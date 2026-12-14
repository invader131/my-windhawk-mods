// ==WindhawkMod==
// @id              macos-style-alt-tab
// @name            macOS-style Alt+Tab
// @description     Replaces the Windows Alt+Tab switcher with a macOS-like icon row (app name under the selected icon) and a configurable pre-delay (default 150 ms)
// @version         1.0.0
// @author          you
// @include         windhawk-mod-uiaccess.exe
// @include         windhawk.exe
// @compilerOptions -ldwmapi -lgdi32 -luser32 -lshcore -lversion
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# macOS-style Alt+Tab

Replaces the built-in Alt+Tab with a macOS-like switcher: a single translucent,
rounded bar of large app icons, a highlight box on the selected icon and the
application name underneath it.

## Controls
* **Alt+Tab / Alt+Shift+Tab** - next / previous app (hold Alt, keep pressing Tab)
* **Left / Right / Up / Down** - move the selection while Alt is held
* **Esc** - cancel
* **Q** - close the selected app (optional, see settings)
* **Mouse** - hover to select, click to switch
* Release **Alt** to switch.

## Pre-delay
The bar only appears after the pre-delay (default **150 ms**). If you release Alt
before that, the switch happens instantly without any UI - just like a quick
Cmd+Tab flick on macOS. Set it to 0 to show the bar immediately.

## Notes
* Ctrl+Alt+Tab is left alone, so Windows' own persistent switcher still works.
* The switcher runs in a UIAccess host process, so it also sees and switches
  windows that are running as administrator.
* "One entry per application" groups windows by executable, UWP/Store apps are
  always listed per window.
* Only one host process runs the switcher (the first one that loads the mod).
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- preDelay: 150
  $name: Pre-delay (ms)
  $description: Time to wait after Alt+Tab before the switcher appears. If Alt is released earlier the switch happens instantly with no UI. 0 = show immediately.
- iconSize: 96
  $name: Icon size
  $description: Icon size in pixels at 100% display scaling (32-256).
- groupByApp: true
  $name: One entry per application
  $description: Show one icon per application instead of one per window.
- opacity: 80
  $name: Background opacity (%)
  $description: Opacity of the dark bar behind the icons (0-100).
- quitKey: true
  $name: Q closes the selected app
  $description: Press Q while the switcher is open to send WM_CLOSE to the selected app's windows.
*/
// ==/WindhawkModSettings==

#ifndef NOMINMAX
#define NOMINMAX
#endif

#include <windows.h>
#include <dwmapi.h>
#include <windhawk_tool_mod.h>
#include <shellscalingapi.h>

#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstdint>
#include <cwchar>
#include <string>
#include <unordered_map>
#include <vector>

#ifndef DWMWA_CLOAKED
#define DWMWA_CLOAKED 14
#endif
#ifndef DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2
#define DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2 ((DPI_AWARENESS_CONTEXT)-4)
#endif

