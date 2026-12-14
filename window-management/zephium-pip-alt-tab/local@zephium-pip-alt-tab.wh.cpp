// ==WindhawkMod==
// @id              zephium-pip-alt-tab
// @name            Zephium: PiP window merging + Win+Alt+P
// @description     Zephium's picture-in-picture window is a separate WebView2 top-level window, so Alt+Tab lists it next to Zephium. This mod folds it into the Zephium entry (tool window style, re-applied if the app resets it) and adds a global Win+Alt+P shortcut that toggles PiP for the video playing in Zephium.
// @version         1.0.0
// @author          invader131
// @include         windhawk.exe
// @architecture    x86-64
// @compilerOptions -luser32 -lole32 -loleaut32 -luuid
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Zephium: PiP window merging + Win+Alt+P

Zephium (Tauri + WebView2) implements Picture-in-Picture by letting Chromium
create its native video overlay window. That window belongs to
`msedgewebview2.exe`, not to `zephium-desktop.exe`, and it is an ordinary
top-level window - which is why it gets its own entry in Alt+Tab / Task View.

This mod runs as a **tool mod** inside `windhawk.exe` (nothing is injected into
Zephium or WebView2) and does two things.

## 1. Folds the PiP window into the Zephium entry

A 300 ms poller looks for Zephium's PiP window:

* class `Chrome_WidgetWin_1`
* owned by a process whose ancestry contains `zephium-desktop.exe` (normally
  `msedgewebview2.exe`)
* has a native caption, `WS_EX_TOPMOST`, is not `WS_EX_NOACTIVATE`, is unowned
* title `Picture in picture` (an empty title is accepted while Chromium
  re-creates the window)

For every match it sets `WS_EX_TOOLWINDOW` and clears `WS_EX_APPWINDOW`. A tool
window is never listed in Alt+Tab / Task View and never gets a taskbar button,
while the PiP overlay keeps floating on top as before. The style is re-applied
if Zephium/Chromium resets it, and the original style is restored when the mod
is unloaded.

Because the window is not given an owner, the overlay stays visible while the
Zephium window is minimized (an owned window would be hidden with its owner).

## 2. Win+Alt+P toggles PiP

Zephium has no PiP keyboard action (its keymap only has play/pause/seek), so the
shortcut drives the app's own UI:

1. find the Zephium window and its "Now playing" media player through UI
   Automation,
2. park the mouse over the player for a moment so its hover-only control row
   appears,
3. press the "Picture in picture" button (UI Automation `Invoke`, then
   `LegacyIAccessible::DoDefaultAction`, then a real click as a fallback),
4. put the mouse cursor back where it was.

The same hotkey leaves PiP again when it is already open.

Notes and limitations:

* The "Now playing" player lives in Zephium's browser sidebar, so the sidebar
  must be open and the Zephium window must be reachable on screen (not fully
  covered by other windows) for the shortcut to work. If the player or the
  button cannot be found, the mod only writes a line to its log and does not
  click anywhere.
* `Win+Alt+P` is registered with `MOD_NOREPEAT`. If another program already
  owns it, the mod logs `RegisterHotKey failed` and feature 1 keeps working.
* Both features can be switched off in the mod settings.
*/
// ==/WindhawkMod==

// ==WindhawkModSettings==
/*
- hide-pip-from-alt-tab: true
  $name: Merge the PiP window into the Zephium Alt+Tab entry
  $description: >-
    Sets WS_EX_TOOLWINDOW on Zephium's WebView2 picture-in-picture window so it
    stops appearing as a separate Alt+Tab / Task View entry and gets no taskbar
    button. The overlay itself keeps floating on top.
- enable-hotkey: true
  $name: Win+Alt+P toggles picture-in-picture
  $description: >-
    Global hotkey that opens/closes PiP through Zephium's "Now playing" player.
    Needs the browser sidebar open and the Zephium window visible on screen.
*/
// ==/WindhawkModSettings==

#define _WIN32_WINNT 0x0A00

#include <windows.h>
#include <oleauto.h>
#include <tlhelp32.h>
#include <uiautomation.h>
#include <windhawk_api.h>
#include <windhawk_tool_mod.h>

#include <atomic>
#include <cstdarg>
#include <cstdio>
#include <cwchar>
#include <cwctype>
#include <string>
#include <unordered_map>
#include <vector>

