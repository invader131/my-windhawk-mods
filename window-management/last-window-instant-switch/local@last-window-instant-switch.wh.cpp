// ==WindhawkMod==
// @id              last-window-instant-switch
// @name            Instant Last-Window Switch (no Alt+Tab menu)
// @description     A hotkey that instantly toggles between your two most recent windows without showing the Alt+Tab overlay. Bind it to the 3-finger swipe in Windows touchpad settings.
// @version         1.1.0
// @author          you
// @include         windhawk-mod-uiaccess.exe
// @include         windhawk.exe
// @compilerOptions -ldwmapi -luser32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Instant Last-Window Switch

Toggles between the two most recently used windows, with no Alt+Tab overlay.

## Setup
1. Install and enable this mod.
2. Open Settings > Bluetooth & devices > Touchpad > Advanced gestures.
3. Set Swipe left and Swipe right to **Custom shortcut** and record the hotkey
   below (default Ctrl+Alt+Shift+Q).

Pressing it repeatedly bounces between the last two windows.

While an elevated window has focus, Windows blocks the hotkey a touchpad's
"Custom shortcut" gesture would inject, so such a swipe never reaches this mod.
The macos-gestures fork's built-in "Instant last-window switch" swipe action
does the switch inside Explorer and works over elevated windows too; the hotkey
pressed on the keyboard works there as well.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- key: Q
  $name: Hotkey key
  $description: A single letter or digit (A-Z, 0-9)
- ctrl: true
  $name: Ctrl
- alt: true
  $name: Alt
- shift: true
  $name: Shift
- win: false
  $name: Win
*/
// ==/WindhawkModSettings==

#include <windows.h>
#include <dwmapi.h>
#include <windhawk_tool_mod.h>

#ifndef DWMWA_CLOAKED
#define DWMWA_CLOAKED 14
#endif

static UINT g_vk = 'Q';
static UINT g_mods = MOD_NOREPEAT;
static HANDLE g_hookThread = nullptr;
static DWORD g_hookThreadId = 0;
static HANDLE g_switchThread = nullptr;
static HANDLE g_stopEvent = nullptr;
static HANDLE g_switchEvent = nullptr;
static HHOOK g_keyHook = nullptr;
static bool g_hotkeyDown = false;  // hook thread only

static void LoadSettings() {
    g_mods = MOD_NOREPEAT;
    if (Wh_GetIntSetting(L"ctrl"))  g_mods |= MOD_CONTROL;
    if (Wh_GetIntSetting(L"alt"))   g_mods |= MOD_ALT;
    if (Wh_GetIntSetting(L"shift")) g_mods |= MOD_SHIFT;
    if (Wh_GetIntSetting(L"win"))   g_mods |= MOD_WIN;

    g_vk = 'Q';
    PCWSTR key = Wh_GetStringSetting(L"key");
    if (key) {
        WCHAR c = key[0];
        if (c >= L'a' && c <= L'z') c -= 32;
        if ((c >= L'A' && c <= L'Z') || (c >= L'0' && c <= L'9')) {
            g_vk = c;
        }
        Wh_FreeStringSetting(key);
    }
}

// ---- Modifier handling -----------------------------------------------------

static const WORD kModifierKeys[] = {
    VK_LCONTROL, VK_RCONTROL,
    VK_LSHIFT,   VK_RSHIFT,
    VK_LMENU,    VK_RMENU,
    VK_LWIN,     VK_RWIN,
};

static bool IsKeyDown(WORD vk) {
    return (GetAsyncKeyState(vk) & 0x8000) != 0;
}

static bool AnyModifierDown() {
    for (WORD vk : kModifierKeys) {
        if (IsKeyDown(vk)) return true;
    }
    return false;
}

static void SendKey(WORD vk, bool up) {
    INPUT in = {};
    in.type = INPUT_KEYBOARD;
    in.ki.wVk = vk;
    in.ki.dwFlags = up ? KEYEVENTF_KEYUP : 0;
    SendInput(1, &in, sizeof(in));
}

// Tap an unassigned key while modifiers are held, so releasing Alt/Win alone
// doesn't activate a menu bar / Start menu in the window we're leaving.
static void SendMaskKey() {
    SendKey(0xFF, false);
    SendKey(0xFF, true);
}

// Wait for the gesture's synthetic modifiers to be released. If any are still
// down after the timeout, force a key-up so nothing stays stuck.
static void WaitForModifiersReleased() {
    for (int i = 0; i < 60 && AnyModifierDown(); i++) {
        Sleep(10);
    }
    for (WORD vk : kModifierKeys) {
        if (IsKeyDown(vk)) {
            SendKey(vk, true);
        }
    }
}

// ---- Window switching ------------------------------------------------------

