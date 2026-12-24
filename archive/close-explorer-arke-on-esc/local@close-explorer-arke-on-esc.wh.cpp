// ==WindhawkMod==
// @id              close-explorer-arke-on-esc
// @name            Close Explorer and Arke on Esc
// @description     Press Esc in File Explorer or Arke to close the window; ignores rename and input fields.
// @version         1.0
// @author          lieyanbang (fork by invader131)
// @include         explorer.exe
// @compilerOptions -lcomdlg32 -limm32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Close Explorer and Arke on Esc

Fork of **Close Explorer on Esc** by [lieyanbang](https://github.com/lieyanbang).
It keeps the original File Explorer behavior and adds the same behavior for
[Arke](https://github.com/Koimsurai/Arke) windows (or any other program you list
in the settings).

**English**

Press **Esc** to close the current window of:

- File Explorer (`CabinetWClass` / `ExploreWClass`)
- Arke (`arke.exe`, main window only)
- Any other executable added to *Also close these programs on Esc*

Safety checks:

- File Explorer: no action while renaming, while a text/input field has focus, or
  when the foreground window is not the current Explorer window.
- Arke and other programs: no action when the window is not the main window
  (owned dialogs, menus and popups are skipped), while a native menu or a
  move/size loop is active, or while an IME composition is in progress.

**Note for Arke:** the key is swallowed, so Arke's own Esc shortcuts (Quick Look,
clearing the filter or the selection, closing menus, cancelling a rename) will not
run while this mod is enabled. That is intended: Esc closes the window instead.

**How it works**

A low-level keyboard hook runs inside `explorer.exe`. On `VK_ESCAPE` it checks the
foreground top-level window and sends `WM_CLOSE` when the window belongs to a
supported program and the safety checks pass.

---

**中文说明**

在 **资源管理器** 或 **Arke** 窗口中按 **Esc** 关闭当前窗口（也可在设置中添加其他程序）。
资源管理器仍会避免在重命名或输入框聚焦时误关；其他程序仅在主窗口、无原生菜单、
无尺寸调整循环、无输入法组合时关闭。

由于 Esc 被拦截，Arke 自身的 Esc 功能（快速预览、清除筛选/选择、关闭菜单、
取消重命名）在该模块启用时不再触发。
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- allowWhenImeCandidate: false
  $name: Allow closing when IME candidate window is present
  $description: Ignore temporary Edit focus created by IME candidate popups (File Explorer only).
- additionalProcesses: arke.exe
  $name: Also close these programs on Esc
  $description: >-
    Comma-separated executable names. Esc closes their main window the same way it
    closes a File Explorer window. Arke is included by default.
*/
// ==/WindhawkModSettings==

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <shlwapi.h>
#include <imm.h>
#pragma comment(lib, "shlwapi.lib")
#pragma comment(lib, "imm32.lib")

// ---------- settings ----------
static bool  g_allowImeCandidate = false;
static WCHAR g_extraProcesses[512] = {}; // comma-separated executable names

// ---------- hook thread state ----------
static HHOOK  g_hook           = nullptr;
static HANDLE g_hookThread     = nullptr;
static DWORD  g_hookThreadId   = 0;
static HANDLE g_hookReadyEvent = nullptr; // signaled after SetWindowsHookEx

// ---------- helpers ----------
static bool IsClass(HWND h, LPCWSTR cls) {
    if (!h) return false;
    WCHAR buf[64] = {};
    if (!GetClassNameW(h, buf, ARRAYSIZE(buf))) return false;
    return lstrcmpiW(buf, cls) == 0;
}

static HWND GetTopLevel(HWND h) {
    return h ? GetAncestor(h, GA_ROOT) : nullptr;
}

static bool IsExplorerTop(HWND hTop) {
    return hTop && (IsClass(hTop, L"CabinetWClass") || IsClass(hTop, L"ExploreWClass"));
}

static bool IsDescendant(HWND parent, HWND child) {
    if (!parent || !child) return false;
    if (parent == child) return true;
    return IsChild(parent, child) != 0;
}

static bool IsInlineRename(HWND hFocus) {
    if (!hFocus) return false;
    if (!IsClass(hFocus, L"Edit") && !IsClass(hFocus, L"RichEdit20W")) return false;
    HWND p = hFocus;
    for (int i = 0; i < 8 && p; ++i) {
        p = GetParent(p);
        if (!p) break;
        if (IsClass(p, L"SHELLDLL_DefView") || IsClass(p, L"DirectUIHWND"))
            return true;
    }
    return false;
}

