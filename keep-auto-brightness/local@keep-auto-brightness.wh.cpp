
// ==WindhawkMod==
// @id              keep-auto-brightness
// @name            Keep Auto Brightness Enabled
// @description     Keeps adaptive brightness enabled on AC and battery
// @version         1.1
// @author          invader131
// @include         explorer.exe
// @compilerOptions -lpowrprof
// ==/WindhawkMod==

// ==WindhawkModSettings==
/*
- checkIntervalSeconds: 30
  $name: Check interval (seconds)
  $description: How often to verify adaptive brightness
*/
// ==/WindhawkModSettings==

#include <windows.h>
#include <powrprof.h>

// Power settings GUIDs
static const GUID kSubVideo = {
    0x7516b95f, 0xf776, 0x4464,
    {0x8c, 0x53, 0x06, 0x16, 0x7f, 0x40, 0xcc, 0x99}
};

static const GUID kAdaptiveBrightness = {
    0xfbd9aa66, 0x9553, 0x4097,
    {0xba, 0x44, 0xed, 0x6e, 0x9d, 0x65, 0xea, 0xb8}
};

// Thread synchronization
static HANDLE g_stopEvent = nullptr;
static HANDLE g_settingsEvent = nullptr;
static HANDLE g_thread = nullptr;

static volatile LONG g_intervalMs = 30000;

// ------------------------------------------------------------
// Settings
// ------------------------------------------------------------

static void LoadSettings() {
    int seconds = Wh_GetIntSetting(L"checkIntervalSeconds");

    if (seconds < 1)
        seconds = 1;
    else if (seconds > 3600)
        seconds = 3600;

    InterlockedExchange(&g_intervalMs, seconds * 1000L);

    if (g_settingsEvent)
        SetEvent(g_settingsEvent);
}

// ------------------------------------------------------------
// Adaptive brightness
// ------------------------------------------------------------

static void EnforceAutoBrightness() {
    GUID* scheme = nullptr;

    if (PowerGetActiveScheme(nullptr, &scheme) != ERROR_SUCCESS ||
        !scheme) {
        return;
    }

    bool changed = false;
    DWORD value = 0;

    // AC power
    if (PowerReadACValueIndex(
            nullptr, scheme,
            &kSubVideo, &kAdaptiveBrightness,
            &value) == ERROR_SUCCESS && value != 1) {

        if (PowerWriteACValueIndex(
                nullptr, scheme,
                &kSubVideo, &kAdaptiveBrightness,
                1) == ERROR_SUCCESS) {

            changed = true;
            Wh_Log(L"Re-enabled adaptive brightness (AC)");
        }
    }

    // Battery power
    if (PowerReadDCValueIndex(
            nullptr, scheme,
            &kSubVideo, &kAdaptiveBrightness,
            &value) == ERROR_SUCCESS && value != 1) {

        if (PowerWriteDCValueIndex(
                nullptr, scheme,
                &kSubVideo, &kAdaptiveBrightness,
                1) == ERROR_SUCCESS) {

            changed = true;
            Wh_Log(L"Re-enabled adaptive brightness (battery)");
        }
    }

    // Apply only when something changed
    if (changed) {
        PowerSetActiveScheme(nullptr, scheme);
    }

    LocalFree(scheme);
}

// ------------------------------------------------------------
// Worker thread
// ------------------------------------------------------------

static DWORD WINAPI WorkerThread(LPVOID) {
    HANDLE events[] = {
        g_stopEvent,
        g_settingsEvent
    };

    while (true) {
        EnforceAutoBrightness();

        DWORD interval = static_cast<DWORD>(
            InterlockedCompareExchange(&g_intervalMs, 0, 0)
        );

        DWORD result = WaitForMultipleObjects(
            ARRAYSIZE(events),
            events,
            FALSE,
            interval
        );

        if (result == WAIT_OBJECT_0)
            break;

        // Settings changed: immediately perform another check
        if (result == WAIT_OBJECT_0 + 1)
            continue;

        if (result != WAIT_TIMEOUT)
            break;
    }

    return 0;
}

// ------------------------------------------------------------
// Windhawk lifecycle
// ------------------------------------------------------------

BOOL Wh_ModInit() {
    LoadSettings();

    g_stopEvent = CreateEventW(
        nullptr, TRUE, FALSE, nullptr
    );

    if (!g_stopEvent)
        return FALSE;

    g_settingsEvent = CreateEventW(
        nullptr, FALSE, FALSE, nullptr
    );

    if (!g_settingsEvent) {
        CloseHandle(g_stopEvent);
        g_stopEvent = nullptr;
        return FALSE;
    }

    g_thread = CreateThread(
        nullptr, 0,
        WorkerThread,
        nullptr, 0, nullptr
    );

    if (!g_thread) {
        CloseHandle(g_settingsEvent);
        CloseHandle(g_stopEvent);

        g_settingsEvent = nullptr;
        g_stopEvent = nullptr;

        return FALSE;
    }

    return TRUE;
}

void Wh_ModSettingsChanged() {
    LoadSettings();
}

void Wh_ModUninit() {
    if (g_stopEvent)
        SetEvent(g_stopEvent);

    if (g_thread) {
        WaitForSingleObject(g_thread, INFINITE);
        CloseHandle(g_thread);
        g_thread = nullptr;
    }

    if (g_settingsEvent) {
        CloseHandle(g_settingsEvent);
        g_settingsEvent = nullptr;
    }

    if (g_stopEvent) {
        CloseHandle(g_stopEvent);
        g_stopEvent = nullptr;
    }
}