// Roughly the set of windows that appear in Alt+Tab.
static bool IsSwitchableWindow(HWND hwnd) {
    if (!IsWindowVisible(hwnd)) return false;

    DWORD cloaked = 0;
    if (SUCCEEDED(DwmGetWindowAttribute(hwnd, DWMWA_CLOAKED, &cloaked, sizeof(cloaked))) && cloaked) {
        return false;  // suspended UWP / other virtual desktop
    }

    LONG_PTR ex = GetWindowLongPtrW(hwnd, GWL_EXSTYLE);
    if (ex & WS_EX_NOACTIVATE) return false;
    if ((ex & WS_EX_TOOLWINDOW) && !(ex & WS_EX_APPWINDOW)) return false;
    if (GetWindow(hwnd, GW_OWNER) && !(ex & WS_EX_APPWINDOW)) return false;
    if (GetWindowTextLengthW(hwnd) == 0) return false;

    WCHAR cls[64] = {};
    GetClassNameW(hwnd, cls, ARRAYSIZE(cls));
    if (!wcscmp(cls, L"Progman") || !wcscmp(cls, L"WorkerW") ||
        !wcscmp(cls, L"Shell_TrayWnd") || !wcscmp(cls, L"Shell_SecondaryTrayWnd")) {
        return false;
    }
    return true;
}

static void ActivateWindow(HWND target) {
    HWND originalTarget = target;
    HWND popup = GetLastActivePopup(target);
    if (popup && popup != target && IsWindowVisible(popup)) {
        target = popup;
    }

    if (IsIconic(target)) {
        ShowWindow(target, SW_RESTORE);
    }

    // No AttachThreadInput: it shares keyboard state between threads and can
    // leave modifiers stuck. We just received a hotkey, so this process is
    // allowed to take the foreground.
    BringWindowToTop(target);
    SetLastError(0);
    BOOL ok = SetForegroundWindow(target);
    DWORD err = GetLastError();
    HWND fg = GetForegroundWindow();
    Wh_Log(L"[diag] SetForegroundWindow orig=%p target=%p popup=%p ok=%d err=%lu result_fg=%p",
           originalTarget, target, popup, ok, err, fg);
}

struct EnumCtx {
    HWND current;
    HWND target;
};

static BOOL CALLBACK EnumWindowsProc(HWND hwnd, LPARAM lParam) {
    EnumCtx* c = reinterpret_cast<EnumCtx*>(lParam);
    if (hwnd == c->current) return TRUE;
    if (!IsSwitchableWindow(hwnd)) return TRUE;
    c->target = hwnd;
    return FALSE;
}

static void SwitchToPreviousWindow() {
    EnumCtx ctx{};

    HWND fg = GetForegroundWindow();
    ctx.current = fg ? GetAncestor(fg, GA_ROOTOWNER) : nullptr;

    // EnumWindows walks top-level windows in Z-order, top to bottom. The first
    // switchable window that isn't the current one is the previous window, and
    // activating it moves it to the top, so the next press toggles back.
    EnumWindows(EnumWindowsProc, reinterpret_cast<LPARAM>(&ctx));

    if (ctx.target) {
        DWORD fgPid = 0; DWORD targetPid = 0;
        if (fg) GetWindowThreadProcessId(fg, &fgPid);
        if (ctx.target) GetWindowThreadProcessId(ctx.target, &targetPid);
        WCHAR cls[64] = {}; WCHAR tcls[64] = {};
        if (fg) GetClassNameW(fg, cls, ARRAYSIZE(cls));
        if (ctx.target) GetClassNameW(ctx.target, tcls, ARRAYSIZE(tcls));
        Wh_Log(L"[diag] foreground=%p current=%p target=%p", fg, ctx.current, ctx.target);
        Wh_Log(L"[diag] fg pid=%lu class=%s target pid=%lu class=%s",
               fgPid, cls, targetPid, tcls);
        // Additional lever: grant permission to change foreground
        AllowSetForegroundWindow(ASFW_ANY);
        ActivateWindow(ctx.target);
    } else {
        Wh_Log(L"[diag] no target window found; foreground=%p", fg);
    }
}

static void HandleHotkey() {
    Wh_Log(L"[diag] HandleHotkey running");
    SendMaskKey();
    WaitForModifiersReleased();
    SwitchToPreviousWindow();
}

// ---- Hotkey thread ---------------------------------------------------------

// The mod runs in the UIAccess host, which is not elevated. RegisterHotKey
// hotkeys aren't delivered while an elevated window has focus, so the
// combination is matched with a low-level keyboard hook instead. The hook runs
// on its own thread and only recognises the keys: switching sleeps while the
// gesture's synthetic modifiers are released, and a low-level hook callback
// must never block (Windows removes hooks that take too long).
static bool HotkeyModifiersMatch() {
    UINT have = 0;
    if (IsKeyDown(VK_CONTROL)) have |= MOD_CONTROL;
    if (IsKeyDown(VK_MENU)) have |= MOD_ALT;
    if (IsKeyDown(VK_SHIFT)) have |= MOD_SHIFT;
    if (IsKeyDown(VK_LWIN) || IsKeyDown(VK_RWIN)) have |= MOD_WIN;
    return have == (g_mods & (MOD_CONTROL | MOD_ALT | MOD_SHIFT | MOD_WIN));
}

