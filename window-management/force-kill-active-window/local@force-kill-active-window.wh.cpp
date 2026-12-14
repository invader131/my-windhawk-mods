// ==WindhawkMod==
// @id              force-kill-active-window
// @name            Force Kill Active Window
// @description     Win+Ctrl+Q hard-kills, Win+Q safely closes, Win+M toggles minimize/maximize of the active window.
// @version         1.3
// @author          vfxturjo
// @include         windhawk.exe
// @include         windhawk-mod-elevated.exe
// @github          https://github.com/zunaidFarouque
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Force Kill Active Window

Three actions for the window you are looking at:

* **Hard kill** (default **Win+Ctrl+Q**) - terminates the foreground process
  immediately with `TerminateProcess`. No save prompts, no cleanup. Use it for
  frozen or hung applications.
* **Safe close** (default **Win+Q**) - sends a normal close request
  (`WM_SYSCOMMAND` / `SC_CLOSE`, the same thing Alt+F4 does), so the
  application can show its "Save changes?" prompt and shut down cleanly.
* **Minimize / maximize** (default **Win+M**) - toggles the active window
  between maximized and minimized. If the window that was last toggled is
  minimized, pressing the shortcut again restores and maximizes it, so repeated
  presses cycle the same window.

The safe close is intentionally conservative:

* It never runs while a **fullscreen** app (game, video player, etc.) is in the
  foreground. The hotkey is swallowed, so the app and the shell never see it.
* It never touches processes on the protected blacklist. Again, the hotkey is
  swallowed and nothing happens.
* If the app is hung and never handles the close request, nothing happens.
  Use the hard kill hotkey in that case.

### ⚠️ Warning
Hard kill performs a hard termination (`TerminateProcess`). The target
application will **not** be given a chance to save your work. Use strictly as a
last resort.

### Notes
* All shortcuts are captured with a low-level keyboard hook, so the mod can also
  take over system shortcuts:
  * **Win+Ctrl+Q** normally opens Quick Assist.
  * **Win+Q** normally opens Windows Search.
  * **Win+M** normally minimizes all windows.
* The safe close hotkey is global. While the mod is active, the shortcut is
  consumed by the mod for normal windows, so the foreground app will not receive
  that key combination. In fullscreen apps and protected apps it is swallowed
  too (it does nothing there) so the Windows shell never sees it either.
* All hotkeys are customizable below and updates apply instantly.
* **Protected Applications:** apps listed there are never killed or closed, and
  the safe close hotkey is swallowed for them. Minimize/maximize is harmless and
  still works for them.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- kill_key: "Q"
  $name: Hard Kill - Key
  $description: Main key for the hard kill hotkey (e.g., F4, Q, X, 1).
- req_ctrl: true
  $name: Hard Kill - Require Ctrl
- req_alt: false
  $name: Hard Kill - Require Alt
- req_shift: false
  $name: Hard Kill - Require Shift
- req_win: true
  $name: Hard Kill - Require Win
- safe_combo: "Win+Q"
  $name: Safe Close - Hotkey
  $description: 'Modifiers and key joined with "+" (Ctrl, Alt, Shift, Win), for example "Win+Q" or "Ctrl+Alt+Q". At least one modifier is required.'
- safe_close_in_fullscreen: false
  $name: Safe Close - Allow in Fullscreen Apps
  $description: When off, the safe close hotkey is ignored while a fullscreen window is in the foreground. The hotkey is swallowed (it does nothing) rather than passed to the shell.
- minmax_combo: "Win+M"
  $name: Minimize/Maximize - Hotkey
  $description: 'Modifiers and key joined with "+". Toggles the active window between minimized and maximized; while the last toggled window is minimized, the shortcut restores it. At least one modifier is required.'
- protected_apps: "devenv.exe, winword.exe, excel.exe, explorer.exe"
  $name: Protected Applications (Blacklist)
  $description: Comma-separated list of executable names that this mod will refuse to terminate or close.
*/
// ==/WindhawkModSettings==

#include <algorithm>
#include <cwctype>
#include <mutex>
#include <string>
#include <vector>
#include <windows.h>

#define WM_HARD_KILL (WM_APP + 1)
#define WM_SAFE_CLOSE (WM_APP + 2)
#define WM_MINMAX (WM_APP + 3)
#define WM_MASK_WIN (WM_APP + 4)

HANDLE g_hThread = NULL;
DWORD g_dwThreadId = 0;
HHOOK g_hKeyboardHook = NULL;

