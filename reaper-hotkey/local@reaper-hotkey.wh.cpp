// ==WindhawkMod==
// @id              reaper-hotkey
// @name            Launch REAPER (Ctrl+Shift+R)
// @description     Opens the REAPER (x64) shortcut with Ctrl+Shift+R
// @version         1.0
// @author          you
// @include         explorer.exe
// @compilerOptions -luser32 -lshell32
// ==/WindhawkMod==

#include <windows.h>
#include <shellapi.h>

static const wchar_t* kTarget =
    L"C:\\ProgramData\\Microsoft\\Windows\\Start Menu\\Programs\\REAPER (x64)\\REAPER (x64).lnk";

static HANDLE g_thread = nullptr;
static HANDLE g_ready = nullptr;
static DWORD g_threadId = 0;

static void Launch() {
    HINSTANCE r = ShellExecuteW(nullptr, L"open", kTarget, nullptr, nullptr, SW_SHOWNORMAL);
    if ((INT_PTR)r <= 32) {
        Wh_Log(L"ShellExecute failed: %d", (int)(INT_PTR)r);
    }
}

static DWORD WINAPI HotkeyThread(LPVOID) {
    MSG msg;
    PeekMessageW(&msg, nullptr, WM_USER, WM_USER, PM_NOREMOVE); // create message queue
    g_threadId = GetCurrentThreadId();
    SetEvent(g_ready);

    if (!RegisterHotKey(nullptr, 1, MOD_CONTROL | MOD_SHIFT | MOD_NOREPEAT, 'R')) {
        Wh_Log(L"RegisterHotKey failed: %lu", GetLastError());
        return 1;
    }

    while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
        if (msg.message == WM_HOTKEY && msg.wParam == 1) {
            Launch();
        }
    }

    UnregisterHotKey(nullptr, 1);
    return 0;
}

BOOL Wh_ModInit() {
    g_ready = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    g_thread = CreateThread(nullptr, 0, HotkeyThread, nullptr, 0, nullptr);
    if (!g_thread) return FALSE;
    WaitForSingleObject(g_ready, 2000);
    return TRUE;
}

void Wh_ModUninit() {
    if (g_thread) {
        PostThreadMessageW(g_threadId, WM_QUIT, 0, 0);
        WaitForSingleObject(g_thread, 2000);
        CloseHandle(g_thread);
        g_thread = nullptr;
    }
    if (g_ready) {
        CloseHandle(g_ready);
        g_ready = nullptr;
    }
}