static LRESULT CALLBACK LowLevelKeyboardProc(int code, WPARAM wp, LPARAM lp) {
    if (code == HC_ACTION) {
        const auto* k = reinterpret_cast<const KBDLLHOOKSTRUCT*>(lp);
        if (k->vkCode == g_vk) {
            if (wp == WM_KEYDOWN || wp == WM_SYSKEYDOWN) {
                UINT have = 0;
                if (IsKeyDown(VK_CONTROL)) have |= MOD_CONTROL;
                if (IsKeyDown(VK_MENU)) have |= MOD_ALT;
                if (IsKeyDown(VK_SHIFT)) have |= MOD_SHIFT;
                if (IsKeyDown(VK_LWIN) || IsKeyDown(VK_RWIN)) have |= MOD_WIN;
                UINT want = g_mods & (MOD_CONTROL | MOD_ALT | MOD_SHIFT | MOD_WIN);
                bool match = HotkeyModifiersMatch();
                Wh_Log(L"[diag] Q keydown vk=%u have=%u want=%u match=%d g_hotkeyDown=%d injected=%d",
                       k->vkCode, have, want, match, g_hotkeyDown, (k->flags & LLKHF_INJECTED) != 0);
                if (!g_hotkeyDown && match) {
                    g_hotkeyDown = true;
                    SetEvent(g_switchEvent);
                    return 1;  // swallow it, like RegisterHotKey used to
                }
            } else if (g_hotkeyDown) {
                g_hotkeyDown = false;
                return 1;  // release of the swallowed press
            }
        }
    }
    return CallNextHookEx(nullptr, code, wp, lp);
}

static DWORD WINAPI HookThread(LPVOID) {
    MSG msg;
    PeekMessageW(&msg, nullptr, WM_USER, WM_USER, PM_NOREMOVE);  // create the queue
    g_keyHook = SetWindowsHookExW(WH_KEYBOARD_LL, LowLevelKeyboardProc,
                                  GetModuleHandleW(nullptr), 0);
    if (!g_keyHook) {
        Wh_Log(L"SetWindowsHookExW(WH_KEYBOARD_LL) failed (%lu)", GetLastError());
    }

    while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }

    if (g_keyHook) {
        UnhookWindowsHookEx(g_keyHook);
        g_keyHook = nullptr;
    }
    return 0;
}

static DWORD WINAPI SwitchThread(LPVOID) {
    HANDLE handles[] = {g_stopEvent, g_switchEvent};
    for (;;) {
        DWORD r = WaitForMultipleObjects(ARRAYSIZE(handles), handles, FALSE, INFINITE);
        if (r == WAIT_OBJECT_0) break;
        if (r == WAIT_OBJECT_0 + 1) {
            HandleHotkey();
            // Drop a repeat queued while the switch was running, so one swipe
            // can't toggle twice.
            ResetEvent(g_switchEvent);
        }
    }
    return 0;
}

static void StartThreads() {
    LoadSettings();
    g_stopEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    g_switchEvent = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    if (!g_stopEvent || !g_switchEvent) {
        Wh_Log(L"Couldn't create the hotkey events");
        return;
    }
    g_hookThread = CreateThread(nullptr, 0, HookThread, nullptr, 0, &g_hookThreadId);
    g_switchThread = CreateThread(nullptr, 0, SwitchThread, nullptr, 0, nullptr);
}

static void StopThreads() {
    if (g_stopEvent) SetEvent(g_stopEvent);
    if (g_hookThreadId) PostThreadMessageW(g_hookThreadId, WM_QUIT, 0, 0);
    if (g_hookThread) {
        WaitForSingleObject(g_hookThread, 5000);
        CloseHandle(g_hookThread);
        g_hookThread = nullptr;
    }
    if (g_switchThread) {
        WaitForSingleObject(g_switchThread, 5000);
        CloseHandle(g_switchThread);
        g_switchThread = nullptr;
    }
    g_hookThreadId = 0;
    if (g_keyHook) {
        UnhookWindowsHookEx(g_keyHook);
        g_keyHook = nullptr;
    }
    if (g_switchEvent) {
        CloseHandle(g_switchEvent);
        g_switchEvent = nullptr;
    }
    if (g_stopEvent) {
        CloseHandle(g_stopEvent);
        g_stopEvent = nullptr;
    }
}

BOOL WhTool_ModInit() {
    StartThreads();
    return TRUE;
}

void WhTool_ModUninit() {
    StopThreads();
}

void WhTool_ModSettingsChanged() {
    StopThreads();
    StartThreads();
}