// Only accessed from the hotkey/hook thread.
bool g_hardKeyHeld = false;
bool g_safeKeyHeld = false;
bool g_minMaxKeyHeld = false;
HWND g_minMaxWindow = NULL;

// Global settings and synchronization mutex
std::mutex g_settingsMutex;
UINT g_modifiers = 0;
UINT g_vkCode = VK_F4;
UINT g_safeModifiers = 0;
UINT g_safeVkCode = 0;
bool g_safeEnabled = false;
bool g_safeCloseInFullscreen = false;
UINT g_minMaxModifiers = 0;
UINT g_minMaxVkCode = 0;
bool g_minMaxEnabled = false;
std::vector<std::wstring> g_blacklist;

UINT ParseKeyCode(PCWSTR keyStr) {
  std::wstring k(keyStr ? keyStr : L"");
  if (k.empty())
    return VK_F4;

  if (k.length() == 1) {
    wchar_t c = towupper(k[0]);
    if ((c >= L'A' && c <= L'Z') || (c >= L'0' && c <= L'9'))
      return c;
  } else if (k.length() >= 2 && towupper(k[0]) == L'F') {
    int fNum = _wtoi(k.c_str() + 1);
    if (fNum >= 1 && fNum <= 24)
      return VK_F1 + fNum - 1;
  }
  return VK_F4;
}

std::wstring Trim(const std::wstring &s) {
  size_t begin = s.find_first_not_of(L" \t");
  if (begin == std::wstring::npos)
    return std::wstring();
  size_t end = s.find_last_not_of(L" \t");
  return s.substr(begin, end - begin + 1);
}

// Parses a combination such as "Win+Q" or "Ctrl+Shift+W".
bool ParseHotkeyCombo(PCWSTR comboStr, UINT *outModifiers, UINT *outVk) {
  std::wstring text(comboStr ? comboStr : L"");
  UINT modifiers = 0;
  UINT vk = 0;

  size_t start = 0;
  while (start <= text.size()) {
    size_t end = text.find(L'+', start);
    if (end == std::wstring::npos)
      end = text.size();

    std::wstring token = Trim(text.substr(start, end - start));
    if (!token.empty()) {
      if (lstrcmpiW(token.c_str(), L"ctrl") == 0 ||
          lstrcmpiW(token.c_str(), L"control") == 0) {
        modifiers |= MOD_CONTROL;
      } else if (lstrcmpiW(token.c_str(), L"alt") == 0) {
        modifiers |= MOD_ALT;
      } else if (lstrcmpiW(token.c_str(), L"shift") == 0) {
        modifiers |= MOD_SHIFT;
      } else if (lstrcmpiW(token.c_str(), L"win") == 0 ||
                 lstrcmpiW(token.c_str(), L"windows") == 0) {
        modifiers |= MOD_WIN;
      } else {
        vk = ParseKeyCode(token.c_str());
      }
    }

    if (end == text.size())
      break;
    start = end + 1;
  }

  if (!vk)
    return false;

  *outModifiers = modifiers;
  *outVk = vk;
  return true;
}

