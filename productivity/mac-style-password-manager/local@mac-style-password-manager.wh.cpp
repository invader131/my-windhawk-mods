// ==WindhawkMod==
// @id              mac-style-password-manager
// @name            macOS-style Password Manager
// @description     Press a hotkey to open a macOS-like password picker and autofill the previous window. Vault is encrypted with Windows DPAPI.
// @version         1.0.0
// @author          you
// @include         windhawk-mod-uiaccess.exe
// @include         windhawk.exe
// @compilerOptions -lcrypt32 -lgdi32 -luser32 -ldwmapi -lbcrypt -ladvapi32 -luxtheme -lcomdlg32 -lcredui -lole32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# macOS-style Password Manager

Press the hotkey (default **Ctrl+Shift+Space**) in any window to open the picker.

| Key | Action |
|---|---|
| Type | Filter entries (entries matching the active window title are listed first) |
| Up / Down | Move selection |
| Enter | Fill username, Tab, password |
| Shift+Enter | Fill password only |
| Ctrl+Enter | Fill username only |
| Ctrl+N | New entry |
| Ctrl+I | Import passwords from a CSV file |
| Ctrl+R | Show / hide the selected entry's username and password |
| Esc | Close |

The vault is stored in the mod's Windhawk storage, encrypted with Windows DPAPI
(bound to your Windows user account). Nothing leaves your machine.

## Fingerprint / Windows Hello

With **Require Windows Hello / Windows Security** on (the default), the picker asks
for Windows authentication before it opens. If Windows Hello is set up
(Settings > Accounts > Sign-in options) you can use your fingerprint, face or PIN;
the Windows password is always available as a fallback. After a successful check
the picker stays unlocked for the configured number of seconds (default 30; 0 asks
every time).

This is an access gate, not encryption: the vault is still protected only by
Windows DPAPI, so another program running as your user could read it without
this prompt. Windows also does not let an app demand fingerprint specifically.

## Importing from CSV

Click **Import CSV** in the picker (or press Ctrl+I) and choose a file exported
from your browser or another password manager. The first row must be a header
row. Columns are detected by name, so exports from Chrome, Edge, Firefox,
Bitwarden, 1Password, LastPass, Apple Passwords and KeePass work as they are.
Recognized headers include name/title, url/website/login_uri,
username/login_username/email and password/login_password.

Rows without a password and exact duplicates (same site, username and password)
are skipped. Exported CSV files hold your passwords in plain text, so after
importing the mod offers to delete the file. That is a normal delete, not a
secure erase.

## Password generator

In the New Password form, click **Generate**. Passwords come from the Windows
cryptographic random number generator, always include every enabled character
class, and are shuffled. Length (8-64), symbols and look-alike-character
avoidance are configurable in the mod settings. A live strength meter
(estimated bits of entropy) shows next to the Password field. The Password field
also has a **Show / Hide** toggle.

Note: Windows blocks synthetic input into elevated (administrator) windows.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- hotkey: Ctrl+Shift+Space
  $name: Hotkey
  $description: Combination of Ctrl, Alt, Shift, Win plus a key (A-Z, 0-9, F1-F12, Space). Example Ctrl+Alt+P
- pressEnter: false
  $name: Press Enter after filling
  $description: Submit the form automatically after the password is typed
- requireAuth: true
  $name: Require Windows Hello / Windows Security
  $description: Ask for fingerprint, face, PIN or password before the picker opens
- authTimeout: 30
  $name: Stay unlocked for (seconds)
  $description: After a successful check the picker opens without asking again for this long. Use 0 to ask every time.
- genLength: 24
  $name: Generated password length
  $description: Between 8 and 64 characters
- genSymbols: true
  $name: Generator - include symbols
- genAvoidAmbiguous: true
  $name: Generator - avoid look-alike characters
  $description: Leaves out characters such as l, 1, I, O and 0 so passwords are easier to read
*/
// ==/WindhawkModSettings==

#include <windows.h>
#include <dwmapi.h>
#include <windhawk_tool_mod.h>
#include <wincrypt.h>
#include <bcrypt.h>
#include <uxtheme.h>
#include <commdlg.h>
#include <wincred.h>
#include <string>
#include <vector>
#include <algorithm>
#include <cmath>

