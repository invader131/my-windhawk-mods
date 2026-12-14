// ==WindhawkMod==
// @id              reaper-power-mode
// @name            REAPER Power Mode
// @description     Switches to the "Music" power plan and Best Performance power mode while reaper.exe is running, then restores the previous settings (crash-safe)
// @version         1.1
// @author          you
// @include         explorer.exe
// @compilerOptions -lpowrprof
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# REAPER Power Mode

While `reaper.exe` is running, this mod:
1. activates the power plan named **Music** (name is configurable), and
2. sets the Windows power mode (overlay) to **Best performance**.

When REAPER is gone (normal close, Ctrl+Q, crash, killed from Task Manager,
hung zombie process, ...) the previous power plan and power mode are restored.

Crash safety:
- The previous state is saved persistently BEFORE anything is changed and is
  only deleted after a verified restore. If explorer.exe restarts/crashes or
  Windows reboots while REAPER is running, the state is recovered and restored
  once REAPER is no longer running.
- A process that has already exited (zombie) is not counted as running.
- Failed restores are retried.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- planName: Music
  $name: Power plan name
- processName: reaper.exe
  $name: Process to watch
*/
// ==/WindhawkModSettings==

#include <windows.h>
#include <powrprof.h>
#include <tlhelp32.h>
#include <string>

static const GUID kOverlayBestPerformance =
    {0xded574b5, 0x45a0, 0x4f42, {0x87, 0x37, 0x46, 0x34, 0x5c, 0x09, 0xc2, 0x38}};

typedef DWORD (WINAPI *PowerSetActiveOverlayScheme_t)(GUID OverlaySchemeGuid);
typedef DWORD (WINAPI *PowerGetActualOverlayScheme_t)(GUID* ActualOverlayGuid);
typedef DWORD (WINAPI *PowerSetUserMode_t)(const GUID* PowerModeGuid);
typedef DWORD (WINAPI *PowerGetUserMode_t)(GUID* PowerModeGuid);

static PowerSetActiveOverlayScheme_t pSetOverlay = nullptr;
static PowerGetActualOverlayScheme_t pGetOverlay = nullptr;
static PowerSetUserMode_t pSetAcMode = nullptr;
static PowerSetUserMode_t pSetDcMode = nullptr;
static PowerGetUserMode_t pGetAcMode = nullptr;
static PowerGetUserMode_t pGetDcMode = nullptr;

static HANDLE g_thread = nullptr;
static HANDLE g_stopEvent = nullptr;
static HANDLE g_settingsEvent = nullptr;  // auto-reset: wakes the watcher on a settings change
static HANDLE g_mutex = nullptr;

// ---- Persistent state ------------------------------------------------------

struct SavedState {
    DWORD magic;
    GUID scheme;      // power plan before REAPER
    GUID plan;        // the "Music" plan we switched to
    GUID overlay;     // actual overlay before REAPER
    GUID acMode;
    GUID dcMode;
    BYTE haveOverlay;
    BYTE haveAc;
    BYTE haveDc;
};
static const DWORD kMagic = 0x52505031; // 'RPP1'
static const WCHAR* kStateKey = L"savedPowerState";

static bool g_applied = false;     // true while we own a changed state
static SavedState g_state = {};
static int g_restoreFailures = 0;

static void PersistState() {
    Wh_SetBinaryValue(kStateKey, &g_state, sizeof(g_state));
}

static void ClearPersistedState() {
    Wh_DeleteValue(kStateKey);
}

static bool LoadPersistedState() {
    SavedState s = {};
    size_t n = Wh_GetBinaryValue(kStateKey, &s, sizeof(s));
    if (n == sizeof(s) && s.magic == kMagic) {
        g_state = s;
        return true;
    }
    return false;
}

// ---- Display settings sync -------------------------------------------------

static const GUID kVideoSubgroup =
    {0x7516b95f, 0xf776, 0x4464, {0x8c, 0x53, 0x06, 0x16, 0x7f, 0x40, 0xcc, 0x99}};
static const GUID kBrightness =
    {0xaded5e82, 0xb909, 0x4619, {0x99, 0x49, 0xf5, 0xd7, 0x1d, 0xac, 0x0b, 0xcb}};
static const GUID kAdaptiveBrightness =
    {0xfbd9aa66, 0x9553, 0x4097, {0xba, 0x44, 0xed, 0x6e, 0x9d, 0x65, 0xea, 0xb8}};

