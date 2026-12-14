// ==WindhawkMod==
// @id              always-on-top-hotkey
// @name            Always On Top Hotkey
// @description     Win+Ctrl+T toggles always-on-top for the focused window and marks it with a colored border
// @version         1.0.0
// @author          you
// @include         windhawk.exe
// @include         windhawk-mod-elevated.exe
// @compilerOptions -ldwmapi -luser32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Always On Top Hotkey

Press **Win + Ctrl + T** to toggle "always on top" for the currently focused
window. Pinned windows get a colored border (and optionally a tinted title bar)
so you can tell at a glance that they are pinned.

Pressing the hotkey again removes the always-on-top state and restores the
window's normal colors.

## Notes
* The colored border / title bar uses DWM attributes, which require
  **Windows 11 (build 22000 or newer)**. On Windows 10 the pinning itself still
  works, but no colors are shown.
* Windows running as administrator can only be pinned if Windhawk itself is
  running elevated (Windows UIPI restriction).
* When the mod is disabled or unloaded, all pinned windows are un-pinned and
  their colors are restored.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- hotkeyLetter: "T"
  $name: Hotkey letter
  $description: Used together with Win + Ctrl (A-Z or 0-9)
- borderColor: "FF3B30"
  $name: Border color
  $description: Hex RGB, for example FF3B30 (red) or 00C853 (green)
- tintTitleBar: true
  $name: Also tint the title bar
- titleBarColor: "8B1A12"
  $name: Title bar color
  $description: Hex RGB, only used when title bar tinting is enabled
*/
// ==/WindhawkModSettings==

#include <windows.h>
#include <dwmapi.h>
#include <set>
#include <windhawk_tool_mod.h>

// DWM attribute IDs (Windows 11). Defined here so older SDKs still compile.
static const DWORD kAttrBorderColor  = 34;  // DWMWA_BORDER_COLOR
static const DWORD kAttrCaptionColor = 35;  // DWMWA_CAPTION_COLOR
static const COLORREF kColorDefault  = 0xFFFFFFFF;  // DWMWA_COLOR_DEFAULT

static const int  kHotkeyId     = 1;
static const UINT WM_APP_RELOAD = WM_APP + 1;

struct Settings {
    COLORREF borderColor = RGB(0xFF, 0x3B, 0x30);
    COLORREF titleColor  = RGB(0x8B, 0x1A, 0x12);
    bool     tintTitle   = true;
    UINT     hotkeyVk    = 'T';
};

// Only touched from the worker thread.
static Settings        g_settings;
static std::set<HWND>  g_pinned;

static HANDLE g_thread   = nullptr;
static DWORD  g_threadId = 0;

// ---------------------------------------------------------------------------
// Helpers
// ---------------------------------------------------------------------------

// Parses "RRGGBB" or "#RRGGBB" into a COLORREF.
static COLORREF ParseColor(PCWSTR text, COLORREF fallback) {
    if (!text || !*text) return fallback;
    if (*text == L'#') text++;

    wchar_t* end = nullptr;
    unsigned long v = wcstoul(text, &end, 16);
    if (end == text) return fallback;

    return RGB((v >> 16) & 0xFF, (v >> 8) & 0xFF, v & 0xFF);
}

static void LoadSettings() {
    Settings s;

    PCWSTR str = Wh_GetStringSetting(L"borderColor");
    s.borderColor = ParseColor(str, s.borderColor);
    Wh_FreeStringSetting(str);

    str = Wh_GetStringSetting(L"titleBarColor");
    s.titleColor = ParseColor(str, s.titleColor);
    Wh_FreeStringSetting(str);

    s.tintTitle = Wh_GetIntSetting(L"tintTitleBar") != 0;

    str = Wh_GetStringSetting(L"hotkeyLetter");
    if (str && *str) {
        wchar_t c = towupper(str[0]);
        if ((c >= L'A' && c <= L'Z') || (c >= L'0' && c <= L'9')) {
            s.hotkeyVk = (UINT)c;
        }
    }
    Wh_FreeStringSetting(str);

    g_settings = s;
}

static bool RegisterHotkey() {
    if (!RegisterHotKey(nullptr, kHotkeyId,
                        MOD_WIN | MOD_CONTROL | MOD_NOREPEAT,
                        g_settings.hotkeyVk)) {
        Wh_Log(L"RegisterHotKey failed (error %lu). Is the combo in use?",
               GetLastError());
        return false;
    }
    return true;
}

static bool IsTopmost(HWND hwnd) {
    return (GetWindowLongPtrW(hwnd, GWL_EXSTYLE) & WS_EX_TOPMOST) != 0;
}

// Skip the desktop and shell windows.
static bool IsPinnable(HWND hwnd) {
    if (!hwnd || !IsWindow(hwnd) || !IsWindowVisible(hwnd)) return false;

    wchar_t cls[64] = {};
    GetClassNameW(hwnd, cls, ARRAYSIZE(cls));
    static const wchar_t* kBlocked[] = {
        L"Progman", L"WorkerW", L"Shell_TrayWnd", L"Shell_SecondaryTrayWnd",
    };
    for (auto* b : kBlocked) {
        if (wcscmp(cls, b) == 0) return false;
    }
    return true;
}

// ---------------------------------------------------------------------------
// Visual indicator
// ---------------------------------------------------------------------------

