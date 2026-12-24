// ==WindhawkMod==
// @id              reaper-hotkey
// @name            Launch REAPER (Ctrl+Shift+R)
// @description     Opens REAPER (x64) with Ctrl+Shift+R
// @version         1.2
// @author          you
// @include         explorer.exe
// @compilerOptions -luser32 -lshell32
// ==/WindhawkMod==

// Changelog:
// 1.2 - Robustness pass: the hotkey thread id is now returned by CreateThread
//       instead of being written from the thread, Wh_ModUninit waits for the
//       thread to really exit before closing its handle (closing it early could
//       let Windhawk unload this DLL while the thread still runs), and the
//       startup wait distinguishes "hotkey not registered" from "thread never
//       became ready" instead of reporting both as a hotkey conflict.
// 1.1 - Fixed the target path. 1.0 pointed at
//       "...\Start Menu\Programs\REAPER (x64)\REAPER (x64).lnk", a subfolder that
//       doesn't exist, so ShellExecuteW failed with SE_ERR_FNF (2) and nothing
//       happened. Now the real shortcut is used, with fallbacks, and every
//       failure is logged with the path that was tried.
// 1.0 - Initial version.

#include <windows.h>
#include <shellapi.h>

static HANDLE g_thread = nullptr;
static HANDLE g_ready = nullptr;
static DWORD g_threadId = 0;
static volatile bool g_hotkeyRegistered = false;
static volatile DWORD g_registerError = 0;

// Ordered list of launch targets. The first one that exists wins.
static const wchar_t* kCandidates[] = {
    // Machine-wide Start Menu shortcut (what the installer creates).
    L"%ProgramData%\\Microsoft\\Windows\\Start Menu\\Programs\\REAPER (x64).lnk",
    // Per-user Start Menu shortcut.
    L"%APPDATA%\\Microsoft\\Windows\\Start Menu\\Programs\\REAPER (x64).lnk",
    // Last resort: the executable itself.
    L"%ProgramFiles%\\REAPER (x64)\\reaper.exe",
};

static bool ExpandPath(const wchar_t* in, wchar_t* out, size_t cch) {
    DWORD n = ExpandEnvironmentStringsW(in, out, (DWORD)cch);
    if (n == 0 || n > cch) {
        Wh_Log(L"ExpandEnvironmentStringsW failed for %s", in);
        return false;
    }
    return true;
}

// Returns true if something was actually started.
static bool TryLaunch(const wchar_t* path) {
    if (GetFileAttributesW(path) == INVALID_FILE_ATTRIBUTES) {
        return false;  // candidate missing, not an error
    }

    HINSTANCE r = ShellExecuteW(nullptr, L"open", path, nullptr, nullptr, SW_SHOWNORMAL);
    if ((INT_PTR)r > 32) {
        Wh_Log(L"Launched: %s", path);
        return true;
    }

    Wh_Log(L"ShellExecuteW failed for %s: %d", path, (int)(INT_PTR)r);
    return false;
}

static void Launch() {
    wchar_t path[MAX_PATH];

    for (const wchar_t* candidate : kCandidates) {
        if (!ExpandPath(candidate, path, ARRAYSIZE(path))) {
            continue;
        }
        if (TryLaunch(path)) {
            return;
        }
    }

    Wh_Log(L"No REAPER shortcut or executable found (tried ProgramData, APPDATA, Program Files)");
}

static DWORD WINAPI HotkeyThread(LPVOID) {
    MSG msg;
    PeekMessageW(&msg, nullptr, WM_USER, WM_USER, PM_NOREMOVE);  // create message queue

    g_hotkeyRegistered =
        RegisterHotKey(nullptr, 1, MOD_CONTROL | MOD_SHIFT | MOD_NOREPEAT, 'R') != FALSE;
    if (!g_hotkeyRegistered) {
        g_registerError = GetLastError();
    }

    SetEvent(g_ready);  // everything above is published to Wh_ModInit

    if (!g_hotkeyRegistered) {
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
    if (!g_ready) {
        Wh_Log(L"CreateEventW failed: %lu", GetLastError());
        return FALSE;
    }

    g_thread = CreateThread(nullptr, 0, HotkeyThread, nullptr, 0, &g_threadId);
    if (!g_thread) {
        Wh_Log(L"CreateThread failed: %lu", GetLastError());
        CloseHandle(g_ready);
        g_ready = nullptr;
        return FALSE;
    }

    DWORD wait = WaitForSingleObject(g_ready, 2000);
    if (wait != WAIT_OBJECT_0) {
        // Never unload here: the thread may still be alive and would then run
        // code from a freed DLL. Stay loaded and say what actually happened.
        Wh_Log(L"Hotkey thread did not become ready (wait=%lu)", wait);
        return TRUE;
    }

    if (g_hotkeyRegistered) {
        Wh_Log(L"Ctrl+Shift+R registered");
    } else {
        // Mod stays loaded but inert; e.g. another app already owns the combo.
        Wh_Log(L"Ctrl+Shift+R not registered (RegisterHotKey error %lu)", g_registerError);
    }

    return TRUE;
}

void Wh_ModUninit() {
    if (g_thread) {
        if (g_threadId) {
            PostThreadMessageW(g_threadId, WM_QUIT, 0, 0);
        }

        // Wait for a real exit: Windhawk unloads this DLL right after Uninit, so
        // returning while the thread still runs would be a use-after-unload.
        if (WaitForSingleObject(g_thread, 5000) == WAIT_OBJECT_0) {
            CloseHandle(g_thread);
            g_thread = nullptr;
        } else {
            Wh_Log(L"Hotkey thread did not exit within 5s");
        }
    }

    if (g_ready) {
        CloseHandle(g_ready);
        g_ready = nullptr;
    }
}
