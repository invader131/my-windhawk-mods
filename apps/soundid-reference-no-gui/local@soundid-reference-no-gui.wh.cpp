// ==WindhawkMod==
// @id              soundid-reference-no-gui
// @name            SoundID Reference - No GUI
// @description     Prevents SoundID Reference GUI from opening automatically. Win+Shift+I opens it manually.
// @version         2.3
// @author          invader131
// @include         SoundID Reference.exe
// @compilerOptions -luser32
// ==/WindhawkMod==

#include <windows.h>
#include <atomic>

namespace {

using ShowWindow_t = BOOL(WINAPI*)(HWND, int);
using ShowWindowAsync_t = BOOL(WINAPI*)(HWND, int);
using SetWindowPos_t = BOOL(WINAPI*)(HWND, HWND, int, int, int, int, UINT);

ShowWindow_t OriginalShowWindow = nullptr;
ShowWindowAsync_t OriginalShowWindowAsync = nullptr;
SetWindowPos_t OriginalSetWindowPos = nullptr;

DWORD g_processId = 0;

// The hooks use atomics because they can run on different UI threads.
std::atomic<bool> g_allowGui{false};
std::atomic<bool> g_discoveryEnabled{true};
std::atomic<HWND> g_soundIdWindow{nullptr};

HANDLE g_stopEvent = nullptr;
HANDLE g_workerThread = nullptr;

constexpr int kHotkeyId = 0x5349;
constexpr UINT kHotkeyModifiers = MOD_WIN | MOD_SHIFT | MOD_NOREPEAT;
constexpr UINT kHotkeyVirtualKey = 'I';
constexpr UINT kWindowTextTimeoutMs = 100;

// ============================================================
// Small, allocation-free string helpers
// ============================================================

wchar_t ToLowerAscii(wchar_t ch) {
    if (ch >= L'A' && ch <= L'Z') {
        return ch + (L'a' - L'A');
    }

    return ch;
}

bool ContainsIgnoreCase(const wchar_t* text, const wchar_t* value) {
    if (!text || !*text || !value || !*value) {
        return false;
    }

    for (const wchar_t* start = text; *start; ++start) {
        const wchar_t* left = start;
        const wchar_t* right = value;

        while (*left && *right &&
               ToLowerAscii(*left) == ToLowerAscii(*right)) {
            ++left;
            ++right;
        }

        if (!*right) {
            return true;
        }
    }

    return false;
}

bool EqualsIgnoreCase(const wchar_t* left, const wchar_t* right) {
    if (!left || !right) {
        return false;
    }

    while (*left && *right) {
        if (ToLowerAscii(*left) != ToLowerAscii(*right)) {
            return false;
        }

        ++left;
        ++right;
    }

    return *left == L'\0' && *right == L'\0';
}

// GetWindowTextW can wait for a window procedure in the same process.
// A timeout keeps startup discovery and the one-time hook fallback bounded.
bool GetWindowTextBounded(HWND hwnd, wchar_t* buffer, int bufferChars) {
    if (!buffer || bufferChars <= 0) {
        return false;
    }

    buffer[0] = L'\0';

    DWORD_PTR copiedChars = 0;
    const LRESULT result = SendMessageTimeoutW(
        hwnd,
        WM_GETTEXT,
        static_cast<WPARAM>(bufferChars),
        reinterpret_cast<LPARAM>(buffer),
        SMTO_ABORTIFHUNG | SMTO_ERRORONEXIT,
        kWindowTextTimeoutMs,
        &copiedChars);

    if (!result) {
        buffer[0] = L'\0';
        return false;
    }

    buffer[bufferChars - 1] = L'\0';
    return true;
}

// ============================================================
// Window identification and caching
// ============================================================

// Returns 2 for a strong SoundID match, 1 for the legacy exact "Reference"
// title fallback, and 0 for an unrelated window. The fallback is exact rather
// than a broad substring match, so titles such as "Other Reference Tool" do
// not get treated as the SoundID GUI.
int GetSoundIDWindowMatchScore(HWND hwnd) {
    if (!hwnd || !IsWindow(hwnd)) {
        return 0;
    }

    DWORD processId = 0;
    GetWindowThreadProcessId(hwnd, &processId);
    if (processId != g_processId) {
        return 0;
    }

    const LONG_PTR style = GetWindowLongPtrW(hwnd, GWL_STYLE);
    if (style & WS_CHILD) {
        return 0;
    }

    wchar_t title[512] = {};
    wchar_t className[256] = {};

    GetWindowTextBounded(hwnd, title, ARRAYSIZE(title));
    GetClassNameW(hwnd, className, ARRAYSIZE(className));

    if (ContainsIgnoreCase(title, L"SoundID") ||
        ContainsIgnoreCase(className, L"SoundID")) {
        return 2;
    }

    if (EqualsIgnoreCase(title, L"Reference")) {
        return 1;
    }

    return 0;
}

struct FindWindowData {
    HWND hwnd = nullptr;
    int bestScore = 0;
};

BOOL CALLBACK EnumWindowsProc(HWND hwnd, LPARAM lParam) {
    auto* data = reinterpret_cast<FindWindowData*>(lParam);
    if (!data) {
        return TRUE;
    }

    const int score = GetSoundIDWindowMatchScore(hwnd);
    if (score > data->bestScore) {
        data->hwnd = hwnd;
        data->bestScore = score;
    }

    // Stop immediately after finding a strong match.
    return data->bestScore < 2;
}

// Enumeration is used only once during initialization. Runtime tracking is
// handled by the cached HWND and the event-driven lifecycle notifications.
HWND FindSoundIDWindow() {
    FindWindowData data;
    EnumWindows(EnumWindowsProc, reinterpret_cast<LPARAM>(&data));

    if (data.hwnd) {
        g_soundIdWindow.store(data.hwnd, std::memory_order_release);
        g_discoveryEnabled.store(false, std::memory_order_release);
    }

    return data.hwnd;
}

HWND GetSoundIDWindow() {
    HWND hwnd = g_soundIdWindow.load(std::memory_order_acquire);

    if (hwnd && IsWindow(hwnd)) {
        return hwnd;
    }

    if (hwnd) {
        HWND expected = hwnd;
        if (g_soundIdWindow.compare_exchange_strong(
                expected,
                nullptr,
                std::memory_order_acq_rel)) {
            g_allowGui.store(false, std::memory_order_release);
            g_discoveryEnabled.store(true, std::memory_order_release);
        } else {
            // A WinEvent callback may have cached a replacement concurrently.
            HWND replacement = g_soundIdWindow.load(std::memory_order_acquire);
            if (replacement && IsWindow(replacement)) {
                return replacement;
            }
        }
    }

    // Do not enumerate windows on the hotkey worker. A replacement window is
    // discovered by the API-hook fast path after the destroy notification.
    return nullptr;
}

bool TryCacheSoundIDWindow(HWND hwnd) {
    if (!g_discoveryEnabled.load(std::memory_order_acquire) ||
        GetSoundIDWindowMatchScore(hwnd) == 0) {
        return false;
    }

    HWND expected = nullptr;
    if (g_soundIdWindow.compare_exchange_strong(
            expected,
            hwnd,
            std::memory_order_acq_rel) || expected == hwnd) {
        g_discoveryEnabled.store(false, std::memory_order_release);
        return true;
    }

    return false;
}

// Fast path: after the main window is identified, the API hooks only do an
// atomic HWND comparison. The title/class query is needed only until the
// first match is cached; create/name-change events normally cache it earlier.
bool IsTrackedSoundIDWindow(HWND hwnd) {
    HWND tracked = g_soundIdWindow.load(std::memory_order_acquire);
    if (tracked) {
        return hwnd == tracked;
    }

    return TryCacheSoundIDWindow(hwnd);
}

// ============================================================
// Manual GUI opening
// ============================================================

void ShowSoundIDGui() {
    HWND hwnd = GetSoundIDWindow();
    if (!hwnd) {
        Wh_Log(L"SoundID GUI window wasn't found");
        return;
    }

    g_allowGui.store(true, std::memory_order_release);

    // Use asynchronous window operations so a hung or busy UI thread cannot
    // keep the hotkey worker from responding to the stop event during unload.
    if (OriginalShowWindowAsync) {
        OriginalShowWindowAsync(hwnd, IsIconic(hwnd) ? SW_RESTORE : SW_SHOW);
    } else {
        ShowWindowAsync(hwnd, IsIconic(hwnd) ? SW_RESTORE : SW_SHOW);
    }

    if (OriginalSetWindowPos) {
        OriginalSetWindowPos(
            hwnd,
            HWND_TOP,
            0,
            0,
            0,
            0,
            SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_ASYNCWINDOWPOS);
    }

    SetForegroundWindow(hwnd);
}

// ============================================================
// Event-driven hide/destroy tracking
// ============================================================

void CALLBACK WinEventProc(
    HWINEVENTHOOK,
    DWORD event,
    HWND hwnd,
    LONG idObject,
    LONG idChild,
    DWORD,
    DWORD) {

    if (!hwnd || idObject != OBJID_WINDOW || idChild != CHILDID_SELF) {
        return;
    }

    if (event == EVENT_OBJECT_CREATE || event == EVENT_OBJECT_NAMECHANGE) {
        // Cache a new GUI window from infrequent lifecycle events. This avoids
        // repeated title/class queries in the ShowWindow hooks.
        TryCacheSoundIDWindow(hwnd);
        return;
    }

    if (event == EVENT_OBJECT_HIDE) {
        // Minimized windows can emit accessibility visibility events while
        // still being WS_VISIBLE. Do not revoke manual permission in that case.
        if (g_soundIdWindow.load(std::memory_order_acquire) == hwnd &&
            !IsWindowVisible(hwnd)) {
            g_allowGui.store(false, std::memory_order_release);
        }
        return;
    }

    if (event == EVENT_OBJECT_DESTROY) {
        HWND expected = hwnd;
        if (g_soundIdWindow.compare_exchange_strong(
                expected,
                nullptr,
                std::memory_order_acq_rel)) {
            g_allowGui.store(false, std::memory_order_release);
            g_discoveryEnabled.store(true, std::memory_order_release);
        }
    }
}

// ============================================================
// Hotkey and WinEvent worker
// ============================================================

DWORD WINAPI WorkerThread(LPVOID) {
    // Create the message queue before registering the hotkey or WinEvent hooks.
    MSG message = {};
    PeekMessageW(&message, nullptr, WM_USER, WM_USER, PM_NOREMOVE);

    const BOOL hotkeyRegistered = RegisterHotKey(
        nullptr,
        kHotkeyId,
        kHotkeyModifiers,
        kHotkeyVirtualKey);

    if (!hotkeyRegistered) {
        Wh_Log(
            L"RegisterHotKey failed for Win+Shift+I (error %lu)",
            GetLastError());
    }

    // The hooks are process-filtered and event-driven. Creation/name-change
    // events identify a new GUI HWND; hide/destroy events maintain its state.
    // The worker's message loop receives notifications and owns cleanup.
    HWINEVENTHOOK createHook = SetWinEventHook(
        EVENT_OBJECT_CREATE,
        EVENT_OBJECT_CREATE,
        nullptr,
        WinEventProc,
        g_processId,
        0,
        WINEVENT_OUTOFCONTEXT);

    HWINEVENTHOOK nameChangeHook = SetWinEventHook(
        EVENT_OBJECT_NAMECHANGE,
        EVENT_OBJECT_NAMECHANGE,
        nullptr,
        WinEventProc,
        g_processId,
        0,
        WINEVENT_OUTOFCONTEXT);

    HWINEVENTHOOK hideHook = SetWinEventHook(
        EVENT_OBJECT_HIDE,
        EVENT_OBJECT_HIDE,
        nullptr,
        WinEventProc,
        g_processId,
        0,
        WINEVENT_OUTOFCONTEXT);

    HWINEVENTHOOK destroyHook = SetWinEventHook(
        EVENT_OBJECT_DESTROY,
        EVENT_OBJECT_DESTROY,
        nullptr,
        WinEventProc,
        g_processId,
        0,
        WINEVENT_OUTOFCONTEXT);

    if (!createHook) {
        Wh_Log(L"SetWinEventHook(EVENT_OBJECT_CREATE) failed: %lu", GetLastError());
    }
    if (!nameChangeHook) {
        Wh_Log(L"SetWinEventHook(EVENT_OBJECT_NAMECHANGE) failed: %lu", GetLastError());
    }
    if (!hideHook) {
        Wh_Log(L"SetWinEventHook(EVENT_OBJECT_HIDE) failed: %lu", GetLastError());
    }
    if (!destroyHook) {
        Wh_Log(L"SetWinEventHook(EVENT_OBJECT_DESTROY) failed: %lu", GetLastError());
    }

    bool shouldStop = false;

    while (!shouldStop) {
        const DWORD waitResult = MsgWaitForMultipleObjects(
            1,
            &g_stopEvent,
            FALSE,
            INFINITE,
            QS_ALLINPUT);

        if (waitResult == WAIT_OBJECT_0) {
            break;
        }

        if (waitResult == WAIT_OBJECT_0 + 1) {
            while (PeekMessageW(&message, nullptr, 0, 0, PM_REMOVE)) {
                // Do not drain an arbitrarily large message backlog after
                // unload has been requested.
                if (WaitForSingleObject(g_stopEvent, 0) == WAIT_OBJECT_0) {
                    shouldStop = true;
                    break;
                }

                if (message.message == WM_QUIT) {
                    shouldStop = true;
                    break;
                }

                if (message.message == WM_HOTKEY &&
                    message.wParam == kHotkeyId) {
                    ShowSoundIDGui();
                    continue;
                }

                TranslateMessage(&message);
                DispatchMessageW(&message);
            }

            continue;
        }

        if (waitResult == WAIT_FAILED) {
            Wh_Log(L"Worker message wait failed: %lu", GetLastError());
            break;
        }
    }

    if (hotkeyRegistered) {
        UnregisterHotKey(nullptr, kHotkeyId);
    }

    // Unhook on the same thread that installed the hooks.
    if (createHook) {
        UnhookWinEvent(createHook);
    }
    if (nameChangeHook) {
        UnhookWinEvent(nameChangeHook);
    }
    if (hideHook) {
        UnhookWinEvent(hideHook);
    }
    if (destroyHook) {
        UnhookWinEvent(destroyHook);
    }

    g_soundIdWindow.store(nullptr, std::memory_order_release);
    return 0;
}

// ============================================================
// ShowWindow hook
// ============================================================

BOOL WINAPI HookShowWindow(HWND hwnd, int nCmdShow) {
    if (IsTrackedSoundIDWindow(hwnd)) {
        if (nCmdShow == SW_HIDE) {
            g_allowGui.store(false, std::memory_order_release);
        } else if (!g_allowGui.load(std::memory_order_acquire)) {
            // Match ShowWindow's documented return semantics: report whether
            // the window was visible before this suppressed operation.
            return IsWindowVisible(hwnd);
        }
    }

    return OriginalShowWindow(hwnd, nCmdShow);
}

// ============================================================
// ShowWindowAsync hook
// ============================================================

BOOL WINAPI HookShowWindowAsync(HWND hwnd, int nCmdShow) {
    if (IsTrackedSoundIDWindow(hwnd)) {
        if (nCmdShow == SW_HIDE) {
            g_allowGui.store(false, std::memory_order_release);
        } else if (!g_allowGui.load(std::memory_order_acquire)) {
            // ShowWindowAsync returns whether the request was queued. Report
            // success while intentionally suppressing the automatic request.
            return TRUE;
        }
    }

    return OriginalShowWindowAsync(hwnd, nCmdShow);
}

// ============================================================
// SetWindowPos hook
// ============================================================

BOOL WINAPI HookSetWindowPos(
    HWND hwnd,
    HWND hWndInsertAfter,
    int X,
    int Y,
    int cx,
    int cy,
    UINT uFlags) {

    if (IsTrackedSoundIDWindow(hwnd)) {
        if (uFlags & SWP_HIDEWINDOW) {
            g_allowGui.store(false, std::memory_order_release);
        } else if (!g_allowGui.load(std::memory_order_acquire) &&
                   (uFlags & SWP_SHOWWINDOW)) {
            // Suppress automatic showing without changing requested geometry.
            uFlags &= ~SWP_SHOWWINDOW;
            uFlags |= SWP_NOACTIVATE;
        }
    }

    return OriginalSetWindowPos(
        hwnd,
        hWndInsertAfter,
        X,
        Y,
        cx,
        cy,
        uFlags);
}

} // namespace