static void ApplyColors(HWND hwnd) {
    COLORREF border = g_settings.borderColor;
    DwmSetWindowAttribute(hwnd, kAttrBorderColor, &border, sizeof(border));

    if (g_settings.tintTitle) {
        COLORREF title = g_settings.titleColor;
        DwmSetWindowAttribute(hwnd, kAttrCaptionColor, &title, sizeof(title));
    }
}

static void ClearColors(HWND hwnd) {
    COLORREF def = kColorDefault;
    DwmSetWindowAttribute(hwnd, kAttrBorderColor, &def, sizeof(def));
    DwmSetWindowAttribute(hwnd, kAttrCaptionColor, &def, sizeof(def));
}

// ---------------------------------------------------------------------------
// Pin / unpin
// ---------------------------------------------------------------------------

// The prune timer only exists while at least one window is pinned, so an idle
// mod never wakes the thread. (Thread timer: created/killed on the worker.)
static UINT_PTR g_pruneTimer = 0;

static void EnsurePruneTimer() {
    if (!g_pruneTimer) g_pruneTimer = SetTimer(nullptr, 0, 1000, nullptr);
}

static void StopPruneTimerIfIdle() {
    if (g_pinned.empty() && g_pruneTimer) {
        KillTimer(nullptr, g_pruneTimer);
        g_pruneTimer = 0;
    }
}

static void Pin(HWND hwnd) {
    if (!SetWindowPos(hwnd, HWND_TOPMOST, 0, 0, 0, 0,
                      SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE)) {
        Wh_Log(L"Failed to pin window %p (error %lu)", hwnd, GetLastError());
        return;
    }
    g_pinned.insert(hwnd);
    ApplyColors(hwnd);
    EnsurePruneTimer();
}

static void Unpin(HWND hwnd) {
    if (IsWindow(hwnd)) {
        SetWindowPos(hwnd, HWND_NOTOPMOST, 0, 0, 0, 0,
                     SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
        ClearColors(hwnd);
    }
    g_pinned.erase(hwnd);
    StopPruneTimerIfIdle();
}

static void TogglePinned() {
    HWND hwnd = GetForegroundWindow();
    if (!hwnd) return;
    hwnd = GetAncestor(hwnd, GA_ROOT);
    if (!IsPinnable(hwnd)) return;

    if (IsTopmost(hwnd)) {
        Unpin(hwnd);
    } else {
        Pin(hwnd);
    }
}

// Drops windows that were closed, or that lost topmost status some other way.
static void PruneWindows() {
    for (auto it = g_pinned.begin(); it != g_pinned.end();) {
        HWND hwnd = *it;
        if (!IsWindow(hwnd)) {
            it = g_pinned.erase(it);
        } else if (!IsTopmost(hwnd)) {
            ClearColors(hwnd);
            it = g_pinned.erase(it);
        } else {
            ++it;
        }
    }
    StopPruneTimerIfIdle();
}

static void ReloadSettings() {
    UnregisterHotKey(nullptr, kHotkeyId);
    LoadSettings();
    RegisterHotkey();

    for (HWND hwnd : g_pinned) {
        ClearColors(hwnd);   // clears title tint if it was turned off
        ApplyColors(hwnd);
    }
}

// ---------------------------------------------------------------------------
// Worker thread (owns the hotkey and its message loop)
// ---------------------------------------------------------------------------

static DWORD WINAPI WorkerThread(LPVOID param) {
    HANDLE ready = (HANDLE)param;

    // Force creation of this thread's message queue.
    MSG msg;
    PeekMessageW(&msg, nullptr, WM_USER, WM_USER, PM_NOREMOVE);

    LoadSettings();
    RegisterHotkey();

    SetEvent(ready);

    while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
        switch (msg.message) {
            case WM_HOTKEY:
                if (msg.wParam == kHotkeyId) TogglePinned();
                break;
            case WM_TIMER:
                if (msg.hwnd == nullptr) PruneWindows();
                break;
            case WM_APP_RELOAD:
                ReloadSettings();
                break;
        }
    }

    // Cleanup: unpin everything so nothing is left half-configured.
    if (g_pruneTimer) {
        KillTimer(nullptr, g_pruneTimer);
        g_pruneTimer = 0;
    }
    UnregisterHotKey(nullptr, kHotkeyId);
    while (!g_pinned.empty()) {
        Unpin(*g_pinned.begin());
    }
    return 0;
}

// ---------------------------------------------------------------------------
// Windhawk entry points
// ---------------------------------------------------------------------------

BOOL WhTool_ModInit() {
    Wh_Log(L"Init");

    HANDLE ready = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!ready) return FALSE;

    g_thread = CreateThread(nullptr, 0, WorkerThread, ready, 0, &g_threadId);
    if (!g_thread) {
        CloseHandle(ready);
        return FALSE;
    }

    WaitForSingleObject(ready, INFINITE);
    CloseHandle(ready);
    return TRUE;
}

void WhTool_ModSettingsChanged() {
    Wh_Log(L"Settings changed");
    if (g_threadId) PostThreadMessageW(g_threadId, WM_APP_RELOAD, 0, 0);
}

void WhTool_ModUninit() {
    Wh_Log(L"Uninit");
    if (g_thread) {
        PostThreadMessageW(g_threadId, WM_QUIT, 0, 0);
        WaitForSingleObject(g_thread, INFINITE);
        CloseHandle(g_thread);
        g_thread = nullptr;
        g_threadId = 0;
    }
}