void LoadSettings() {
  // Lock the mutex before modifying global settings
  std::lock_guard<std::mutex> lock(g_settingsMutex);

  // --- Hard kill hotkey ------------------------------------------------------
  g_modifiers = 0;
  if (Wh_GetIntSetting(L"req_ctrl"))
    g_modifiers |= MOD_CONTROL;
  if (Wh_GetIntSetting(L"req_alt"))
    g_modifiers |= MOD_ALT;
  if (Wh_GetIntSetting(L"req_shift"))
    g_modifiers |= MOD_SHIFT;
  if (Wh_GetIntSetting(L"req_win"))
    g_modifiers |= MOD_WIN;

  PCWSTR keyStr = Wh_GetStringSetting(L"kill_key");
  g_vkCode = ParseKeyCode(keyStr);
  Wh_FreeStringSetting(keyStr);

  // Never act on a bare key. This also protects against missing settings,
  // which are all read as zero/empty.
  if ((g_modifiers & (MOD_CONTROL | MOD_ALT | MOD_SHIFT | MOD_WIN)) == 0) {
    Wh_Log(L"[ForceKill] Hard kill hotkey has no modifier, using Ctrl+Win+Q.");
    g_modifiers = MOD_CONTROL | MOD_WIN;
    g_vkCode = 'Q';
  }

  // --- Safe close hotkey -----------------------------------------------------
  g_safeEnabled = false;
  g_safeModifiers = 0;
  g_safeVkCode = 0;

  UINT safeModifiers = 0;
  UINT safeVk = 0;
  PCWSTR safeComboStr = Wh_GetStringSetting(L"safe_combo");
  bool safeComboValid = ParseHotkeyCombo(safeComboStr, &safeModifiers, &safeVk);
  Wh_FreeStringSetting(safeComboStr);

  if (!safeComboValid) {
    // Missing or malformed setting: fall back to the intended default so a bad
    // setting can never turn this into a bare-key global hotkey.
    safeModifiers = MOD_WIN;
    safeVk = 'Q';
  }

  if ((safeModifiers & (MOD_CONTROL | MOD_ALT | MOD_SHIFT | MOD_WIN)) == 0) {
    Wh_Log(L"[ForceKill] Safe close hotkey needs at least one modifier; "
           L"safe close is disabled.");
  } else if (safeModifiers == g_modifiers && safeVk == g_vkCode) {
    Wh_Log(L"[ForceKill] Safe close and hard kill hotkeys are identical; "
           L"safe close is disabled.");
  } else {
    g_safeModifiers = safeModifiers;
    g_safeVkCode = safeVk;
    g_safeEnabled = true;
  }

  g_safeCloseInFullscreen = Wh_GetIntSetting(L"safe_close_in_fullscreen") != 0;

  // --- Minimize / maximize hotkey --------------------------------------------
  g_minMaxEnabled = false;
  g_minMaxModifiers = 0;
  g_minMaxVkCode = 0;

  UINT minMaxModifiers = 0;
  UINT minMaxVk = 0;
  PCWSTR minMaxComboStr = Wh_GetStringSetting(L"minmax_combo");
  bool minMaxComboValid =
      ParseHotkeyCombo(minMaxComboStr, &minMaxModifiers, &minMaxVk);
  Wh_FreeStringSetting(minMaxComboStr);

  if (!minMaxComboValid) {
    minMaxModifiers = MOD_WIN;
    minMaxVk = 'M';
  }

  bool sameAsSafe = g_safeEnabled && minMaxModifiers == g_safeModifiers &&
                    minMaxVk == g_safeVkCode;
  if ((minMaxModifiers & (MOD_CONTROL | MOD_ALT | MOD_SHIFT | MOD_WIN)) == 0) {
    Wh_Log(L"[ForceKill] Minimize/maximize hotkey needs at least one modifier; "
           L"disabled.");
  } else if (minMaxModifiers == g_modifiers && minMaxVk == g_vkCode) {
    Wh_Log(L"[ForceKill] Minimize/maximize and hard kill hotkeys are identical; "
           L"disabled.");
  } else if (sameAsSafe) {
    Wh_Log(L"[ForceKill] Minimize/maximize and safe close hotkeys are "
           L"identical; disabled.");
  } else {
    g_minMaxModifiers = minMaxModifiers;
    g_minMaxVkCode = minMaxVk;
    g_minMaxEnabled = true;
  }

  // --- Protected applications ------------------------------------------------
  g_blacklist.clear();
  PCWSTR appsStr = Wh_GetStringSetting(L"protected_apps");
  std::wstring rawApps(appsStr ? appsStr : L"");
  Wh_FreeStringSetting(appsStr);

  size_t start = 0, end = 0;
  while ((end = rawApps.find(L',', start)) != std::wstring::npos) {
    std::wstring app = rawApps.substr(start, end - start);
    app.erase(std::remove_if(app.begin(), app.end(), iswspace), app.end());
    std::transform(app.begin(), app.end(), app.begin(), ::towlower);
    if (!app.empty())
      g_blacklist.push_back(app);
    start = end + 1;
  }
  std::wstring lastApp = rawApps.substr(start);
  lastApp.erase(std::remove_if(lastApp.begin(), lastApp.end(), iswspace),
                lastApp.end());
  std::transform(lastApp.begin(), lastApp.end(), lastApp.begin(), ::towlower);
  if (!lastApp.empty())
    g_blacklist.push_back(lastApp);
}