namespace {

// ---------------------------------------------------------------------------
// UIA GUIDs - the MinGW import libraries in Windhawk's compiler don't export
// the UIAutomation CLSIDs/IIDs, so define the two we need locally.
// ---------------------------------------------------------------------------

const CLSID kClsidCUIAutomation = {
    0xff48dba4, 0x60ef, 0x4201,
    {0xaa, 0x87, 0x54, 0x10, 0x3e, 0xef, 0x59, 0x4e}};

const IID kIidIUIAutomation = {
    0x30cbe57d, 0xd9d0, 0x452a,
    {0xab, 0x13, 0x7a, 0xc5, 0xac, 0x48, 0x25, 0xee}};

const IID kIidIUIAutomation2 = {
    0x34723aff, 0x0c9d, 0x49d0,
    {0x98, 0x96, 0x7a, 0xb5, 0x2d, 0xf8, 0xcd, 0x8a}};

// Bound every cross-process UIA call so a hung Zephium can never block mod
// unload for longer than the uninit timeout.
constexpr int kUiaTimeoutMs = 2000;

// ---------------------------------------------------------------------------
// Constants
// ---------------------------------------------------------------------------

constexpr wchar_t kZephiumExe[] = L"zephium-desktop.exe";
constexpr wchar_t kWebViewExe[] = L"msedgewebview2.exe";
constexpr wchar_t kPipClass[] = L"Chrome_WidgetWin_1";
constexpr wchar_t kZephiumMainClass[] = L"Tauri Window";
constexpr wchar_t kZephiumMainTitle[] = L"Zephium";

constexpr int kHotkeyId = 0x5A50;  // 'ZP'
constexpr UINT kHotkeyVk = 'P';
constexpr UINT kHotkeyMods = MOD_WIN | MOD_ALT | MOD_NOREPEAT;

constexpr DWORD kPollIntervalMs = 300;
constexpr DWORD kHoverTimeoutMs = 1500;

// ---------------------------------------------------------------------------
// Globals
// ---------------------------------------------------------------------------

std::atomic<bool> g_stop{false};
HANDLE g_stopEvent = nullptr;

HANDLE g_pollThread = nullptr;
HANDLE g_hotkeyThread = nullptr;

std::atomic<bool> g_hideFromAltTab{true};
std::atomic<bool> g_enableHotkey{true};

// Windows whose extended style we changed, with the style they had before.
struct StyleChange {
    HWND hwnd;
    DWORD pid;
    LONG_PTR originalExStyle;
};
CRITICAL_SECTION g_styleLock;
bool g_styleLockInit = false;
std::vector<StyleChange> g_styleChanges;

void RestoreAllStyles();

// ---------------------------------------------------------------------------
// Small helpers
// ---------------------------------------------------------------------------

DWORD WindowPid(HWND hwnd) {
    DWORD pid = 0;
    GetWindowThreadProcessId(hwnd, &pid);
    return pid;
}

std::wstring WindowClass(HWND hwnd) {
    wchar_t buf[256] = {};
    GetClassNameW(hwnd, buf, ARRAYSIZE(buf));
    return buf;
}

std::wstring ToLower(std::wstring s) {
    for (auto& c : s) {
        c = (wchar_t)towlower(c);
    }
    return s;
}

bool StartsWithNoCase(const std::wstring& s, const wchar_t* prefix) {
    size_t n = wcslen(prefix);
    return s.size() >= n && _wcsnicmp(s.c_str(), prefix, n) == 0;
}

bool ContainsNoCase(const std::wstring& s, const wchar_t* needle) {
    if (s.empty()) {
        return false;
    }
    return ToLower(s).find(ToLower(needle)) != std::wstring::npos;
}

// Mod log: Wh_Log for the Windhawk UI plus a plain file in %TEMP%, so the
// behaviour can be inspected without opening the Windhawk window.
void FileLog(const wchar_t* text) {
    wchar_t dir[MAX_PATH];
    DWORD n = GetTempPathW(MAX_PATH, dir);
    if (n == 0 || n >= MAX_PATH) {
        return;
    }
    std::wstring path = std::wstring(dir) + L"zephium-pip-alt-tab.log";

    char utf8[2048];
    int len = WideCharToMultiByte(CP_UTF8, 0, text, -1, utf8, sizeof(utf8),
                                 nullptr, nullptr);
    if (len <= 0) {
        return;
    }

    FILE* f = _wfopen(path.c_str(), L"a");
    if (!f) {
        return;
    }
    SYSTEMTIME st;
    GetLocalTime(&st);
    fprintf(f, "[%02u:%02u:%02u.%03u] %s\n", st.wHour, st.wMinute, st.wSecond,
            st.wMilliseconds, utf8);
    fclose(f);
}

void Log(const wchar_t* fmt, ...) {
    wchar_t buf[1024];
    va_list args;
    va_start(args, fmt);
    _vsnwprintf(buf, ARRAYSIZE(buf) - 1, fmt, args);
    va_end(args);
    buf[ARRAYSIZE(buf) - 1] = L'\0';
    Wh_Log(L"%s", buf);
    FileLog(buf);
}

void ResetLogFile() {
    wchar_t dir[MAX_PATH];
    DWORD n = GetTempPathW(MAX_PATH, dir);
    if (n == 0 || n >= MAX_PATH) {
        return;
    }
    std::wstring path = std::wstring(dir) + L"zephium-pip-alt-tab.log";
    DeleteFileW(path.c_str());
}

void EnablePerMonitorDpi() {    using SetDpiAwarenessContextT = BOOL(WINAPI*)(HANDLE);
    HMODULE user32 = GetModuleHandleW(L"user32.dll");
    if (!user32) {
        return;
    }
    auto setContext = reinterpret_cast<SetDpiAwarenessContextT>(
        GetProcAddress(user32, "SetProcessDpiAwarenessContext"));
    if (setContext) {
        // DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2; fails harmlessly if the
        // process already has an awareness context from its manifest.
        setContext((HANDLE)-4);
    }
}

// Process snapshot: pid -> {parent pid, image name}. One snapshot per poll
// tick keeps the ancestry walk cheap even with many windows around.
class ProcSnapshot {
   public:
    void Refresh() {
        map_.clear();
        HANDLE snap = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
        if (snap == INVALID_HANDLE_VALUE) {
            return;
        }
        PROCESSENTRY32W pe = {};
        pe.dwSize = sizeof(pe);
        if (Process32FirstW(snap, &pe)) {
            do {
                Entry e;
                e.parentPid = pe.th32ParentProcessID;
                e.name = pe.szExeFile;
                map_[pe.th32ProcessID] = e;
            } while (Process32NextW(snap, &pe));
        }
        CloseHandle(snap);
    }