namespace {

// ---------------------------------------------------------------- helpers
template <class T> T Min(T a, T b) { return a < b ? a : b; }
template <class T> T Max(T a, T b) { return a > b ? a : b; }
template <class T> T Clamp(T v, T lo, T hi) { return v < lo ? lo : (v > hi ? hi : v); }

constexpr UINT_PTR TIMER_SHOW = 1;
constexpr UINT_PTR TIMER_POLL = 2;
constexpr UINT WM_APP_BEGIN = WM_APP + 1;    // wParam: 1 = reverse
constexpr UINT WM_APP_STEP = WM_APP + 2;     // wParam: 1 = reverse
constexpr UINT WM_APP_ARROW = WM_APP + 3;    // wParam: VK_*
constexpr UINT WM_APP_COMMIT = WM_APP + 4;
constexpr UINT WM_APP_CANCEL = WM_APP + 5;
constexpr UINT WM_APP_QUITAPP = WM_APP + 6;
constexpr UINT WM_APP_SHUTDOWN = WM_APP + 7;
constexpr ULONG_PTR kMarker = 0x57484154;  // marks our own injected keys
constexpr wchar_t kClassName[] = L"WindhawkMacAltTabWnd";

// ---------------------------------------------------------------- settings
std::atomic<int> g_preDelay{150};
std::atomic<int> g_iconSize{96};
std::atomic<bool> g_groupByApp{true};
std::atomic<int> g_opacity{80};
std::atomic<bool> g_quitKey{true};

void LoadSettings() {
    g_preDelay = Clamp(Wh_GetIntSetting(L"preDelay"), 0, 2000);
    g_iconSize = Clamp(Wh_GetIntSetting(L"iconSize"), 32, 256);
    g_groupByApp = Wh_GetIntSetting(L"groupByApp") != 0;
    g_opacity = Clamp(Wh_GetIntSetting(L"opacity"), 0, 100);
    g_quitKey = Wh_GetIntSetting(L"quitKey") != 0;
}

// ---------------------------------------------------------------- state
HMODULE g_module = nullptr;
HWND g_hwnd = nullptr;
HHOOK g_hook = nullptr;
HANDLE g_thread = nullptr;
HANDLE g_ready = nullptr;
HANDLE g_mutex = nullptr;

// Touched by the keyboard hook and the window procedure - both run on the
// same (our own) thread, so no locking is needed.
bool g_open = false;      // an Alt+Tab session is in progress (from the hook's view)
bool g_maskAlt = false;   // Alt-up needs a masking key so apps don't open their menu
bool g_swallowed[256] = {};

struct Entry {
    std::vector<HWND> windows;  // most recently used first
    std::wstring label;
    std::wstring path;
    bool uwp = false;
    std::vector<uint32_t> pixels;  // premultiplied BGRA, iconPx * iconPx
};

struct Session {
    bool active = false;
    bool visible = false;
    bool mouseArmed = false;
    std::vector<Entry> entries;
    int index = 0;
    int dpi = 96;
    RECT monitor{};
    POINT cursorAtShow{};
    // layout (pixels)
    int iconPx = 0, cell = 0, padX = 0, padTop = 0, labelArea = 0;
    int cols = 1, rows = 1, W = 0, H = 0, fontPx = 0, radius = 0;
    int winX = 0, winY = 0;
};
Session g_s;

std::unordered_map<std::wstring, std::vector<uint32_t>> g_iconCache;
std::unordered_map<std::wstring, std::wstring> g_nameCache;

// ---------------------------------------------------------------- window info
bool KeyDown(int vk) { return (GetAsyncKeyState(vk) & 0x8000) != 0; }

std::wstring GetProcessPath(HWND hwnd) {
    DWORD pid = 0;
    GetWindowThreadProcessId(hwnd, &pid);
    if (!pid) return L"";
    HANDLE h = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
    if (!h) return L"";
    wchar_t buf[MAX_PATH * 2];
    DWORD len = ARRAYSIZE(buf);
    std::wstring r;
    if (QueryFullProcessImageNameW(h, 0, buf, &len)) r.assign(buf, len);
    CloseHandle(h);
    return r;
}

std::wstring GetWindowTitle(HWND hwnd) {
    int len = GetWindowTextLengthW(hwnd);
    if (len <= 0) return L"";
    std::wstring s(len + 1, L'\0');
    int got = GetWindowTextW(hwnd, &s[0], len + 1);
    s.resize(got > 0 ? got : 0);
    return s;
}

std::wstring GetAppName(const std::wstring& path) {
    auto it = g_nameCache.find(path);
    if (it != g_nameCache.end()) return it->second;

    std::wstring name;
    DWORD dummy = 0;
    DWORD sz = GetFileVersionInfoSizeW(path.c_str(), &dummy);
    if (sz) {
        std::vector<BYTE> data(sz);
        if (GetFileVersionInfoW(path.c_str(), 0, sz, data.data())) {
            struct LangCp { WORD lang, cp; } *tr = nullptr;
            UINT len = 0;
            if (VerQueryValueW(data.data(), L"\\VarFileInfo\\Translation", (LPVOID*)&tr, &len) &&
                tr && len >= sizeof(LangCp)) {
                const wchar_t* fields[] = {L"FileDescription", L"ProductName"};
                for (const wchar_t* f : fields) {
                    wchar_t q[160];
                    wsprintfW(q, L"\\StringFileInfo\\%04x%04x\\%s", tr[0].lang, tr[0].cp, f);
                    wchar_t* val = nullptr;
                    UINT vl = 0;
                    if (VerQueryValueW(data.data(), q, (LPVOID*)&val, &vl) && val && vl > 1 && val[0]) {
                        name = val;
                        break;
                    }
                }
            }
        }
    }
    if (name.empty()) {
        size_t slash = path.find_last_of(L"\\/");
        name = slash == std::wstring::npos ? path : path.substr(slash + 1);
        size_t dot = name.find_last_of(L'.');
        if (dot != std::wstring::npos) name.resize(dot);
    }
    g_nameCache[path] = name;
    return name;
}

bool IsSwitchable(HWND hwnd) {
    if (hwnd == g_hwnd || !IsWindowVisible(hwnd)) return false;
    LONG_PTR ex = GetWindowLongPtrW(hwnd, GWL_EXSTYLE);
    if (ex & WS_EX_NOACTIVATE) return false;
    if ((ex & WS_EX_TOOLWINDOW) && !(ex & WS_EX_APPWINDOW)) return false;
    if (GetWindow(hwnd, GW_OWNER) && !(ex & WS_EX_APPWINDOW)) return false;
    BOOL cloaked = FALSE;
    if (SUCCEEDED(DwmGetWindowAttribute(hwnd, DWMWA_CLOAKED, &cloaked, sizeof(cloaked))) && cloaked)
        return false;
    if (GetWindowTextLengthW(hwnd) == 0) return false;
    wchar_t cls[64] = {};
    GetClassNameW(hwnd, cls, ARRAYSIZE(cls));
    static const wchar_t* skip[] = {L"Progman", L"WorkerW", L"Shell_TrayWnd", L"Shell_SecondaryTrayWnd",
                                    L"Windows.UI.Core.CoreWindow"};
    for (const wchar_t* c : skip)
        if (wcscmp(cls, c) == 0) return false;
    return true;
}

BOOL CALLBACK EnumProc(HWND hwnd, LPARAM lp) {
    if (IsSwitchable(hwnd)) ((std::vector<HWND>*)lp)->push_back(hwnd);
    return TRUE;
}

// Returns true if the first entry is the current foreground window.
bool BuildEntries(std::vector<Entry>& out) {
    out.clear();
    std::vector<HWND> wins;
    EnumWindows(EnumProc, (LPARAM)&wins);

    bool fgFirst = false;
    HWND fg = GetForegroundWindow();
    if (fg) {
        HWND root = GetAncestor(fg, GA_ROOT);
        auto it = std::find(wins.begin(), wins.end(), root);
        if (it != wins.end()) {
            if (it != wins.begin()) std::rotate(wins.begin(), it, it + 1);
            fgFirst = true;
        }
    }

    const bool group = g_groupByApp;
    std::unordered_map<std::wstring, size_t> byKey;
    for (HWND w : wins) {
        std::wstring path = GetProcessPath(w);
        wchar_t cls[64] = {};
        GetClassNameW(w, cls, ARRAYSIZE(cls));
        bool uwp = wcscmp(cls, L"ApplicationFrameWindow") == 0;
        bool grouped = group && !uwp && !path.empty();

        if (grouped) {
            std::wstring key = path;
            for (auto& ch : key) ch = (wchar_t)towlower(ch);
            auto it = byKey.find(key);
            if (it != byKey.end()) {
                out[it->second].windows.push_back(w);
                continue;
            }
            byKey[key] = out.size();
        }
        Entry e;
        e.windows.push_back(w);
        e.path = path;
        e.uwp = uwp;
        e.label = grouped ? GetAppName(path) : GetWindowTitle(w);
        out.push_back(std::move(e));
    }
    return fgFirst;
}

// ---------------------------------------------------------------- icons
HICON GetWindowIcon(HWND hwnd) {
    DWORD_PTR r = 0;
    HICON icon = nullptr;
    if (SendMessageTimeoutW(hwnd, WM_GETICON, ICON_BIG, 0, SMTO_ABORTIFHUNG | SMTO_BLOCK, 50, &r) && r)
        icon = (HICON)r;
    if (!icon && SendMessageTimeoutW(hwnd, WM_GETICON, ICON_SMALL2, 0, SMTO_ABORTIFHUNG | SMTO_BLOCK, 50, &r) && r)
        icon = (HICON)r;
    if (!icon) icon = (HICON)GetClassLongPtrW(hwnd, GCLP_HICON);
    if (!icon) icon = (HICON)GetClassLongPtrW(hwnd, GCLP_HICONSM);
    return icon;
}

// Renders an icon into premultiplied BGRA by drawing it on black and on white
// and recovering the alpha from the difference (works for any icon format).
std::vector<uint32_t> RenderIcon(HICON icon, int px) {
    std::vector<uint32_t> out((size_t)px * px, 0);
    HDC screen = GetDC(nullptr);
    HDC mem = CreateCompatibleDC(screen);

    BITMAPINFO bi = {};
    bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bi.bmiHeader.biWidth = px;
    bi.bmiHeader.biHeight = -px;
    bi.bmiHeader.biPlanes = 1;
    bi.bmiHeader.biBitCount = 32;
    bi.bmiHeader.biCompression = BI_RGB;

    void* bitsBlack = nullptr;
    void* bitsWhite = nullptr;
    HBITMAP dBlack = CreateDIBSection(screen, &bi, DIB_RGB_COLORS, &bitsBlack, nullptr, 0);
    HBITMAP dWhite = CreateDIBSection(screen, &bi, DIB_RGB_COLORS, &bitsWhite, nullptr, 0);

    if (dBlack && dWhite && bitsBlack && bitsWhite) {
        auto draw = [&](HBITMAP d, void* bits, uint32_t fill) {
            HGDIOBJ old = SelectObject(mem, d);
            std::fill_n((uint32_t*)bits, (size_t)px * px, fill);
            DrawIconEx(mem, 0, 0, icon, px, px, 0, nullptr, DI_NORMAL);
            GdiFlush();
            SelectObject(mem, old);
        };
        draw(dBlack, bitsBlack, 0xFF000000);
        draw(dWhite, bitsWhite, 0xFFFFFFFF);

        const uint32_t* kp = (const uint32_t*)bitsBlack;
        const uint32_t* wp = (const uint32_t*)bitsWhite;
        for (size_t i = 0; i < out.size(); ++i) {
            int kr = (kp[i] >> 16) & 255, kg = (kp[i] >> 8) & 255, kb = kp[i] & 255;
            int wr = (wp[i] >> 16) & 255, wg = (wp[i] >> 8) & 255, wb = wp[i] & 255;
            int diff = ((wr - kr) + (wg - kg) + (wb - kb)) / 3;
            int a = Clamp(255 - diff, 0, 255);
            kr = Min(kr, a);
            kg = Min(kg, a);
            kb = Min(kb, a);
            out[i] = ((uint32_t)a << 24) | ((uint32_t)kr << 16) | ((uint32_t)kg << 8) | (uint32_t)kb;
        }
    }
    if (dBlack) DeleteObject(dBlack);
    if (dWhite) DeleteObject(dWhite);
    DeleteDC(mem);
    ReleaseDC(nullptr, screen);
    return out;
}

void LoadEntryIcon(Entry& e, int px) {
    if (!e.uwp && !e.path.empty()) {
        std::wstring key = e.path + L"|" + std::to_wstring(px);
        auto it = g_iconCache.find(key);
        if (it != g_iconCache.end()) {
            e.pixels = it->second;
            return;
        }
        HICON icon = nullptr;
        UINT n = PrivateExtractIconsW(e.path.c_str(), 0, px, px, &icon, nullptr, 1, LR_DEFAULTCOLOR);
        if (n != 0 && n != 0xFFFFFFFF && icon) {
            e.pixels = RenderIcon(icon, px);
            DestroyIcon(icon);
            if (g_iconCache.size() > 256) g_iconCache.clear();
            g_iconCache[key] = e.pixels;
            return;
        }
    }
    HICON icon = GetWindowIcon(e.windows[0]);
    if (!icon) icon = LoadIconW(nullptr, IDI_APPLICATION);
    e.pixels = RenderIcon(icon, px);
}

// ---------------------------------------------------------------- drawing
// Anti-aliased rounded rectangle (filled, or a ring of thickness `ring`),
// alpha-blended into a premultiplied BGRA buffer.
void FillRRect(uint32_t* px, int W, int H, float x, float y, float w, float h, float r,
               int cr, int cg, int cb, float alpha, float ring) {
    int x0 = Max(0, (int)floorf(x) - 1), x1 = Min(W, (int)ceilf(x + w) + 1);
    int y0 = Max(0, (int)floorf(y) - 1), y1 = Min(H, (int)ceilf(y + h) + 1);
    float cx = x + w * 0.5f, cy = y + h * 0.5f;
    float hx = w * 0.5f - r, hy = h * 0.5f - r;
    for (int yy = y0; yy < y1; ++yy) {
        for (int xx = x0; xx < x1; ++xx) {
            float qx = fabsf(xx + 0.5f - cx) - hx;
            float qy = fabsf(yy + 0.5f - cy) - hy;
            float ox = Max(qx, 0.f), oy = Max(qy, 0.f);
            float sd = sqrtf(ox * ox + oy * oy) + Min(Max(qx, qy), 0.f) - r;
            float cov = Clamp(0.5f - sd, 0.f, 1.f);
            if (ring > 0.f) cov *= Clamp(sd + ring + 0.5f, 0.f, 1.f);
            if (cov <= 0.f) continue;
            float a = alpha * cov, ia = 1.f - a;
            uint32_t d = px[(size_t)yy * W + xx];
            float oa = a * 255.f + ((d >> 24) & 255) * ia;
            float orr = cr * a + ((d >> 16) & 255) * ia;
            float og = cg * a + ((d >> 8) & 255) * ia;
            float ob = cb * a + (d & 255) * ia;
            px[(size_t)yy * W + xx] = ((uint32_t)Min(255, (int)(oa + 0.5f)) << 24) |
                                      ((uint32_t)Min(255, (int)(orr + 0.5f)) << 16) |
                                      ((uint32_t)Min(255, (int)(og + 0.5f)) << 8) |
                                      (uint32_t)Min(255, (int)(ob + 0.5f));
        }
    }
}

void BlendPremul(uint32_t* dst, int W, int H, int x, int y, int size, const std::vector<uint32_t>& src) {
    if (src.size() < (size_t)size * size) return;
    for (int yy = 0; yy < size; ++yy) {
        int dy = y + yy;
        if (dy < 0 || dy >= H) continue;
        for (int xx = 0; xx < size; ++xx) {
            int dx = x + xx;
            if (dx < 0 || dx >= W) continue;
            uint32_t s = src[(size_t)yy * size + xx];
            uint32_t sa = s >> 24;
            if (!sa) continue;
            uint32_t& d = dst[(size_t)dy * W + dx];
            uint32_t ia = 255 - sa;
            uint32_t oa = sa + (((d >> 24) & 255) * ia + 127) / 255;
            uint32_t orr = ((s >> 16) & 255) + (((d >> 16) & 255) * ia + 127) / 255;
            uint32_t og = ((s >> 8) & 255) + (((d >> 8) & 255) * ia + 127) / 255;
            uint32_t ob = (s & 255) + ((d & 255) * ia + 127) / 255;
            d = (Min(oa, 255u) << 24) | (Min(orr, 255u) << 16) | (Min(og, 255u) << 8) | Min(ob, 255u);
        }
    }
}

void DrawLabel(uint32_t* px, HDC screen) {
    const Entry& e = g_s.entries[g_s.index];
    if (e.label.empty()) return;

    LOGFONTW lf = {};
    lf.lfHeight = -g_s.fontPx;
    lf.lfWeight = FW_SEMIBOLD;
    lf.lfQuality = ANTIALIASED_QUALITY;
    lf.lfCharSet = DEFAULT_CHARSET;
    lstrcpynW(lf.lfFaceName, L"Segoe UI", LF_FACESIZE);
    HFONT font = CreateFontIndirectW(&lf);
    HDC dc = CreateCompatibleDC(screen);
    HGDIOBJ oldFont = SelectObject(dc, font);

    int maxW = Max(16, g_s.W - 2 * g_s.padX);
    RECT rc = {0, 0, maxW, 0};
    DrawTextW(dc, e.label.c_str(), -1, &rc, DT_CALCRECT | DT_SINGLELINE | DT_NOPREFIX);
    int tw = Min((int)rc.right, maxW) + 4;
    int th = (int)rc.bottom + 4;

    BITMAPINFO bi = {};
    bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bi.bmiHeader.biWidth = tw;
    bi.bmiHeader.biHeight = -th;
    bi.bmiHeader.biPlanes = 1;
    bi.bmiHeader.biBitCount = 32;
    bi.bmiHeader.biCompression = BI_RGB;
    void* bits = nullptr;
    HBITMAP dib = CreateDIBSection(screen, &bi, DIB_RGB_COLORS, &bits, nullptr, 0);
    if (dib && bits) {
        HGDIOBJ oldBmp = SelectObject(dc, dib);
        memset(bits, 0, (size_t)tw * th * 4);
        SetBkMode(dc, TRANSPARENT);
        SetTextColor(dc, RGB(255, 255, 255));
        RECT tr = {2, 2, tw - 2, th - 2};
        DrawTextW(dc, e.label.c_str(), -1, &tr,
                  DT_SINGLELINE | DT_NOPREFIX | DT_END_ELLIPSIS | DT_CENTER | DT_VCENTER);
        GdiFlush();

        int cellCx = g_s.padX + (g_s.index % g_s.cols) * g_s.cell + g_s.cell / 2;
        int lx = Clamp(cellCx - tw / 2, 4, Max(4, g_s.W - tw - 4));
        int ly = g_s.padTop + g_s.rows * g_s.cell + (g_s.labelArea - th) / 2;

        const uint32_t* tp = (const uint32_t*)bits;
        for (int yy = 0; yy < th; ++yy) {
            int dy = ly + yy;
            if (dy < 0 || dy >= g_s.H) continue;
            for (int xx = 0; xx < tw; ++xx) {
                int dx = lx + xx;
                if (dx < 0 || dx >= g_s.W) continue;
                uint32_t L = (tp[(size_t)yy * tw + xx] >> 8) & 255;  // grayscale coverage
                if (!L) continue;
                L = L * 245 / 255;
                uint32_t& d = px[(size_t)dy * g_s.W + dx];
                uint32_t ia = 255 - L;
                uint32_t oa = L + (((d >> 24) & 255) * ia + 127) / 255;
                uint32_t orr = L + (((d >> 16) & 255) * ia + 127) / 255;
                uint32_t og = L + (((d >> 8) & 255) * ia + 127) / 255;
                uint32_t ob = L + ((d & 255) * ia + 127) / 255;
                d = (Min(oa, 255u) << 24) | (Min(orr, 255u) << 16) | (Min(og, 255u) << 8) | Min(ob, 255u);
            }
        }
        SelectObject(dc, oldBmp);
    }
    if (dib) DeleteObject(dib);
    SelectObject(dc, oldFont);
    DeleteObject(font);
    DeleteDC(dc);
}

// ---------------------------------------------------------------- layout / render
void ComputeLayout() {
    double sc = g_s.dpi / 96.0;
    int n = (int)g_s.entries.size();
    g_s.iconPx = Max(16, (int)lround(g_iconSize * sc));
    g_s.cell = (int)lround(g_s.iconPx * 1.30);
    g_s.padX = (int)lround(g_s.iconPx * 0.20);
    g_s.padTop = g_s.padX;
    g_s.fontPx = MulDiv(13, g_s.dpi, 72);
    g_s.labelArea = (int)lround(g_s.fontPx * 2.2);
    g_s.radius = (int)lround(g_s.cell * 0.28);

    int monW = g_s.monitor.right - g_s.monitor.left;
    int monH = g_s.monitor.bottom - g_s.monitor.top;
    int availW = monW - (int)lround(80 * sc);
    g_s.cols = Clamp((availW - 2 * g_s.padX) / g_s.cell, 1, Max(1, n));
    g_s.rows = Max(1, (n + g_s.cols - 1) / g_s.cols);
    g_s.W = g_s.cols * g_s.cell + 2 * g_s.padX;
    g_s.H = g_s.padTop + g_s.rows * g_s.cell + g_s.labelArea;
    g_s.winX = g_s.monitor.left + (monW - g_s.W) / 2;
    g_s.winY = g_s.monitor.top + (monH - g_s.H) / 2;
}

int HitTest(int x, int y) {
    int cx = x - g_s.padX, cy = y - g_s.padTop;
    if (cx < 0 || cy < 0) return -1;
    int col = cx / g_s.cell, row = cy / g_s.cell;
    if (col >= g_s.cols || row >= g_s.rows) return -1;
    int idx = row * g_s.cols + col;
    return idx < (int)g_s.entries.size() ? idx : -1;
}

void Render() {
    if (!g_hwnd || g_s.entries.empty()) return;
    const int W = g_s.W, H = g_s.H;
    const float sc = g_s.dpi / 96.f;

    HDC screen = GetDC(nullptr);
    HDC mem = CreateCompatibleDC(screen);
    BITMAPINFO bi = {};
    bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bi.bmiHeader.biWidth = W;
    bi.bmiHeader.biHeight = -H;
    bi.bmiHeader.biPlanes = 1;
    bi.bmiHeader.biBitCount = 32;
    bi.bmiHeader.biCompression = BI_RGB;
    void* bits = nullptr;
    HBITMAP dib = CreateDIBSection(screen, &bi, DIB_RGB_COLORS, &bits, nullptr, 0);
    if (!dib || !bits) {
        if (dib) DeleteObject(dib);
        DeleteDC(mem);
        ReleaseDC(nullptr, screen);
        return;
    }
    HGDIOBJ old = SelectObject(mem, dib);
    uint32_t* px = (uint32_t*)bits;
    memset(px, 0, (size_t)W * H * 4);

    // Bar background + hairline border
    FillRRect(px, W, H, 0, 0, (float)W, (float)H, (float)g_s.radius, 26, 26, 34, g_opacity / 100.f, 0.f);
    FillRRect(px, W, H, 0, 0, (float)W, (float)H, (float)g_s.radius, 255, 255, 255, 0.14f, Max(1.f, sc));

    // Highlight behind the selected icon
    {
        int col = g_s.index % g_s.cols, row = g_s.index / g_s.cols;
        float hx = (float)(g_s.padX + col * g_s.cell);
        float hy = (float)(g_s.padTop + row * g_s.cell);
        FillRRect(px, W, H, hx, hy, (float)g_s.cell, (float)g_s.cell, g_s.cell * 0.20f, 255, 255, 255, 0.20f, 0.f);
    }

    // Icons
    for (int i = 0; i < (int)g_s.entries.size(); ++i) {
        int col = i % g_s.cols, row = i / g_s.cols;
        int x = g_s.padX + col * g_s.cell + (g_s.cell - g_s.iconPx) / 2;
        int y = g_s.padTop + row * g_s.cell + (g_s.cell - g_s.iconPx) / 2;
        BlendPremul(px, W, H, x, y, g_s.iconPx, g_s.entries[i].pixels);
    }

    DrawLabel(px, screen);

    POINT pos = {g_s.winX, g_s.winY};
    SIZE size = {W, H};
    POINT src = {0, 0};
    BLENDFUNCTION bf = {AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
    UpdateLayeredWindow(g_hwnd, screen, &pos, &size, mem, &src, 0, &bf, ULW_ALPHA);

    SelectObject(mem, old);
    DeleteObject(dib);
    DeleteDC(mem);
    ReleaseDC(nullptr, screen);
}

// ---------------------------------------------------------------- session
void EndSession() {
    if (g_hwnd) {
        KillTimer(g_hwnd, TIMER_SHOW);
        KillTimer(g_hwnd, TIMER_POLL);
        if (g_s.visible) ShowWindow(g_hwnd, SW_HIDE);
    }
    g_s.active = false;
    g_s.visible = false;
    g_s.entries.clear();
}

void ShowSwitcher() {
    if (!g_s.active || g_s.visible) return;
    KillTimer(g_hwnd, TIMER_SHOW);
    for (auto& e : g_s.entries)
        if (e.pixels.empty()) LoadEntryIcon(e, g_s.iconPx);
    GetCursorPos(&g_s.cursorAtShow);
    g_s.mouseArmed = false;
    g_s.visible = true;
    Render();
    SetWindowPos(g_hwnd, HWND_TOPMOST, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_SHOWWINDOW);
}

void ActivateWindow(HWND target) {
    if (!IsWindow(target)) return;
    HWND popup = GetLastActivePopup(target);
    if (popup && popup != target && IsWindowVisible(popup) && IsWindowEnabled(popup)) target = popup;
    if (IsIconic(target)) ShowWindow(target, SW_RESTORE);

    HWND fg = GetForegroundWindow();
    DWORD fgTid = fg ? GetWindowThreadProcessId(fg, nullptr) : 0;
    DWORD me = GetCurrentThreadId();
    bool attached = fgTid && fgTid != me && AttachThreadInput(me, fgTid, TRUE);
    BringWindowToTop(target);
    SetForegroundWindow(target);
    if (attached) AttachThreadInput(me, fgTid, FALSE);

    if (GetForegroundWindow() != target) {
        using SwitchToThisWindow_t = void(WINAPI*)(HWND, BOOL);
        static auto fn = (SwitchToThisWindow_t)GetProcAddress(GetModuleHandleW(L"user32.dll"), "SwitchToThisWindow");
        if (fn) fn(target, TRUE);
    }
}

void OnBegin(bool reverse) {
    EndSession();
    bool fgFirst = BuildEntries(g_s.entries);
    int n = (int)g_s.entries.size();
    if (n == 0) return;

    HMODULE unused = nullptr;
    (void)unused;
    HMONITOR mon = MonitorFromWindow(GetForegroundWindow(), MONITOR_DEFAULTTOPRIMARY);
    MONITORINFO mi = {sizeof(mi)};
    GetMonitorInfoW(mon, &mi);
    g_s.monitor = mi.rcMonitor;
    UINT dx = 96, dy = 96;
    if (FAILED(GetDpiForMonitor(mon, MDT_EFFECTIVE_DPI, &dx, &dy))) dx = 96;
    g_s.dpi = (int)dx;

    if (n == 1) g_s.index = 0;
    else if (reverse) g_s.index = n - 1;
    else g_s.index = fgFirst ? 1 : 0;

    ComputeLayout();
    g_s.active = true;
    g_s.visible = false;

    int delay = g_preDelay;
    if (delay <= 0) ShowSwitcher();
    else SetTimer(g_hwnd, TIMER_SHOW, (UINT)delay, nullptr);
    SetTimer(g_hwnd, TIMER_POLL, 30, nullptr);
}

void OnStep(bool reverse) {
    if (!g_s.active) return;
    int n = (int)g_s.entries.size();
    g_s.index = (g_s.index + (reverse ? -1 : 1) + n) % n;
    if (g_s.visible) Render();
}

void OnArrow(UINT vk) {
    if (!g_s.active) return;
    int n = (int)g_s.entries.size();
    int idx = g_s.index;
    switch (vk) {
        case VK_LEFT: idx = (idx - 1 + n) % n; break;
        case VK_RIGHT: idx = (idx + 1) % n; break;
        case VK_UP: if (idx - g_s.cols >= 0) idx -= g_s.cols; break;
        case VK_DOWN: if (idx + g_s.cols < n) idx += g_s.cols; break;
    }
    g_s.index = idx;
    if (!g_s.visible) ShowSwitcher();
    else Render();
}

void OnCommit() {
    HWND target = nullptr;
    if (g_s.active && g_s.index >= 0 && g_s.index < (int)g_s.entries.size())
        target = g_s.entries[g_s.index].windows[0];
    EndSession();
    if (target) ActivateWindow(target);
}

void OnQuitApp() {
    if (!g_s.active || g_s.index < 0 || g_s.index >= (int)g_s.entries.size()) return;
    for (HWND w : g_s.entries[g_s.index].windows) PostMessageW(w, WM_CLOSE, 0, 0);
    g_s.entries.erase(g_s.entries.begin() + g_s.index);
    if (g_s.entries.empty()) {
        g_open = false;
        EndSession();
        return;
    }
    if (g_s.index >= (int)g_s.entries.size()) g_s.index = (int)g_s.entries.size() - 1;
    ComputeLayout();
    if (g_s.visible) Render();
}

LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
        case WM_APP_BEGIN: OnBegin(wParam != 0); return 0;
        case WM_APP_STEP: OnStep(wParam != 0); return 0;
        case WM_APP_ARROW: OnArrow((UINT)wParam); return 0;
        case WM_APP_COMMIT: OnCommit(); return 0;
        case WM_APP_CANCEL: EndSession(); return 0;
        case WM_APP_QUITAPP: OnQuitApp(); return 0;
        case WM_APP_SHUTDOWN:
            EndSession();
            PostQuitMessage(0);
            return 0;

        case WM_TIMER:
            if (wParam == TIMER_SHOW) {
                ShowSwitcher();
            } else if (wParam == TIMER_POLL) {
                // Safety net in case the Alt-up event was missed
                if (g_s.active && !KeyDown(VK_MENU)) {
                    g_open = false;
                    OnCommit();
                }
            }
            return 0;

        case WM_MOUSEMOVE: {
            if (!g_s.visible) return 0;
            POINT p = {(int)(short)LOWORD(lParam), (int)(short)HIWORD(lParam)};
            if (!g_s.mouseArmed) {
                POINT sp = p;
                ClientToScreen(hwnd, &sp);
                if (sp.x == g_s.cursorAtShow.x && sp.y == g_s.cursorAtShow.y) return 0;
                g_s.mouseArmed = true;
            }
            int idx = HitTest(p.x, p.y);
            if (idx >= 0 && idx != g_s.index) {
                g_s.index = idx;
                Render();
            }
            return 0;
        }

        case WM_LBUTTONUP: {
            if (!g_s.visible) return 0;
            int idx = HitTest((int)(short)LOWORD(lParam), (int)(short)HIWORD(lParam));
            if (idx >= 0) {
                g_s.index = idx;
                g_open = false;
                OnCommit();
            }
            return 0;
        }

        case WM_MOUSEACTIVATE: return MA_NOACTIVATE;
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

// ---------------------------------------------------------------- keyboard hook
void SendMaskKey() {
    INPUT in[2] = {};
    in[0].type = INPUT_KEYBOARD;
    in[0].ki.wVk = 0xE8;  // unassigned VK, cancels the "Alt alone -> menu" behaviour
    in[0].ki.dwExtraInfo = kMarker;
    in[1] = in[0];
    in[1].ki.dwFlags = KEYEVENTF_KEYUP;
    SendInput(2, in, sizeof(INPUT));
}

LRESULT CALLBACK KeyboardHook(int code, WPARAM wParam, LPARAM lParam) {
    if (code != HC_ACTION || !g_hwnd) return CallNextHookEx(nullptr, code, wParam, lParam);

    const KBDLLHOOKSTRUCT* kb = (const KBDLLHOOKSTRUCT*)lParam;
    if ((kb->flags & LLKHF_INJECTED) && kb->dwExtraInfo == kMarker)
        return CallNextHookEx(nullptr, code, wParam, lParam);

    const bool down = wParam == WM_KEYDOWN || wParam == WM_SYSKEYDOWN;
    const DWORD vk = kb->vkCode;
    const bool isAlt = vk == VK_LMENU || vk == VK_RMENU || vk == VK_MENU;

    // Swallow the key-up of every key whose key-down we swallowed
    if (!down && vk < 256 && g_swallowed[vk]) {
        g_swallowed[vk] = false;
        return 1;
    }

    // Alt+Tab / Alt+Shift+Tab (Ctrl+Alt+Tab and anything with Win is left to Windows)
    if (vk == VK_TAB && down && (kb->flags & LLKHF_ALTDOWN) && !KeyDown(VK_CONTROL) &&
        !KeyDown(VK_LWIN) && !KeyDown(VK_RWIN)) {
        g_swallowed[VK_TAB] = true;
        g_maskAlt = true;
        bool shift = KeyDown(VK_SHIFT);
        if (!g_open) {
            g_open = true;
            PostMessageW(g_hwnd, WM_APP_BEGIN, shift ? 1 : 0, 0);
        } else {
            PostMessageW(g_hwnd, WM_APP_STEP, shift ? 1 : 0, 0);
        }
        return 1;
    }

    if (g_open && down) {
        switch (vk) {
            case VK_ESCAPE:
                g_swallowed[vk] = true;
                g_open = false;
                PostMessageW(g_hwnd, WM_APP_CANCEL, 0, 0);
                return 1;
            case VK_LEFT:
            case VK_RIGHT:
            case VK_UP:
            case VK_DOWN:
                g_swallowed[vk] = true;
                PostMessageW(g_hwnd, WM_APP_ARROW, vk, 0);
                return 1;
            case 'Q':
                if (g_quitKey) {
                    g_swallowed[vk] = true;
                    PostMessageW(g_hwnd, WM_APP_QUITAPP, 0, 0);
                    return 1;
                }
                break;
        }
    }

    if (isAlt && !down) {
        if (g_open) {
            g_open = false;
            PostMessageW(g_hwnd, WM_APP_COMMIT, 0, 0);
        }
        if (g_maskAlt) {
            g_maskAlt = false;
            SendMaskKey();
        }
    }

    return CallNextHookEx(nullptr, code, wParam, lParam);
}

// ---------------------------------------------------------------- UI thread
DWORD WINAPI ThreadProc(LPVOID) {
    SetThreadDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);

    WNDCLASSW wc = {};
    wc.lpfnWndProc = WndProc;
    wc.hInstance = g_module;
    wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    wc.lpszClassName = kClassName;
    RegisterClassW(&wc);

    g_hwnd = CreateWindowExW(WS_EX_LAYERED | WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE,
                             kClassName, L"Windhawk macOS Alt+Tab", WS_POPUP, 0, 0, 1, 1,
                             nullptr, nullptr, g_module, nullptr);
    if (g_hwnd) {
        g_hook = SetWindowsHookExW(WH_KEYBOARD_LL, KeyboardHook, g_module, 0);
        if (!g_hook) {
            Wh_Log(L"SetWindowsHookEx failed: %lu", GetLastError());
            DestroyWindow(g_hwnd);
            g_hwnd = nullptr;
        }
    } else {
        Wh_Log(L"CreateWindowEx failed: %lu", GetLastError());
    }
    SetEvent(g_ready);
    if (!g_hwnd) return 1;

    MSG msg;
    while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }

    UnhookWindowsHookEx(g_hook);
    g_hook = nullptr;
    HWND w = g_hwnd;
    g_hwnd = nullptr;
    DestroyWindow(w);
    UnregisterClassW(kClassName, g_module);
    return 0;
}

}  // namespace

// ---------------------------------------------------------------- Windhawk entry points
BOOL WhTool_ModInit() {
    LoadSettings();

    // Only one host process should host the switcher
    g_mutex = CreateMutexW(nullptr, TRUE, L"Local\\WindhawkMacStyleAltTab_Singleton");
    if (!g_mutex) return FALSE;
    if (GetLastError() == ERROR_ALREADY_EXISTS) {
        CloseHandle(g_mutex);
        g_mutex = nullptr;
        Wh_Log(L"Another host process already runs the switcher");
        return TRUE;
    }

    GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                       (LPCWSTR)&ThreadProc, &g_module);

    g_ready = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    g_thread = CreateThread(nullptr, 0, ThreadProc, nullptr, 0, nullptr);
    if (!g_thread) {
        Wh_Log(L"CreateThread failed");
        return FALSE;
    }
    return TRUE;
}

void WhTool_ModSettingsChanged() {
    LoadSettings();
}

void WhTool_ModUninit() {
    if (g_thread) {
        WaitForSingleObject(g_ready, 5000);
        if (g_hwnd) PostMessageW(g_hwnd, WM_APP_SHUTDOWN, 0, 0);
        WaitForSingleObject(g_thread, 5000);
        CloseHandle(g_thread);
        g_thread = nullptr;
    }
    if (g_ready) {
        CloseHandle(g_ready);
        g_ready = nullptr;
    }
    if (g_mutex) {
        ReleaseMutex(g_mutex);
        CloseHandle(g_mutex);
        g_mutex = nullptr;
    }
    g_iconCache.clear();
    g_nameCache.clear();
}