bool IsProcessProtected(DWORD pid) {
  if (pid <= 4 || pid == GetCurrentProcessId())
    return true;

  // Lock the mutex before reading the blacklist
  std::lock_guard<std::mutex> lock(g_settingsMutex);

  if (g_blacklist.empty())
    return false;

  HANDLE hProc = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
  if (!hProc)
    return false;

  wchar_t path[MAX_PATH];
  DWORD size = MAX_PATH;
  bool isProtected = false;

  if (QueryFullProcessImageNameW(hProc, 0, path, &size)) {
    std::wstring wPath(path);
    size_t pos = wPath.find_last_of(L"\\/");
    std::wstring exeName =
        (pos != std::wstring::npos) ? wPath.substr(pos + 1) : wPath;
    std::transform(exeName.begin(), exeName.end(), exeName.begin(), ::towlower);

    for (const auto &blocked : g_blacklist) {
      if (exeName == blocked) {
        isProtected = true;
        break;
      }
    }
  }
  CloseHandle(hProc);
  return isProtected;
}

// Modifier state is tracked from the hook's own key events. GetAsyncKeyState
// can lag behind inside a low-level hook, so Win+Q pressed quickly was seen as
// "no Win held" and fell through to the shell. Hook-thread only.
struct ModState {
  bool down = false;
  DWORD time = 0;
};
ModState g_ctrl, g_alt, g_shift, g_win;

ModState *ModStateFor(DWORD vk) {
  switch (vk) {
  case VK_LCONTROL: case VK_RCONTROL: case VK_CONTROL: return &g_ctrl;
  case VK_LMENU: case VK_RMENU: case VK_MENU: return &g_alt;
  case VK_LSHIFT: case VK_RSHIFT: case VK_SHIFT: return &g_shift;
  case VK_LWIN: case VK_RWIN: return &g_win;
  }
  return nullptr;
}

void TrackModifier(DWORD vk, bool down, DWORD time) {
  ModState *m = ModStateFor(vk);
  if (!m)
    return;
  m->down = down;
  m->time = time;
}

bool IsTracked(ModState &m, int vkA, int vkB) {
  if (!m.down)
    return (GetAsyncKeyState(vkA) & 0x8000) || (vkB && (GetAsyncKeyState(vkB) & 0x8000));
  // Drop a stale "down" (e.g. missed key-up after Win+L) once the system
  // agrees the key is up and it has been held for a while.
  if (GetTickCount() - m.time > 1500 && !(GetAsyncKeyState(vkA) & 0x8000) &&
      !(vkB && (GetAsyncKeyState(vkB) & 0x8000)))
    m.down = false;
  return m.down;
}

bool ModifiersMatch(UINT modifiers) {
  bool ctrl = IsTracked(g_ctrl, VK_LCONTROL, VK_RCONTROL);
  bool alt = IsTracked(g_alt, VK_LMENU, VK_RMENU);
  bool shift = IsTracked(g_shift, VK_LSHIFT, VK_RSHIFT);
  bool win = IsTracked(g_win, VK_LWIN, VK_RWIN);

  return (((modifiers & MOD_CONTROL) != 0) == ctrl) &&
         (((modifiers & MOD_ALT) != 0) == alt) &&
         (((modifiers & MOD_SHIFT) != 0) == shift) &&
         (((modifiers & MOD_WIN) != 0) == win);
}

bool IsFullscreenWindow(HWND hWnd) {
  if (!hWnd || !IsWindowVisible(hWnd) || IsIconic(hWnd))
    return false;

  // A normally maximized window also covers its monitor. Such windows are not
  // fullscreen apps, and safe close should still work in them.
  if (IsZoomed(hWnd))
    return false;

  RECT windowRect;
  if (!GetWindowRect(hWnd, &windowRect))
    return false;

  HMONITOR monitor = MonitorFromWindow(hWnd, MONITOR_DEFAULTTONEAREST);
  MONITORINFO monitorInfo;
  monitorInfo.cbSize = sizeof(monitorInfo);
  if (!GetMonitorInfoW(monitor, &monitorInfo))
    return false;

  const RECT &bounds = monitorInfo.rcMonitor;
  const int tolerance = 2;
  return windowRect.left <= bounds.left + tolerance &&
         windowRect.top <= bounds.top + tolerance &&
         windowRect.right >= bounds.right - tolerance &&
         windowRect.bottom >= bounds.bottom - tolerance;
}

bool ShouldHandleSafeClose(HWND hWnd) {
  if (!hWnd || !IsWindow(hWnd) || hWnd == GetShellWindow())
    return false;

  DWORD pid = 0;
  GetWindowThreadProcessId(hWnd, &pid);
  if (IsProcessProtected(pid))
    return false;

  bool closeInFullscreen;
  {
    std::lock_guard<std::mutex> lock(g_settingsMutex);
    closeInFullscreen = g_safeCloseInFullscreen;
  }
  if (!closeInFullscreen && IsFullscreenWindow(hWnd))
    return false;

  return true;
}

