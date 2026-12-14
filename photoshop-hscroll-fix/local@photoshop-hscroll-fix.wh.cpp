// ==WindhawkMod==
// @id              photoshop-hscroll-fix
// @name            Photoshop Horizontal Scroll Fix
// @description     Reverses the horizontal scroll direction (WM_MOUSEHWHEEL) in Photoshop
// @version         1.0.0
// @author          you
// @include         photoshop.exe
// @compilerOptions -luser32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Photoshop Horizontal Scroll Fix
Inverts the direction of horizontal mouse wheel / touchpad scrolling in
Photoshop, which is reversed on some systems.

Only `photoshop.exe` is targeted. Disable the mod to restore the original behavior.
*/
// ==/WindhawkModReadme==

#include <windows.h>

static void FlipHWheel(LPMSG msg) {
    if (msg && msg->message == WM_MOUSEHWHEEL) {
        short delta = (short)HIWORD(msg->wParam);
        if (delta != SHRT_MIN) {
            delta = (short)-delta;
        }
        // Keep the key-state flags in the low word, replace the delta in the high word.
        msg->wParam = (WPARAM)((msg->wParam & ~((WPARAM)0xFFFF0000)) |
                               ((WPARAM)(WORD)delta << 16));
    }
}

using GetMessageW_t = decltype(&GetMessageW);
GetMessageW_t GetMessageW_Original;
BOOL WINAPI GetMessageW_Hook(LPMSG lpMsg, HWND hWnd, UINT wMin, UINT wMax) {
    BOOL ret = GetMessageW_Original(lpMsg, hWnd, wMin, wMax);
    if (ret > 0) {
        FlipHWheel(lpMsg);
    }
    return ret;
}

using PeekMessageW_t = decltype(&PeekMessageW);
PeekMessageW_t PeekMessageW_Original;
BOOL WINAPI PeekMessageW_Hook(LPMSG lpMsg, HWND hWnd, UINT wMin, UINT wMax, UINT wRemove) {
    BOOL ret = PeekMessageW_Original(lpMsg, hWnd, wMin, wMax, wRemove);
    // Only flip messages actually being removed from the queue, so they're never flipped twice.
    if (ret && (wRemove & PM_REMOVE)) {
        FlipHWheel(lpMsg);
    }
    return ret;
}

BOOL Wh_ModInit() {
    Wh_Log(L"Photoshop horizontal scroll fix: init");
    Wh_SetFunctionHook((void*)GetMessageW, (void*)GetMessageW_Hook,
                       (void**)&GetMessageW_Original);
    Wh_SetFunctionHook((void*)PeekMessageW, (void*)PeekMessageW_Hook,
                       (void**)&PeekMessageW_Original);
    return TRUE;
}

void Wh_ModUninit() {
    Wh_Log(L"Photoshop horizontal scroll fix: uninit");
}