    const wchar_t* Name(DWORD pid) const {
        auto it = map_.find(pid);
        return it == map_.end() ? L"" : it->second.name.c_str();
    }

    bool IsExe(DWORD pid, const wchar_t* exe) const {
        return _wcsicmp(Name(pid), exe) == 0;
    }

    bool HasSelfOrAncestorExe(DWORD pid, const wchar_t* exe,
                              int maxDepth = 12) const {
        for (int i = 0; i < maxDepth && pid != 0; i++) {
            auto it = map_.find(pid);
            if (it == map_.end()) {
                return false;
            }
            if (_wcsicmp(it->second.name.c_str(), exe) == 0) {
                return true;
            }
            pid = it->second.parentPid;
        }
        return false;
    }

   private:
    struct Entry {
        DWORD parentPid = 0;
        std::wstring name;
    };
    std::unordered_map<DWORD, Entry> map_;
};

// ---------------------------------------------------------------------------
// Feature 1: keep the PiP window out of Alt+Tab / Task View
// ---------------------------------------------------------------------------

bool IsZephiumPipWindow(HWND hwnd, const ProcSnapshot& procs,
                        LONG_PTR* outExStyle) {
    if (!IsWindowVisible(hwnd)) {
        return false;
    }
    if (WindowClass(hwnd) != kPipClass) {
        return false;
    }

    LONG_PTR ex = GetWindowLongPtrW(hwnd, GWL_EXSTYLE);
    LONG_PTR style = GetWindowLongPtrW(hwnd, GWL_STYLE);

    // A PiP overlay is a framed top-level window that is always on top and can
    // take focus. Chromium's helper windows are WS_EX_NOACTIVATE - leave those
    // alone.
    if (!(ex & WS_EX_TOPMOST) || (ex & WS_EX_NOACTIVATE)) {
        return false;
    }
    if ((style & WS_CAPTION) != WS_CAPTION) {
        return false;
    }
    // Owned windows are already folded into their owner's Alt+Tab entry.
    if (GetWindow(hwnd, GW_OWNER) != nullptr) {
        return false;
    }

    DWORD pid = WindowPid(hwnd);
    if (pid == 0) {
        return false;
    }
    if (!procs.HasSelfOrAncestorExe(pid, kZephiumExe)) {
        return false;
    }
    // The overlay itself lives in WebView2; other Zephium windows are not ours.
    if (!procs.IsExe(pid, kWebViewExe)) {
        return false;
    }

    wchar_t title[256] = {};
    GetWindowTextW(hwnd, title, ARRAYSIZE(title));
    if (title[0] != 0) {
        std::wstring t = title;
        if (!ContainsNoCase(t, L"picture in picture") &&
            !ContainsNoCase(t, L"picture-in-picture") &&
            !ContainsNoCase(t, L"bild-in-bild")) {
            return false;
        }
    }

    *outExStyle = ex;
    return true;
}

void RememberStyleChange(HWND hwnd, LONG_PTR originalExStyle) {
    if (!g_styleLockInit) {
        return;
    }
    EnterCriticalSection(&g_styleLock);
    bool known = false;
    for (const auto& c : g_styleChanges) {
        if (c.hwnd == hwnd) {
            known = true;
            break;
        }
    }
    if (!known) {
        g_styleChanges.push_back({hwnd, WindowPid(hwnd), originalExStyle});
    }
    LeaveCriticalSection(&g_styleLock);
}

void ApplyToolWindowStyle(HWND hwnd, LONG_PTR ex) {
    LONG_PTR want = (ex | WS_EX_TOOLWINDOW) & ~WS_EX_APPWINDOW;
    if (want == ex) {
        return;
    }

    RememberStyleChange(hwnd, ex);
    SetWindowLongPtrW(hwnd, GWL_EXSTYLE, want);
    // Let the shell re-evaluate the window without moving, resizing,
    // re-ordering or activating it.
    SetWindowPos(hwnd, nullptr, 0, 0, 0, 0,
                 SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE |
                     SWP_NOOWNERZORDER);

    Log(L"PiP window %p: exstyle 0x%llX -> 0x%llX (tool window)",
           (void*)hwnd, (unsigned long long)ex, (unsigned long long)want);
}

struct PollContext {
    const ProcSnapshot* procs;
    HWND pipHwnd;
    int merged;
};

BOOL CALLBACK PollEnumProc(HWND hwnd, LPARAM lParam) {
    auto* ctx = reinterpret_cast<PollContext*>(lParam);

    LONG_PTR ex = 0;
    if (!IsZephiumPipWindow(hwnd, *ctx->procs, &ex)) {
        return TRUE;
    }

    if (ctx->pipHwnd == nullptr) {
        ctx->pipHwnd = hwnd;
    }
    if ((ex & WS_EX_TOOLWINDOW) && !(ex & WS_EX_APPWINDOW)) {
        return TRUE;  // already merged
    }

    ApplyToolWindowStyle(hwnd, ex);
    ctx->merged++;
    return TRUE;
}

DWORD WINAPI PollThreadProc(void* /*param*/) {
    EnablePerMonitorDpi();
    Log(L"PiP poller started (%lu ms)", kPollIntervalMs);

    ProcSnapshot procs;
    HWND lastPip = nullptr;

    while (!g_stop.load(std::memory_order_relaxed)) {
        if (g_hideFromAltTab.load(std::memory_order_relaxed)) {
            procs.Refresh();

            PollContext ctx = {};
            ctx.procs = &procs;
            EnumWindows(PollEnumProc, reinterpret_cast<LPARAM>(&ctx));

            if (ctx.pipHwnd != lastPip) {
                if (ctx.pipHwnd) {
                    Log(L"PiP window detected: %p%s", (void*)ctx.pipHwnd,
                           ctx.merged ? L"" : L" (already merged)");
                } else if (lastPip) {
                    Log(L"PiP window gone");
                }
                lastPip = ctx.pipHwnd;
            }
        } else if (lastPip) {
            // Feature switched off in the settings: put the window back.
            RestoreAllStyles();
            lastPip = nullptr;
        }

        if (g_stopEvent) {
            WaitForSingleObject(g_stopEvent, kPollIntervalMs);
        } else {
            Sleep(kPollIntervalMs);
        }
    }

    Log(L"PiP poller stopped");
    return 0;
}

// ---------------------------------------------------------------------------
// Cursor helpers for the hotkey
// ---------------------------------------------------------------------------

void MoveCursorTo(int x, int y) {
    int vx = GetSystemMetrics(SM_XVIRTUALSCREEN);
    int vy = GetSystemMetrics(SM_YVIRTUALSCREEN);
    int vw = GetSystemMetrics(SM_CXVIRTUALSCREEN);
    int vh = GetSystemMetrics(SM_CYVIRTUALSCREEN);
    if (vw < 2 || vh < 2) {
        return;
    }

    INPUT in = {};
    in.type = INPUT_MOUSE;
    in.mi.dwFlags =
        MOUSEEVENTF_MOVE | MOUSEEVENTF_ABSOLUTE | MOUSEEVENTF_VIRTUALDESK;
    in.mi.dx = MulDiv(x - vx, 65535, vw - 1);
    in.mi.dy = MulDiv(y - vy, 65535, vh - 1);
    SendInput(1, &in, sizeof(in));
}

bool ClickAt(int x, int y, const ProcSnapshot& procs) {
    // Never click blind: if another window covers the button, the click would
    // land in that window instead.
    POINT pt = {x, y};
    HWND under = WindowFromPoint(pt);
    DWORD pid = under ? WindowPid(under) : 0;
    if (pid == 0 || !procs.HasSelfOrAncestorExe(pid, kZephiumExe)) {
        Log(L"click point %d,%d is not over Zephium (hwnd %p, pid %lu), "
               L"skipping the fallback click",
               x, y, (void*)under, pid);
        return false;
    }

    MoveCursorTo(x, y);
    Sleep(25);

    INPUT in[2] = {};
    in[0].type = INPUT_MOUSE;
    in[0].mi.dwFlags = MOUSEEVENTF_LEFTDOWN;
    in[1].type = INPUT_MOUSE;
    in[1].mi.dwFlags = MOUSEEVENTF_LEFTUP;
    SendInput(2, in, sizeof(INPUT));
    return true;
}

// ---------------------------------------------------------------------------
// Feature 2: Win+Alt+P toggle through Zephium's "Now playing" player
// ---------------------------------------------------------------------------

class UiaSession {
   public:
    UiaSession() {
        HRESULT hr = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
        if (SUCCEEDED(hr)) {
            shouldUninit_ = true;
        } else if (hr != RPC_E_CHANGED_MODE) {
            Log(L"CoInitializeEx failed: 0x%lX", hr);
            return;
        }
        hr = CoCreateInstance(kClsidCUIAutomation, nullptr,
                              CLSCTX_INPROC_SERVER, kIidIUIAutomation,
                              (void**)&uia_);
        if (FAILED(hr) || !uia_) {
            Log(L"CoCreateInstance(CUIAutomation) failed: 0x%lX", hr);
            uia_ = nullptr;
            return;
        }
        IUIAutomation2* uia2 = nullptr;
        if (SUCCEEDED(uia_->QueryInterface(kIidIUIAutomation2, (void**)&uia2)) &&
            uia2) {
            uia2->put_ConnectionTimeout(kUiaTimeoutMs);
            uia2->put_TransactionTimeout(kUiaTimeoutMs);
            uia2->Release();
        }
        hr = uia_->CreateTrueCondition(&trueCondition_);
        if (FAILED(hr)) {
            trueCondition_ = nullptr;
        }
    }