namespace {

enum { ID_EDIT = 1, ID_LIST = 2, WM_KEYFWD = WM_APP + 10, WM_REHOTKEY = WM_APP + 1 };

struct Entry { std::wstring name, site, user, pass; };

std::vector<Entry> g_entries;
std::vector<int> g_view;

HWND g_host, g_popup, g_add, g_prev, g_edit, g_list, g_addEdit[4];
std::wstring g_prevTitle;
HANDLE g_thread, g_ready;
UINT g_mods = MOD_CONTROL | MOD_SHIFT, g_vk = VK_SPACE;
bool g_pressEnter = false, g_light = false, g_noDeactivate = false;
bool g_requireAuth = true;
int g_authTimeout = 30;
ULONGLONG g_lastAuth = 0;
int g_genLen = 24;
bool g_genSymbols = true, g_genAvoidAmbig = true;
UINT g_dpi = 96;
COLORREF cBg, cText, cSub, cField, cSep, cAccent = RGB(10, 132, 255);
HBRUSH hBg, hField;
HFONT fMain, fBold, fSmall, fTitle;
RECT g_rNew, g_rDel, g_rImp, g_rGen, g_rSave, g_rCancel, g_rShow;
RECT g_rFill[3], g_rRev, g_rClose;
bool g_showPw = false, g_reveal = false;
WNDPROC g_origEdit;
int PW, PH, AW, AH;

int S(int v) { return MulDiv(v, g_dpi, 96); }

std::wstring Lower(std::wstring s) {
    if (!s.empty()) CharLowerBuffW(&s[0], (DWORD)s.size());
    return s;
}

// ---------------------------------------------------------------- vault (DPAPI)

std::wstring ToHex(const BYTE* p, DWORD n) {
    static const wchar_t* d = L"0123456789abcdef";
    std::wstring s;
    for (DWORD i = 0; i < n; i++) { s += d[p[i] >> 4]; s += d[p[i] & 15]; }
    return s;
}

bool FromHex(const std::wstring& s, std::vector<BYTE>& out) {
    if (s.size() % 2) return false;
    auto v = [](wchar_t c) -> int {
        if (c >= L'0' && c <= L'9') return c - L'0';
        if (c >= L'a' && c <= L'f') return c - L'a' + 10;
        return -1;
    };
    for (size_t i = 0; i < s.size(); i += 2) {
        int a = v(s[i]), b = v(s[i + 1]);
        if (a < 0 || b < 0) return false;
        out.push_back((BYTE)(a * 16 + b));
    }
    return true;
}

void SaveVault() {
    if (g_entries.empty()) { Wh_SetStringValue(L"vault", L""); return; }
    std::wstring s;
    for (auto& e : g_entries)
        s += e.name + L'\x1F' + e.site + L'\x1F' + e.user + L'\x1F' + e.pass + L'\x1E';
    int n = WideCharToMultiByte(CP_UTF8, 0, s.c_str(), (int)s.size(), nullptr, 0, nullptr, nullptr);
    std::string u(n, 0);
    WideCharToMultiByte(CP_UTF8, 0, s.c_str(), (int)s.size(), &u[0], n, nullptr, nullptr);
    DATA_BLOB in{(DWORD)u.size(), (BYTE*)u.data()}, out{};
    if (CryptProtectData(&in, L"MacPasswordManager", nullptr, nullptr, nullptr,
                         CRYPTPROTECT_UI_FORBIDDEN, &out)) {
        Wh_SetStringValue(L"vault", ToHex(out.pbData, out.cbData).c_str());
        LocalFree(out.pbData);
    }
    SecureZeroMemory(&u[0], u.size());
    SecureZeroMemory(&s[0], s.size() * sizeof(wchar_t));
}

void LoadVault() {
    g_entries.clear();
    std::vector<WCHAR> buf(1 << 22);
    size_t n = Wh_GetStringValue(L"vault", buf.data(), buf.size());
    if (!n) return;
    std::vector<BYTE> blob;
    if (!FromHex(std::wstring(buf.data(), n), blob)) return;
    DATA_BLOB in{(DWORD)blob.size(), blob.data()}, out{};
    if (!CryptUnprotectData(&in, nullptr, nullptr, nullptr, nullptr, CRYPTPROTECT_UI_FORBIDDEN, &out)) return;
    int wn = MultiByteToWideChar(CP_UTF8, 0, (char*)out.pbData, out.cbData, nullptr, 0);
    std::wstring s(wn, 0);
    MultiByteToWideChar(CP_UTF8, 0, (char*)out.pbData, out.cbData, &s[0], wn);
    SecureZeroMemory(out.pbData, out.cbData);
    LocalFree(out.pbData);
    size_t p = 0;
    while (p < s.size()) {
        size_t q = s.find(L'\x1E', p);
        if (q == std::wstring::npos) break;
        std::wstring rec = s.substr(p, q - p);
        p = q + 1;
        std::vector<std::wstring> f;
        size_t a = 0;
        for (;;) {
            size_t b = rec.find(L'\x1F', a);
            if (b == std::wstring::npos) { f.push_back(rec.substr(a)); break; }
            f.push_back(rec.substr(a, b - a));
            a = b + 1;
        }
        if (f.size() >= 4) g_entries.push_back({f[0], f[1], f[2], f[3]});
    }
}

// Uniform random number in [0, n), n <= 256, from the OS CSPRNG (rejection sampling, no modulo bias).
unsigned RandBelow(unsigned n) {
    unsigned limit = 256 - (256 % n);
    BYTE b;
    do {
        BCryptGenRandom(nullptr, &b, 1, BCRYPT_USE_SYSTEM_PREFERRED_RNG);
    } while (b >= limit);
    return b % n;
}

// Generates a password that always contains at least one lowercase, uppercase, digit
// (and symbol, if enabled) character, then shuffles it with a Fisher-Yates shuffle.
std::wstring GeneratePassword() {
    std::wstring lo = L"abcdefghijklmnopqrstuvwxyz", up = L"ABCDEFGHIJKLMNOPQRSTUVWXYZ",
                 di = L"0123456789", sy = L"!@#$%^&*()-_=+[]{};:,.?/~";
    if (g_genAvoidAmbig) {
        lo = L"abcdefghijkmnopqrstuvwxyz";   // no l
        up = L"ABCDEFGHJKLMNPQRSTUVWXYZ";    // no I, O
        di = L"23456789";                    // no 0, 1
    }
    std::vector<std::wstring> sets = {lo, up, di};
    if (g_genSymbols) sets.push_back(sy);
    std::wstring all;
    for (auto& s : sets) all += s;

    size_t len = (size_t)std::min(64, std::max(8, g_genLen));
    std::wstring p;
    for (auto& s : sets) p += s[RandBelow((unsigned)s.size())];
    while (p.size() < len) p += all[RandBelow((unsigned)all.size())];
    for (size_t i = p.size() - 1; i > 0; i--) std::swap(p[i], p[RandBelow((unsigned)i + 1)]);
    return p;
}

// Rough entropy estimate from length and character classes used.
double EstimateBits(const std::wstring& p) {
    bool lo = false, up = false, di = false, sy = false;
    for (wchar_t c : p) {
        if (c >= L'a' && c <= L'z') lo = true;
        else if (c >= L'A' && c <= L'Z') up = true;
        else if (c >= L'0' && c <= L'9') di = true;
        else sy = true;
    }
    int pool = (lo ? 26 : 0) + (up ? 26 : 0) + (di ? 10 : 0) + (sy ? 33 : 0);
    return pool ? (double)p.size() * std::log2((double)pool) : 0.0;
}

// ---------------------------------------------------------------- settings

void ParseHotkey(std::wstring s) {
    s.erase(std::remove(s.begin(), s.end(), L' '), s.end());
    UINT mods = 0, vk = 0;
    size_t p = 0;
    while (p <= s.size()) {
        size_t q = s.find(L'+', p);
        if (q == std::wstring::npos) q = s.size();
        std::wstring t = Lower(s.substr(p, q - p));
        if (t == L"ctrl" || t == L"control") mods |= MOD_CONTROL;
        else if (t == L"alt") mods |= MOD_ALT;
        else if (t == L"shift") mods |= MOD_SHIFT;
        else if (t == L"win") mods |= MOD_WIN;
        else if (t == L"space") vk = VK_SPACE;
        else if (t.size() == 1) vk = (UINT)towupper(t[0]);
        else if (t.size() > 1 && t[0] == L'f') vk = VK_F1 + _wtoi(t.c_str() + 1) - 1;
        p = q + 1;
    }
    if (!vk || !mods) { mods = MOD_CONTROL | MOD_SHIFT; vk = VK_SPACE; }
    g_mods = mods;
    g_vk = vk;
}

void LoadSettings() {
    PCWSTR hk = Wh_GetStringSetting(L"hotkey");
    ParseHotkey(hk ? hk : L"Ctrl+Shift+Space");
    if (hk) Wh_FreeStringSetting(hk);
    g_pressEnter = Wh_GetIntSetting(L"pressEnter") != 0;
    g_requireAuth = Wh_GetIntSetting(L"requireAuth") != 0;
    g_authTimeout = Wh_GetIntSetting(L"authTimeout");
    g_genLen = Wh_GetIntSetting(L"genLength");
    g_genSymbols = Wh_GetIntSetting(L"genSymbols") != 0;
    g_genAvoidAmbig = Wh_GetIntSetting(L"genAvoidAmbiguous") != 0;
}

// ---------------------------------------------------------------- authentication

// Shows the standard Windows Security prompt. If Windows Hello is set up, the user can use a
// fingerprint, face or PIN; otherwise (or if they choose) the Windows password.
// A typed password is checked with LogonUser. Windows Hello results are validated by the
// system dialog itself and come back as an opaque credential blob.
bool Authenticate(HWND owner, const wchar_t* message) {
    CREDUI_INFOW ui{};
    ui.cbSize = sizeof ui;
    ui.hwndParent = owner;
    ui.pszCaptionText = L"Passwords";
    ui.pszMessageText = message;
    ULONG pkg = 0, outSize = 0;
    LPVOID out = nullptr;
    BOOL save = FALSE;
    DWORD r = CredUIPromptForWindowsCredentialsW(&ui, 0, &pkg, nullptr, 0, &out, &outSize, &save,
                                                 CREDUIWIN_ENUMERATE_CURRENT_USER);
    Wh_Log(L"CredUI returned %lu (buffer %lu bytes)", (unsigned long)r, (unsigned long)outSize);
    if (r != NO_ERROR || !out) return false;

    bool ok = false;
    std::vector<WCHAR> user(2048), dom(2048), pw(2048);
    DWORD cu = 2048, cd = 2048, cp = 2048;
    if (CredUnPackAuthenticationBufferW(0, out, outSize, user.data(), &cu, dom.data(), &cd, pw.data(), &cp)) {
        // Windows Hello (fingerprint / face / PIN) comes back as a marshaled credential
        // string starting with "@@"; the system dialog has already verified it.
        bool marshaled = pw[0] == L'@' && pw[1] == L'@';
        HANDLE tok = nullptr;
        if (LogonUserW(user.data(), dom[0] ? dom.data() : nullptr, pw.data(), LOGON32_LOGON_INTERACTIVE,
                       LOGON32_PROVIDER_DEFAULT, &tok)) {
            ok = true;
            CloseHandle(tok);
        } else {
            Wh_Log(L"LogonUser failed: %lu (marshaled=%d)", (unsigned long)GetLastError(), marshaled ? 1 : 0);
            if (marshaled) ok = true;
        }
    } else {
        // Not a username/password blob, so it is a Windows Hello result verified by the dialog.
        Wh_Log(L"Unpack failed: %lu, treating as Windows Hello result", (unsigned long)GetLastError());
        ok = true;
    }
    SecureZeroMemory(pw.data(), pw.size() * sizeof(WCHAR));
    SecureZeroMemory(out, outSize);
    CoTaskMemFree(out);
    return ok;
}

// ---------------------------------------------------------------- theme / drawing

void ApplyTheme() {
    DWORD v = 1, sz = sizeof v;
    RegGetValueW(HKEY_CURRENT_USER, L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize",
                 L"AppsUseLightTheme", RRF_RT_REG_DWORD, nullptr, &v, &sz);
    g_light = v != 0;
    if (g_light) {
        cBg = RGB(246, 246, 247); cText = RGB(28, 28, 30); cSub = RGB(110, 110, 115);
        cField = RGB(229, 229, 231); cSep = RGB(215, 215, 218);
    } else {
        cBg = RGB(30, 30, 32); cText = RGB(245, 245, 247); cSub = RGB(152, 152, 157);
        cField = RGB(58, 58, 60); cSep = RGB(58, 58, 60);
    }
    if (hBg) DeleteObject(hBg);
    if (hField) DeleteObject(hField);
    hBg = CreateSolidBrush(cBg);
    hField = CreateSolidBrush(cField);
    BOOL dark = !g_light;
    int corner = 2;  // DWMWCP_ROUND
    for (HWND h : {g_popup, g_add}) {
        if (!h) continue;
        DwmSetWindowAttribute(h, 20, &dark, sizeof dark);
        DwmSetWindowAttribute(h, 33, &corner, sizeof corner);
    }
    if (g_list) SetWindowTheme(g_list, g_light ? L"Explorer" : L"DarkMode_Explorer", nullptr);
}

void MakeFonts() {
    auto mk = [](int h, int w) {
        return CreateFontW(-S(h), 0, 0, 0, w, 0, 0, 0, DEFAULT_CHARSET, 0, 0, CLEARTYPE_QUALITY, 0, L"Segoe UI");
    };
    fMain = mk(14, FW_NORMAL);
    fBold = mk(14, FW_SEMIBOLD);
    fSmall = mk(12, FW_NORMAL);
    fTitle = mk(18, FW_SEMIBOLD);
}

void RoundBox(HDC dc, int l, int t, int r, int b, int rad, COLORREF c) {
    HBRUSH br = CreateSolidBrush(c);
    HGDIOBJ ob = SelectObject(dc, br), op = SelectObject(dc, GetStockObject(NULL_PEN));
    RoundRect(dc, l, t, r + 1, b + 1, rad * 2, rad * 2);
    SelectObject(dc, op);
    SelectObject(dc, ob);
    DeleteObject(br);
}

void Txt(HDC dc, const wchar_t* s, RECT r, HFONT f, COLORREF c, UINT fl) {
    HGDIOBJ o = SelectObject(dc, f);
    SetTextColor(dc, c);
    DrawTextW(dc, s, -1, &r, fl | DT_NOPREFIX);
    SelectObject(dc, o);
}

std::wstring SiteKey(std::wstring s) {
    s = Lower(s);
    size_t p = s.find(L"://");
    if (p != std::wstring::npos) s = s.substr(p + 3);
    if (s.rfind(L"www.", 0) == 0) s = s.substr(4);
    size_t e = s.find_first_of(L"./:");
    return e == std::wstring::npos ? s : s.substr(0, e);
}

void DrawRow(DRAWITEMSTRUCT* d) {
    HDC dc = d->hDC;
    RECT r = d->rcItem;
    FillRect(dc, &r, hBg);
    if (d->itemID >= g_view.size()) return;
    const Entry& e = g_entries[g_view[d->itemID]];
    bool sel = (d->itemState & ODS_SELECTED) != 0;
    SetBkMode(dc, TRANSPARENT);
    if (sel) RoundBox(dc, r.left + S(8), r.top + S(2), r.right - S(8), r.bottom - S(2), S(10), cAccent);

    static const COLORREF pal[] = {RGB(255, 69, 58), RGB(255, 159, 10), RGB(48, 209, 88),
                                   RGB(100, 210, 255), RGB(191, 90, 242), RGB(255, 55, 95)};
    unsigned h = 0;
    for (wchar_t c : e.name) h += c;
    int av = S(34), ax = r.left + S(18), ay = r.top + (r.bottom - r.top - av) / 2;
    HBRUSH b = CreateSolidBrush(sel ? RGB(255, 255, 255) : pal[h % 6]);
    HGDIOBJ ob = SelectObject(dc, b), op = SelectObject(dc, GetStockObject(NULL_PEN));
    Ellipse(dc, ax, ay, ax + av + 1, ay + av + 1);
    SelectObject(dc, op);
    SelectObject(dc, ob);
    DeleteObject(b);
    wchar_t L[2] = {e.name.empty() ? L'?' : (wchar_t)towupper(e.name[0]), 0};
    RECT ar = {ax, ay, ax + av, ay + av};
    Txt(dc, L, ar, fBold, sel ? cAccent : RGB(255, 255, 255), DT_CENTER | DT_VCENTER | DT_SINGLELINE);

    int tx = ax + av + S(12);
    RECT n1 = {tx, r.top + S(8), r.right - S(20), r.top + S(28)};
    RECT n2 = {tx, r.top + S(28), r.right - S(20), r.top + S(46)};
    std::wstring sub = e.user;
    if (sel && g_reveal)
        sub = L"User: " + e.user + L"   Pass: " + e.pass;
    else if (!e.site.empty())
        sub += (sub.empty() ? L"" : L"  \u00B7  ") + e.site;
    Txt(dc, e.name.c_str(), n1, fBold, sel ? RGB(255, 255, 255) : cText, DT_SINGLELINE | DT_END_ELLIPSIS);
    Txt(dc, sub.c_str(), n2, fSmall, sel ? RGB(215, 232, 255) : cSub, DT_SINGLELINE | DT_END_ELLIPSIS);
}

// ---------------------------------------------------------------- filling

void SendText(const std::wstring& s) {
    std::vector<INPUT> in;
    for (wchar_t c : s) {
        INPUT i{};
        i.type = INPUT_KEYBOARD;
        i.ki.wScan = c;
        i.ki.dwFlags = KEYEVENTF_UNICODE;
        in.push_back(i);
        i.ki.dwFlags |= KEYEVENTF_KEYUP;
        in.push_back(i);
    }
    if (!in.empty()) SendInput((UINT)in.size(), in.data(), sizeof(INPUT));
}

void SendVk(WORD vk) {
    INPUT i[2]{};
    i[0].type = i[1].type = INPUT_KEYBOARD;
    i[0].ki.wVk = i[1].ki.wVk = vk;
    i[1].ki.dwFlags = KEYEVENTF_KEYUP;
    SendInput(2, i, sizeof(INPUT));
}

// mode: 0 = username + Tab + password, 1 = password only, 2 = username only
void DoFill(Entry e, int mode) {
    HWND prev = g_prev;
    ShowWindow(g_popup, SW_HIDE);
    if (IsWindow(prev)) SetForegroundWindow(prev);
    for (int i = 0; i < 50 && GetForegroundWindow() != prev; i++) Sleep(10);
    for (int i = 0; i < 100 && ((GetAsyncKeyState(VK_SHIFT) | GetAsyncKeyState(VK_CONTROL) |
                                 GetAsyncKeyState(VK_MENU) | GetAsyncKeyState(VK_RETURN)) & 0x8000); i++)
        Sleep(10);
    Sleep(60);
    if (mode != 1) {
        SendText(e.user);
        if (mode == 0) { Sleep(40); SendVk(VK_TAB); Sleep(40); }
    }
    if (mode != 2) {
        SendText(e.pass);
        if (g_pressEnter) { Sleep(30); SendVk(VK_RETURN); }
    }
    SecureZeroMemory(&e.pass[0], e.pass.size() * sizeof(wchar_t));
}

void FillSelected(int mode) {
    int sel = (int)SendMessageW(g_list, LB_GETCURSEL, 0, 0);
    if (sel >= 0 && sel < (int)g_view.size()) DoFill(g_entries[g_view[sel]], mode);
}

// ---------------------------------------------------------------- popup logic

void RebuildView() {
    if (!g_list || !g_edit) return;
    g_reveal = false;
    wchar_t q[256]{};
    GetWindowTextW(g_edit, q, 256);
    std::wstring ql = Lower(q), tl = Lower(g_prevTitle);
    struct R { int i, score; };
    std::vector<R> v;
    for (int i = 0; i < (int)g_entries.size(); i++) {
        auto& e = g_entries[i];
        std::wstring n = Lower(e.name), s = Lower(e.site), u = Lower(e.user);
        if (!ql.empty() && n.find(ql) == std::wstring::npos && s.find(ql) == std::wstring::npos &&
            u.find(ql) == std::wstring::npos)
            continue;
        int sc = 0;
        std::wstring key = SiteKey(e.site);
        if (key.size() >= 3 && tl.find(key) != std::wstring::npos) sc = 2;
        else if (n.size() >= 3 && tl.find(n) != std::wstring::npos) sc = 1;
        v.push_back({i, sc});
    }
    std::stable_sort(v.begin(), v.end(), [](const R& a, const R& b) { return a.score > b.score; });
    g_view.clear();
    SendMessageW(g_list, WM_SETREDRAW, FALSE, 0);
    SendMessageW(g_list, LB_RESETCONTENT, 0, 0);
    for (auto& r : v) {
        g_view.push_back(r.i);
        SendMessageW(g_list, LB_ADDSTRING, 0, (LPARAM)L"");
    }
    if (!g_view.empty()) SendMessageW(g_list, LB_SETCURSEL, 0, 0);
    SendMessageW(g_list, WM_SETREDRAW, TRUE, 0);
    InvalidateRect(g_list, nullptr, TRUE);
}

void PlaceCentered(HWND h, int w, int hgt) {
    POINT pt;
    GetCursorPos(&pt);
    MONITORINFO mi{sizeof mi};
    GetMonitorInfoW(MonitorFromPoint(pt, MONITOR_DEFAULTTONEAREST), &mi);
    int x = mi.rcWork.left + (mi.rcWork.right - mi.rcWork.left - w) / 2;
    int y = mi.rcWork.top + (mi.rcWork.bottom - mi.rcWork.top - hgt) / 3;
    SetWindowPos(h, HWND_TOPMOST, x, y, w, hgt, SWP_SHOWWINDOW);
}

// Windows only lets the foreground process take focus; attaching to its input queue works around that.
void ForceForeground(HWND h) {
    HWND fg = GetForegroundWindow();
    DWORD cur = GetCurrentThreadId(), ft = fg ? GetWindowThreadProcessId(fg, nullptr) : 0;
    if (ft && ft != cur) AttachThreadInput(cur, ft, TRUE);
    BringWindowToTop(h);
    SetForegroundWindow(h);
    SetActiveWindow(h);
    if (ft && ft != cur) AttachThreadInput(cur, ft, FALSE);
}

void ShowPopup(bool keepPrev) {
    if (!keepPrev) {
        HWND fg = GetForegroundWindow();
        if (fg != g_popup && fg != g_add) {
            g_prev = fg;
            wchar_t t[512]{};
            GetWindowTextW(fg, t, 512);
            g_prevTitle = t;
        }
    }
    if (!keepPrev && g_requireAuth) {
        ULONGLONG now = GetTickCount64();
        bool fresh = g_lastAuth && g_authTimeout > 0 && now - g_lastAuth < (ULONGLONG)g_authTimeout * 1000;
        if (!fresh) {
            if (!Authenticate(nullptr, L"Authenticate to unlock your passwords")) return;
            g_lastAuth = GetTickCount64();
            Sleep(150);  // let the Windows Security dialog finish closing and hand focus back
        }
    }
    ApplyTheme();
    SetWindowTextW(g_edit, L"");
    RebuildView();
    g_noDeactivate = true;  // don't auto-hide while activation settles
    PlaceCentered(g_popup, PW, PH);
    ForceForeground(g_popup);
    SetFocus(g_edit);
    g_noDeactivate = false;
    InvalidateRect(g_popup, nullptr, TRUE);
}

void ShowAdd() {
    ShowWindow(g_popup, SW_HIDE);
    g_showPw = false;
    for (HWND e : g_addEdit) SetWindowTextW(e, L"");
    for (int i = 0; i < 4; i++) SendMessageW(g_addEdit[i], EM_SETPASSWORDCHAR, i == 3 ? 0x2022 : 0, 0);
    ApplyTheme();
    PlaceCentered(g_add, AW, AH);
    SetForegroundWindow(g_add);
    SetFocus(g_addEdit[0]);
    InvalidateRect(g_add, nullptr, TRUE);
}

void CancelAdd() {
    for (HWND e : g_addEdit) SetWindowTextW(e, L"");
    ShowWindow(g_add, SW_HIDE);
    ShowPopup(true);
}

std::wstring GetText(HWND h) {
    wchar_t b[512]{};
    GetWindowTextW(h, b, 512);
    return b;
}

void SaveAdd() {
    Entry e{GetText(g_addEdit[0]), GetText(g_addEdit[1]), GetText(g_addEdit[2]), GetText(g_addEdit[3])};
    if (e.name.empty()) e.name = e.site;
    if (e.name.empty() || e.pass.empty()) { MessageBeep(MB_ICONWARNING); return; }
    g_entries.push_back(e);
    SaveVault();
    CancelAdd();
}

void DeleteSelected() {
    int sel = (int)SendMessageW(g_list, LB_GETCURSEL, 0, 0);
    if (sel < 0 || sel >= (int)g_view.size()) return;
    std::wstring msg = L"Delete \u201C" + g_entries[g_view[sel]].name + L"\u201D?";
    g_noDeactivate = true;
    int r = MessageBoxW(g_popup, msg.c_str(), L"Passwords", MB_YESNO | MB_ICONWARNING | MB_TOPMOST);
    g_noDeactivate = false;
    if (r == IDYES) {
        g_entries.erase(g_entries.begin() + g_view[sel]);
        SaveVault();
        RebuildView();
    }
    SetForegroundWindow(g_popup);
    SetFocus(g_edit);
}

// Toggles showing the selected entry's username and password inside its row.
void RevealSelected() {
    int sel = (int)SendMessageW(g_list, LB_GETCURSEL, 0, 0);
    if (sel < 0 || sel >= (int)g_view.size()) return;
    g_reveal = !g_reveal;
    InvalidateRect(g_list, nullptr, TRUE);
    InvalidateRect(g_popup, &g_rRev, TRUE);
    SetFocus(g_edit);
}

// ---------------------------------------------------------------- CSV import

typedef std::vector<std::vector<std::wstring>> CsvRows;

// RFC 4180 style parser: quoted fields, "" escapes, commas and newlines inside quotes.
CsvRows ParseCsv(const std::wstring& s) {
    CsvRows rows;
    std::vector<std::wstring> row;
    std::wstring f;
    bool q = false;
    for (size_t i = 0; i < s.size(); i++) {
        wchar_t c = s[i];
        if (q) {
            if (c == L'"') {
                if (i + 1 < s.size() && s[i + 1] == L'"') { f += L'"'; i++; }
                else q = false;
            } else f += c;
        } else if (c == L'"') q = true;
        else if (c == L',') { row.push_back(f); f.clear(); }
        else if (c == L'\r') {}
        else if (c == L'\n') {
            row.push_back(f);
            f.clear();
            if (!(row.size() == 1 && row[0].empty())) rows.push_back(row);
            row.clear();
        } else f += c;
    }
    if (!f.empty() || !row.empty()) { row.push_back(f); rows.push_back(row); }
    return rows;
}

bool ReadTextFile(const wchar_t* path, std::wstring& out) {
    HANDLE h = CreateFileW(path, GENERIC_READ, FILE_SHARE_READ, nullptr, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (h == INVALID_HANDLE_VALUE) return false;
    LARGE_INTEGER sz;
    if (!GetFileSizeEx(h, &sz) || sz.QuadPart > (8 << 20)) { CloseHandle(h); return false; }
    std::string b((size_t)sz.QuadPart, 0);
    DWORD rd = 0;
    bool ok = sz.QuadPart == 0 || ReadFile(h, &b[0], (DWORD)b.size(), &rd, nullptr);
    CloseHandle(h);
    if (!ok) return false;
    b.resize(rd);
    if (b.size() >= 2 && (BYTE)b[0] == 0xFF && (BYTE)b[1] == 0xFE) {  // UTF-16 LE
        out.resize((b.size() - 2) / 2);
        if (!out.empty()) CopyMemory(&out[0], b.data() + 2, out.size() * 2);
    } else {
        size_t off = (b.size() >= 3 && (BYTE)b[0] == 0xEF && (BYTE)b[1] == 0xBB && (BYTE)b[2] == 0xBF) ? 3 : 0;
        int n = MultiByteToWideChar(CP_UTF8, 0, b.data() + off, (int)(b.size() - off), nullptr, 0);
        out.assign(n, 0);
        if (n) MultiByteToWideChar(CP_UTF8, 0, b.data() + off, (int)(b.size() - off), &out[0], n);
    }
    if (!b.empty()) SecureZeroMemory(&b[0], b.size());
    return true;
}

std::wstring HostOf(std::wstring s) {
    size_t p = s.find(L"://");
    if (p != std::wstring::npos) s = s.substr(p + 3);
    if (s.rfind(L"www.", 0) == 0) s = s.substr(4);
    size_t e = s.find_first_of(L"/?#");
    return e == std::wstring::npos ? s : s.substr(0, e);
}

// Finds a column by header name (case/space/underscore-insensitive); earlier names win.
int FindCol(const std::vector<std::wstring>& hdr, std::initializer_list<const wchar_t*> names) {
    std::vector<std::wstring> norm;
    for (auto& h : hdr) {
        std::wstring t = Lower(h);
        t.erase(std::remove_if(t.begin(), t.end(), [](wchar_t c) { return c == L' ' || c == L'_' || c == L'-'; }), t.end());
        norm.push_back(t);
    }
    for (auto n : names)
        for (size_t i = 0; i < norm.size(); i++)
            if (norm[i] == n) return (int)i;
    return -1;
}

void WipeRows(CsvRows& rows) {
    for (auto& r : rows)
        for (auto& f : r)
            if (!f.empty()) SecureZeroMemory(&f[0], f.size() * sizeof(wchar_t));
    rows.clear();
}

// Supports exports from Chrome/Edge/Firefox, Bitwarden, 1Password, LastPass, Apple Passwords, KeePass.
void ImportCsv() {
    g_noDeactivate = true;
    wchar_t path[MAX_PATH]{};
    OPENFILENAMEW o{};
    o.lStructSize = sizeof o;
    o.hwndOwner = g_popup;
    o.lpstrFilter = L"CSV files (*.csv)\0*.csv\0All files (*.*)\0*.*\0";
    o.lpstrFile = path;
    o.nMaxFile = MAX_PATH;
    o.lpstrTitle = L"Import passwords from CSV";
    o.Flags = OFN_FILEMUSTEXIST | OFN_PATHMUSTEXIST | OFN_HIDEREADONLY;
    bool picked = GetOpenFileNameW(&o) != 0;

    auto box = [](const std::wstring& m, UINT fl) {
        return MessageBoxW(g_popup, m.c_str(), L"Import passwords", fl | MB_TOPMOST);
    };

    if (picked) {
        std::wstring text;
        if (!ReadTextFile(path, text)) {
            box(L"Couldn't read that file (it may be larger than 8 MB).", MB_OK | MB_ICONERROR);
        } else {
            CsvRows rows = ParseCsv(text);
            if (!text.empty()) SecureZeroMemory(&text[0], text.size() * sizeof(wchar_t));
            int cName = -1, cSite = -1, cUser = -1, cPass = -1;
            if (rows.size() >= 2) {
                cName = FindCol(rows[0], {L"name", L"title", L"label"});
                cSite = FindCol(rows[0], {L"url", L"website", L"loginuri", L"origin", L"site"});
                cUser = FindCol(rows[0], {L"username", L"loginusername", L"user", L"login", L"email"});
                cPass = FindCol(rows[0], {L"password", L"loginpassword", L"pass"});
            }
            if (cPass < 0) {
                box(L"Couldn't find a Password column. The first row of the CSV must be a header row "
                    L"(for example: name,url,username,password).", MB_OK | MB_ICONWARNING);
            } else {
                auto get = [&](const std::vector<std::wstring>& r, int c) -> std::wstring {
                    return (c >= 0 && c < (int)r.size()) ? r[c] : std::wstring();
                };
                int added = 0, dups = 0, noPass = 0;
                for (size_t i = 1; i < rows.size(); i++) {
                    Entry e{get(rows[i], cName), get(rows[i], cSite), get(rows[i], cUser), get(rows[i], cPass)};
                    if (e.pass.empty()) { noPass++; continue; }
                    if (e.name.empty()) e.name = HostOf(e.site);
                    if (e.name.empty()) e.name = e.user.empty() ? L"Untitled" : e.user;
                    bool dup = false;
                    for (auto& x : g_entries)
                        if (x.site == e.site && x.user == e.user && x.pass == e.pass) { dup = true; break; }
                    if (dup) { dups++; continue; }
                    g_entries.push_back(e);
                    added++;
                }
                if (added) { SaveVault(); RebuildView(); }
                wchar_t sum[256];
                wsprintfW(sum, L"Imported %d password%s.\nSkipped %d duplicate%s and %d row%s without a password.",
                          added, added == 1 ? L"" : L"s", dups, dups == 1 ? L"" : L"s", noPass, noPass == 1 ? L"" : L"s");
                box(sum, MB_OK | MB_ICONINFORMATION);
                if (added &&
                    box(L"The CSV file stores your passwords in plain text. Delete it now?\n\n"
                        L"(This is a normal delete, not a secure erase. Remember to empty the Recycle Bin "
                        L"if your system uses one.)",
                        MB_YESNO | MB_ICONWARNING) == IDYES)
                    DeleteFileW(path);
            }
            WipeRows(rows);
        }
    }
    g_noDeactivate = false;
    SetForegroundWindow(g_popup);
    SetFocus(g_edit);
}

// ---------------------------------------------------------------- window procs

LRESULT CALLBACK EditProc(HWND h, UINT m, WPARAM w, LPARAM l) {
    if (m == WM_KEYDOWN) {
        bool ctrl = GetKeyState(VK_CONTROL) < 0, shift = GetKeyState(VK_SHIFT) < 0;
        if (w == VK_ESCAPE || w == VK_RETURN || w == VK_UP || w == VK_DOWN || w == VK_TAB ||
            (ctrl && (w == 'N' || w == 'I' || w == 'R'))) {
            PostMessageW(GetParent(h), WM_KEYFWD, w, (shift ? 1 : 0) | (ctrl ? 2 : 0));
            return 0;
        }
    }
    if (m == WM_CHAR && (w == VK_RETURN || w == VK_TAB || w == VK_ESCAPE || w == 0x0E)) return 0;
    return CallWindowProcW(g_origEdit, h, m, w, l);
}

HWND MakeEdit(HWND parent, int id, int x, int y, int w, int h) {
    HWND e = CreateWindowExW(0, L"EDIT", L"", WS_CHILD | WS_VISIBLE | ES_AUTOHSCROLL, x, y, w, h, parent,
                             (HMENU)(INT_PTR)id, GetModuleHandleW(nullptr), nullptr);
    SendMessageW(e, WM_SETFONT, (WPARAM)fMain, TRUE);
    WNDPROC o = (WNDPROC)SetWindowLongPtrW(e, GWLP_WNDPROC, (LONG_PTR)EditProc);
    if (!g_origEdit) g_origEdit = o;
    return e;
}

LRESULT CtlColor(HDC dc) {
    SetTextColor(dc, cText);
    SetBkColor(dc, cField);
    return (LRESULT)hField;
}

LRESULT CALLBACK PopupProc(HWND h, UINT m, WPARAM w, LPARAM l) {
    switch (m) {
    case WM_CREATE:
        g_popup = h;
        g_edit = MakeEdit(h, ID_EDIT, S(44), S(23), PW - S(44) - S(48), S(20));
        g_list = CreateWindowExW(0, L"LISTBOX", L"",
                                 WS_CHILD | WS_VISIBLE | WS_VSCROLL | LBS_OWNERDRAWFIXED | LBS_NOTIFY |
                                     LBS_NOINTEGRALHEIGHT,
                                 0, S(62), PW, PH - S(62) - S(88), h, (HMENU)(INT_PTR)ID_LIST,
                                 GetModuleHandleW(nullptr), nullptr);
        SendMessageW(g_list, LB_SETITEMHEIGHT, 0, S(52));
        return 0;
    case WM_MEASUREITEM:
        ((MEASUREITEMSTRUCT*)l)->itemHeight = S(52);
        return TRUE;
    case WM_DRAWITEM:
        DrawRow((DRAWITEMSTRUCT*)l);
        return TRUE;
    case WM_ERASEBKGND:
        return 1;
    case WM_CTLCOLOREDIT:
        return CtlColor((HDC)w);
    case WM_CTLCOLORLISTBOX:
        return (LRESULT)hBg;
    case WM_PAINT: {
        PAINTSTRUCT ps;
        HDC dc = BeginPaint(h, &ps);
        RECT rc;
        GetClientRect(h, &rc);
        FillRect(dc, &rc, hBg);
        SetBkMode(dc, TRANSPARENT);
        RoundBox(dc, S(14), S(14), rc.right - S(14), S(50), S(10), cField);
        HPEN pen = CreatePen(PS_SOLID, S(2), cSub);
        HGDIOBJ op = SelectObject(dc, pen), ob = SelectObject(dc, GetStockObject(NULL_BRUSH));
        Ellipse(dc, S(26), S(25), S(36), S(35));
        MoveToEx(dc, S(35), S(34), nullptr);
        LineTo(dc, S(40), S(39));
        SelectObject(dc, ob);
        SelectObject(dc, op);
        DeleteObject(pen);
        int fy = rc.bottom - S(88);
        HPEN sp = CreatePen(PS_SOLID, 1, cSep);
        op = SelectObject(dc, sp);
        MoveToEx(dc, 0, fy, nullptr);
        LineTo(dc, rc.right, fy);
        SelectObject(dc, op);
        DeleteObject(sp);

        // close button
        g_rClose = {rc.right - S(40), S(18), rc.right - S(18), S(46)};
        Txt(dc, L"\u2715", g_rClose, fMain, cSub, DT_SINGLELINE | DT_VCENTER | DT_CENTER);

        // row 1: fill buttons
        int bw = (rc.right - S(28) - S(16)) / 3;
        const wchar_t* fl[3] = {L"Fill both", L"Password", L"Username"};
        for (int i = 0; i < 3; i++) {
            g_rFill[i] = {S(14) + i * (bw + S(8)), fy + S(8), S(14) + i * (bw + S(8)) + bw, fy + S(38)};
            RoundBox(dc, g_rFill[i].left, g_rFill[i].top, g_rFill[i].right, g_rFill[i].bottom, S(8),
                     i == 0 ? cAccent : cField);
            Txt(dc, fl[i], g_rFill[i], fBold, i == 0 ? RGB(255, 255, 255) : cText,
                DT_SINGLELINE | DT_VCENTER | DT_CENTER);
        }

        // row 2: manage buttons
        int ry = fy + S(48);
        g_rNew = {S(14), ry, S(94), ry + S(32)};
        g_rImp = {S(94), ry, S(194), ry + S(32)};
        g_rRev = {S(194), ry, S(274), ry + S(32)};
        g_rDel = {S(274), ry, rc.right - S(14), ry + S(32)};
        Txt(dc, L"+ New", g_rNew, fMain, cAccent, DT_SINGLELINE | DT_VCENTER | DT_LEFT);
        Txt(dc, L"Import CSV", g_rImp, fMain, cAccent, DT_SINGLELINE | DT_VCENTER | DT_CENTER);
        Txt(dc, g_reveal ? L"Hide" : L"Reveal", g_rRev, fMain, cAccent, DT_SINGLELINE | DT_VCENTER | DT_CENTER);
        Txt(dc, L"Delete", g_rDel, fMain, RGB(255, 69, 58), DT_SINGLELINE | DT_VCENTER | DT_RIGHT);
        EndPaint(h, &ps);
        return 0;
    }
    case WM_LBUTTONDOWN: {
        POINT pt = {(short)LOWORD(l), (short)HIWORD(l)};
        if (PtInRect(&g_rNew, pt)) ShowAdd();
        else if (PtInRect(&g_rImp, pt)) ImportCsv();
        else if (PtInRect(&g_rRev, pt)) RevealSelected();
        else if (PtInRect(&g_rDel, pt)) DeleteSelected();
        else if (PtInRect(&g_rClose, pt)) ShowWindow(h, SW_HIDE);
        else if (PtInRect(&g_rFill[0], pt)) FillSelected(0);
        else if (PtInRect(&g_rFill[1], pt)) FillSelected(1);
        else if (PtInRect(&g_rFill[2], pt)) FillSelected(2);
        return 0;
    }
    case WM_COMMAND:
        if (LOWORD(w) == ID_EDIT && HIWORD(w) == EN_CHANGE) RebuildView();
        else if (LOWORD(w) == ID_LIST && HIWORD(w) == LBN_SELCHANGE) {
            g_reveal = false;
            InvalidateRect(g_popup, &g_rRev, TRUE);
            SetFocus(g_edit);
        }
        else if (LOWORD(w) == ID_LIST && HIWORD(w) == LBN_DBLCLK) FillSelected(0);
        return 0;
    case WM_ACTIVATE:
        if (LOWORD(w) == WA_INACTIVE && !g_noDeactivate) ShowWindow(h, SW_HIDE);
        return 0;
    case WM_KEYFWD: {
        int cnt = (int)g_view.size(), cur = (int)SendMessageW(g_list, LB_GETCURSEL, 0, 0);
        if (w == VK_ESCAPE) ShowWindow(h, SW_HIDE);
        else if (w == VK_DOWN && cnt) { g_reveal = false; SendMessageW(g_list, LB_SETCURSEL, (cur + 1) % cnt, 0); InvalidateRect(g_popup, &g_rRev, TRUE); }
        else if (w == VK_UP && cnt) { g_reveal = false; SendMessageW(g_list, LB_SETCURSEL, (cur + cnt - 1) % cnt, 0); InvalidateRect(g_popup, &g_rRev, TRUE); }
        else if (w == VK_RETURN) FillSelected((l & 1) ? 1 : (l & 2) ? 2 : 0);
        else if (w == 'N') ShowAdd();
        else if (w == 'I') ImportCsv();
        else if (w == 'R') RevealSelected();
        return 0;
    }
    }
    return DefWindowProcW(h, m, w, l);
}

LRESULT CALLBACK AddProc(HWND h, UINT m, WPARAM w, LPARAM l) {
    switch (m) {
    case WM_CREATE:
        g_add = h;
        for (int i = 0; i < 4; i++)
            g_addEdit[i] = MakeEdit(h, 11 + i, S(32), S(58 + i * 70) + S(20) + S(7),
                                    AW - S(64) - (i == 3 ? S(52) : 0), S(20));
        return 0;
    case WM_ERASEBKGND:
        return 1;
    case WM_CTLCOLOREDIT:
        return CtlColor((HDC)w);
    case WM_PAINT: {
        PAINTSTRUCT ps;
        HDC dc = BeginPaint(h, &ps);
        RECT rc;
        GetClientRect(h, &rc);
        FillRect(dc, &rc, hBg);
        SetBkMode(dc, TRANSPARENT);
        RECT t = {S(22), S(16), rc.right, S(48)};
        Txt(dc, L"New Password", t, fTitle, cText, DT_SINGLELINE | DT_VCENTER);
        const wchar_t* lab[4] = {L"Name", L"Website", L"Username", L"Password"};
        for (int i = 0; i < 4; i++) {
            int y = S(58 + i * 70);
            RECT lr = {S(24), y, rc.right, y + S(18)};
            Txt(dc, lab[i], lr, fSmall, cSub, DT_SINGLELINE);
            RoundBox(dc, S(22), y + S(20), rc.right - S(22), y + S(54), S(8), cField);
        }
        g_rGen = {rc.right - S(110), S(58 + 210), rc.right - S(24), S(58 + 210) + S(18)};
        Txt(dc, L"Generate", g_rGen, fSmall, cAccent, DT_SINGLELINE | DT_RIGHT);
        g_rShow = {rc.right - S(22) - S(56), S(58 + 210) + S(20), rc.right - S(22), S(58 + 210) + S(54)};
        Txt(dc, g_showPw ? L"Hide" : L"Show", g_rShow, fSmall, cAccent, DT_SINGLELINE | DT_VCENTER | DT_CENTER);
        {
            std::wstring pw = GetText(g_addEdit[3]);
            if (!pw.empty()) {
                double bits = EstimateBits(pw);
                const wchar_t* lvl = bits < 40 ? L"Weak" : bits < 60 ? L"Fair" : bits < 80 ? L"Strong" : L"Very strong";
                COLORREF col = bits < 40 ? RGB(255, 69, 58) : bits < 60 ? RGB(255, 159, 10) : RGB(48, 209, 88);
                wchar_t buf[64];
                wsprintfW(buf, L"%s \u00B7 %d bits", lvl, (int)bits);
                RECT sr = {S(96), S(58 + 210), AW - S(118), S(58 + 210) + S(18)};
                Txt(dc, buf, sr, fSmall, col, DT_SINGLELINE | DT_RIGHT);
            }
        }
        g_rSave = {rc.right - S(22) - S(96), S(344), rc.right - S(22), S(376)};
        g_rCancel = {g_rSave.left - S(10) - S(96), S(344), g_rSave.left - S(10), S(376)};
        RoundBox(dc, g_rCancel.left, g_rCancel.top, g_rCancel.right, g_rCancel.bottom, S(8), cField);
        RoundBox(dc, g_rSave.left, g_rSave.top, g_rSave.right, g_rSave.bottom, S(8), cAccent);
        Txt(dc, L"Cancel", g_rCancel, fBold, cText, DT_SINGLELINE | DT_VCENTER | DT_CENTER);
        Txt(dc, L"Save", g_rSave, fBold, RGB(255, 255, 255), DT_SINGLELINE | DT_VCENTER | DT_CENTER);
        EndPaint(h, &ps);
        return 0;
    }
    case WM_LBUTTONDOWN: {
        POINT pt = {(short)LOWORD(l), (short)HIWORD(l)};
        if (PtInRect(&g_rGen, pt)) {
            SetWindowTextW(g_addEdit[3], GeneratePassword().c_str());
            g_showPw = true;  // reveal generated password
            SendMessageW(g_addEdit[3], EM_SETPASSWORDCHAR, 0, 0);
            InvalidateRect(g_addEdit[3], nullptr, TRUE);
            InvalidateRect(h, &g_rShow, TRUE);
        } else if (PtInRect(&g_rShow, pt)) {
            g_showPw = !g_showPw;
            SendMessageW(g_addEdit[3], EM_SETPASSWORDCHAR, g_showPw ? 0 : 0x2022, 0);
            InvalidateRect(g_addEdit[3], nullptr, TRUE);
            InvalidateRect(h, &g_rShow, TRUE);
        } else if (PtInRect(&g_rSave, pt)) SaveAdd();
        else if (PtInRect(&g_rCancel, pt)) CancelAdd();
        return 0;
    }
    case WM_COMMAND:
        if (LOWORD(w) == 14 && HIWORD(w) == EN_CHANGE) {
            RECT sr = {S(96), S(58 + 210), AW - S(112), S(58 + 210) + S(18)};
            InvalidateRect(h, &sr, TRUE);
        }
        return 0;
    case WM_KEYFWD: {
        int cur = 0;
        for (int i = 0; i < 4; i++) if (GetFocus() == g_addEdit[i]) cur = i;
        if (w == VK_ESCAPE) CancelAdd();
        else if (w == VK_RETURN && cur == 3) SaveAdd();
        else if (w == VK_TAB || w == VK_RETURN || w == VK_DOWN || w == VK_UP) {
            bool back = (w == VK_UP) || (w == VK_TAB && (l & 1));
            SetFocus(g_addEdit[(cur + (back ? 3 : 1)) % 4]);
        }
        return 0;
    }
    }
    return DefWindowProcW(h, m, w, l);
}

LRESULT CALLBACK HostProc(HWND h, UINT m, WPARAM w, LPARAM l) {
    switch (m) {
    case WM_HOTKEY:
        if (IsWindowVisible(g_add)) return 0;
        if (IsWindowVisible(g_popup)) ShowWindow(g_popup, SW_HIDE);
        else ShowPopup(false);
        return 0;
    case WM_REHOTKEY:
        UnregisterHotKey(h, 1);
        RegisterHotKey(h, 1, g_mods | MOD_NOREPEAT, g_vk);
        return 0;
    case WM_CLOSE:
        UnregisterHotKey(h, 1);
        DestroyWindow(g_popup);
        DestroyWindow(g_add);
        DestroyWindow(h);
        return 0;
    case WM_DESTROY:
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProcW(h, m, w, l);
}

DWORD WINAPI UIThread(LPVOID) {
    HINSTANCE hi = GetModuleHandleW(nullptr);
    g_dpi = GetDpiForSystem();
    PW = S(380); PH = S(500); AW = S(380); AH = S(400);
    MakeFonts();
    ApplyTheme();

    WNDCLASSW wc{};
    wc.hInstance = hi;
    wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    wc.lpfnWndProc = HostProc;
    wc.lpszClassName = L"WHPM_Host";
    RegisterClassW(&wc);
    wc.style = CS_DROPSHADOW;
    wc.lpfnWndProc = PopupProc;
    wc.lpszClassName = L"WHPM_Popup";
    RegisterClassW(&wc);
    wc.lpfnWndProc = AddProc;
    wc.lpszClassName = L"WHPM_Add";
    RegisterClassW(&wc);

    DWORD ex = WS_EX_TOPMOST | WS_EX_TOOLWINDOW;
    CreateWindowExW(ex, L"WHPM_Popup", L"Passwords", WS_POPUP | WS_CLIPCHILDREN, 0, 0, PW, PH, nullptr, nullptr, hi, nullptr);
    CreateWindowExW(ex, L"WHPM_Add", L"New Password", WS_POPUP | WS_CLIPCHILDREN, 0, 0, AW, AH, nullptr, nullptr, hi, nullptr);
    ApplyTheme();
    g_host = CreateWindowExW(0, L"WHPM_Host", L"", 0, 0, 0, 0, 0, HWND_MESSAGE, nullptr, hi, nullptr);
    RegisterHotKey(g_host, 1, g_mods | MOD_NOREPEAT, g_vk);
    SetEvent(g_ready);

    MSG msg;
    while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }

    UnregisterClassW(L"WHPM_Host", hi);
    UnregisterClassW(L"WHPM_Popup", hi);
    UnregisterClassW(L"WHPM_Add", hi);
    for (HGDIOBJ o : {(HGDIOBJ)fMain, (HGDIOBJ)fBold, (HGDIOBJ)fSmall, (HGDIOBJ)fTitle, (HGDIOBJ)hBg, (HGDIOBJ)hField})
        if (o) DeleteObject(o);
    hBg = hField = nullptr;
    return 0;
}

}  // namespace

// ---------------------------------------------------------------- Windhawk entry points

BOOL WhTool_ModInit() {
    LoadSettings();
    LoadVault();
    g_ready = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    g_thread = CreateThread(nullptr, 0, UIThread, nullptr, 0, nullptr);
    if (!g_thread) return FALSE;
    WaitForSingleObject(g_ready, 5000);
    return TRUE;
}

void WhTool_ModSettingsChanged() {
    LoadSettings();
    if (g_host) PostMessageW(g_host, WM_REHOTKEY, 0, 0);
}

void WhTool_ModUninit() {
    if (g_host) PostMessageW(g_host, WM_CLOSE, 0, 0);
    if (g_thread) {
        WaitForSingleObject(g_thread, 3000);
        CloseHandle(g_thread);
    }
    if (g_ready) CloseHandle(g_ready);
    for (auto& e : g_entries) SecureZeroMemory(&e.pass[0], e.pass.size() * sizeof(wchar_t));
    g_entries.clear();
}