static bool IsTextInput(HWND hFocus) {
    if (!hFocus) return false;
    if (IsClass(hFocus, L"Edit") || IsClass(hFocus, L"RichEdit20W")) return true;
    if (IsClass(hFocus, L"ComboBox") || IsClass(hFocus, L"ComboBoxEx32")) return true;
    return false;
}

static bool IsImeCandidate(HWND hFocus, HWND explorerTop) {
    HWND top = GetTopLevel(hFocus);
    return top && top != explorerTop;
}

static bool SafeToCloseExplorer(HWND explorerTop) {
    if (!explorerTop) return false;

    GUITHREADINFO gi = { sizeof(gi) };
    DWORD tid = GetWindowThreadProcessId(explorerTop, nullptr);
    if (!GetGUIThreadInfo(tid, &gi)) return false;

    HWND hFocus = gi.hwndFocus;
    if (!IsDescendant(explorerTop, hFocus)) return false;
    if (IsInlineRename(hFocus)) return false;

    if (IsTextInput(hFocus)) {
        if (!(g_allowImeCandidate && IsImeCandidate(hFocus, explorerTop)))
            return false;
    }
    return true;
}

// ---------- other programs (Arke) ----------
static const WCHAR* FileNamePart(const WCHAR* path) {
    const WCHAR* name = path;
    for (const WCHAR* p = path; p && *p; ++p) {
        if (*p == L'\\' || *p == L'/') name = p + 1;
    }
    return name;
}

static bool GetWindowProcessName(HWND hWnd, WCHAR* buf, DWORD cch) {
    DWORD pid = 0;
    GetWindowThreadProcessId(hWnd, &pid);
    if (!pid) return false;

    HANDLE proc = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
    if (!proc) return false;

    DWORD size = cch;
    BOOL ok = QueryFullProcessImageNameW(proc, 0, buf, &size);
    CloseHandle(proc);
    if (ok && size < cch) buf[size] = L'\0';
    return ok != FALSE;
}

// Matches the window's executable name against the comma-separated setting.
static bool IsExtraProcessWindow(HWND hWnd) {
    if (!g_extraProcesses[0]) return false;

    WCHAR path[MAX_PATH] = {};
    if (!GetWindowProcessName(hWnd, path, ARRAYSIZE(path))) return false;

    const WCHAR* name = FileNamePart(path);
    int nameLen = lstrlenW(name);

    const WCHAR* p = g_extraProcesses;
    while (*p) {
        while (*p == L' ' || *p == L'\t' || *p == L',') ++p;
        if (!*p) break;

        const WCHAR* end = p;
        while (*end && *end != L',') ++end;

        const WCHAR* tail = end;
        while (tail > p && (tail[-1] == L' ' || tail[-1] == L'\t')) --tail;

        int len = (int)(tail - p);
        if (len > 0 && len == nameLen && _wcsnicmp(p, name, len) == 0)
            return true;

        p = end;
    }
    return false;
}

static bool IsComposingIme(HWND hFocus) {
    if (!hFocus) return false;
    HIMC imc = ImmGetContext(hFocus);
    if (!imc) return false;
    LONG len = ImmGetCompositionStringW(imc, GCS_COMPSTR, nullptr, 0);
    ImmReleaseContext(hFocus, imc);
    return len > 0;
}

static bool SafeToCloseApp(HWND top) {
    if (!top || !IsWindowVisible(top) || IsIconic(top)) return false;

    // Main window only: skip owned windows (dialogs), popups and tool windows.
    if (GetWindow(top, GW_OWNER) != nullptr) return false;
    if (GetWindowLongW(top, GWL_STYLE) & WS_POPUP) return false;
    if (GetWindowLongW(top, GWL_EXSTYLE) & WS_EX_TOOLWINDOW) return false;
    if (!IsWindowEnabled(top)) return false;
    if (IsClass(top, L"#32770")) return false; // native dialog

    GUITHREADINFO gi = { sizeof(gi) };
    DWORD tid = GetWindowThreadProcessId(top, nullptr);
    if (!GetGUIThreadInfo(tid, &gi)) return false;

    // Esc must keep its normal meaning while a menu or a move/size loop is active.
    if (gi.flags & (GUI_INMENUMODE | GUI_POPUPMENUMODE | GUI_SYSTEMMENUMODE | GUI_INMOVESIZE))
        return false;

    // Esc must keep cancelling the IME composition.
    if (IsComposingIme(gi.hwndFocus) || IsComposingIme(top))
        return false;

    return true;
}