    ~UiaSession() {
        if (trueCondition_) {
            trueCondition_->Release();
        }
        if (uia_) {
            uia_->Release();
        }
        if (shouldUninit_) {
            CoUninitialize();
        }
    }

    UiaSession(const UiaSession&) = delete;
    UiaSession& operator=(const UiaSession&) = delete;

    IUIAutomationElement* ElementFromHandle(HWND hwnd) const {
        if (!uia_) {
            return nullptr;
        }
        IUIAutomationElement* el = nullptr;
        if (FAILED(uia_->ElementFromHandle(hwnd, &el)) || !el) {
            return nullptr;
        }
        return el;
    }

    IUIAutomationCondition* TrueCondition() const { return trueCondition_; }

   private:
    IUIAutomation* uia_ = nullptr;
    IUIAutomationCondition* trueCondition_ = nullptr;
    bool shouldUninit_ = false;
};

std::wstring ElementName(IUIAutomationElement* el) {
    BSTR name = nullptr;
    std::wstring result;
    if (SUCCEEDED(el->get_CurrentName(&name)) && name) {
        result = name;
    }
    if (name) {
        SysFreeString(name);
    }
    return result;
}

std::wstring ElementClass(IUIAutomationElement* el) {
    BSTR cls = nullptr;
    std::wstring result;
    if (SUCCEEDED(el->get_CurrentClassName(&cls)) && cls) {
        result = cls;
    }
    if (cls) {
        SysFreeString(cls);
    }
    return result;
}

// First descendant of `root` whose class name starts with `classPrefix`.
IUIAutomationElement* FindByClassPrefix(const UiaSession& session,
                                        IUIAutomationElement* root,
                                        const wchar_t* classPrefix) {
    if (!session.TrueCondition() || !root) {
        return nullptr;
    }

    IUIAutomationElementArray* all = nullptr;
    if (FAILED(root->FindAll(TreeScope_Descendants, session.TrueCondition(),
                             &all)) ||
        !all) {
        return nullptr;
    }

    IUIAutomationElement* found = nullptr;
    int length = 0;
    all->get_Length(&length);
    for (int i = 0; i < length && !found; i++) {
        IUIAutomationElement* el = nullptr;
        if (FAILED(all->GetElement(i, &el)) || !el) {
            continue;
        }
        if (StartsWithNoCase(ElementClass(el), classPrefix)) {
            found = el;  // caller releases
        } else {
            el->Release();
        }
    }
    all->Release();
    return found;
}

// The "Picture in picture" control only exists in the accessibility tree while
// the player is hovered (it is a hover-only control row).
IUIAutomationElement* FindPipButton(const UiaSession& session,
                                    IUIAutomationElement* root,
                                    std::wstring* seenControls) {
    if (!session.TrueCondition() || !root) {
        return nullptr;
    }

    IUIAutomationElementArray* all = nullptr;
    if (FAILED(root->FindAll(TreeScope_Descendants, session.TrueCondition(),
                             &all)) ||
        !all) {
        return nullptr;
    }

    IUIAutomationElement* found = nullptr;
    int length = 0;
    all->get_Length(&length);
    for (int i = 0; i < length; i++) {
        IUIAutomationElement* el = nullptr;
        if (FAILED(all->GetElement(i, &el)) || !el) {
            continue;
        }

        std::wstring name = ElementName(el);
        std::wstring cls = ElementClass(el);
        if (seenControls && StartsWithNoCase(cls, L"media-control") &&
            !name.empty()) {
            *seenControls += L"[" + name + L"] ";
        }

        bool isPip = ContainsNoCase(name, L"picture in picture") ||
                     ContainsNoCase(name, L"picture-in-picture") ||
                     ContainsNoCase(name, L"bild-in-bild") ||
                     _wcsicmp(name.c_str(), L"pip") == 0;
        if (isPip && !found) {
            found = el;
        } else {
            el->Release();
        }
    }
    all->Release();
    return found;
}

// Returns true when the button was activated through UI Automation.
bool InvokeElement(IUIAutomationElement* el, int x, int y,
                   const ProcSnapshot& procs) {
    IUnknown* pattern = nullptr;

    if (SUCCEEDED(el->GetCurrentPattern(UIA_InvokePatternId, &pattern)) &&
        pattern) {
        auto* invoke = static_cast<IUIAutomationInvokePattern*>(pattern);
        HRESULT hr = invoke->Invoke();
        pattern->Release();
        if (SUCCEEDED(hr)) {
            Log(L"PiP button pressed via InvokePattern");
            return true;
        }
        Log(L"InvokePattern::Invoke failed: 0x%lX", hr);
    }

    if (SUCCEEDED(el->GetCurrentPattern(UIA_LegacyIAccessiblePatternId,
                                        &pattern)) &&
        pattern) {
        auto* legacy =
            static_cast<IUIAutomationLegacyIAccessiblePattern*>(pattern);
        HRESULT hr = legacy->DoDefaultAction();
        pattern->Release();
        if (SUCCEEDED(hr)) {
            Log(L"PiP button pressed via LegacyIAccessible::DoDefaultAction");
            return true;
        }
        Log(L"LegacyIAccessible::DoDefaultAction failed: 0x%lX", hr);
    }

    Log(L"no invokable pattern on the PiP button, falling back to a click");
    ClickAt(x, y, procs);
    return false;
}

HWND FindZephiumMainWindow(const ProcSnapshot& procs) {
    struct Ctx {
        const ProcSnapshot* procs;
        HWND found;
    } ctx = {&procs, nullptr};

    EnumWindows(
        [](HWND hwnd, LPARAM lParam) -> BOOL {
            auto* c = reinterpret_cast<Ctx*>(lParam);
            if (!IsWindowVisible(hwnd)) {
                return TRUE;
            }
            if (WindowClass(hwnd) != kZephiumMainClass) {
                return TRUE;
            }
            wchar_t title[256] = {};
            GetWindowTextW(hwnd, title, ARRAYSIZE(title));
            if (wcscmp(title, kZephiumMainTitle) != 0) {
                return TRUE;
            }
            DWORD pid = WindowPid(hwnd);
            if (!c->procs->HasSelfOrAncestorExe(pid, kZephiumExe)) {
                return TRUE;
            }
            c->found = hwnd;
            return FALSE;
        },
        reinterpret_cast<LPARAM>(&ctx));

    return ctx.found;
}

bool FindPipWindow(const ProcSnapshot& procs, HWND* outHwnd) {
    struct Ctx {
        const ProcSnapshot* procs;
        HWND found;
    } ctx = {&procs, nullptr};

    EnumWindows(
        [](HWND hwnd, LPARAM lParam) -> BOOL {
            auto* c = reinterpret_cast<Ctx*>(lParam);
            LONG_PTR ex = 0;
            if (IsZephiumPipWindow(hwnd, *c->procs, &ex)) {
                c->found = hwnd;
                return FALSE;
            }
            return TRUE;
        },
        reinterpret_cast<LPARAM>(&ctx));

    *outHwnd = ctx.found;
    return ctx.found != nullptr;
}

void TogglePip() {
    ProcSnapshot procs;
    procs.Refresh();

    HWND pipBefore = nullptr;
    bool wasInPip = FindPipWindow(procs, &pipBefore);
    Log(L"toggle request (PiP %s)", wasInPip ? L"is open" : L"is closed");

    if (wasInPip && pipBefore) {
        // Leaving PiP: the in-app button may be gone while the overlay is up,
        // so ask the overlay window itself to close (Chromium exits PiP).
        Log(L"closing PiP window %p with WM_CLOSE", (void*)pipBefore);
        PostMessageW(pipBefore, WM_CLOSE, 0, 0);
        Sleep(700);
        procs.Refresh();
        HWND pipAfter = nullptr;
        if (!FindPipWindow(procs, &pipAfter)) {
            Log(L"PiP closed");
            return;
        }
        Log(L"WM_CLOSE did not close PiP, trying the player button");
    }

    HWND main = FindZephiumMainWindow(procs);
    if (!main) {
        Log(L"Zephium main window not found");
        return;
    }

    UiaSession session;
    IUIAutomationElement* root = session.ElementFromHandle(main);
    if (!root) {
        Log(L"UI Automation could not attach to Zephium (%p)", (void*)main);
        return;
    }

    // The PiP control lives in the sidebar's "Now playing" player; search only
    // inside it so an unrelated button elsewhere in Zephium is never pressed.
    IUIAutomationElement* player =
        FindByClassPrefix(session, root, L"media-player");
    if (!player) {
        root->Release();
        Log(L"no 'Now playing' player found - is the browser sidebar open "
               L"and a video loaded?");
        return;
    }

    RECT pr = {};
    player->get_CurrentBoundingRectangle(&pr);
    if (pr.right <= pr.left || pr.bottom <= pr.top) {
        player->Release();
        root->Release();
        Log(L"'Now playing' player has an empty rect, giving up");
        return;
    }

    int cx = pr.left + (pr.right - pr.left) / 2;
    int cy = pr.top + (pr.bottom - pr.top) / 2;
    Log(L"player rect %ld,%ld %ldx%ld", pr.left, pr.top, pr.right - pr.left,
           pr.bottom - pr.top);

    POINT savedCursor = {};
    bool haveSavedCursor = GetCursorPos(&savedCursor) != FALSE;

    IUIAutomationElement* button = FindPipButton(session, player, nullptr);
    if (button) {
        Log(L"PiP button already in the tree");
    } else {
        Log(L"hovering the player at %d,%d to reveal its controls", cx, cy);
        MoveCursorTo(cx, cy);
        Sleep(60);
        MoveCursorTo(cx + 2, cy);

        ULONGLONG start = GetTickCount64();
        std::wstring seen;
        while (!button && GetTickCount64() - start < kHoverTimeoutMs) {
            Sleep(120);
            button = FindPipButton(session, player, &seen);
            if (!button) {
                // The player may have re-rendered and invalidated `player`.
                IUIAutomationElement* fresh =
                    FindByClassPrefix(session, root, L"media-player");
                if (fresh) {
                    player->Release();
                    player = fresh;
                    button = FindPipButton(session, player, &seen);
                }
            }
        }
        Log(L"waited %llu ms for the PiP button",
            (unsigned long long)(GetTickCount64() - start));
        if (!button) {
            Log(L"controls seen while hovering: %s",
                   seen.empty() ? L"(none)" : seen.c_str());
        }
    }

    if (button) {
        RECT br = {};
        button->get_CurrentBoundingRectangle(&br);
        int bx = br.left + (br.right - br.left) / 2;
        int by = br.top + (br.bottom - br.top) / 2;
        Log(L"PiP button rect %ld,%ld %ldx%ld", br.left, br.top,
            br.right - br.left, br.bottom - br.top);
        InvokeElement(button, bx, by, procs);
        button->Release();
        Sleep(300);

        // The app's button reports a successful DoDefaultAction without doing
        // anything, so trust only the observable state change.
        procs.Refresh();
        HWND pipCheck = nullptr;
        if (FindPipWindow(procs, &pipCheck) == wasInPip) {
            Log(L"PiP state unchanged after the UIA invoke, retrying with a "
                L"real click");
            IUIAutomationElement* freshPlayer =
                FindByClassPrefix(session, root, L"media-player");
            IUIAutomationElement* freshButton =
                freshPlayer ? FindPipButton(session, freshPlayer, nullptr)
                            : nullptr;
            if (freshButton) {
                RECT fr = {};
                freshButton->get_CurrentBoundingRectangle(&fr);
                if (fr.right > fr.left && fr.bottom > fr.top) {
                    ClickAt(fr.left + (fr.right - fr.left) / 2,
                            fr.top + (fr.bottom - fr.top) / 2, procs);
                }
                freshButton->Release();
            } else {
                Log(L"PiP button is gone before the click retry");
            }
            if (freshPlayer) {
                freshPlayer->Release();
            }
        }
    } else {
        Log(L"PiP button not found - is the Zephium window visible where the "
               L"player is?");
    }

    player->Release();
    root->Release();

    if (haveSavedCursor) {
        Sleep(100);
        MoveCursorTo(savedCursor.x, savedCursor.y);
    }

    Sleep(400);
    procs.Refresh();
    HWND pipAfter = nullptr;
    bool isInPip = FindPipWindow(procs, &pipAfter);
    if (isInPip != wasInPip) {
        Log(L"PiP is now %s", isInPip ? L"open" : L"closed");
    } else {
        Log(L"PiP state unchanged");
    }
}

DWORD WINAPI HotkeyThreadProc(void* /*param*/) {
    EnablePerMonitorDpi();

    bool registered = false;
    bool loggedFailure = false;
    ULONGLONG lastAttempt = 0;

    auto sync = [&]() {
        bool want = g_enableHotkey.load(std::memory_order_relaxed);
        if (want && !registered) {
            // Retry slowly, and log a conflict only once.
            ULONGLONG now = GetTickCount64();
            if (now - lastAttempt < 5000) {
                return;
            }
            lastAttempt = now;
            registered =
                RegisterHotKey(nullptr, kHotkeyId, kHotkeyMods, kHotkeyVk) != 0;
            if (registered) {
                Log(L"Win+Alt+P registered");
                loggedFailure = false;
            } else if (!loggedFailure) {
                Log(L"RegisterHotKey(Win+Alt+P) failed: %lu - the shortcut "
                       L"is probably taken by another program",
                       GetLastError());
                loggedFailure = true;
            }
        } else if (!want && registered) {
            UnregisterHotKey(nullptr, kHotkeyId);
            registered = false;
            Log(L"Win+Alt+P unregistered");
        }
    };

    MSG msg;
    while (!g_stop.load(std::memory_order_relaxed)) {
        sync();

        HANDLE handles[1] = {g_stopEvent};
        MsgWaitForMultipleObjects(g_stopEvent ? 1 : 0, handles, FALSE, 250,
                                  QS_ALLINPUT);

        while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
            if (msg.message == WM_HOTKEY && (int)msg.wParam == kHotkeyId) {
                TogglePip();
            }
        }
    }