void RequestSafeClose(HWND hWnd) {
  if (!ShouldHandleSafeClose(hWnd)) {
    Wh_Log(L"[SafeClose] Ignored: window is invalid, protected or fullscreen.");
    return;
  }

  DWORD pid = 0;
  GetWindowThreadProcessId(hWnd, &pid);

  // This is the same close request that Alt+F4 produces. DefWindowProc turns
  // it into WM_CLOSE, so the application can show its "Save changes?" prompt
  // and exit gracefully.
  if (PostMessageW(hWnd, WM_SYSCOMMAND, SC_CLOSE, 0)) {
    Wh_Log(L"[SafeClose] Sent graceful close request to PID %lu.", pid);
  } else {
    Wh_Log(L"[SafeClose] Failed to request close for PID %lu (error %lu).", pid,
           GetLastError());
  }
}

void TerminateWindow(HWND hWnd) {
  if (!hWnd || !IsWindow(hWnd) || hWnd == GetShellWindow())
    return;

  DWORD pid = 0;
  GetWindowThreadProcessId(hWnd, &pid);

  if (IsProcessProtected(pid)) {
    Wh_Log(L"[ForceKill] Target PID %lu is on the protected blacklist. "
           L"Aborting.",
           pid);
    return;
  }

  HANDLE hProcess = OpenProcess(PROCESS_TERMINATE, FALSE, pid);
  if (hProcess) {
    TerminateProcess(hProcess, 1);
    CloseHandle(hProcess);
    Wh_Log(L"[ForceKill] Successfully terminated PID: %lu", pid);
  } else {
    Wh_Log(L"[ForceKill] Failed to terminate PID: %lu. (UAC/Access Denied).",
           pid);
  }
}

void CycleMinMaxWindow(HWND hWnd) {
  // A minimized window can't be the foreground window, so restore a window
  // that this shortcut minimized last time. This makes repeated presses cycle
  // the same window: maximize -> minimize -> maximize -> ...
  if (g_minMaxWindow && IsWindow(g_minMaxWindow) && IsIconic(g_minMaxWindow)) {
    ShowWindowAsync(g_minMaxWindow, SW_MAXIMIZE);
    SetForegroundWindow(g_minMaxWindow);
    Wh_Log(L"[MinMax] Restored and maximized the remembered window.");
    return;
  }

  if (!hWnd || !IsWindow(hWnd) || hWnd == GetShellWindow())
    return;

  if (IsZoomed(hWnd)) {
    ShowWindowAsync(hWnd, SW_MINIMIZE);
    Wh_Log(L"[MinMax] Minimized the active window.");
  } else {
    ShowWindowAsync(hWnd, SW_MAXIMIZE);
    Wh_Log(L"[MinMax] Maximized the active window.");
  }
  g_minMaxWindow = hWnd;
}

// Win-only shortcuts can leave Windows thinking the Win key was pressed alone,
// which opens the Start menu on release. Send a harmless Ctrl tap (the same
// trick AutoHotkey uses with #MenuMaskKey) so that doesn't happen.
void MaybeMaskWinKeyUp(UINT modifiers) {
  if ((modifiers & MOD_WIN) && !(modifiers & MOD_CONTROL))
    PostThreadMessageW(GetCurrentThreadId(), WM_MASK_WIN, 0, 0);
}

// SendInput must NOT be called from the thread that owns the low-level hook:
// the hook can't be serviced while the thread is blocked in SendInput, so the
// hook times out and Windows skips/removes it. Use a short-lived worker thread
// and an unassigned virtual key (0xE8, like AutoHotkey's MenuMaskKey) so no
// Win+Ctrl shortcut can be triggered by the mask itself.
DWORD WINAPI MaskWinKeyThread(LPVOID) {
  INPUT inputs[2] = {};
  inputs[0].type = INPUT_KEYBOARD;
  inputs[0].ki.wVk = 0xE8;
  inputs[1].type = INPUT_KEYBOARD;
  inputs[1].ki.wVk = 0xE8;
  inputs[1].ki.dwFlags = KEYEVENTF_KEYUP;
  if (!SendInput(ARRAYSIZE(inputs), inputs, sizeof(INPUT)))
    Wh_Log(L"[MinMax] Failed to mask Win key-up (%lu).", GetLastError());
  return 0;
}