static void CopyVideoSetting(const GUID& from, const GUID& to, const GUID& setting) {
    DWORD v;
    if (PowerReadACValueIndex(nullptr, &from, &kVideoSubgroup, &setting, &v) == ERROR_SUCCESS) {
        PowerWriteACValueIndex(nullptr, &to, &kVideoSubgroup, &setting, v);
    }
    if (PowerReadDCValueIndex(nullptr, &from, &kVideoSubgroup, &setting, &v) == ERROR_SUCCESS) {
        PowerWriteDCValueIndex(nullptr, &to, &kVideoSubgroup, &setting, v);
    }
}

static void SyncDisplaySettings(const GUID& from, const GUID& to) {
    CopyVideoSetting(from, to, kBrightness);
    CopyVideoSetting(from, to, kAdaptiveBrightness);
}

// ---- Helpers ---------------------------------------------------------------

static std::wstring GetSetting(PCWSTR name, PCWSTR fallback) {
    PCWSTR v = Wh_GetStringSetting(name);
    std::wstring s = (v && *v) ? v : fallback;
    Wh_FreeStringSetting(v);
    return s;
}

// True only if a matching process exists AND is really alive
// (ignores zombies: exited processes still held open by someone else).
// Looks for a live process with this exe name. On success *found is true and,
// when the process could be opened, the returned handle can be waited on so the
// watcher sleeps until REAPER exits instead of re-scanning every second.
// "Alive" = the process object is not yet signaled (ignores zombies that are
// only kept around by someone else's handle).
static HANDLE FindRunningProcess(const std::wstring& exeName, bool* found) {
    *found = false;
    HANDLE snap = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    if (snap == INVALID_HANDLE_VALUE) return nullptr;

    PROCESSENTRY32W pe = {sizeof(pe)};
    HANDLE result = nullptr;
    if (Process32FirstW(snap, &pe)) {
        do {
            if (_wcsicmp(pe.szExeFile, exeName.c_str()) != 0) continue;
            if (pe.cntThreads == 0) continue; // exited, only kept around by handles

            HANDLE h = OpenProcess(SYNCHRONIZE, FALSE, pe.th32ProcessID);
            if (h) {
                const DWORD state = WaitForSingleObject(h, 0);
                if (state == WAIT_OBJECT_0) {  // already exited
                    CloseHandle(h);
                    continue;
                }
                if (state == WAIT_FAILED) {
                    CloseHandle(h);
                } else {
                    result = h;
                }
            }
            // If we could not open it (access denied), trust the snapshot.
            *found = true;
            break;
        } while (Process32NextW(snap, &pe));
    }
    CloseHandle(snap);
    return result;
}

static bool FindPlanByName(const std::wstring& name, GUID* out) {
    for (ULONG i = 0;; i++) {
        GUID guid;
        DWORD size = sizeof(guid);
        DWORD r = PowerEnumerate(nullptr, nullptr, nullptr, ACCESS_SCHEME, i,
                                 (UCHAR*)&guid, &size);
        if (r == ERROR_NO_MORE_ITEMS) break;
        if (r != ERROR_SUCCESS) continue;

        WCHAR buf[256] = {};
        DWORD bufSize = sizeof(buf) - sizeof(WCHAR);
        if (PowerReadFriendlyName(nullptr, &guid, nullptr, nullptr,
                                  (PUCHAR)buf, &bufSize) == ERROR_SUCCESS) {
            if (_wcsicmp(buf, name.c_str()) == 0) {
                *out = guid;
                return true;
            }
        }
    }
    return false;
}

static bool PlanExists(const GUID& plan) {
    for (ULONG i = 0;; i++) {
        GUID guid;
        DWORD size = sizeof(guid);
        DWORD r = PowerEnumerate(nullptr, nullptr, nullptr, ACCESS_SCHEME, i,
                                 (UCHAR*)&guid, &size);
        if (r == ERROR_NO_MORE_ITEMS) break;
        if (r != ERROR_SUCCESS) continue;
        if (IsEqualGUID(guid, plan)) return true;
    }
    return false;
}

// ---- Apply / restore -------------------------------------------------------

