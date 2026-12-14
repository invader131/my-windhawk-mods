// ==WindhawkMod==
// @id              win-tab-elevated-relay
// @name            Win+Tab over elevated windows (Mission Control relay)
// @description     Makes the macOS Gestures - Mission Control mod catch Win+Tab (and Win+X) while an elevated / "Run as administrator" window has focus, where UIPI stops the gestures mod's own keyboard hook in explorer.exe.
// @version         1.0.3
// @author          invader131
// @include         windhawk.exe
// @include         windhawk-mod-elevated.exe
// @architecture    x86-64
// @compilerOptions -luser32 -ladvapi32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Win+Tab over elevated windows (Mission Control relay)

The **macOS Gestures - Mission Control** mod runs inside `explorer.exe`,
which is a normal-integrity process. Its Win+Tab interception uses a
`WH_KEYBOARD_LL` hook, and Windows (UIPI) does not deliver keys to a
lower-integrity hook while an elevated window has focus. The result: over an
admin window, Win+Tab opens Windows' own Task View instead of Mission Control.
Touchpad swipes are not affected.

This mod runs in Windhawk's built-in **elevated host**
(`windhawk-mod-elevated.exe`), installs the same kind of keyboard hook at high
integrity, and when the focused window is elevated:

1. swallows Win+Tab (so Windows' Task View does not open), and
2. posts the gestures mod's own `WM_APP + 3` message to its overlay window
   (`MacGesturesMissionControlOverlay`), which opens/closes Mission Control.

When the focused window is not elevated, this mod does nothing: the gestures
mod's own hook in `explorer.exe` keeps handling Win+Tab exactly as before.

## Notes

* It reads `replaceWinTab` / `replaceWinX` from the gestures mod's settings
  (`HKLM\SOFTWARE\Windhawk\Engine\Mods\local@macos-gestures-mission-control-fork\Settings`),
  so turning those options off in the gestures mod also turns the relay off.
* If the gestures mod is disabled or its overlay does not exist, the relay does
  not swallow anything; Win+Tab falls back to the Windows default.
* This is a companion to the gestures mod. It depends on that mod's overlay
  window class and message number, which are internal to it.
* A diagnostic log is written to `%LOCALAPPDATA%\windhawk-win-tab-relay.log`.
*/
// ==/WindhawkModReadme==

#include <windows.h>
#include <sddl.h>
#include <cstdarg>
#include <cstdio>
#include <cwchar>
#include <windhawk_tool_mod.h>

extern "C" IMAGE_DOS_HEADER __ImageBase;

namespace {

constexpr UINT kMsgWinTab = WM_APP + 3;  // macOS Gestures: WM_APP_WIN_TAB
constexpr wchar_t kOverlayClass[] = L"MacGesturesMissionControlOverlay";

constexpr wchar_t kGesturesSettingsPath[] =
    L"SOFTWARE\\Windhawk\\Engine\\Mods\\local@macos-gestures-mission-control-fork\\Settings";

// Explorer (medium integrity) cannot send WM_CLOSE to elevated windows. The
// gestures mod asks us over this pipe; we perform the close from up here.
constexpr wchar_t kClosePipeName[] =
    L"\\\\.\\pipe\\windhawk-win-tab-relay-close";

// Explorer also cannot activate an elevated window: SetForegroundWindow from a
// lower integrity process silently does nothing for a higher integrity target,
// so Mission Control's pick appears to "roll back" when its overlay closes.
// The gestures mod sends the pick here and we put it in the foreground from up
// here, where the integrity levels match.
constexpr wchar_t kFocusPipeName[] =
    L"\\\\.\\pipe\\windhawk-win-tab-relay-focus";

HINSTANCE ModuleInstance() {
    return reinterpret_cast<HINSTANCE>(&__ImageBase);
}

HANDLE g_hookThread = nullptr;
DWORD g_hookThreadId = 0;
HHOOK g_hook = nullptr;

HANDLE g_closeThread = nullptr;
DWORD g_closeThreadId = 0;
volatile bool g_closeThreadStop = false;

HANDLE g_focusThread = nullptr;
DWORD g_focusThreadId = 0;
volatile bool g_focusThreadStop = false;

// Hook-thread state: whether we swallowed the press and must also swallow the
// matching release.
bool g_tabDown = false;
bool g_xDown = false;

void FileLog(const wchar_t* fmt, ...) {
    wchar_t path[MAX_PATH];
    DWORD n = GetEnvironmentVariableW(L"LOCALAPPDATA", path, MAX_PATH);
    if (!n || n >= MAX_PATH - 40) {
        return;
    }
    wcscat_s(path, L"\\windhawk-win-tab-relay.log");

    HANDLE f = CreateFileW(path, FILE_APPEND_DATA,
                           FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr,
                           OPEN_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (f == INVALID_HANDLE_VALUE) {
        return;
    }

    SYSTEMTIME st{};
    GetLocalTime(&st);
    wchar_t line[1024];
    int off = swprintf_s(line, L"%04u-%02u-%02u %02u:%02u:%02u.%03u ",
                         st.wYear, st.wMonth, st.wDay, st.wHour, st.wMinute,
                         st.wSecond, st.wMilliseconds);
    if (off > 0) {
        va_list args;
        va_start(args, fmt);
        _vsnwprintf_s(line + off, ARRAYSIZE(line) - off, _TRUNCATE, fmt, args);
        va_end(args);
        size_t len = wcslen(line);
        if (len < ARRAYSIZE(line) - 2) {
            line[len++] = L'\r';
            line[len++] = L'\n';
            line[len] = 0;
        }
    }

    DWORD written = 0;
    WriteFile(f, line, static_cast<DWORD>(wcslen(line) * sizeof(wchar_t)),
              &written, nullptr);
    CloseHandle(f);
}

bool KeyHeld(int vk) {
    return (GetAsyncKeyState(vk) & 0x8000) != 0;
}

void EnableSecurityPrivilege() {
    HANDLE token = nullptr;
    if (!OpenProcessToken(GetCurrentProcess(),
                          TOKEN_ADJUST_PRIVILEGES | TOKEN_QUERY, &token)) {
        return;
    }
    LUID luid{};
    if (LookupPrivilegeValueW(nullptr, SE_SECURITY_NAME, &luid)) {
        TOKEN_PRIVILEGES tp{};
        tp.PrivilegeCount = 1;
        tp.Privileges[0].Luid = luid;
        tp.Privileges[0].Attributes = SE_PRIVILEGE_ENABLED;
        AdjustTokenPrivileges(token, FALSE, &tp, sizeof(tp), nullptr, nullptr);
    }
    CloseHandle(token);
}

bool CurrentUserSidString(wchar_t* out, size_t cch) {
    HANDLE token = nullptr;
    if (!OpenProcessToken(GetCurrentProcess(), TOKEN_QUERY, &token)) {
        return false;
    }
    BYTE buffer[256] = {};
    DWORD needed = 0;
    bool ok = false;
    if (GetTokenInformation(token, TokenUser, buffer, sizeof(buffer),
                            &needed)) {
        auto* user = reinterpret_cast<TOKEN_USER*>(buffer);
        wchar_t* sidString = nullptr;
        if (ConvertSidToStringSidW(user->User.Sid, &sidString)) {
            wcscpy_s(out, cch, sidString);
            LocalFree(sidString);
            ok = true;
        }
    }
    CloseHandle(token);
    return ok;
}

// The pipe must be writable by explorer.exe (medium integrity). Objects created
// by an elevated process get a high mandatory label, which blocks that write, so
// the descriptor explicitly lowers the label to medium and grants the user.
PSECURITY_DESCRIPTOR BuildPipeSecurityDescriptor() {
    wchar_t sid[256];
    if (!CurrentUserSidString(sid, ARRAYSIZE(sid))) {
        FileLog(L"pipe: failed to get the user SID: %lu", GetLastError());
        return nullptr;
    }

    wchar_t sddl[512];
    swprintf_s(sddl, L"D:(A;;GA;;;SY)(A;;GA;;;%s)S:(ML;;NW;;;ME)", sid);

    PSECURITY_DESCRIPTOR sd = nullptr;
    if (!ConvertStringSecurityDescriptorToSecurityDescriptorW(
            sddl, SDDL_REVISION_1, &sd, nullptr)) {
        FileLog(L"pipe: SDDL conversion failed: %lu", GetLastError());
        return nullptr;
    }
    FileLog(L"pipe: security descriptor for %s", sid);
    return sd;
}

bool WinHeld() {
    return KeyHeld(VK_LWIN) || KeyHeld(VK_RWIN);
}

// Reads a boolean-ish value from the gestures mod's settings. Returns false if
// the key/value is missing (mod not installed, or option never written).
bool GesturesSettingOn(const wchar_t* name) {
    HKEY key = nullptr;
    if (RegOpenKeyExW(HKEY_LOCAL_MACHINE, kGesturesSettingsPath, 0,
                      KEY_QUERY_VALUE, &key) != ERROR_SUCCESS) {
        return false;
    }

    DWORD type = 0;
    BYTE data[64] = {};
    DWORD size = sizeof(data);
    LONG r = RegQueryValueExW(key, name, nullptr, &type, data, &size);
    RegCloseKey(key);
    if (r != ERROR_SUCCESS) {
        return false;
    }

    if (type == REG_DWORD) {
        DWORD v = 0;
        memcpy(&v, data, sizeof(v));
        return v != 0;
    }
    if (type == REG_SZ) {
        const wchar_t* s = reinterpret_cast<const wchar_t*>(data);
        return s[0] == L'1' || s[0] == L't' || s[0] == L'T' || s[0] == L'y' ||
               s[0] == L'Y';
    }
    return false;
}

// True when the process runs at high integrity ("Run as administrator").
bool ProcessIsHighIntegrity(DWORD pid) {
    bool high = false;
    HANDLE proc = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
    if (!proc) {
        return false;
    }

    HANDLE token = nullptr;
    if (OpenProcessToken(proc, TOKEN_QUERY, &token)) {
        BYTE buffer[SECURITY_MAX_SID_SIZE + sizeof(TOKEN_MANDATORY_LABEL) + 8] = {};
        DWORD needed = 0;
        if (GetTokenInformation(token, TokenIntegrityLevel, buffer,
                                sizeof(buffer), &needed)) {
            auto* label = reinterpret_cast<TOKEN_MANDATORY_LABEL*>(buffer);
            if (label->Label.Sid) {
                DWORD count = *GetSidSubAuthorityCount(label->Label.Sid);
                if (count > 0) {
                    DWORD rid = *GetSidSubAuthority(label->Label.Sid, count - 1);
                    high = rid >= SECURITY_MANDATORY_HIGH_RID;
                }
            }
        }
        CloseHandle(token);
    }

    CloseHandle(proc);
    return high;
}

bool ForegroundIsHighIntegrity() {
    HWND fg = GetForegroundWindow();
    if (!fg) {
        return false;
    }
    DWORD pid = 0;
    GetWindowThreadProcessId(fg, &pid);
    return pid != 0 && ProcessIsHighIntegrity(pid);
}

// An unassigned key pressed while Win is down, so Windows treats the press as
// a shortcut and doesn't open the Start menu when Win is released.
void MaskWinKey() {
    INPUT in[2] = {};
    in[0].type = INPUT_KEYBOARD;
    in[0].ki.wVk = 0xE8;
    in[1] = in[0];
    in[1].ki.dwFlags = KEYEVENTF_KEYUP;
    SendInput(2, in, sizeof(INPUT));
}

// The gestures mod's overlay lives in explorer.exe. Find it on demand.
HWND FindGesturesOverlay() {
    HWND hwnd = FindWindowW(kOverlayClass, nullptr);
    return (hwnd && IsWindow(hwnd)) ? hwnd : nullptr;
}

bool RelayKey(UINT vk, WPARAM wp, LPARAM lp) {
    const auto* k = reinterpret_cast<const KBDLLHOOKSTRUCT*>(lp);
    if (k->flags & LLKHF_INJECTED) {
        return false;  // never react to synthetic input
    }

    const bool down = (wp == WM_KEYDOWN || wp == WM_SYSKEYDOWN);
    bool* downFlag = nullptr;
    bool settingEnabled = false;

    if (vk == VK_TAB) {
        downFlag = &g_tabDown;
    } else if (vk == 'X') {
        downFlag = &g_xDown;
    } else {
        return false;
    }

    if (!down) {
        if (*downFlag) {
            *downFlag = false;
            return true;  // swallow the release of a press we swallowed
        }
        return false;
    }

    // Cheap checks first: only Win+Tab / Win+X reach the more expensive ones.
    if (!WinHeld() || KeyHeld(VK_CONTROL) || KeyHeld(VK_MENU)) {
        return false;
    }
    if (vk == 'X' && KeyHeld(VK_SHIFT)) {
        return false;
    }
    if (!ForegroundIsHighIntegrity()) {
        return false;  // the gestures mod's own explorer hook handles this
    }
    settingEnabled = (vk == VK_TAB) ? GesturesSettingOn(L"replaceWinTab")
                                    : GesturesSettingOn(L"replaceWinX");
    if (!settingEnabled) {
        return false;
    }

    HWND overlay = FindGesturesOverlay();
    if (!overlay) {
        return false;  // let Windows handle it rather than swallowing silently
    }

    if (!*downFlag) {  // ignore key repeat
        *downFlag = true;
        MaskWinKey();
        if (!PostMessageW(overlay, kMsgWinTab, 0, 0)) {
            FileLog(L"PostMessageW(%p) failed: %lu", overlay, GetLastError());
        } else {
            DWORD fgPid = 0;
            HWND fg = GetForegroundWindow();
            if (fg) {
                GetWindowThreadProcessId(fg, &fgPid);
            }
            FileLog(L"relayed Win+%c over elevated pid %lu to overlay %p", vk,
                    fgPid, overlay);
        }
    }
    return true;  // swallow: no native Task View / power menu
}

LRESULT CALLBACK RelayHookProc(int code, WPARAM wp, LPARAM lp) {
    if (code == HC_ACTION) {
        const auto* k = reinterpret_cast<const KBDLLHOOKSTRUCT*>(lp);
        if (RelayKey(k->vkCode, wp, lp)) {
            return 1;
        }
    }
    return CallNextHookEx(nullptr, code, wp, lp);
}

DWORD WINAPI HookThreadProc(void*) {
    MSG msg{};
    PeekMessageW(&msg, nullptr, WM_USER, WM_USER, PM_NOREMOVE);

    g_hook = SetWindowsHookExW(WH_KEYBOARD_LL, RelayHookProc, ModuleInstance(), 0);
    if (!g_hook) {
        FileLog(L"SetWindowsHookExW failed: %lu", GetLastError());
        return 0;
    }
    FileLog(L"keyboard hook installed (pid %lu)", GetCurrentProcessId());

    while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }

    UnhookWindowsHookEx(g_hook);
    g_hook = nullptr;
    FileLog(L"keyboard hook removed (pid %lu)", GetCurrentProcessId());
    return 0;
}

// Brings target to the foreground from this (high integrity) process. Attaching
// the calling thread to the current foreground thread's input queue is the
// reliable way around the foreground-lock rules; running at high integrity is
// what makes it work when the target itself is elevated.
bool ForceForeground(HWND target) {
    if (!target || !IsWindow(target)) {
        return false;
    }
    if (IsIconic(target)) {
        ShowWindowAsync(target, SW_RESTORE);
    }
    if (GetForegroundWindow() == target) {
        return true;
    }

    HWND fg = GetForegroundWindow();
    DWORD fgThread = fg ? GetWindowThreadProcessId(fg, nullptr) : 0;
    const DWORD myThread = GetCurrentThreadId();
    bool attached = false;
    if (fgThread && fgThread != myThread) {
        attached = AttachThreadInput(myThread, fgThread, TRUE) != FALSE;
        if (!attached) {
            FileLog(L"focus: AttachThreadInput(%lu,%lu) failed: %lu", myThread,
                    fgThread, GetLastError());
        }
    }

    BringWindowToTop(target);
    const BOOL ok = SetForegroundWindow(target);
    const DWORD err = ok ? 0 : GetLastError();

    if (attached) {
        AttachThreadInput(myThread, fgThread, FALSE);
    }
    FileLog(L"focus request: hwnd %p ok=%d err=%lu attached=%d", target,
            static_cast<int>(ok), static_cast<unsigned long>(err),
            static_cast<int>(attached));
    return ok != FALSE;
}

DWORD WINAPI CloseServerThreadProc(void*) {
    EnableSecurityPrivilege();
    PSECURITY_DESCRIPTOR sd = BuildPipeSecurityDescriptor();
    SECURITY_ATTRIBUTES sa{};
    if (sd) {
        sa.nLength = sizeof(sa);
        sa.lpSecurityDescriptor = sd;
        sa.bInheritHandle = FALSE;
    }

    FileLog(L"close pipe server started (pid %lu)", GetCurrentProcessId());
    while (!g_closeThreadStop) {
        HANDLE pipe =
            CreateNamedPipeW(kClosePipeName, PIPE_ACCESS_INBOUND,
                             PIPE_TYPE_BYTE | PIPE_READMODE_BYTE | PIPE_WAIT,
                             PIPE_UNLIMITED_INSTANCES, sizeof(ULONG_PTR),
                             sizeof(ULONG_PTR), 0, sd ? &sa : nullptr);
        if (pipe == INVALID_HANDLE_VALUE) {
            DWORD err = GetLastError();
            FileLog(L"CreateNamedPipeW failed: %lu", err);
            if (sd) {
                LocalFree(sd);
                sd = nullptr;
                sa.lpSecurityDescriptor = nullptr;
                FileLog(L"pipe: falling back to the default descriptor");
            }
            Sleep(1000);
            continue;
        }

        BOOL connected = ConnectNamedPipe(pipe, nullptr);
        if (!connected && GetLastError() != ERROR_PIPE_CONNECTED) {
            DWORD err = GetLastError();
            CloseHandle(pipe);
            if (!g_closeThreadStop) {
                FileLog(L"ConnectNamedPipe failed: %lu", err);
                Sleep(200);
            }
            continue;
        }

        ULONG_PTR hwndValue = 0;
        DWORD total = 0;
        while (total < sizeof(hwndValue)) {
            DWORD read = 0;
            if (!ReadFile(pipe, reinterpret_cast<BYTE*>(&hwndValue) + total,
                          static_cast<DWORD>(sizeof(hwndValue) - total), &read,
                          nullptr) ||
                read == 0) {
                break;
            }
            total += read;
        }

        if (total == sizeof(hwndValue)) {
            HWND hwnd = reinterpret_cast<HWND>(hwndValue);
            DWORD pid = 0;
            if (hwnd && IsWindow(hwnd)) {
                GetWindowThreadProcessId(hwnd, &pid);
            }
            if (pid && ProcessIsHighIntegrity(pid)) {
                BOOL posted = PostMessageW(hwnd, WM_CLOSE, 0, 0);
                DWORD err = posted ? 0 : GetLastError();
                FileLog(L"close request: hwnd %p pid %lu posted=%d err=%lu",
                        hwnd, pid, static_cast<int>(posted),
                        static_cast<unsigned long>(err));
            } else {
                FileLog(L"close request for non-elevated hwnd %p pid %lu ignored",
                        hwnd, pid);
            }
        }

        DisconnectNamedPipe(pipe);
        CloseHandle(pipe);
    }
    if (sd) {
        LocalFree(sd);
    }
    FileLog(L"close pipe server stopped");
    return 0;
}

DWORD WINAPI FocusServerThreadProc(void*) {
    // AttachThreadInput wants a thread with an input queue; create one without
    // pumping it (the activation messages go to the windows' own threads).
    MSG msg{};
    PeekMessageW(&msg, nullptr, WM_USER, WM_USER, PM_NOREMOVE);

    EnableSecurityPrivilege();
    PSECURITY_DESCRIPTOR sd = BuildPipeSecurityDescriptor();
    SECURITY_ATTRIBUTES sa{};
    if (sd) {
        sa.nLength = sizeof(sa);
        sa.lpSecurityDescriptor = sd;
        sa.bInheritHandle = FALSE;
    }

    FileLog(L"focus pipe server started (pid %lu)", GetCurrentProcessId());
    while (!g_focusThreadStop) {
        HANDLE pipe =
            CreateNamedPipeW(kFocusPipeName, PIPE_ACCESS_INBOUND,
                             PIPE_TYPE_BYTE | PIPE_READMODE_BYTE | PIPE_WAIT,
                             PIPE_UNLIMITED_INSTANCES, sizeof(ULONG_PTR),
                             sizeof(ULONG_PTR), 0, sd ? &sa : nullptr);
        if (pipe == INVALID_HANDLE_VALUE) {
            DWORD err = GetLastError();
            FileLog(L"focus: CreateNamedPipeW failed: %lu", err);
            if (sd) {
                LocalFree(sd);
                sd = nullptr;
                sa.lpSecurityDescriptor = nullptr;
                FileLog(L"focus: falling back to the default descriptor");
            }
            Sleep(1000);
            continue;
        }

        BOOL connected = ConnectNamedPipe(pipe, nullptr);
        if (!connected && GetLastError() != ERROR_PIPE_CONNECTED) {
            DWORD err = GetLastError();
            CloseHandle(pipe);
            if (!g_focusThreadStop) {
                FileLog(L"focus: ConnectNamedPipe failed: %lu", err);
                Sleep(200);
            }
            continue;
        }

        ULONG_PTR hwndValue = 0;
        DWORD total = 0;
        while (total < sizeof(hwndValue)) {
            DWORD read = 0;
            if (!ReadFile(pipe, reinterpret_cast<BYTE*>(&hwndValue) + total,
                          static_cast<DWORD>(sizeof(hwndValue) - total), &read,
                          nullptr) ||
                read == 0) {
                break;
            }
            total += read;
        }

        if (total == sizeof(hwndValue)) {
            HWND hwnd = reinterpret_cast<HWND>(hwndValue);
            DWORD pid = 0;
            if (hwnd && IsWindow(hwnd)) {
                GetWindowThreadProcessId(hwnd, &pid);
            }
            if (pid && ProcessIsHighIntegrity(pid)) {
                ForceForeground(hwnd);
            } else {
                FileLog(L"focus request for non-elevated hwnd %p pid %lu ignored",
                        hwnd, pid);
            }
        }

        DisconnectNamedPipe(pipe);
        CloseHandle(pipe);
    }
    if (sd) {
        LocalFree(sd);
    }
    FileLog(L"focus pipe server stopped");
    return 0;
}

}  // namespace

BOOL WhTool_ModInit() {
    wchar_t exe[MAX_PATH] = {};
    GetModuleFileNameW(nullptr, exe, MAX_PATH);

    // The mod is installed for the elevated host only; stay inert anywhere else.
    if (!wcsstr(exe, L"windhawk-mod-elevated.exe")) {
        FileLog(L"loaded in %s (not the elevated host): idle", exe);
        return TRUE;
    }

    FileLog(L"---- relay init in %s (pid %lu) ----", exe, GetCurrentProcessId());

    g_hookThread = CreateThread(nullptr, 0, HookThreadProc, nullptr, 0,
                                &g_hookThreadId);
    if (!g_hookThread) {
        FileLog(L"CreateThread failed: %lu", GetLastError());
        return FALSE;
    }

    g_closeThread = CreateThread(nullptr, 0, CloseServerThreadProc, nullptr, 0,
                                 &g_closeThreadId);
    if (!g_closeThread) {
        // The Win+Tab relay still works; closing elevated windows won't.
        FileLog(L"close server thread failed: %lu", GetLastError());
    }

    g_focusThread = CreateThread(nullptr, 0, FocusServerThreadProc, nullptr, 0,
                                 &g_focusThreadId);
    if (!g_focusThread) {
        // The Win+Tab relay still works; activating elevated windows won't.
        FileLog(L"focus server thread failed: %lu", GetLastError());
    }
    return TRUE;
}

void WhTool_ModSettingsChanged() {
    // Nothing to reload: the hook reads the gestures mod's settings on demand.
}

void WhTool_ModUninit() {
    if (g_hookThread) {
        PostThreadMessageW(g_hookThreadId, WM_QUIT, 0, 0);
        WaitForSingleObject(g_hookThread, 3000);
        CloseHandle(g_hookThread);
        g_hookThread = nullptr;
        g_hookThreadId = 0;
    }

    if (g_closeThread) {
        g_closeThreadStop = true;
        // Unblock ConnectNamedPipe by connecting to our own pipe.
        HANDLE unblock = CreateFileW(kClosePipeName, GENERIC_WRITE, 0, nullptr,
                                     OPEN_EXISTING, 0, nullptr);
        if (unblock != INVALID_HANDLE_VALUE) {
            CloseHandle(unblock);
        }
        WaitForSingleObject(g_closeThread, 3000);
        CloseHandle(g_closeThread);
        g_closeThread = nullptr;
        g_closeThreadId = 0;
    }

    if (g_focusThread) {
        g_focusThreadStop = true;
        // Unblock ConnectNamedPipe by connecting to our own pipe.
        HANDLE unblock = CreateFileW(kFocusPipeName, GENERIC_WRITE, 0, nullptr,
                                     OPEN_EXISTING, 0, nullptr);
        if (unblock != INVALID_HANDLE_VALUE) {
            CloseHandle(unblock);
        }
        WaitForSingleObject(g_focusThread, 3000);
        CloseHandle(g_focusThread);
        g_focusThread = nullptr;
        g_focusThreadId = 0;
    }
}