void MaskWinKeyUp() {
  HANDLE h = CreateThread(NULL, 0, MaskWinKeyThread, NULL, 0, NULL);
  if (h)
    CloseHandle(h);
}

LRESULT CALLBACK LowLevelKeyboardProc(int nCode, WPARAM wParam, LPARAM lParam) {
  if (nCode == HC_ACTION) {
    const KBDLLHOOKSTRUCT *kb = (const KBDLLHOOKSTRUCT *)lParam;
    // Track modifiers from ALL events, injected ones included: other tools
    // (e.g. a dock mod's Win-key handling) may re-inject or swallow Win events.
    if (kb) {
      bool d = (wParam == WM_KEYDOWN || wParam == WM_SYSKEYDOWN);
      bool u = (wParam == WM_KEYUP || wParam == WM_SYSKEYUP);
      if (d || u)
        TrackModifier(kb->vkCode, d, kb->time);
    }
    if (kb && !(kb->flags & LLKHF_INJECTED)) {
      UINT hardModifiers;
      UINT hardVk;
      UINT safeModifiers;
      UINT safeVk;
      bool safeEnabled;
      UINT minMaxModifiers;
      UINT minMaxVk;
      bool minMaxEnabled;
      {
        std::lock_guard<std::mutex> lock(g_settingsMutex);
        hardModifiers = g_modifiers;
        hardVk = g_vkCode;
        safeEnabled = g_safeEnabled;
        safeModifiers = g_safeModifiers;
        safeVk = g_safeVkCode;
        minMaxEnabled = g_minMaxEnabled;
        minMaxModifiers = g_minMaxModifiers;
        minMaxVk = g_minMaxVkCode;
      }

      bool isDown = (wParam == WM_KEYDOWN || wParam == WM_SYSKEYDOWN);
      bool isUp = (wParam == WM_KEYUP || wParam == WM_SYSKEYUP);

      // Safe close (default Win+Q). The combo is always swallowed when it
      // matches, even for fullscreen or protected windows, because passing a
      // Win-based combo through to the shell would open Windows Search. In
      // those windows the mod simply does nothing.
      if (safeVk && kb->vkCode == safeVk) {
        if (isUp) {
          if (g_safeKeyHeld) {
            g_safeKeyHeld = false;
            return 1;
          }
        } else if (isDown) {
          if (g_safeKeyHeld)
            return 1;
          if (safeEnabled && ModifiersMatch(safeModifiers)) {
            g_safeKeyHeld = true;
            MaybeMaskWinKeyUp(safeModifiers);
            HWND hForeground = GetForegroundWindow();
            if (ShouldHandleSafeClose(hForeground)) {
              PostThreadMessageW(GetCurrentThreadId(), WM_SAFE_CLOSE,
                                 (WPARAM)hForeground, 0);
            } else {
              Wh_Log(L"[SafeClose] Swallowed the hotkey; window is invalid, "
                     L"protected or fullscreen.");
            }
            return 1;
          }
        }
      }

      // Hard kill (default Win+Ctrl+Q).
      if (hardVk && kb->vkCode == hardVk) {
        if (isUp) {
          if (g_hardKeyHeld) {
            g_hardKeyHeld = false;
            return 1;
          }
        } else if (isDown) {
          if (g_hardKeyHeld)
            return 1;
          if (ModifiersMatch(hardModifiers)) {
            g_hardKeyHeld = true;
            PostThreadMessageW(GetCurrentThreadId(), WM_HARD_KILL,
                               (WPARAM)GetForegroundWindow(), 0);
            MaybeMaskWinKeyUp(hardModifiers);
            return 1;
          }
        }
      }

      // Minimize / maximize (default Win+M).
      if (minMaxVk && kb->vkCode == minMaxVk) {
        if (isUp) {
          if (g_minMaxKeyHeld) {
            g_minMaxKeyHeld = false;
            return 1;
          }
        } else if (isDown) {
          if (g_minMaxKeyHeld)
            return 1;
          if (minMaxEnabled && ModifiersMatch(minMaxModifiers)) {
            g_minMaxKeyHeld = true;
            PostThreadMessageW(GetCurrentThreadId(), WM_MINMAX,
                               (WPARAM)GetForegroundWindow(), 0);
            MaybeMaskWinKeyUp(minMaxModifiers);
            return 1;
          }
        }
      }
    }
  }
  return CallNextHookEx(g_hKeyboardHook, nCode, wParam, lParam);
}