// ============================================================
// Windhawk lifecycle
// ============================================================

BOOL Wh_ModInit() {
    g_processId = GetCurrentProcessId();
    g_allowGui.store(false, std::memory_order_release);
    g_discoveryEnabled.store(true, std::memory_order_release);
    g_soundIdWindow.store(nullptr, std::memory_order_release);

    g_stopEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!g_stopEvent) {
        Wh_Log(L"Failed to create worker stop event: %lu", GetLastError());
        return FALSE;
    }

    if (!Wh_SetFunctionHook(
            reinterpret_cast<void*>(ShowWindow),
            reinterpret_cast<void*>(HookShowWindow),
            reinterpret_cast<void**>(&OriginalShowWindow))) {
        Wh_Log(L"Failed to hook ShowWindow");
        CloseHandle(g_stopEvent);
        g_stopEvent = nullptr;
        return FALSE;
    }

    if (!Wh_SetFunctionHook(
            reinterpret_cast<void*>(ShowWindowAsync),
            reinterpret_cast<void*>(HookShowWindowAsync),
            reinterpret_cast<void**>(&OriginalShowWindowAsync))) {
        Wh_Log(L"Failed to hook ShowWindowAsync");
        CloseHandle(g_stopEvent);
        g_stopEvent = nullptr;
        return FALSE;
    }

    if (!Wh_SetFunctionHook(
            reinterpret_cast<void*>(SetWindowPos),
            reinterpret_cast<void*>(HookSetWindowPos),
            reinterpret_cast<void**>(&OriginalSetWindowPos))) {
        Wh_Log(L"Failed to hook SetWindowPos");
        CloseHandle(g_stopEvent);
        g_stopEvent = nullptr;
        return FALSE;
    }

    // Seed the cache if the GUI already exists. If it is created later, the
    // first matching ShowWindow/SetWindowPos call caches it before proceeding.
    HWND initialWindow = FindSoundIDWindow();
    if (initialWindow && IsWindowVisible(initialWindow)) {
        ShowWindowAsync(initialWindow, SW_HIDE);
    }

    g_workerThread = CreateThread(
        nullptr,
        0,
        WorkerThread,
        nullptr,
        0,
        nullptr);

    if (!g_workerThread) {
        Wh_Log(L"Failed to create worker thread: %lu", GetLastError());
        CloseHandle(g_stopEvent);
        g_stopEvent = nullptr;
        return FALSE;
    }

    return TRUE;
}

void Wh_ModUninit() {
    g_allowGui.store(false, std::memory_order_release);

    if (g_stopEvent) {
        SetEvent(g_stopEvent);
    }

    if (g_workerThread) {
        // The worker has no polling loop and performs window operations
        // asynchronously. It exits on the stop event, unregisters the hotkey,
        // removes its WinEvent hooks, and only then may the mod be unloaded.
        // Waiting for completion is intentional: unloading while the worker
        // can still execute code from this module would be unsafe.
        const DWORD waitResult = WaitForSingleObject(g_workerThread, INFINITE);
        if (waitResult != WAIT_OBJECT_0) {
            Wh_Log(L"Waiting for worker thread failed: %lu", GetLastError());
        }

        CloseHandle(g_workerThread);
        g_workerThread = nullptr;
    }

    if (g_stopEvent) {
        CloseHandle(g_stopEvent);
        g_stopEvent = nullptr;
    }

    g_soundIdWindow.store(nullptr, std::memory_order_release);
}
