// ==WindhawkMod==
// @id              zephium-pip-alt-tab
// @name            Zephium: PiP window merging
// @description     Zephium's picture-in-picture window is a separate WebView2 top-level window, so Alt+Tab lists it next to Zephium. This mod folds it into the Zephium entry by marking it as a tool window, re-applying the style if the app resets it.
// @version         1.1.0
// @author          invader131
// @include         windhawk.exe
// @architecture    x86-64
// @compilerOptions -luser32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Zephium: PiP window merging

Zephium (Tauri + WebView2) implements Picture-in-Picture by letting Chromium
create its native video overlay window. That window belongs to
`msedgewebview2.exe`, not to `zephium-desktop.exe`, and it is an ordinary
top-level window - which is why it gets its own entry in Alt+Tab / Task View.

This mod runs as a **tool mod** inside `windhawk.exe` (nothing is injected into
Zephium or WebView2). A 300 ms poller looks for Zephium's PiP window:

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
*/
// ==/WindhawkModSettings==

#define _WIN32_WINNT 0x0A00

#include <windows.h>
#include <tlhelp32.h>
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
// Constants
// ---------------------------------------------------------------------------

constexpr wchar_t kZephiumExe[] = L"zephium-desktop.exe";
constexpr wchar_t kWebViewExe[] = L"msedgewebview2.exe";
constexpr wchar_t kPipClass[] = L"Chrome_WidgetWin_1";

constexpr DWORD kPollIntervalMs = 300;

// ---------------------------------------------------------------------------
// Globals
// ---------------------------------------------------------------------------

std::atomic<bool> g_stop{false};
HANDLE g_stopEvent = nullptr;

HANDLE g_pollThread = nullptr;

std::atomic<bool> g_hideFromAltTab{true};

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
// Keep the PiP window out of Alt+Tab / Task View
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
// Settings / lifecycle
// ---------------------------------------------------------------------------

void LoadSettings() {
    // Defaults come from the settings YAML; Wh_GetIntSetting only returns
    // what is stored (0 when absent).
    g_hideFromAltTab = Wh_GetIntSetting(L"hide-pip-from-alt-tab") != 0;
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

    return TRUE;
}

void WhTool_ModSettingsChanged() {
    LoadSettings();
    Log(L"settings reloaded: hide=%d", g_hideFromAltTab.load());
}

void WhTool_ModUninit() {
    Log(L"uninit");

    g_stop = true;
    if (g_stopEvent) {
        SetEvent(g_stopEvent);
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