DWORD WINAPI HotkeyThread(LPVOID lpParam) {
  // Make sure the thread has a message queue before installing the hook.
  MSG msg;
  PeekMessage(&msg, NULL, WM_USER, WM_USER, PM_NOREMOVE);

  // The hook procedure lives in this DLL, not in the host EXE. Passing the
  // wrong module handle makes SetWindowsHookEx succeed but the hook is never
  // dispatched, so resolve the real module from the procedure address.
  HMODULE hookModule = NULL;
  GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                         GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                     (LPCWSTR)LowLevelKeyboardProc, &hookModule);

  g_hKeyboardHook =
      SetWindowsHookExW(WH_KEYBOARD_LL, LowLevelKeyboardProc, hookModule, 0);
  if (!g_hKeyboardHook) {
    Wh_Log(L"[ForceKill] Failed to install keyboard hook (%lu).",
           GetLastError());
  } else {
    Wh_Log(L"[ForceKill] Keyboard hook installed (module %p).", hookModule);
  }

  while (GetMessage(&msg, NULL, 0, 0) > 0) {
    if (msg.message == WM_HARD_KILL) {
      TerminateWindow((HWND)msg.wParam);
      continue;
    }
    if (msg.message == WM_SAFE_CLOSE) {
      RequestSafeClose((HWND)msg.wParam);
      continue;
    }
    if (msg.message == WM_MINMAX) {
      CycleMinMaxWindow((HWND)msg.wParam);
      continue;
    }
    if (msg.message == WM_MASK_WIN) {
      MaskWinKeyUp();
      continue;
    }

    TranslateMessage(&msg);
    DispatchMessage(&msg);
  }

  if (g_hKeyboardHook) {
    UnhookWindowsHookEx(g_hKeyboardHook);
    g_hKeyboardHook = NULL;
  }
  return 0;
}

// Tool mod entry points (invoked from isolated windhawk.exe child process
// only).
bool WhTool_ModInit() {
  LoadSettings();
  g_hThread = CreateThread(NULL, 0, HotkeyThread, NULL, 0, &g_dwThreadId);
  return true;
}

void WhTool_ModUninit() {
  if (g_dwThreadId)
    PostThreadMessage(g_dwThreadId, WM_QUIT, 0, 0);
  if (g_hThread) {
    WaitForSingleObject(g_hThread, INFINITE);
    CloseHandle(g_hThread);
    g_hThread = NULL;
    g_dwThreadId = 0;
  }
}

// Triggered by Windhawk whenever the user clicks "Save" in the Settings UI
void WhTool_ModSettingsChanged() {
  Wh_Log(L"[ForceKill] Settings changed. Reloading...");
  // The hook reads the settings on every key press, so no rebinding is needed.
  LoadSettings();
}

////////////////////////////////////////////////////////////////////////////////
// Windhawk tool mod implementation for mods which don't need to inject to other
// processes or hook other functions. Context:
// https://github.com/ramensoftware/windhawk/wiki/Mods-as-tools:-Running-mods-in-a-dedicated-process
//
// The mod will load and run in a dedicated windhawk.exe process.
//
// Paste the code below as part of the mod code, and use these callbacks:
// * WhTool_ModInit
// * WhTool_ModSettingsChanged
// * WhTool_ModUninit
//
// Currently, other callbacks are not supported.

bool g_isToolModProcessLauncher;
HANDLE g_toolModProcessMutex;

void WINAPI EntryPoint_Hook() {
  Wh_Log(L">");
  ExitThread(0);
}