// ---------- keyboard hook ----------
static LRESULT CALLBACK LowLevelKeyboardProc(int code, WPARAM wParam, LPARAM lParam) {
    if (code == HC_ACTION) {
        const KBDLLHOOKSTRUCT* ks = reinterpret_cast<const KBDLLHOOKSTRUCT*>(lParam);
        if ((wParam == WM_KEYDOWN || wParam == WM_SYSKEYDOWN) && ks->vkCode == VK_ESCAPE) {
            HWND fg = GetForegroundWindow();
            HWND top = GetTopLevel(fg);

            if (IsExplorerTop(top) && SafeToCloseExplorer(top)) {
                PostMessageW(top, WM_CLOSE, 0, 0);
                return 1; // consume Esc
            }

            if (IsExtraProcessWindow(top) && SafeToCloseApp(top)) {
                Wh_Log(L"Closing window 0x%08X on Esc", (UINT)(ULONG_PTR)top);
                PostMessageW(top, WM_CLOSE, 0, 0);
                return 1; // consume Esc
            }
        }
    }
    return CallNextHookEx(g_hook, code, wParam, lParam);
}

// ---------- hook thread ----------
static DWORD WINAPI HookThreadProc(LPVOID) {
    // Obtain the HMODULE of this DLL for SetWindowsHookEx.
    HMODULE hMod = nullptr;
    GetModuleHandleExW(
        GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
        reinterpret_cast<LPCWSTR>(&LowLevelKeyboardProc),
        &hMod);

    g_hook = SetWindowsHookExW(WH_KEYBOARD_LL, LowLevelKeyboardProc, hMod, 0);
    if (g_hookReadyEvent) SetEvent(g_hookReadyEvent);

    if (!g_hook) {
        g_hookThreadId = 0;
        return 0;
    }

    // Message loop required by WH_KEYBOARD_LL delivery.
    MSG msg;
    while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }

    if (g_hook) {
        UnhookWindowsHookEx(g_hook);
        g_hook = nullptr;
    }
    g_hookThreadId = 0;
    return 0;
}

// ---------- windhawk entry points ----------
static void LoadSettings() {
    g_allowImeCandidate = Wh_GetIntSetting(L"allowWhenImeCandidate") != 0;

    PCWSTR extra = Wh_GetStringSetting(L"additionalProcesses");
    if (extra) {
        lstrcpynW(g_extraProcesses, extra, ARRAYSIZE(g_extraProcesses));
        Wh_FreeStringSetting(extra);
    } else {
        g_extraProcesses[0] = L'\0';
    }
}

BOOL Wh_ModInit() {
    LoadSettings();

    g_hookReadyEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!g_hookReadyEvent) return FALSE;

    g_hookThread = CreateThread(nullptr, 0, HookThreadProc, nullptr, 0, &g_hookThreadId);
    if (!g_hookThread) {
        CloseHandle(g_hookReadyEvent);
        g_hookReadyEvent = nullptr;
        return FALSE;
    }

    // Wait for the hook attempt to complete (install success or fail).
    WaitForSingleObject(g_hookReadyEvent, 5000);
    CloseHandle(g_hookReadyEvent);
    g_hookReadyEvent = nullptr;

    if (!g_hook) {
        if (g_hookThread) {
            WaitForSingleObject(g_hookThread, INFINITE);
            CloseHandle(g_hookThread);
            g_hookThread = nullptr;
        }
        g_hookThreadId = 0;
        return FALSE;
    }

    Wh_Log(L"Keyboard hook installed");
    return TRUE;
}

void Wh_ModUninit() {
    if (g_hookThreadId) {
        PostThreadMessageW(g_hookThreadId, WM_QUIT, 0, 0);
    }
    if (g_hookThread) {
        WaitForSingleObject(g_hookThread, 3000);
        CloseHandle(g_hookThread);
        g_hookThread = nullptr;
    }
}

void Wh_ModSettingsChanged() {
    LoadSettings();
}