    if (registered) {
        UnregisterHotKey(nullptr, kHotkeyId);
        Log(L"Win+Alt+P unregistered");
    }
    return 0;
}

// ---------------------------------------------------------------------------
// Settings / lifecycle
// ---------------------------------------------------------------------------

void LoadSettings() {
    // Defaults come from the settings YAML; Wh_GetIntSetting only returns
    // what is stored (0 when absent).
    bool hide = Wh_GetIntSetting(L"hide-pip-from-alt-tab") != 0;
    bool hotkey = Wh_GetIntSetting(L"enable-hotkey") != 0;
    g_hideFromAltTab = hide;
    g_enableHotkey = hotkey;
}

void RestoreAllStyles() {
    if (!g_styleLockInit) {
        return;
    }
    EnterCriticalSection(&g_styleLock);
    for (const auto& c : g_styleChanges) {
        // HWNDs are recycled: only touch the window if it still belongs to the
        // process whose style we saved.
        if (IsWindow(c.hwnd) && WindowPid(c.hwnd) == c.pid) {
            LONG_PTR ex = GetWindowLongPtrW(c.hwnd, GWL_EXSTYLE);
            SetWindowLongPtrW(c.hwnd, GWL_EXSTYLE, c.originalExStyle);
            Log(L"restored exstyle of %p: 0x%llX -> 0x%llX", (void*)c.hwnd,
                   (unsigned long long)ex,
                   (unsigned long long)c.originalExStyle);
        }
    }
    g_styleChanges.clear();
    LeaveCriticalSection(&g_styleLock);
}

}  // namespace