BOOL Wh_ModInit() {
  bool isExcluded = false;
  bool isToolModProcess = false;
  bool isCurrentToolModProcess = false;
  int argc;
  LPWSTR *argv = CommandLineToArgvW(GetCommandLine(), &argc);
  if (!argv) {
    Wh_Log(L"CommandLineToArgvW failed");
    return FALSE;
  }

  for (int i = 1; i < argc; i++) {
    if (wcscmp(argv[i], L"-service") == 0 ||
        wcscmp(argv[i], L"-service-start") == 0 ||
        wcscmp(argv[i], L"-service-stop") == 0) {
      isExcluded = true;
      break;
    }
  }

  for (int i = 1; i < argc - 1; i++) {
    if (wcscmp(argv[i], L"-tool-mod") == 0) {
      isToolModProcess = true;
      if (wcscmp(argv[i + 1], WH_MOD_ID) == 0) {
        isCurrentToolModProcess = true;
      }
      break;
    }
  }

  LocalFree(argv);

  if (isExcluded) {
    return FALSE;
  }

  if (isCurrentToolModProcess) {
    g_toolModProcessMutex =
        CreateMutex(nullptr, TRUE, L"windhawk-tool-mod_" WH_MOD_ID);
    if (!g_toolModProcessMutex) {
      Wh_Log(L"CreateMutex failed");
      ExitProcess(1);
    }

    if (GetLastError() == ERROR_ALREADY_EXISTS) {
      Wh_Log(L"Tool mod already running (%s)", WH_MOD_ID);
      ExitProcess(1);
    }

    if (!WhTool_ModInit()) {
      ExitProcess(1);
    }

    IMAGE_DOS_HEADER *dosHeader = (IMAGE_DOS_HEADER *)GetModuleHandle(nullptr);
    IMAGE_NT_HEADERS *ntHeaders =
        (IMAGE_NT_HEADERS *)((BYTE *)dosHeader + dosHeader->e_lfanew);

    DWORD entryPointRVA = ntHeaders->OptionalHeader.AddressOfEntryPoint;
    void *entryPoint = (BYTE *)dosHeader + entryPointRVA;

    Wh_SetFunctionHook(entryPoint, (void *)EntryPoint_Hook, nullptr);
    return TRUE;
  }

  if (isToolModProcess) {
    return FALSE;
  }

  g_isToolModProcessLauncher = true;
  return TRUE;
}

void Wh_ModAfterInit() {
  if (!g_isToolModProcessLauncher) {
    return;
  }

  WCHAR currentProcessPath[MAX_PATH];
  switch (GetModuleFileName(nullptr, currentProcessPath,
                            ARRAYSIZE(currentProcessPath))) {
  case 0:
  case ARRAYSIZE(currentProcessPath):
    Wh_Log(L"GetModuleFileName failed");
    return;
  }

  WCHAR
  commandLine[MAX_PATH + 2 +
              (sizeof(L" -tool-mod \"" WH_MOD_ID "\"") / sizeof(WCHAR)) - 1];
  swprintf_s(commandLine, L"\"%s\" -tool-mod \"%s\"", currentProcessPath,
             WH_MOD_ID);

  HMODULE kernelModule = GetModuleHandle(L"kernelbase.dll");
  if (!kernelModule) {
    kernelModule = GetModuleHandle(L"kernel32.dll");
    if (!kernelModule) {
      Wh_Log(L"No kernelbase.dll/kernel32.dll");
      return;
    }
  }

  using CreateProcessInternalW_t = BOOL(WINAPI *)(
      HANDLE hUserToken, LPCWSTR lpApplicationName, LPWSTR lpCommandLine,
      LPSECURITY_ATTRIBUTES lpProcessAttributes,
      LPSECURITY_ATTRIBUTES lpThreadAttributes, WINBOOL bInheritHandles,
      DWORD dwCreationFlags, LPVOID lpEnvironment, LPCWSTR lpCurrentDirectory,
      LPSTARTUPINFOW lpStartupInfo, LPPROCESS_INFORMATION lpProcessInformation,
      PHANDLE hRestrictedUserToken);
  CreateProcessInternalW_t pCreateProcessInternalW =
      (CreateProcessInternalW_t)GetProcAddress(kernelModule,
                                               "CreateProcessInternalW");
  if (!pCreateProcessInternalW) {
    Wh_Log(L"No CreateProcessInternalW");
    return;
  }

  STARTUPINFO si{
      .cb = sizeof(STARTUPINFO),
      .dwFlags = STARTF_FORCEOFFFEEDBACK,
  };
  PROCESS_INFORMATION pi;
  if (!pCreateProcessInternalW(nullptr, currentProcessPath, commandLine,
                               nullptr, nullptr, FALSE, NORMAL_PRIORITY_CLASS,
                               nullptr, nullptr, &si, &pi, nullptr)) {
    Wh_Log(L"CreateProcess failed");
    return;
  }

  CloseHandle(pi.hProcess);
  CloseHandle(pi.hThread);
}

void Wh_ModSettingsChanged() {
  if (g_isToolModProcessLauncher) {
    return;
  }

  WhTool_ModSettingsChanged();
}

void Wh_ModUninit() {
  if (g_isToolModProcessLauncher) {
    return;
  }

  WhTool_ModUninit();
  ExitProcess(0);
}