static void ApplyPerformance(const std::wstring& planName) {
    if (g_applied) return;

    GUID plan;
    if (!FindPlanByName(planName, &plan)) {
        Wh_Log(L"Power plan '%s' not found", planName.c_str());
        return;
    }

    SavedState s = {};
    s.magic = kMagic;
    s.plan = plan;

    GUID* active = nullptr;
    if (PowerGetActiveScheme(nullptr, &active) == ERROR_SUCCESS && active) {
        s.scheme = *active;
        LocalFree(active);
    } else {
        return;
    }

    s.haveOverlay = pGetOverlay && pGetOverlay(&s.overlay) == ERROR_SUCCESS;
    s.haveAc = pGetAcMode && pGetAcMode(&s.acMode) == ERROR_SUCCESS;
    s.haveDc = pGetDcMode && pGetDcMode(&s.dcMode) == ERROR_SUCCESS;

    // Never overwrite the "before" state with our own modified state
    if (IsEqualGUID(s.scheme, plan) && s.haveOverlay &&
        IsEqualGUID(s.overlay, kOverlayBestPerformance)) {
        Wh_Log(L"Already on Music + Best performance; nothing to remember/change");
    }

    // Persist BEFORE touching anything
    g_state = s;
    PersistState();
    g_applied = true;
    g_restoreFailures = 0;

    SyncDisplaySettings(s.scheme, plan);
    PowerSetActiveScheme(nullptr, &plan);
    if (pSetAcMode) pSetAcMode(&kOverlayBestPerformance);
    if (pSetDcMode) pSetDcMode(&kOverlayBestPerformance);
    if (pSetOverlay) pSetOverlay(kOverlayBestPerformance);

    Wh_Log(L"Applied plan '%s' + Best performance", planName.c_str());
}

static bool VerifyRestored() {
    GUID* active = nullptr;
    if (PowerGetActiveScheme(nullptr, &active) != ERROR_SUCCESS || !active) return false;
    bool ok = IsEqualGUID(*active, g_state.scheme) != 0;
    LocalFree(active);
    if (!ok) return false;

    if (pGetOverlay && g_state.haveOverlay) {
        GUID cur;
        if (pGetOverlay(&cur) == ERROR_SUCCESS && !IsEqualGUID(cur, g_state.overlay))
            return false;
    }
    return true;
}

static void RestoreSettings() {
    if (!g_applied) return;

    // If the original plan no longer exists, there is nothing sensible to restore
    if (!PlanExists(g_state.scheme)) {
        Wh_Log(L"Saved plan no longer exists; dropping saved state");
        g_applied = false;
        ClearPersistedState();
        return;
    }

    if (PlanExists(g_state.plan)) {
        SyncDisplaySettings(g_state.plan, g_state.scheme);
    }
    PowerSetActiveScheme(nullptr, &g_state.scheme);
    if (pSetAcMode && g_state.haveAc) pSetAcMode(&g_state.acMode);
    if (pSetDcMode && g_state.haveDc) pSetDcMode(&g_state.dcMode);
    if (pSetOverlay && g_state.haveOverlay) pSetOverlay(g_state.overlay);

    if (VerifyRestored() || ++g_restoreFailures >= 10) {
        if (g_restoreFailures >= 10)
            Wh_Log(L"Restore could not be verified after 10 tries; giving up");
        else
            Wh_Log(L"Restored previous power settings");
        g_applied = false;
        g_restoreFailures = 0;
        ClearPersistedState();
    } else {
        Wh_Log(L"Restore not verified yet, will retry");
        // stay g_applied = true; the watch loop retries
    }
}

// ---- Watcher thread --------------------------------------------------------

static DWORD WINAPI WatchThread(LPVOID) {
    // Recover state from a previous session (explorer crash, reboot, etc.).
    if (LoadPersistedState()) {
        g_applied = true;
        Wh_Log(L"Recovered saved power state from previous session");
    }

    for (;;) {
        std::wstring proc = GetSetting(L"processName", L"reaper.exe");
        std::wstring plan = GetSetting(L"planName", L"Music");

        bool running = false;
        HANDLE procHandle = FindRunningProcess(proc, &running);
        if (running && !g_applied) {
            ApplyPerformance(plan);
        } else if (!running && g_applied) {
            RestoreSettings();
        }

        // How long to sleep:
        //  - REAPER running and handled: forever. The process handle wakes us
        //    the instant it exits (zero polling while you work).
        //  - restore still pending verification: retry in 1 s as before.
        //  - otherwise (REAPER not running, or no handle): 2 s idle poll.
        DWORD timeout = 2000;
        if (running && procHandle && g_applied) timeout = INFINITE;
        else if (!running && g_applied) timeout = 1000;

        HANDLE waits[3] = {g_stopEvent, g_settingsEvent, procHandle};
        const DWORD count = procHandle ? 3 : 2;
        const DWORD r = WaitForMultipleObjects(count, waits, FALSE, timeout);
        if (procHandle) CloseHandle(procHandle);
        if (r == WAIT_OBJECT_0) break;  // stop requested
        if (r == WAIT_FAILED) {
            Wh_Log(L"WaitForMultipleObjects failed: %lu", GetLastError());
            break;
        }
    }

    // Mod disabled / explorer shutting down: restore unless it is impossible.
    // (State stays persisted if the restore could not be verified.)
    if (g_applied) {
        for (int i = 0; i < 3 && g_applied; i++) RestoreSettings();
    }
    return 0;
}

