// ==WindhawkMod==
// @id              copilot-key-vscode
// @name            Copilot Key -> Zed
// @description     Remaps the Copilot key (Win+Shift+F23) to launch Zed
// @version         2.0
// @author          you
// @include         explorer.exe
// @compilerOptions -luser32 -lshell32
// ==/WindhawkMod==

// ==WindhawkModSettings==
/*
- zedPath: ""
  $name: Path to Zed.exe
  $description: >-
    Leave empty to auto-detect (%LOCALAPPDATA%\Programs\Zed\Zed.exe, then
    Program Files\Zed, then App Paths / PATH lookup for zed.exe).
- arguments: ""
  $name: Command-line arguments
  $description: >-
    Optional arguments passed to Zed (e.g. -e to reuse the existing window,
    or a project path).
*/
// ==/WindhawkModSettings==

#include <windows.h>
#include <shellapi.h>
#include <string>

static HHOOK  g_hook     = nullptr;
static HANDLE g_thread   = nullptr;
static DWORD  g_threadId = 0;
static bool   g_f23Down  = false;

static constexpr ULONG_PTR kMaskMarker = 0x43504B56; // tag for our own injected key

static bool FileExists(const std::wstring& p) {
    DWORD a = GetFileAttributesW(p.c_str());
    return a != INVALID_FILE_ATTRIBUTES && !(a & FILE_ATTRIBUTE_DIRECTORY);
}

static std::wstring Expand(const wchar_t* s) {
    wchar_t buf[MAX_PATH * 2];
    DWORD n = ExpandEnvironmentStringsW(s, buf, ARRAYSIZE(buf));
    return (n && n <= ARRAYSIZE(buf)) ? std::wstring(buf) : std::wstring(s);
}

static DWORD WINAPI LaunchWorker(LPVOID) {
    PCWSTR rawPath = Wh_GetStringSetting(L"zedPath");
    PCWSTR rawArgs = Wh_GetStringSetting(L"arguments");

    std::wstring path = (rawPath && *rawPath) ? Expand(rawPath) : L"";
    std::wstring args = rawArgs ? rawArgs : L"";
    Wh_FreeStringSetting(rawPath);
    Wh_FreeStringSetting(rawArgs);

    if (path.empty()) {
        const wchar_t* candidates[] = {
            L"%LOCALAPPDATA%\\Programs\\Zed\\Zed.exe",
            L"%ProgramFiles%\\Zed\\Zed.exe",
            L"%ProgramFiles(x86)%\\Zed\\Zed.exe",
        };
        for (auto c : candidates) {
            std::wstring p = Expand(c);
            if (FileExists(p)) { path = p; break; }
        }
    }
    if (path.empty()) {
        path = L"zed.exe"; // falls back to App Paths / PATH lookup
    }

    HINSTANCE r = ShellExecuteW(nullptr, L"open", path.c_str(),
                                args.empty() ? nullptr : args.c_str(),
                                nullptr, SW_SHOWNORMAL);
    if ((INT_PTR)r <= 32) {
        Wh_Log(L"Failed to launch Zed (%s), error %d", path.c_str(), (int)(INT_PTR)r);
    }
    return 0;
}

// Sends an unassigned key press so releasing Win afterwards doesn't open the Start menu.
static void SendMaskKey() {
    INPUT in[2] = {};
    in[0].type = INPUT_KEYBOARD;
    in[0].ki.wVk = 0xE8; // unassigned
    in[0].ki.dwExtraInfo = kMaskMarker;
    in[1] = in[0];
    in[1].ki.dwFlags = KEYEVENTF_KEYUP;
    SendInput(2, in, sizeof(INPUT));
}

static LRESULT CALLBACK LowLevelKeyboardProc(int nCode, WPARAM wParam, LPARAM lParam) {
    if (nCode == HC_ACTION) {
        auto* kb = (KBDLLHOOKSTRUCT*)lParam;

        if (kb->vkCode == VK_F23 && kb->dwExtraInfo != kMaskMarker) {
            bool winDown   = (GetAsyncKeyState(VK_LWIN)   & 0x8000) || (GetAsyncKeyState(VK_RWIN) & 0x8000);
            bool shiftDown = (GetAsyncKeyState(VK_SHIFT)  & 0x8000) != 0;
            bool isDown    = (wParam == WM_KEYDOWN || wParam == WM_SYSKEYDOWN);
            bool isUp      = (wParam == WM_KEYUP   || wParam == WM_SYSKEYUP);

            if (isDown && winDown && shiftDown) {
                if (!g_f23Down) {            // ignore auto-repeat
                    g_f23Down = true;
                    SendMaskKey();
                    QueueUserWorkItem(LaunchWorker, nullptr, WT_EXECUTEDEFAULT);
                }
                return 1; // swallow so Copilot doesn't launch
            }
            if (isUp && g_f23Down) {
                g_f23Down = false;
                return 1;
            }
        }
    }
    return CallNextHookEx(g_hook, nCode, wParam, lParam);
}

static DWORD WINAPI HookThread(LPVOID) {
    MSG msg;
    PeekMessageW(&msg, nullptr, WM_USER, WM_USER, PM_NOREMOVE); // create message queue

    g_hook = SetWindowsHookExW(WH_KEYBOARD_LL, LowLevelKeyboardProc,
                               GetModuleHandleW(nullptr), 0);
    if (!g_hook) {
        Wh_Log(L"SetWindowsHookEx failed: %u", GetLastError());
        return 1;
    }

    while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }

    UnhookWindowsHookEx(g_hook);
    g_hook = nullptr;
    return 0;
}

BOOL Wh_ModInit() {
    Wh_Log(L"Copilot key -> Zed: init");
    g_thread = CreateThread(nullptr, 0, HookThread, nullptr, 0, &g_threadId);
    return g_thread != nullptr;
}

void Wh_ModUninit() {
    if (g_thread) {
        PostThreadMessageW(g_threadId, WM_QUIT, 0, 0);
        WaitForSingleObject(g_thread, 3000);
        CloseHandle(g_thread);
        g_thread = nullptr;
    }
}