// ---------------------------------------------------------------------------
// Tool mod entry points
// ---------------------------------------------------------------------------

BOOL WhTool_ModInit() {
    ResetLogFile();
    Log(L"init");

    InitializeCriticalSection(&g_styleLock);
    g_styleLockInit = true;

    LoadSettings();

    g_stop = false;
    g_stopEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);

    g_pollThread = CreateThread(nullptr, 0, PollThreadProc, nullptr, 0, nullptr);
    if (!g_pollThread) {
        Log(L"CreateThread(poller) failed: %lu", GetLastError());
    }

    g_hotkeyThread =
        CreateThread(nullptr, 0, HotkeyThreadProc, nullptr, 0, nullptr);
    if (!g_hotkeyThread) {
        Log(L"CreateThread(hotkey) failed: %lu", GetLastError());
    }

    return TRUE;
}

void WhTool_ModSettingsChanged() {
    LoadSettings();
    Log(L"settings reloaded: hide=%d hotkey=%d", g_hideFromAltTab.load(),
           g_enableHotkey.load());
    // Both workers re-read the flags on every iteration, so nothing else to do.
}

void WhTool_ModUninit() {
    Log(L"uninit");

    g_stop = true;
    if (g_stopEvent) {
        SetEvent(g_stopEvent);
    }

    if (g_hotkeyThread) {
        WaitForSingleObject(g_hotkeyThread, 3000);
        CloseHandle(g_hotkeyThread);
        g_hotkeyThread = nullptr;
    }
    if (g_pollThread) {
        WaitForSingleObject(g_pollThread, 3000);
        CloseHandle(g_pollThread);
        g_pollThread = nullptr;
    }

    RestoreAllStyles();

    if (g_stopEvent) {
        CloseHandle(g_stopEvent);
        g_stopEvent = nullptr;
    }

    if (g_styleLockInit) {
        DeleteCriticalSection(&g_styleLock);
        g_styleLockInit = false;
    }
}