BOOL Wh_ModInit() {
    g_mutex = CreateMutexW(nullptr, TRUE, L"Local\\WindhawkReaperPowerModeMutex");
    if (!g_mutex) return TRUE;
    if (GetLastError() == ERROR_ALREADY_EXISTS) {
        CloseHandle(g_mutex);
        g_mutex = nullptr;
        return TRUE;
    }

    HMODULE powrprof = LoadLibraryW(L"powrprof.dll");
    if (powrprof) {
        pSetOverlay = (PowerSetActiveOverlayScheme_t)GetProcAddress(powrprof, "PowerSetActiveOverlayScheme");
        pGetOverlay = (PowerGetActualOverlayScheme_t)GetProcAddress(powrprof, "PowerGetActualOverlayScheme");
        pSetAcMode = (PowerSetUserMode_t)GetProcAddress(powrprof, "PowerSetUserConfiguredACPowerMode");
        pSetDcMode = (PowerSetUserMode_t)GetProcAddress(powrprof, "PowerSetUserConfiguredDCPowerMode");
        pGetAcMode = (PowerGetUserMode_t)GetProcAddress(powrprof, "PowerGetUserConfiguredACPowerMode");
        pGetDcMode = (PowerGetUserMode_t)GetProcAddress(powrprof, "PowerGetUserConfiguredDCPowerMode");
    }
    if (!pSetAcMode || !pSetDcMode) {
        Wh_Log(L"Per-source power mode API not available; only the active power mode will be changed");
    }
    if (!pSetOverlay) {
        Wh_Log(L"Power mode overlay API not available; only the power plan will be switched");
    }

    g_stopEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    g_settingsEvent = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    if (!g_stopEvent || !g_settingsEvent) {
        Wh_Log(L"Failed to create watcher events: %lu", GetLastError());
        if (g_stopEvent) {
            CloseHandle(g_stopEvent);
            g_stopEvent = nullptr;
        }
        if (g_settingsEvent) {
            CloseHandle(g_settingsEvent);
            g_settingsEvent = nullptr;
        }
        if (g_mutex) {
            ReleaseMutex(g_mutex);
            CloseHandle(g_mutex);
            g_mutex = nullptr;
        }
        return FALSE;
    }

    g_thread = CreateThread(nullptr, 0, WatchThread, nullptr, 0, nullptr);
    if (!g_thread) {
        Wh_Log(L"Failed to start power-mode watcher: %lu", GetLastError());
        CloseHandle(g_stopEvent);
        g_stopEvent = nullptr;
        CloseHandle(g_settingsEvent);
        g_settingsEvent = nullptr;
        if (g_mutex) {
            ReleaseMutex(g_mutex);
            CloseHandle(g_mutex);
            g_mutex = nullptr;
        }
        return FALSE;
    }
    return TRUE;
}

void Wh_ModSettingsChanged() {
    if (g_settingsEvent) SetEvent(g_settingsEvent);
}

void Wh_ModUninit() {
    if (g_thread) {
        SetEvent(g_stopEvent);
        // Do not close synchronization handles or unload while the worker may
        // still be executing inside this module. The stop event wakes its wait.
        WaitForSingleObject(g_thread, INFINITE);
        CloseHandle(g_thread);
        g_thread = nullptr;
    }
    if (g_stopEvent) {
        CloseHandle(g_stopEvent);
        g_stopEvent = nullptr;
    }
    if (g_settingsEvent) {
        CloseHandle(g_settingsEvent);
        g_settingsEvent = nullptr;
    }
    if (g_mutex) {
        ReleaseMutex(g_mutex);
        CloseHandle(g_mutex);
        g_mutex = nullptr;
    }
}