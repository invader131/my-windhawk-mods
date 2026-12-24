// ===== 00_meta.inc =====
// ==WindhawkMod==
// @id              arke-file-dialog
// @name            Arke-style File Dialog
// @description     Replaces the Windows Open and Save As dialogs with a file panel styled after Arke
// @version         1.0.0
// @author          invader131
// @include         *
// @architecture    x86
// @architecture    x86-64
// @compilerOptions -lcomdlg32 -lole32 -loleaut32 -lshlwapi -lshell32 -lgdi32 -luser32 -ldwmapi -luxtheme -lcomctl32 -lgdiplus -ladvapi32 -lmsimg32 -luuid
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Arke-style File Dialog

Replaces the standard Windows **Open** and **Save As** dialogs (the legacy
`GetOpenFileName` / `GetSaveFileName` calls and the modern `IFileOpenDialog` /
`IFileSaveDialog` COM dialogs) with a file panel styled after
[Arke](https://github.com/Koimsurai/Arke): Arke's colors, Segoe UI Variable Text,
8/12 px radii, Arke's orange accent, the frame + paper layout and the sidebar.

- Attaches as a **sheet** under the calling window's title bar (or centers
  itself when the window is too small or unavailable).
- Sidebar: your Arke **Favorites** and **Pinned** folders (read live from
  `%APPDATA%\Arke\settings.json`) and **This PC** with its drives.
- Details list with Name, Date modified, Type and Size, folders first, hidden
  files shown (like Arke), type-ahead selection, multi-select for Open.
- Breadcrumb path bar; click a segment to jump, click the empty end (or Ctrl+L)
  to type a path. Backspace / Alt+Left go up.
- Save: filename field with the name pre-selected, file-type dropdown that also
  picks the default extension, New folder (Ctrl+Shift+N), inline errors, and an
  Arke-style "Replace" confirmation before overwriting.
- Open: single or multiple files, file-type filters, folder picker mode
  (`FOS_PICKFOLDERS` / `Select Folder`).
- Keyboard: Enter accepts (on a folder: enters it), Esc cancels, Tab moves
  between the fields, list and buttons, arrows / Home / End / PageUp / PageDown
  move in the list, F5 refreshes, type a name to jump to it.
- Light and dark follow Windows (`AppsUseLightTheme`).

Apps that add their own options to the dialog (`IFileDialogCustomize`, e.g.
REAPER's Save project options) get them drawn inside the panel as a block above
the buttons: checkboxes, drop-downs, edit boxes and buttons, with the program's
own defaults and the program notified when they change. Apps that ask for
features the panel does not implement fall back to the standard dialog when
**Use the standard dialog when the app asks for features the panel doesn't
support** is on: old-style dialog templates and hook procedures,
`IFileDialog2`, property stores, custom item filters. Apps that run elevated
are handled too: the panel is drawn inside the app's own process, so there is
no integrity-level boundary.

The panel runs in every process, so the mod's **Advanced** process list is the
place to exclude a program if one misbehaves.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- openDialogs: true
  $name: Replace Open dialogs
  $description: Replace the standard Open dialog (GetOpenFileName and IFileOpenDialog).
- saveDialogs: true
  $name: Replace Save As dialogs
  $description: Replace the standard Save As dialog (GetSaveFileName and IFileSaveDialog).
- sheet: true
  $name: Attach as a sheet under the window's title bar
  $description: >-
    Show the panel attached to the parent window's top edge, like a macOS sheet.
    When off, or when the window is too small, the panel is centered on the window.
- useArke: true
  $name: Use Arke's favorites, pinned folders and interface scale
  $description: >-
    Read the Favorites and Pinned folders, and the interface scale, from Arke's
    settings (%APPDATA%\Arke\settings.json) each time a dialog opens.
- uiScale: 110
  $name: Interface scale (%)
  $description: >-
    Scales the panel on top of the Windows DPI scale. Used when Arke settings
    are not read. Arke's default is 110.
- rememberFolder: true
  $name: Remember the last folder per program
  $description: >-
    A dialog without a starting folder opens the folder last used for saving or
    opening in that program. Otherwise Documents is used.
- showHidden: true
  $name: Show hidden files
  $description: List files with the hidden or system attribute, as Arke does by default.
- fallback: true
  $name: Use the standard dialog for unsupported features
  $description: >-
    When an application asks for something the panel cannot show (IFileDialog2, a
    property store, an item filter, a custom dialog template or hook procedure),
    show the standard Windows dialog instead. Turning this off ignores those
    requests and shows the panel anyway.
*/
// ==/WindhawkModSettings==

// ===== 10_common.inc =====
#include <windhawk_api.h>
#include <windhawk_utils.h>
#include <windows.h>
#include <shlobj.h>
#include <shobjidl.h>
#include <shlwapi.h>
#include <shellapi.h>
#include <commdlg.h>
#include <dwmapi.h>
#include <uxtheme.h>
#include <commctrl.h>
#include <cwctype>
#include <map>
#include <atomic>
#include <gdiplus.h>
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <functional>
#include <string>
#include <unordered_map>
#include <vector>

namespace afd {

using std::wstring;
using std::vector;

// ---------------------------------------------------------------- GUIDs (self-contained)

static const GUID kIID_IUnknown = {0x00000000, 0x0000, 0x0000, {0xC0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x46}};
static const GUID kIID_IClassFactory = {0x00000001, 0x0000, 0x0000, {0xC0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x46}};
static const GUID kIID_IModalWindow = {0xb4db1657, 0x70d7, 0x485e, {0x8e, 0x3e, 0x6f, 0xcb, 0x5a, 0x5c, 0x18, 0x02}};
static const GUID kIID_IFileDialog = {0x42f85136, 0xdb7e, 0x439c, {0x85, 0xf1, 0xe4, 0x07, 0x5d, 0x13, 0x5f, 0xc8}};
static const GUID kIID_IFileOpenDialog = {0xd57c7288, 0xd4ad, 0x4768, {0xbe, 0x02, 0x9d, 0x96, 0x95, 0x32, 0xd9, 0x60}};
static const GUID kIID_IFileSaveDialog = {0x84bccd23, 0x5fde, 0x4cdb, {0xae, 0xa4, 0xaf, 0x64, 0xb8, 0x3d, 0x78, 0xab}};
static const GUID kCLSID_FileOpenDialog = {0xdc1c5a9c, 0xe88a, 0x4dde, {0xa5, 0xa1, 0x60, 0xf8, 0x2a, 0x20, 0xae, 0xf7}};
static const GUID kCLSID_FileSaveDialog = {0xc0b4e2f3, 0xba21, 0x4773, {0x8d, 0xba, 0x33, 0x5e, 0xc9, 0x46, 0xeb, 0x8b}};

static bool IsOurClsid(REFCLSID c) {
    return IsEqualGUID(c, kCLSID_FileOpenDialog) || IsEqualGUID(c, kCLSID_FileSaveDialog);
}

// ---------------------------------------------------------------- settings

static bool g_cfgOpen = true;
static bool g_cfgSave = true;
static bool g_cfgSheet = true;
static bool g_cfgUseArke = true;
static bool g_cfgRemember = true;
static bool g_cfgShowHidden = true;
static bool g_cfgFallback = true;
static int g_cfgUiScale = 110;

static void LoadSettings() {
    g_cfgOpen = Wh_GetIntSetting(L"openDialogs", 0) != 0;
    g_cfgSave = Wh_GetIntSetting(L"saveDialogs", 0) != 0;
    g_cfgSheet = Wh_GetIntSetting(L"sheet", 0) != 0;
    g_cfgUseArke = Wh_GetIntSetting(L"useArke", 0) != 0;
    g_cfgRemember = Wh_GetIntSetting(L"rememberFolder", 0) != 0;
    g_cfgShowHidden = Wh_GetIntSetting(L"showHidden", 0) != 0;
    g_cfgFallback = Wh_GetIntSetting(L"fallback", 0) != 0;
    g_cfgUiScale = Wh_GetIntSetting(L"uiScale");
    if (g_cfgUiScale < 60 || g_cfgUiScale > 250) g_cfgUiScale = 110;
}

// TEMP DEBUG (remove before release): appends to the file named by %ARKE_DBG%
static void Dbg(int tag, long a = 0, long b = 0, long c = 0) {
    wchar_t path[MAX_PATH];
    DWORD n = GetEnvironmentVariableW(L"ARKE_DBG", path, MAX_PATH);
    if (!n || n >= MAX_PATH) return;
    HANDLE h = CreateFileW(path, FILE_APPEND_DATA, FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr, OPEN_ALWAYS,
                           FILE_ATTRIBUTE_NORMAL, nullptr);
    if (h == INVALID_HANDLE_VALUE) return;
    wchar_t buf[220];
    int len = wsprintfW(buf, L"p=%lu t=%lu ms=%lu tag=%d a=%ld b=%ld c=%ld\r\n", GetCurrentProcessId(),
                        GetCurrentThreadId(), GetTickCount(), tag, a, b, c);
    DWORD wr = 0;
    WriteFile(h, buf, (DWORD)len * sizeof(wchar_t), &wr, nullptr);
    CloseHandle(h);
}

// ---------------------------------------------------------------- strings & paths

static wstring Lower(wstring s) {
    for (auto& c : s) c = (wchar_t)towlower(c);
    return s;
}

static wstring Trim(const wstring& s) {
    size_t a = 0, b = s.size();
    while (a < b && (s[a] == L' ' || s[a] == L'\t' || s[a] == L'\r' || s[a] == L'\n')) a++;
    while (b > a && (s[b - 1] == L' ' || s[b - 1] == L'\t' || s[b - 1] == L'\r' || s[b - 1] == L'\n')) b--;
    return s.substr(a, b - a);
}

static wstring FormatWinError(DWORD e) {
    wchar_t* msg = nullptr;
    wstring out;
    if (FormatMessageW(FORMAT_MESSAGE_ALLOCATE_BUFFER | FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS,
                       nullptr, e, 0, (LPWSTR)&msg, 0, nullptr) &&
        msg) {
        out = Trim(msg);
        LocalFree(msg);
    }
    return out;
}

static bool StartsWithNoCase(const wstring& s, const wstring& prefix) {
    return s.size() >= prefix.size() && _wcsnicmp(s.c_str(), prefix.c_str(), prefix.size()) == 0;
}

static bool EndsWithNoCase(const wstring& s, const wstring& suffix) {
    return s.size() >= suffix.size() &&
           _wcsnicmp(s.c_str() + s.size() - suffix.size(), suffix.c_str(), suffix.size()) == 0;
}

static bool IsSep(wchar_t c) { return c == L'\\' || c == L'/'; }

static wstring StripTrailingSep(wstring p) {
    while (p.size() > 1 && IsSep(p.back())) {
        // Keep "C:\" as is.
        if (p.size() == 3 && p[1] == L':') break;
        p.pop_back();
    }
    return p;
}

static wstring LeafOf(const wstring& path) {
    wstring p = StripTrailingSep(path);
    size_t i = p.find_last_of(L"\\/");
    return i == wstring::npos ? p : p.substr(i + 1);
}

static wstring ParentPath(const wstring& folder) {
    wstring p = StripTrailingSep(folder);
    if (p.size() <= 3 && p.size() >= 2 && p[1] == L':') return p;  // drive root is its own parent
    size_t i = p.find_last_of(L"\\/");
    if (i == wstring::npos) return p;
    if (i == 2 && p[1] == L':') return p.substr(0, 3);
    return p.substr(0, i);
}

static bool IsAbsPath(const wstring& p) {
    if (p.size() >= 3 && iswalpha(p[0]) && p[1] == L':' && IsSep(p[2])) return true;
    if (p.size() >= 2 && IsSep(p[0]) && IsSep(p[1])) return true;  // UNC
    return false;
}

static bool IsRootPath(const wstring& p) {
    wstring s = StripTrailingSep(p);
    return (s.size() == 2 && s[1] == L':') || (s.size() == 3 && s[1] == L':' && IsSep(s[2]));
}

static wstring NormalizeSeps(wstring p) {
    for (auto& c : p) if (c == L'/') c = L'\\';
    return p;
}

static wstring FullPath(const wstring& folder, const wstring& name) {
    wstring combined;
    if (name.empty()) combined = folder;
    else if (IsAbsPath(name)) combined = NormalizeSeps(name);
    else {
        combined = StripTrailingSep(folder);
        if (!combined.empty() && !IsSep(combined.back())) combined += L'\\';
        combined += NormalizeSeps(name);
    }
    wchar_t buf[1024];
    DWORD n = GetFullPathNameW(combined.c_str(), 1024, buf, nullptr);
    if (n == 0 || n >= 1024) return StripTrailingSep(combined);
    return StripTrailingSep(wstring(buf, n));
}

static wstring ExtOf(const wstring& name) {
    wstring leaf = LeafOf(name);
    size_t dot = leaf.find_last_of(L'.');
    if (dot == wstring::npos || dot == 0) return L"";
    return Lower(leaf.substr(dot));
}

static DWORD AttrOf(const wstring& path) {
    return GetFileAttributesW(path.c_str());
}

static bool PathExists(const wstring& path) {
    return AttrOf(path) != INVALID_FILE_ATTRIBUTES;
}

static bool DirExists(const wstring& path) {
    DWORD a = AttrOf(path);
    return a != INVALID_FILE_ATTRIBUTES && (a & FILE_ATTRIBUTE_DIRECTORY);
}

static bool FileExists(const wstring& path) {
    DWORD a = AttrOf(path);
    return a != INVALID_FILE_ATTRIBUTES && !(a & FILE_ATTRIBUTE_DIRECTORY);
}

static wstring ExpandEnv(const wstring& s) {
    if (s.find(L'%') == wstring::npos) return s;
    wchar_t buf[1024];
    DWORD n = ExpandEnvironmentStringsW(s.c_str(), buf, 1024);
    if (n == 0 || n > 1024) return s;
    return wstring(buf);
}

static wstring SpecialFolder(int csidl) {
    wchar_t buf[MAX_PATH];
    if (SUCCEEDED(SHGetFolderPathW(nullptr, csidl, nullptr, 0, buf))) return buf;
    return L"";
}

static wstring ExeNameLower() {
    wchar_t buf[1024];
    DWORD n = GetModuleFileNameW(nullptr, buf, 1024);
    if (!n || n >= 1024) return L"app";
    wstring name = LeafOf(wstring(buf, n));
    name = Lower(name);
    for (auto& c : name) {
        if (c == L'\\' || c == L'/' || c == L':' || c == L'*' || c == L'?' || c == L'"' || c == L'<' || c == L'>' || c == L'|')
            c = L'_';
    }
    return name.empty() ? L"app" : name;
}

static bool WildcardMatch(const wchar_t* pat, const wchar_t* str) {
    if (*pat == 0) return *str == 0;
    if (*pat == L'*') {
        while (pat[1] == L'*') pat++;
        for (const wchar_t* s = str;; s++) {
            if (WildcardMatch(pat + 1, s)) return true;
            if (*s == 0) return false;
        }
    }
    if (*str == 0) return false;
    if (*pat == L'?' || towlower(*pat) == towlower(*str)) return WildcardMatch(pat + 1, str + 1);
    return false;
}

static bool MatchesSpec(const wstring& spec, const wstring& name) {
    if (spec.empty() || spec == L"*" || spec == L"*.*") return true;
    size_t i = 0;
    while (i <= spec.size()) {
        size_t j = spec.find(L';', i);
        if (j == wstring::npos) j = spec.size();
        wstring pat = Trim(spec.substr(i, j - i));
        if (!pat.empty() && pat != L"*.*" && pat != L"*") {
            if (WildcardMatch(pat.c_str(), name.c_str())) return true;
        } else if (!pat.empty()) {
            return true;
        }
        i = j + 1;
    }
    return false;
}

// Extension a filter's patterns suggest as its default (first pattern like *.ext), without the dot.
static wstring SpecDefaultExt(const wstring& spec) {
    size_t i = 0;
    while (i < spec.size()) {
        size_t j = spec.find(L';', i);
        if (j == wstring::npos) j = spec.size();
        wstring pat = Trim(spec.substr(i, j - i));
        if (pat.size() > 2 && pat[0] == L'*' && pat[1] == L'.') {
            wstring ext = pat.substr(2);
            if (ext.find_first_of(L"*?") == wstring::npos) return Lower(ext);
        }
        i = j + 1;
    }
    return L"";
}

// ---------------------------------------------------------------- tiny JSON reader (Arke settings)

static bool ReadUtf8File(const wstring& path, std::string& out) {
    HANDLE h = CreateFileW(path.c_str(), GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr,
                           OPEN_EXISTING, 0, nullptr);
    if (h == INVALID_HANDLE_VALUE) return false;
    LARGE_INTEGER sz{};
    if (!GetFileSizeEx(h, &sz) || sz.QuadPart > 32 * 1024 * 1024) {
        CloseHandle(h);
        return false;
    }
    out.resize((size_t)sz.QuadPart);
    DWORD got = 0;
    BOOL ok = out.empty() ? TRUE : ReadFile(h, &out[0], (DWORD)out.size(), &got, nullptr);
    CloseHandle(h);
    return ok && got == out.size();
}

// Position just after `"key" :` at the top level of the text (or anywhere for our small file).
static bool JsonAfterKey(const std::string& s, const char* key, size_t& pos) {
    std::string needle = std::string("\"") + key + "\"";
    size_t i = 0;
    while ((i = s.find(needle, i)) != std::string::npos) {
        size_t j = i + needle.size();
        while (j < s.size() && (s[j] == ' ' || s[j] == '\t' || s[j] == '\r' || s[j] == '\n')) j++;
        if (j >= s.size() || s[j] != ':') {
            i += needle.size();
            continue;
        }
        j++;
        while (j < s.size() && (s[j] == ' ' || s[j] == '\t' || s[j] == '\r' || s[j] == '\n')) j++;
        // Skip nested keys: we only accept a key followed by an array or a number.
        if (j < s.size() && (s[j] == '[' || s[j] == '-' || (s[j] >= '0' && s[j] <= '9'))) {
            pos = j;
            return true;
        }
        i += needle.size();
    }
    return false;
}

static void JsonUnescape(const std::string& s, size_t& i, wstring& out) {
    while (i < s.size() && s[i] != '"') {
        unsigned char c = (unsigned char)s[i];
        if (c != '\\') {
            // Decode UTF-8 sequence.
            int len = c < 0x80 ? 1 : (c >> 5) == 6 ? 2 : (c >> 4) == 14 ? 3 : 4;
            if (i + len > s.size()) break;
            wchar_t wc = 0;
            if (len == 1) wc = c;
            else if (len == 2) wc = (wchar_t)(((c & 0x1F) << 6) | (s[i + 1] & 0x3F));
            else if (len == 3) wc = (wchar_t)(((c & 0x0F) << 12) | ((s[i + 1] & 0x3F) << 6) | (s[i + 2] & 0x3F));
            else {
                unsigned cp = ((c & 0x07) << 18) | ((s[i + 1] & 0x3F) << 12) | ((s[i + 2] & 0x3F) << 6) | (s[i + 3] & 0x3F);
                i += 4;
                if (cp >= 0x10000) {
                    cp -= 0x10000;
                    out += (wchar_t)(0xD800 + (cp >> 10));
                    out += (wchar_t)(0xDC00 + (cp & 0x3FF));
                } else {
                    out += (wchar_t)cp;
                }
                continue;
            }
            out += wc;
            i += len;
            continue;
        }
        i++;
        if (i >= s.size()) break;
        char e = s[i++];
        switch (e) {
            case 'n': out += L'\n'; break;
            case 'r': out += L'\r'; break;
            case 't': out += L'\t'; break;
            case 'b': out += L'\b'; break;
            case 'f': out += L'\f'; break;
            case 'u': {
                if (i + 4 > s.size()) break;
                auto hex4 = [&](size_t at, unsigned& v) {
                    v = 0;
                    for (int k = 0; k < 4; k++) {
                        char h = s[at + k];
                        v <<= 4;
                        if (h >= '0' && h <= '9') v |= (unsigned)(h - '0');
                        else if (h >= 'a' && h <= 'f') v |= (unsigned)(h - 'a' + 10);
                        else if (h >= 'A' && h <= 'F') v |= (unsigned)(h - 'A' + 10);
                        else return false;
                    }
                    return true;
                };
                unsigned cp = 0;
                hex4(i, cp);
                i += 4;
                // Surrogate pair: \uD83D\uDE00 -> one code point.
                if (cp >= 0xD800 && cp <= 0xDBFF && i + 6 <= s.size() && s[i] == '\\' && s[i + 1] == 'u') {
                    unsigned lo = 0;
                    if (hex4(i + 2, lo) && lo >= 0xDC00 && lo <= 0xDFFF) {
                        cp = 0x10000 + ((cp - 0xD800) << 10) + (lo - 0xDC00);
                        i += 6;
                    }
                }
                if (cp >= 0x10000) {
                    cp -= 0x10000;
                    out += (wchar_t)(0xD800 + (cp >> 10));
                    out += (wchar_t)(0xDC00 + (cp & 0x3FF));
                } else {
                    out += (wchar_t)cp;
                }
                break;
            }
            default: out += (wchar_t)e; break;
        }
    }
}

static bool JsonStringArray(const std::string& doc, const char* key, vector<wstring>& out) {
    size_t i = 0;
    if (!JsonAfterKey(doc, key, i) || doc[i] != '[') return false;
    i++;
    while (i < doc.size()) {
        while (i < doc.size() && (doc[i] == ' ' || doc[i] == ',' || doc[i] == '\r' || doc[i] == '\n' || doc[i] == '\t')) i++;
        if (i >= doc.size() || doc[i] == ']') break;
        if (doc[i] != '"') break;
        i++;
        wstring item;
        JsonUnescape(doc, i, item);
        if (i < doc.size() && doc[i] == '"') i++;
        if (!item.empty()) out.push_back(item);
    }
    return true;
}

static bool JsonInt(const std::string& doc, const char* key, int& out) {
    size_t i = 0;
    if (!JsonAfterKey(doc, key, i)) return false;
    int v = 0;
    bool neg = false;
    if (doc[i] == '-') {
        neg = true;
        i++;
    }
    if (i >= doc.size() || doc[i] < '0' || doc[i] > '9') return false;
    while (i < doc.size() && doc[i] >= '0' && doc[i] <= '9') v = v * 10 + (doc[i++] - '0');
    out = neg ? -v : v;
    return true;
}

struct ArkePrefs {
    vector<wstring> favorites;
    vector<wstring> pinned;
    int uiScale = 0;
    bool loaded = false;
};

static ArkePrefs LoadArkePrefs() {
    ArkePrefs p;
    wchar_t appdata[MAX_PATH];
    if (!GetEnvironmentVariableW(L"APPDATA", appdata, MAX_PATH)) return p;
    std::string doc;
    if (!ReadUtf8File(wstring(appdata) + L"\\Arke\\settings.json", doc)) return p;
    JsonStringArray(doc, "favorites", p.favorites);
    JsonStringArray(doc, "pinned", p.pinned);
    int s = 0;
    if (JsonInt(doc, "ui_scale", s) && s >= 80 && s <= 150) p.uiScale = s;
    p.loaded = true;
    return p;
}

// ---------------------------------------------------------------- Arke theme tokens

struct Theme {
    bool dark = false;
    COLORREF ground = 0, surface = 0, overlay = 0, ink = 0, signal = 0, onSignal = 0, danger = 0, dangerSurface = 0, veil = 0;
    float aMuted = 0.78f, aSubtle = 0.63f, aDisabled = 0.36f, aLine = 0.10f, aLineStrong = 0.22f;
    float aWash = 0.045f, aWashStrong = 0.08f, aSignalWash = 0.12f, aSelected = 0.12f, aSelection = 0.10f, aFillDisabled = 0.12f;
};

static Theme g_th;

static COLORREF Hex(uint32_t v) { return RGB((v >> 16) & 0xFF, (v >> 8) & 0xFF, v & 0xFF); }

static COLORREF Mix(COLORREF base, COLORREF over, float a) {
    auto ch = [a](int b, int o) { return (int)lround(b + (o - b) * a); };
    return RGB(ch(GetRValue(base), GetRValue(over)), ch(GetGValue(base), GetGValue(over)),
               ch(GetBValue(base), GetBValue(over)));
}

static bool SystemUsesLightTheme() {
    DWORD v = 1, sz = sizeof v;
    if (RegGetValueW(HKEY_CURRENT_USER, L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize",
                     L"AppsUseLightTheme", RRF_RT_REG_DWORD, nullptr, &v, &sz) != ERROR_SUCCESS)
        return true;
    return v != 0;
}

static void SetTheme(bool dark) {
    Theme t;
    t.dark = dark;
    if (!dark) {
        t.ground = Hex(0xf3f3f3);
        t.surface = Hex(0xfbfbfb);
        t.overlay = Hex(0xffffff);
        t.ink = Hex(0x1b1b1b);
        t.signal = Hex(0xc2410c);
        t.onSignal = Hex(0xffffff);
        t.danger = Hex(0xc4314b);
        t.dangerSurface = Hex(0xfde7e9);
        t.veil = Hex(0x141414);
        t.aMuted = 0.78f;
        t.aSubtle = 0.63f;
        t.aDisabled = 0.36f;
        t.aLine = 0.10f;
        t.aLineStrong = 0.22f;
        t.aWash = 0.045f;
        t.aWashStrong = 0.08f;
        t.aSignalWash = 0.12f;
        t.aSelected = 0.12f;
        t.aSelection = 0.10f;
        t.aFillDisabled = 0.12f;
    } else {
        t.ground = Hex(0x101012);
        t.surface = Hex(0x18191b);
        t.overlay = Hex(0x222326);
        t.ink = Hex(0xcdd0d5);
        t.signal = Hex(0xfb923c);
        t.onSignal = Hex(0x1a0f0a);
        t.danger = Hex(0xf07a8c);
        t.dangerSurface = Hex(0x331e20);
        t.veil = Hex(0x000000);
        t.aMuted = 0.77f;
        t.aSubtle = 0.58f;
        t.aDisabled = 0.34f;
        t.aLine = 0.08f;
        t.aLineStrong = 0.16f;
        t.aWash = 0.045f;
        t.aWashStrong = 0.08f;
        t.aSignalWash = 0.10f;
        t.aSelected = 0.20f;
        t.aSelection = 0.11f;
        t.aFillDisabled = 0.10f;
    }
    g_th = t;
}

// Semantic tokens over a given background (GDI has no alpha, so colors are pre-blended).
static COLORREF TText(COLORREF) { return g_th.ink; }
static COLORREF TMuted(COLORREF bg) { return Mix(bg, g_th.ink, g_th.aMuted); }
static COLORREF TSubtle(COLORREF bg) { return Mix(bg, g_th.ink, g_th.aSubtle); }
static COLORREF TDisabled(COLORREF bg) { return Mix(bg, g_th.ink, g_th.aDisabled); }
static COLORREF TLine(COLORREF bg) { return Mix(bg, g_th.ink, g_th.aLine); }
static COLORREF TLineStrong(COLORREF bg) { return Mix(bg, g_th.ink, g_th.aLineStrong); }
static COLORREF TWash(COLORREF bg) { return Mix(bg, g_th.ink, g_th.aWash); }
static COLORREF TWashStrong(COLORREF bg) { return Mix(bg, g_th.ink, g_th.aWashStrong); }
static COLORREF TSignalWash(COLORREF bg) { return Mix(bg, g_th.signal, g_th.aSignalWash); }
static COLORREF TSelected(COLORREF bg) { return Mix(bg, g_th.signal, g_th.aSelected); }
static COLORREF TNeutralSelection(COLORREF bg) { return Mix(bg, g_th.ink, g_th.aSelection); }
static COLORREF TFillDisabled(COLORREF bg) { return Mix(bg, g_th.ink, g_th.aFillDisabled); }
static COLORREF TSignalLine() { return Mix(g_th.ground, g_th.signal, 0.55f); }
static COLORREF TAccentHover() { return g_th.dark ? Mix(g_th.signal, g_th.ground, 0.10f) : Mix(g_th.signal, RGB(255, 255, 255), 0.08f); }
static COLORREF TAccentPressed() { return g_th.dark ? Mix(g_th.signal, g_th.ground, 0.20f) : Mix(g_th.signal, RGB(255, 255, 255), 0.16f); }

// Scale factor: Windows DPI * interface scale (Arke's ui_scale/100).
static int g_dpi = 96;
static int g_uiScale = 110;

static int S(int v) {
    return MulDiv(MulDiv(v, g_dpi, 96), g_uiScale, 100);
}

// ===== 15_draw.inc =====
// ---------------------------------------------------------------- drawing helpers

static bool g_gdiplus = false;
static ULONG_PTR g_gdiplusToken = 0;

static bool EnsureGdiplus() {
    if (g_gdiplus) return true;
    Gdiplus::GdiplusStartupInput in;
    if (Gdiplus::GdiplusStartup(&g_gdiplusToken, &in, nullptr) == Gdiplus::Ok) g_gdiplus = true;
    return g_gdiplus;
}

static void RoundPath(Gdiplus::GraphicsPath& path, float l, float t, float r, float b, float rad) {
    float d = rad * 2;
    if (d > r - l) d = r - l;
    if (d > b - t) d = b - t;
    if (d <= 0) {
        path.AddRectangle(Gdiplus::RectF(l, t, r - l, b - t));
        return;
    }
    path.AddArc(l, t, d, d, 180, 90);
    path.AddArc(r - d, t, d, d, 270, 90);
    path.AddArc(r - d, b - d, d, d, 0, 90);
    path.AddArc(l, b - d, d, d, 90, 90);
    path.CloseFigure();
}

// Rounded filled rect with an optional 1 px border. Anti-aliased via GDI+ when available.
static void FillRound(HDC dc, const RECT& rc, int rad, COLORREF fill, bool border = false, COLORREF borderColor = 0,
                      int borderW = 1) {
    if (rc.right <= rc.left || rc.bottom <= rc.top) return;
    if (EnsureGdiplus()) {
        Gdiplus::Graphics g(dc);
        g.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
        Gdiplus::GraphicsPath path;
        float l = (float)rc.left, t = (float)rc.top, r = (float)rc.right, b = (float)rc.bottom;
        RoundPath(path, l, t, r, b, (float)rad);
        Gdiplus::SolidBrush br(Gdiplus::Color(255, GetRValue(fill), GetGValue(fill), GetBValue(fill)));
        g.FillPath(&br, &path);
        if (border) {
            float inset = borderW / 2.0f;
            Gdiplus::GraphicsPath bp;
            RoundPath(bp, l + inset, t + inset, r - inset, b - inset, (float)std::max(0, rad - (int)inset));
            Gdiplus::Pen pen(Gdiplus::Color(255, GetRValue(borderColor), GetGValue(borderColor), GetBValue(borderColor)),
                             (float)borderW);
            g.DrawPath(&pen, &bp);
        }
        g.Flush();
        return;
    }
    HBRUSH br = CreateSolidBrush(fill);
    HGDIOBJ ob = SelectObject(dc, br);
    HPEN pen = border ? CreatePen(PS_SOLID, borderW, borderColor) : (HPEN)GetStockObject(NULL_PEN);
    HGDIOBJ op = SelectObject(dc, pen);
    RoundRect(dc, rc.left, rc.top, rc.right, rc.bottom, rad * 2, rad * 2);
    SelectObject(dc, op);
    SelectObject(dc, ob);
    if (border) DeleteObject(pen);
    DeleteObject(br);
}

// Anti-aliased outline of a rounded rect (focus ring / field edge).
static void StrokeRound(HDC dc, const RECT& rc, int rad, COLORREF color, int width) {
    if (rc.right <= rc.left || rc.bottom <= rc.top) return;
    if (EnsureGdiplus()) {
        Gdiplus::Graphics g(dc);
        g.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
        Gdiplus::GraphicsPath path;
        float w = (float)width;
        RoundPath(path, rc.left + w / 2, rc.top + w / 2, rc.right - w / 2, rc.bottom - w / 2, (float)std::max(0, rad - width / 2));
        Gdiplus::Pen pen(Gdiplus::Color(255, GetRValue(color), GetGValue(color), GetBValue(color)), w);
        g.DrawPath(&pen, &path);
        g.Flush();
        return;
    }
    HPEN pen = CreatePen(PS_SOLID, width, color);
    HGDIOBJ op = SelectObject(dc, pen);
    HGDIOBJ ob = SelectObject(dc, GetStockObject(NULL_BRUSH));
    RoundRect(dc, rc.left, rc.top, rc.right, rc.bottom, rad * 2, rad * 2);
    SelectObject(dc, ob);
    SelectObject(dc, op);
    DeleteObject(pen);
}

// Dim the whole target with Arke's veil color (dialog backdrop).
static void DimOver(HDC dc, int w, int h, float alpha) {
    BITMAPINFO bi{};
    bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bi.bmiHeader.biWidth = 1;
    bi.bmiHeader.biHeight = 1;
    bi.bmiHeader.biPlanes = 1;
    bi.bmiHeader.biBitCount = 32;
    bi.bmiHeader.biCompression = BI_RGB;
    void* bits = nullptr;
    HDC mem = CreateCompatibleDC(dc);
    HBITMAP bmp = CreateDIBSection(dc, &bi, DIB_RGB_COLORS, &bits, nullptr, 0);
    if (!bmp) {
        DeleteDC(mem);
        return;
    }
    HGDIOBJ old = SelectObject(mem, bmp);
    BYTE* px = (BYTE*)bits;
    px[0] = GetBValue(g_th.veil);
    px[1] = GetGValue(g_th.veil);
    px[2] = GetRValue(g_th.veil);
    px[3] = 255;
    BLENDFUNCTION bf{AC_SRC_OVER, 0, (BYTE)lround(alpha * 255.0f), 0};
    AlphaBlend(dc, 0, 0, w, h, mem, 0, 0, 1, 1, bf);
    SelectObject(mem, old);
    DeleteObject(bmp);
    DeleteDC(mem);
}

// Chevron made of two anti-aliased strokes. dir: 0 right, 1 down, 2 left, 3 up.
static void DrawChevron(HDC dc, int cx, int cy, int size, int dir, COLORREF color, int thick = 2) {
    float h = size / 2.0f;
    float pts[3][2];
    auto set = [&](int i, float x, float y) {
        pts[i][0] = (float)cx + x;
        pts[i][1] = (float)cy + y;
    };
    switch (dir) {
        case 0: set(0, -h / 2, -h); set(1, h / 2, 0); set(2, -h / 2, h); break;
        case 2: set(0, h / 2, -h); set(1, -h / 2, 0); set(2, h / 2, h); break;
        case 1: set(0, -h, -h / 2); set(1, 0, h / 2); set(2, h, -h / 2); break;
        default: set(0, -h, h / 2); set(1, 0, -h / 2); set(2, h, h / 2); break;
    }
    if (EnsureGdiplus()) {
        Gdiplus::Graphics g(dc);
        g.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
        Gdiplus::Pen pen(Gdiplus::Color(255, GetRValue(color), GetGValue(color), GetBValue(color)), (float)thick);
        pen.SetStartCap(Gdiplus::LineCapRound);
        pen.SetEndCap(Gdiplus::LineCapRound);
        pen.SetLineJoin(Gdiplus::LineJoinRound);
        g.DrawLines(&pen, (const Gdiplus::PointF*)pts, 3);
        g.Flush();
        return;
    }
    HPEN pen = CreatePen(PS_SOLID, thick, color);
    HGDIOBJ op = SelectObject(dc, pen);
    MoveToEx(dc, (int)pts[0][0], (int)pts[0][1], nullptr);
    LineTo(dc, (int)pts[1][0], (int)pts[1][1]);
    LineTo(dc, (int)pts[2][0], (int)pts[2][1]);
    SelectObject(dc, op);
    DeleteObject(pen);
}

// ---------------------------------------------------------------- fonts & text

static HFONT g_fBody = nullptr, g_fBodyMed = nullptr, g_fBodyStrong = nullptr, g_fSmall = nullptr,
             g_fSmallStrong = nullptr, g_fTitle = nullptr, g_fMono = nullptr, g_fDense = nullptr;
static wstring g_uiFace;

static int CALLBACK EnumFaceProc(const LOGFONTW*, const TEXTMETRICW*, DWORD, LPARAM lp) {
    *(bool*)lp = true;
    return 0;
}

static bool FontExists(const wchar_t* face) {
    HDC dc = GetDC(nullptr);
    LOGFONTW lf{};
    lf.lfCharSet = DEFAULT_CHARSET;
    wcsncpy(lf.lfFaceName, face, LF_FACESIZE - 1);
    bool found = false;
    EnumFontFamiliesExW(dc, &lf, EnumFaceProc, (LPARAM)&found, 0);
    ReleaseDC(nullptr, dc);
    return found;
}

static void DeleteFonts() {
    for (HFONT* f : {&g_fBody, &g_fBodyMed, &g_fBodyStrong, &g_fSmall, &g_fSmallStrong, &g_fTitle, &g_fMono, &g_fDense}) {
        if (*f) DeleteObject(*f);
        *f = nullptr;
    }
}

static HFONT MakeFont(int px, int weight, const wchar_t* face) {
    return CreateFontW(-S(px), 0, 0, 0, weight, 0, 0, 0, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                       CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_DONTCARE, face);
}

static void MakeFonts() {
    DeleteFonts();
    if (g_uiFace.empty()) {
        g_uiFace = FontExists(L"Segoe UI Variable Text") ? L"Segoe UI Variable Text" : L"Segoe UI";
    }
    const wchar_t* face = g_uiFace.c_str();
    g_fBody = MakeFont(14, FW_NORMAL, face);
    g_fBodyMed = MakeFont(14, FW_MEDIUM, face);
    g_fBodyStrong = MakeFont(14, FW_SEMIBOLD, face);
    g_fSmall = MakeFont(12, FW_NORMAL, face);
    g_fSmallStrong = MakeFont(12, FW_SEMIBOLD, face);
    g_fDense = MakeFont(13, FW_NORMAL, face);
    g_fTitle = MakeFont(15, FW_SEMIBOLD, face);
    const wchar_t* mono = FontExists(L"Cascadia Mono") ? L"Cascadia Mono" : (FontExists(L"Consolas") ? L"Consolas" : face);
    g_fMono = MakeFont(12, FW_NORMAL, mono);
}

static void DrawStr(HDC dc, const wstring& s, RECT r, HFONT f, COLORREF c, UINT flags) {
    HGDIOBJ o = SelectObject(dc, f);
    SetBkMode(dc, TRANSPARENT);
    SetTextColor(dc, c);
    DrawTextW(dc, s.c_str(), (int)s.size(), &r, flags | DT_NOPREFIX);
    SelectObject(dc, o);
}

static int MeasureStr(HDC dc, const wstring& s, HFONT f) {
    HGDIOBJ o = SelectObject(dc, f);
    SIZE sz{};
    GetTextExtentPoint32W(dc, s.c_str(), (int)s.size(), &sz);
    SelectObject(dc, o);
    return sz.cx;
}

// ===== 20_fs.inc =====
// ---------------------------------------------------------------- request model

struct Filter {
    wstring label;
    wstring spec;  // patterns separated by ';'
};

enum class Mode { Open, Save, Folder };

// App-added dialog controls (IFileDialogCustomize): REAPER's "Save Project" options, etc.
// state holds CDCONTROLSTATEF bits (1 = enabled, 2 = visible).
enum class CustKind { Check, Combo, Edit, Button, Text, Separator };

struct CustItem {
    DWORD id = 0;
    wstring label;
    DWORD state = 3;
};

struct CustControl {
    DWORD id = 0;
    CustKind kind = CustKind::Check;
    wstring label;
    wstring text;        // edit box text
    bool checked = false;
    DWORD state = 3;     // enabled | visible
    DWORD selected = 0;  // combo: id of the selected item (0 = none)
    vector<CustItem> items;
};

static bool CustEnabled(const CustControl& c) { return (c.state & 1) != 0; }
static bool CustVisible(const CustControl& c) { return (c.state & 2) != 0; }

struct Request {
    Mode mode = Mode::Save;
    bool overwritePrompt = false;
    bool noChangeDir = true;
    bool multiSelect = false;
    wstring title;
    wstring okLabel;
    wstring nameLabel;
    wstring fileName;
    wstring folder;
    wstring defaultFolder;
    wstring defaultExt;  // without the dot, as GetSaveFileName / IFileDialog store it
    vector<Filter> filters;
    int filterIndex = 0;  // 0-based
    FILEOPENDIALOGOPTIONS options = 0;
    vector<CustControl>* controls = nullptr;  // app-added controls, owned by the COM state
};

struct Entry {
    wstring name;
    bool isDir = false;
    uint64_t size = 0;
    FILETIME mtime{};
    DWORD attrs = 0;
};

// ---------------------------------------------------------------- formatting

static wstring FormatSize(uint64_t bytes) {
    wchar_t buf[64];
    if (bytes < 1024) swprintf(buf, 64, L"%llu B", (unsigned long long)bytes);
    else if (bytes < 1024ull * 1024) swprintf(buf, 64, L"%.1f KB", bytes / 1024.0);
    else if (bytes < 1024ull * 1024 * 1024) swprintf(buf, 64, L"%.1f MB", bytes / (1024.0 * 1024.0));
    else swprintf(buf, 64, L"%.1f GB", bytes / (1024.0 * 1024.0 * 1024.0));
    return buf;
}

static wstring FormatDate(const FILETIME& ft) {
    FILETIME lft{};
    SYSTEMTIME st{};
    if (!FileTimeToLocalFileTime(&ft, &lft) || !FileTimeToSystemTime(&lft, &st)) return L"";
    wchar_t d[64] = L"", t[32] = L"";
    GetDateFormatEx(LOCALE_NAME_USER_DEFAULT, 0, &st, L"yyyy-MM-dd", d, 64, nullptr);
    GetTimeFormatEx(LOCALE_NAME_USER_DEFAULT, 0, &st, L"HH:mm", t, 32);
    return wstring(d) + L" " + t;
}

// ---------------------------------------------------------------- shell icons & type names

static HIMAGELIST g_sysSmall = nullptr;
static std::unordered_map<wstring, int> g_iconCache;
static std::unordered_map<wstring, wstring> g_typeCache;

static bool EnsureSysImageList() {
    if (g_sysSmall) return true;
    SHFILEINFOW sfi{};
    g_sysSmall = (HIMAGELIST)SHGetFileInfoW(L"", 0, &sfi, sizeof sfi, SHGFI_SYSICONINDEX | SHGFI_SMALLICON);
    return g_sysSmall != nullptr;
}

// Index in the system small-icon list. real == true asks the shell about the actual path (drives,
// known folders); otherwise the icon is chosen by kind / extension without touching the disk.
static int SysIconIndex(const wstring& path, bool real) {
    bool isDir = real ? DirExists(path) : false;
    wstring key = real ? (L"R|" + Lower(path)) : (L"F|" + ExtOf(path));
    auto it = g_iconCache.find(key);
    if (it != g_iconCache.end()) return it->second;
    int idx = 0;
    SHFILEINFOW sfi{};
    if (real) {
        if (SHGetFileInfoW(path.c_str(), 0, &sfi, sizeof sfi, SHGFI_SYSICONINDEX | SHGFI_SMALLICON)) idx = sfi.iIcon;
    } else {
        // A file name with the wanted extension; the shell maps it by extension alone.
        wstring probe = L"x" + ExtOf(path);
        if (SHGetFileInfoW(probe.c_str(), FILE_ATTRIBUTE_NORMAL, &sfi, sizeof sfi,
                           SHGFI_SYSICONINDEX | SHGFI_SMALLICON | SHGFI_USEFILEATTRIBUTES))
            idx = sfi.iIcon;
    }
    g_iconCache[key] = idx;
    return idx;
}

static int FolderIconIndex() {
    auto it = g_iconCache.find(L"D|folder");
    if (it != g_iconCache.end()) return it->second;
    SHFILEINFOW sfi{};
    int idx = 0;
    if (SHGetFileInfoW(L"folder", FILE_ATTRIBUTE_DIRECTORY, &sfi, sizeof sfi,
                       SHGFI_SYSICONINDEX | SHGFI_SMALLICON | SHGFI_USEFILEATTRIBUTES))
        idx = sfi.iIcon;
    g_iconCache[L"D|folder"] = idx;
    return idx;
}

static wstring TypeName(const wstring& name, bool isDir) {
    if (isDir) return L"File folder";
    wstring ext = ExtOf(name);
    auto it = g_typeCache.find(ext);
    if (it != g_typeCache.end()) return it->second;
    SHFILEINFOW sfi{};
    wstring tn = L"File";
    wstring probe = L"x" + ext;
    if (SHGetFileInfoW(probe.c_str(), FILE_ATTRIBUTE_NORMAL, &sfi, sizeof sfi, SHGFI_TYPENAME | SHGFI_USEFILEATTRIBUTES) &&
        sfi.szTypeName[0])
        tn = sfi.szTypeName;
    g_typeCache[ext] = tn;
    return tn;
}

static void DrawIconAt(HDC dc, int idx, int x, int y, int size) {
    if (!g_sysSmall || idx <= 0) return;
    HICON icon = ImageList_GetIcon(g_sysSmall, idx, ILD_TRANSPARENT);
    if (!icon) return;
    DrawIconEx(dc, x, y, icon, size, size, 0, nullptr, DI_NORMAL);
    DestroyIcon(icon);
}

// ---------------------------------------------------------------- folder listing

struct FolderListing {
    bool ok = true;
    DWORD error = 0;
    vector<Entry> entries;
};

static FolderListing ReadFolder(const wstring& folder) {
    FolderListing out;
    wstring dir = StripTrailingSep(folder);
    if (dir.empty()) {
        out.ok = false;
        out.error = ERROR_PATH_NOT_FOUND;
        return out;
    }
    wstring search = dir + L"\\*";
    if (search.size() >= 248 && search.rfind(L"\\\\?\\", 0) != 0 && IsAbsPath(search)) search = L"\\\\?\\" + search;
    WIN32_FIND_DATAW fd{};
    HANDLE h = FindFirstFileExW(search.c_str(), FindExInfoBasic, &fd, FindExSearchNameMatch, nullptr,
                                FIND_FIRST_EX_LARGE_FETCH);
    if (h == INVALID_HANDLE_VALUE) h = FindFirstFileW(search.c_str(), &fd);
    if (h == INVALID_HANDLE_VALUE) {
        DWORD e = GetLastError();
        if (e == ERROR_FILE_NOT_FOUND && DirExists(dir)) return out;  // empty folder
        out.ok = false;
        out.error = e;
        return out;
    }
    do {
        if (wcscmp(fd.cFileName, L".") == 0 || wcscmp(fd.cFileName, L"..") == 0) continue;
        Entry e;
        e.name = fd.cFileName;
        e.attrs = fd.dwFileAttributes;
        e.isDir = (fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) != 0;
        e.size = ((uint64_t)fd.nFileSizeHigh << 32) | fd.nFileSizeLow;
        e.mtime = fd.ftLastWriteTime;
        out.entries.push_back(e);
    } while (FindNextFileW(h, &fd));
    FindClose(h);
    return out;
}

// ---------------------------------------------------------------- sidebar

struct SideItem {
    wstring label;
    wstring path;
};

struct SideSection {
    wstring title;
    vector<SideItem> items;
};

static wstring KnownFolderPath(REFKNOWNFOLDERID id) {
    PWSTR p = nullptr;
    wstring r;
    if (SUCCEEDED(SHGetKnownFolderPath(id, 0, nullptr, &p)) && p) r = p;
    if (p) CoTaskMemFree(p);
    return r;
}

static wstring DriveLabel(const wstring& root) {
    wchar_t vol[64] = L"";
    UINT type = GetDriveTypeW(root.c_str());
    GetVolumeInformationW(root.c_str(), vol, 64, nullptr, nullptr, nullptr, nullptr, 0);
    wchar_t letter = root[0];
    if (vol[0]) return wstring(vol) + L" (" + letter + L":)";
    const wchar_t* t = L"Drive";
    switch (type) {
        case DRIVE_FIXED: t = L"Local Disk"; break;
        case DRIVE_REMOVABLE: t = L"Removable Disk"; break;
        case DRIVE_CDROM: t = L"CD Drive"; break;
        case DRIVE_REMOTE: t = L"Network Drive"; break;
        default: break;
    }
    return wstring(t) + L" (" + letter + L":)";
}

static vector<SideSection> BuildSidebar(const ArkePrefs& prefs) {
    vector<SideSection> secs;

    // Favorites: Arke's favorites, or the usual user folders when Arke settings aren't available.
    SideSection fav;
    fav.title = L"Favorites";
    vector<wstring> favPaths;
    if (prefs.loaded && !prefs.favorites.empty()) {
        favPaths = prefs.favorites;
    } else {
        const KNOWNFOLDERID* ids[] = {&FOLDERID_Desktop, &FOLDERID_Downloads, &FOLDERID_Documents,
                                      &FOLDERID_Pictures, &FOLDERID_Music, &FOLDERID_Videos};
        for (auto id : ids) {
            wstring p = KnownFolderPath(*id);
            if (!p.empty()) favPaths.push_back(p);
        }
    }
    for (auto& p : favPaths) {
        wstring path = ExpandEnv(p);
        if (!DirExists(path)) continue;
        wstring label = LeafOf(path);
        if (label.empty()) label = path;
        fav.items.push_back({label, path});
    }
    if (!fav.items.empty()) secs.push_back(fav);

    // Pinned: Arke's pinned folders.
    if (prefs.loaded && !prefs.pinned.empty()) {
        SideSection pin;
        pin.title = L"Pinned";
        for (auto& p : prefs.pinned) {
            wstring path = ExpandEnv(p);
            if (!DirExists(path)) continue;
            wstring label = LeafOf(path);
            if (label.empty()) label = path;
            pin.items.push_back({label, path});
        }
        if (!pin.items.empty()) secs.push_back(pin);
    }

    // This PC: drives.
    SideSection pc;
    pc.title = L"This PC";
    wchar_t buf[16];
    for (wchar_t c = L'A'; c <= L'Z'; c++) {
        swprintf(buf, 16, L"%c:\\", c);
        UINT type = GetDriveTypeW(buf);
        if (type == DRIVE_UNKNOWN || type == DRIVE_NO_ROOT_DIR) continue;
        pc.items.push_back({DriveLabel(buf), buf});
    }
    if (!pc.items.empty()) secs.push_back(pc);
    return secs;
}

// ===== 30_ui.inc =====
// ---------------------------------------------------------------- dialog UI

enum class Overlay { None, Dropdown, Confirm, Prompt };
enum class Focus { None, Name, List, Filter, NewFolder, Cancel, Ok, Path };

struct DialogUi {
    // ---- window & request
    HWND hwnd = nullptr;
    HWND owner = nullptr;
    HWND anchor = nullptr;
    bool ownerDisabled = false;
    HBRUSH brGround = nullptr, brField = nullptr, brPromptField = nullptr;
    Request req;
    Mode mode = Mode::Save;
    bool folderMode = false;
    bool multiSelect = false;
    std::function<bool(DialogUi&)> beforeAccept;

    // ---- geometry (physical pixels)
    int W = 0, H = 0, SW = 0;
    bool attached = false;
    RECT followRect{};
    bool alive = true, accepted = false;
    wstring resultFolder;
    vector<wstring> results;

    RECT rcSidebar{}, rcTitle{}, rcNameLabel{}, rcNameField{}, rcCaption{}, rcCrumb{}, rcPaper{}, rcHeader{}, rcList{},
        rcFilter{}, rcBtnNew{}, rcBtnCancel{}, rcBtnOk{};
    int rowH = 32, headerH = 30, crumbH = 32;
    int hlLeft = 0, hlRight = 0, iconX = 0, nameX = 0, nameColRight = 0, modX = 0, modR = 0, typeX = 0, typeR = 0,
        sizeX = 0, sizeR = 0;
    bool showType = true, showMod = true;
    int visRows = 1;

    // ---- model
    wstring folder;
    ArkePrefs prefs;
    vector<Entry> allEntries;
    vector<Entry> items;
    vector<uint8_t> picked;
    int sel = -1, selAnchor = -1, scroll = 0;
    int sortCol = 0;
    bool sortDesc = false;
    int filterIndex = 0;
    wstring errorText;
    Focus focus = Focus::List;
    bool kbd = false;

    // ---- sidebar
    struct SideRow {
        bool title = false;
        wstring text;
        wstring path;
        RECT rc{};
        int icon = 0;
        bool current = false;
    };
    vector<SideRow> sideRows;
    int sideContentH = 0, sideScroll = 0;

    // ---- overlays
    Overlay overlay = Overlay::None;
    Focus overlayReturn = Focus::Name;
    RECT rcDdPanel{};
    vector<RECT> ddItems;
    int ddSel = 0, ddHover = -1, ddPress = 0;

    wstring cfTitle, cfBody, cfOkLabel, cfPath;
    int cfAction = 0;
    bool cfDanger = false;
    RECT rcCfPanel{}, rcCfBody{}, rcCfCancel{}, rcCfOk{};
    int cfHover = 0, cfPress = 0;

    wstring prTitle, prOkLabel, prError;
    RECT rcPrPanel{}, rcPrCancel{}, rcPrOk{}, rcPrField{}, rcPrError{};
    int prHover = 0, prPress = 0;

    // ---- crumbs
    vector<RECT> crumbHits;
    vector<wstring> crumbPaths;
    vector<wstring> crumbLabels;

    // ---- hover
    int hoverRow = -1, hoverSide = -1, hoverCrumb = -1, hoverBtn = 0;  // 1 new, 2 cancel, 3 ok
    bool hoverFilter = false, hoverScroll = false, hoverSideScroll = false;
    int pressBtn = 0;
    bool mouseTrack = false;

    // ---- child edits
    HWND hName = nullptr, hPath = nullptr, hPrompt = nullptr;
    wstring editTextSaved;  // kept in sync with hName by EN_CHANGE
    bool nameSyncing = false;
    bool nameDirty = false;

    // ---- app-added controls (IFileDialogCustomize), e.g. REAPER's Save Project options
    vector<CustControl>* controls = nullptr;
    vector<RECT> ctlRowRects, ctlFieldRects, ctlLabelRects;
    vector<HWND> ctlEdits;  // parallel to *controls: edit HWND for CustKind::Edit, else nullptr
    int ctlBlockH = 0;
    RECT rcControls{};
    int ctlHover = -1, ctlPress = -1;
    vector<wstring> ddLabels;  // labels shown by the dropdown overlay (filter list or combo items)
    int ddComboCtl = -1;       // >= 0 when the dropdown is a combo control's item list
    std::function<void(int, int)> onControlEvent;  // (control index, 0 = check, 1 = button, 2 = combo item)

    // ---- scrollbar
    RECT rcSbTrack{}, rcSbThumb{};
    bool sbNeeded = false, sbDrag = false;
    int sbGrab = 0;

    // ---- type-ahead
    wstring typeBuf;
    ULONGLONG typeTime = 0;

    // ---- methods
    bool Prepare();
    int RunModal();
    void Cleanup();
    void BuildSideRows();
    void ComputeLayout();
    void RebuildCrumbs();
    void ApplyFilterAndSort(const wstring& keepName);
    bool LoadFolder(const wstring& path);
    bool GoFolder(const wstring& path);
    void GoUp();
    void Refresh();
    void EnsureVisible(int idx);
    void SetScroll(int s);
    void SetFocusKind(Focus f, bool keyboard);
    void SyncNameFromSelection();
    void SetNameText(const wstring& s);
    wstring GetNameText();
    bool FileVisible(const Entry& e);
    void SelectRow(int row, int selMode);
    void MoveSel(int delta);
    int PickedCount() const;
    void ActivateListEntry(int row);
    RECT SideRowRect(int i) const;
    int SideRowAt(POINT pt) const;
    void Paint(HDC dc);
    void PaintSidebar(HDC dc);
    void PaintTop(HDC dc);
    void PaintPaper(HDC dc);
    void PaintFooter(HDC dc);
    void PaintDropdown(HDC dc);
    void PaintConfirm(HDC dc);
    void PaintPrompt(HDC dc);
    void LayoutConfirm();
    void LayoutPrompt();
    void DrawButtonOn(HDC dc, COLORREF base, const RECT& r, const wstring& label, int kind, bool hover, bool press,
                      bool focused);
    void UpdateHover(POINT pt);
    void OnMouseMove(POINT pt);
    void OnLButtonDown(POINT pt);
    void OnLButtonUp(POINT pt);
    void OnLButtonDblClk(POINT pt);
    void OnMouseWheel(int delta, POINT pt);
    void OnKeyDown(WPARAM vk);
    void OnChar(wchar_t ch);
    bool OnEditKey(WPARAM vk, HWND edit);
    void CycleFocus(int dir);
    void ActivateFocus();
    void BeginPathEdit();
    void EndPathEdit(bool commit);
    void OpenDropdown();
    void CloseOverlay();
    void DropdownChoose(int idx);
    int ControlAt(POINT pt) const;
    void LayoutControls();
    void PaintControls(HDC dc);
    void ControlsChanged();
    void ActivateCtl(int idx);
    void OpenComboDropdown(int idx);
    int CtlEditIndex(HWND e) const;
    static int CtlKindHeight(CustKind k);
    void ApplyFilterChange(int newIndex);
    void PromptNewFolder();
    void PromptAccept();
    void ConfirmAccept();
    void ConfirmCancel();
    void ShowConfirm(const wstring& title, const wstring& body, const wstring& okLabel, int action,
                     const wstring& path, bool danger = false);
    void TryAccept();
    void FinishSavePath(const wstring& fullPath);
    void FinishResult(const vector<wstring>& paths, const wstring& folder);
    void Finish(bool ok);
    void CancelDialog();
    bool RowAt(POINT pt, int& row);
    void ComputePlacement(int& x, int& y);
    void PlaceSheetOrCenter();
    void ApplyDwmAttrs();
    bool CreateChildren();
    void DestroyChildren();
    void PositionEdits();
    void UpdateChildVisibility();
    void OnPaint(HDC dc);
};

static std::atomic<int> g_openDialogs{0};  // guards against a second dialog in the same process
static std::atomic<DialogUi*> g_activeUi{nullptr};

static wstring DefaultOkLabel(Mode m, const wstring& custom) {
    if (!custom.empty()) return custom;
    switch (m) {
        case Mode::Save: return L"Save";
        case Mode::Folder: return L"Select";
        default: return L"Open";
    }
}

static wstring DefaultTitle(Mode m, const wstring& custom) {
    if (!custom.empty()) return custom;
    switch (m) {
        case Mode::Save: return L"Save As";
        case Mode::Folder: return L"Select Folder";
        default: return L"Open";
    }
}

// ---------------------------------------------------------------- recent folders per program

static wstring RecentValuePath() {
    return L"Software\\ArkeFileDialog\\Recent\\" + ExeNameLower();
}

static wstring RememberedFolder() {
    wchar_t buf[1024];
    DWORD sz = sizeof(buf);
    if (RegGetValueW(HKEY_CURRENT_USER, RecentValuePath().c_str(), L"Folder", RRF_RT_REG_SZ, nullptr, buf, &sz) ==
            ERROR_SUCCESS &&
        buf[0])
        return buf;
    return L"";
}

static void RememberFolder(const wstring& folder) {
    if (!g_cfgRemember || folder.empty()) return;
    HKEY key = nullptr;
    if (RegCreateKeyExW(HKEY_CURRENT_USER, RecentValuePath().c_str(), 0, nullptr, 0, KEY_SET_VALUE, nullptr, &key,
                        nullptr) != ERROR_SUCCESS)
        return;
    DWORD bytes = (DWORD)((folder.size() + 1) * sizeof(wchar_t));
    RegSetValueExW(key, L"Folder", 0, REG_SZ, (const BYTE*)folder.c_str(), bytes);
    RegCloseKey(key);
}

// ---------------------------------------------------------------- model

bool DialogUi::FileVisible(const Entry& e) {
    // System files/folders (desktop.ini, System Volume Information, ...) never show up.
    if (e.attrs & FILE_ATTRIBUTE_SYSTEM) return false;
    if (!g_cfgShowHidden && (e.attrs & FILE_ATTRIBUTE_HIDDEN)) return false;
    if (e.isDir) return true;
    if (folderMode) return false;
    if (!req.filters.empty()) {
        int fi = std::clamp(filterIndex, 0, (int)req.filters.size() - 1);
        if (!MatchesSpec(req.filters[fi].spec, e.name)) return false;
    }
    return true;
}

void DialogUi::ApplyFilterAndSort(const wstring& keepName) {
    items.clear();
    for (auto& e : allEntries) {
        if (!FileVisible(e)) continue;
        items.push_back(e);
    }
    bool desc = sortDesc;
    int col = sortCol;
    std::stable_sort(items.begin(), items.end(), [col, desc](const Entry& a, const Entry& b) {
        if (a.isDir != b.isDir) return a.isDir;  // folders first, always
        int r = 0;
        switch (col) {
            case 1: r = CompareFileTime(&a.mtime, &b.mtime); break;
            case 2: {
                wstring ta = TypeName(a.name, false), tb = TypeName(b.name, false);
                r = _wcsicmp(ta.c_str(), tb.c_str());
                break;
            }
            case 3: r = a.size < b.size ? -1 : a.size > b.size ? 1 : 0; break;
            default: r = _wcsicmp(a.name.c_str(), b.name.c_str()); break;
        }
        if (r == 0) r = _wcsicmp(a.name.c_str(), b.name.c_str());
        return desc ? r > 0 : r < 0;
    });
    picked.assign(items.size(), 0);
    sel = -1;
    selAnchor = -1;
    if (!keepName.empty()) {
        for (int i = 0; i < (int)items.size(); i++) {
            if (_wcsicmp(items[i].name.c_str(), keepName.c_str()) == 0) {
                sel = i;
                picked[i] = 1;
                selAnchor = i;
                break;
            }
        }
    }
    visRows = std::max(1, (int)(rcList.bottom - rcList.top) / rowH);
    scroll = std::clamp(scroll, 0, std::max(0, (int)items.size() - visRows));
}

bool DialogUi::LoadFolder(const wstring& path) {
    wstring target = path;
    if (target.empty()) target = SpecialFolder(CSIDL_PERSONAL);
    folder = StripTrailingSep(target);
    FolderListing list = ReadFolder(folder);
    allEntries = std::move(list.entries);
    errorText.clear();
    if (!list.ok) {
        errorText = L"You don't have permission to open this folder.";
        allEntries.clear();
    }
    ApplyFilterAndSort(L"");
    scroll = 0;
    RebuildCrumbs();
    BuildSideRows();
    if (hwnd) InvalidateRect(hwnd, nullptr, FALSE);
    return list.ok;
}

bool DialogUi::GoFolder(const wstring& path) {
    wstring target = path;
    if (target.empty()) return false;
    target = FullPath(folder, target);
    if (!DirExists(target)) {
        errorText = L"The folder \u201C" + (path.empty() ? target : path) + L"\u201D doesn't exist.";
        if (hwnd) InvalidateRect(hwnd, nullptr, FALSE);
        return false;
    }
    errorText.clear();
    bool ok = LoadFolder(target);
    if (focus != Focus::Name && focus != Focus::Path && focus != Focus::Filter) SetFocusKind(Focus::List, kbd);
    return ok;
}

void DialogUi::GoUp() {
    wstring parent = ParentPath(folder);
    if (_wcsicmp(parent.c_str(), folder.c_str()) == 0) return;
    GoFolder(parent);
}

void DialogUi::Refresh() {
    wstring keep;
    if (sel >= 0 && sel < (int)items.size()) keep = items[sel].name;
    FolderListing list = ReadFolder(folder);
    bool hadPermError = errorText.find(L"permission") != wstring::npos;
    allEntries = std::move(list.entries);
    if (!list.ok) {
        errorText = L"You don't have permission to open this folder.";
        allEntries.clear();
    } else if (hadPermError) {
        errorText.clear();
    }
    ApplyFilterAndSort(keep);
    if (hwnd) InvalidateRect(hwnd, nullptr, FALSE);
}

void DialogUi::EnsureVisible(int idx) {
    if (idx < 0) return;
    visRows = std::max(1, (int)(rcList.bottom - rcList.top) / rowH);
    if (idx < scroll) scroll = idx;
    else if (idx >= scroll + visRows) scroll = idx - visRows + 1;
    scroll = std::clamp(scroll, 0, std::max(0, (int)items.size() - visRows));
}

void DialogUi::SetScroll(int s) {
    visRows = std::max(1, (int)(rcList.bottom - rcList.top) / rowH);
    int ns = std::clamp(s, 0, std::max(0, (int)items.size() - visRows));
    if (ns != scroll) {
        scroll = ns;
        if (hwnd) InvalidateRect(hwnd, nullptr, FALSE);
    }
}

void DialogUi::SetNameText(const wstring& s) {
    if (!hName) return;
    nameSyncing = true;
    SetWindowTextW(hName, s.c_str());
    editTextSaved = s;
    nameSyncing = false;
    if (hwnd) InvalidateRect(hwnd, nullptr, FALSE);
}

wstring DialogUi::GetNameText() {
    if (!hName) return L"";
    return editTextSaved;
}

void DialogUi::SyncNameFromSelection() {
    if (!hName || folderMode) return;
    int count = PickedCount();
    if (count == 1 && sel >= 0 && sel < (int)items.size()) {
        if (!items[sel].isDir)
            SetNameText(items[sel].name);
        else if (mode == Mode::Open)
            SetNameText(L"");
    } else if (count > 1) {
        SetNameText(L"");
    }
}

int DialogUi::PickedCount() const {
    int c = 0;
    for (auto p : picked) c += p ? 1 : 0;
    return c;
}

void DialogUi::SelectRow(int row, int selMode) {
    if (row < 0 || row >= (int)items.size()) return;
    int mode = multiSelect ? selMode : 0;
    if (mode == 1 && selAnchor >= 0) {  // range
        std::fill(picked.begin(), picked.end(), 0);
        int a = std::min(selAnchor, row), b = std::max(selAnchor, row);
        for (int i = a; i <= b; i++) picked[i] = 1;
        sel = row;
    } else if (mode == 2) {  // toggle
        picked[row] ^= 1;
        if (!picked[row] && PickedCount() == 0) picked[row] = 1;
        sel = row;
        selAnchor = row;
    } else {
        std::fill(picked.begin(), picked.end(), 0);
        picked[row] = 1;
        sel = row;
        selAnchor = row;
    }
    EnsureVisible(sel);
    if (!errorText.empty()) errorText.clear();
    SyncNameFromSelection();
    nameDirty = false;
    if (hwnd) InvalidateRect(hwnd, nullptr, FALSE);
}

void DialogUi::MoveSel(int delta) {
    if (items.empty()) {
        return;
    }
    bool shift = (GetKeyState(VK_SHIFT) & 0x8000) != 0;
    if (sel < 0) {
        SelectRow(delta > 0 ? 0 : (int)items.size() - 1, 0);
        return;
    }
    int next = std::clamp(sel + delta, 0, (int)items.size() - 1);
    SelectRow(next, shift && multiSelect ? 1 : 0);
}

void DialogUi::ActivateListEntry(int row) {
    if (row < 0 || row >= (int)items.size()) return;
    wstring name = items[row].name;
    wstring full = FullPath(folder, name);
    if (items[row].isDir) {
        GoFolder(full);
        return;
    }
    if (folderMode) return;
    std::fill(picked.begin(), picked.end(), 0);
    picked[row] = 1;
    sel = row;
    selAnchor = row;
    SetNameText(name);
    nameDirty = false;
    TryAccept();
}

// ---------------------------------------------------------------- sidebar rows

RECT DialogUi::SideRowRect(int i) const {
    if (i < 0 || i >= (int)sideRows.size()) return RECT{0, 0, 0, 0};
    RECT r = sideRows[i].rc;
    r.top -= sideScroll;
    r.bottom -= sideScroll;
    return r;
}

int DialogUi::SideRowAt(POINT pt) const {
    for (size_t i = 0; i < sideRows.size(); i++) {
        if (sideRows[i].title) continue;
        RECT r = SideRowRect((int)i);
        if (PtInRect(&r, pt)) return (int)i;
    }
    return -1;
}

void DialogUi::BuildSideRows() {
    sideRows.clear();
    int contentH = 0;
    int topPad = S(14);
    int titleH = S(28);
    int itemH = S(32);

    auto addSection = [&](const SideSection& sec) {
        if (sideRows.empty()) contentH += topPad;
        else contentH += S(10);
        SideRow t;
        t.title = true;
        t.text = sec.title;
        t.rc = {S(16), contentH, SW - S(8), contentH + titleH};
        contentH += titleH + S(2);
        sideRows.push_back(t);
        for (auto& it : sec.items) {
            SideRow r;
            r.text = it.label;
            r.path = it.path;
            r.rc = {S(6), contentH, SW - S(6), contentH + itemH};
            r.current = _wcsicmp(StripTrailingSep(it.path).c_str(), folder.c_str()) == 0;
            r.icon = SysIconIndex(it.path, true);
            contentH += itemH;
            sideRows.push_back(r);
        }
        contentH += S(4);
    };

    vector<SideSection> secs = BuildSidebar(prefs);
    for (auto& s : secs) addSection(s);
    sideContentH = contentH;
    int viewH = H - S(12);
    sideScroll = std::clamp(sideScroll, 0, std::max(0, sideContentH - viewH));
}

// ---------------------------------------------------------------- layout

void DialogUi::RebuildCrumbs() {
    crumbHits.clear();
    crumbPaths.clear();
    crumbLabels.clear();

    struct Seg {
        wstring label, path;
    };
    vector<Seg> segs;
    wstring f = StripTrailingSep(folder);
    if (IsAbsPath(f)) {
        wstring rest;
        if (f.size() >= 2 && f[1] == L':') {
            segs.push_back({f.substr(0, 2), f.substr(0, 2) + L"\\"});
            rest = f.size() > 3 ? f.substr(3) : L"";
        } else if (f.rfind(L"\\\\", 0) == 0) {
            wstring body = f.substr(2);
            size_t p1 = body.find(L'\\');
            if (p1 != wstring::npos) {
                size_t p2 = body.find(L'\\', p1 + 1);
                wstring root = body.substr(0, p2 == wstring::npos ? body.size() : p2);
                segs.push_back({root, L"\\\\" + root});
                rest = p2 == wstring::npos ? L"" : body.substr(p2 + 1);
            } else {
                segs.push_back({body, f});
                rest = L"";
            }
        } else {
            segs.push_back({f, f});
            rest = L"";
        }
        size_t i = 0;
        while (i < rest.size()) {
            size_t j = rest.find(L'\\', i);
            if (j == wstring::npos) j = rest.size();
            wstring name = rest.substr(i, j - i);
            if (!name.empty()) {
                wstring cur = segs.back().path;
                if (!cur.empty() && !IsSep(cur.back())) cur += L'\\';
                cur += name;
                segs.push_back({name, cur});
            }
            i = j + 1;
        }
    } else if (!f.empty()) {
        segs.push_back({f, f});
    }
    if (rcCrumb.right <= rcCrumb.left) return;

    HDC dc = GetDC(hwnd);
    HGDIOBJ oldFont = SelectObject(dc, g_fDense);
    int avail = rcCrumb.right - rcCrumb.left - S(8);
    int segPad = S(8);
    int chevW = S(16);
    auto segW = [&](const Seg& s) {
        SIZE sz{};
        GetTextExtentPoint32W(dc, s.label.c_str(), (int)s.label.size(), &sz);
        return sz.cx + 2 * segPad;
    };
    int first = 0;
    int total = 0;
    for (auto& s : segs) total += segW(s) + chevW;
    int ellipsisW = 0;
    if (total > avail) {
        SIZE sz{};
        GetTextExtentPoint32W(dc, L"\u2026", 1, &sz);
        ellipsisW = sz.cx + 2 * segPad;
        while (first < (int)segs.size() - 1 && total + ellipsisW > avail) {
            total -= segW(segs[first]) + chevW;
            first++;
        }
    }
    int x = rcCrumb.left + S(4);
    bool needChev = false;
    if (first > 0) {
        crumbLabels.push_back(L"\u2026");
        crumbPaths.push_back(segs[0].path);  // clicking the ellipsis jumps to the drive root
        crumbHits.push_back({x, rcCrumb.top + S(2), x + ellipsisW, rcCrumb.bottom - S(2)});
        x += ellipsisW;
        needChev = true;
    }
    for (int i = first; i < (int)segs.size(); i++) {
        int w = segW(segs[i]);
        if (x + (needChev ? chevW : 0) + w > rcCrumb.right - S(4)) break;
        if (needChev) x += chevW;
        crumbLabels.push_back(segs[i].label);
        crumbPaths.push_back(segs[i].path);
        crumbHits.push_back({x, rcCrumb.top + S(2), x + w, rcCrumb.bottom - S(2)});
        x += w;
        needChev = true;
    }
    SelectObject(dc, oldFont);
    ReleaseDC(hwnd, dc);
}

int DialogUi::CtlKindHeight(CustKind k) {
    switch (k) {
        case CustKind::Check: return S(24);
        case CustKind::Text: return S(20);
        case CustKind::Separator: return S(10);
        default: return S(28);
    }
}

void DialogUi::ComputeLayout() {
    rowH = S(32);
    headerH = S(30);
    crumbH = S(32);
    int pad = S(20);
    int x0 = SW;
    int cx = x0 + pad;
    int cr = W - pad;
    int y = S(14);

    rcSidebar = {0, 0, SW, H};
    rcTitle = {cx, y, cr, y + S(22)};
    y += S(22) + S(8);

    if (folderMode) {
        rcNameLabel = rcNameField = rcCaption = {0, 0, 0, 0};
    } else {
        rcNameLabel = {cx, y, cr, y + S(16)};
        y += S(16) + S(2);
        rcNameField = {cx, y, cr, y + S(32)};
        y += S(32) + S(2);
        rcCaption = {cx, y, cr, y + S(16)};
        y += S(16) + S(6);
    }
    rcCrumb = {cx, y, cr, y + crumbH};
    y += crumbH + S(8);

    int footerH = S(52);
    // App-added controls sit between the paper and the footer and take their own band.
    ctlBlockH = 0;
    if (controls) {
        for (auto& c : *controls)
            if (CustVisible(c)) ctlBlockH += CtlKindHeight(c.kind) + S(2);
        if (ctlBlockH > 0) ctlBlockH += S(10);
    }
    rcPaper = {x0, y, W - S(4), H - footerH - S(4) - ctlBlockH};
    rcHeader = {rcPaper.left, rcPaper.top, rcPaper.right, rcPaper.top + headerH};
    rcList = {rcPaper.left, rcHeader.bottom, rcPaper.right, rcPaper.bottom};
    visRows = std::max(1, (int)(rcList.bottom - rcList.top) / rowH);

    // columns: Name | Date modified | Type | Size
    hlLeft = rcList.left + S(12);
    hlRight = rcList.right - S(12) - S(10);  // room for the scrollbar
    iconX = hlLeft + S(8);
    nameX = iconX + S(16) + S(10);
    int rightEdge = hlRight - S(8);
    sizeR = rightEdge;
    sizeX = sizeR - S(64);
    modR = sizeX - S(12);
    modX = modR - S(116);
    typeR = modX - S(12);
    typeX = typeR - S(96);
    nameColRight = typeX - S(10);
    showType = (nameColRight - nameX) >= S(130);
    if (!showType) nameColRight = modX - S(10);
    showMod = (nameColRight - nameX) >= S(110);
    if (!showMod) nameColRight = sizeX - S(10);

    // footer
    int fy = H - footerH;
    int btnH = S(32);
    int by = fy + (footerH - btnH) / 2;
    HDC dc = GetDC(hwnd);
    wstring okLabel = DefaultOkLabel(mode, req.okLabel);
    auto btnW = [&](const wstring& label) { return std::max(S(64), MeasureStr(dc, label, g_fBody) + S(32)); };
    int okW = btnW(okLabel), cancelW = btnW(L"Cancel"), newW = btnW(L"New Folder");
    int bx = W - pad;
    rcBtnOk = {bx - okW, by, bx, by + btnH};
    bx = rcBtnOk.left - S(8);
    rcBtnCancel = {bx - cancelW, by, bx, by + btnH};
    bx = rcBtnCancel.left - S(8);
    rcBtnNew = {bx - newW, by, bx, by + btnH};
    if (req.filters.empty()) {
        rcFilter = {0, 0, 0, 0};
    } else {
        int maxRight = (rcBtnNew.right > rcBtnNew.left ? rcBtnNew.left : rcBtnCancel.left) - S(12);
        int maxW = std::max(S(90), maxRight - cx);
        int fw = std::min(S(190), maxW);
        rcFilter = {cx, by, cx + fw, by + btnH};
    }
    ReleaseDC(hwnd, dc);

    LayoutControls();
    RebuildCrumbs();
}

void DialogUi::LayoutControls() {
    size_t n = controls ? controls->size() : 0;
    ctlRowRects.assign(n, RECT{0, 0, 0, 0});
    ctlFieldRects.assign(n, RECT{0, 0, 0, 0});
    ctlLabelRects.assign(n, RECT{0, 0, 0, 0});
    rcControls = {0, 0, 0, 0};
    if (!controls || ctlBlockH <= 0) return;
    int footerH = S(52);
    int pad = S(20);
    int cx = SW + pad;
    int cr = W - pad;
    int indent = S(26);
    int top = H - footerH - ctlBlockH;
    rcControls = {cx, top, cr, H - footerH};
    int y = top + S(5);
    HDC dc = GetDC(hwnd);
    for (size_t i = 0; i < n; i++) {
        const CustControl& c = (*controls)[i];
        if (!CustVisible(c)) continue;
        int h = CtlKindHeight(c.kind);
        RECT row{cx, y, cr, y + h};
        ctlRowRects[i] = row;
        int cy = y + h / 2;
        switch (c.kind) {
            case CustKind::Check: {
                int bs = S(16);
                RECT box{cx, cy - bs / 2, cx + bs, cy + bs / 2};
                ctlFieldRects[i] = box;
                ctlLabelRects[i] = {box.right + S(10), y, cr, y + h};
                break;
            }
            case CustKind::Combo: {
                int fh = S(24), fw = std::min(S(240), std::max(S(80), cr - cx - indent));
                ctlFieldRects[i] = {cx + indent, cy - fh / 2, cx + indent + fw, cy + fh / 2};
                break;
            }
            case CustKind::Edit: {
                int fh = S(24), fw = std::min(S(180), std::max(S(80), cr - cx - indent));
                ctlFieldRects[i] = {cx + indent, cy - fh / 2, cx + indent + fw, cy + fh / 2};
                break;
            }
            case CustKind::Button: {
                int w = std::max(S(64), MeasureStr(dc, c.label, g_fBody) + S(28));
                w = std::min(w, std::max(S(64), cr - cx - indent));
                int bh = S(24);
                ctlFieldRects[i] = {cx + indent, cy - bh / 2, cx + indent + w, cy + bh / 2};
                break;
            }
            case CustKind::Text:
                ctlLabelRects[i] = {cx + S(2), y, cr, y + h};
                break;
            case CustKind::Separator:
                ctlFieldRects[i] = {cx, cy, cr, cy + std::max(1, S(1))};
                break;
        }
        y += h + S(2);
    }
    ReleaseDC(hwnd, dc);
}

int DialogUi::ControlAt(POINT pt) const {
    if (!controls) return -1;
    for (size_t i = 0; i < controls->size(); i++) {
        const CustControl& c = (*controls)[i];
        if (!CustVisible(c) || !CustEnabled(c)) continue;
        const RECT& r = (c.kind == CustKind::Check || c.kind == CustKind::Text) ? ctlRowRects[i] : ctlFieldRects[i];
        if (r.right > r.left && PtInRect(&r, pt)) return (int)i;
    }
    return -1;
}

int DialogUi::CtlEditIndex(HWND e) const {
    for (size_t i = 0; i < ctlEdits.size(); i++)
        if (ctlEdits[i] == e && e) return (int)i;
    return -1;
}

void DialogUi::ActivateCtl(int idx) {
    if (!controls || idx < 0 || idx >= (int)controls->size()) return;
    CustControl& c = (*controls)[idx];
    if (!CustEnabled(c)) return;
    if (c.kind == CustKind::Check) {
        c.checked = !c.checked;
        InvalidateRect(hwnd, nullptr, FALSE);
        if (onControlEvent) onControlEvent(idx, 0);
    } else if (c.kind == CustKind::Button) {
        if (onControlEvent) onControlEvent(idx, 1);
    }
    if (hwnd) InvalidateRect(hwnd, nullptr, FALSE);
}

// Called when the application changed the controls after the panel was created
// (SetControlState, SetCheckButtonState, SetControlLabel, ...).
void DialogUi::ControlsChanged() {
    if (!hwnd || !controls) return;
    if (ctlEdits.size() != controls->size()) ctlEdits.resize(controls->size(), nullptr);
    for (size_t i = 0; i < controls->size(); i++) {
        HWND e = ctlEdits[i];
        if (!e) continue;
        int len = GetWindowTextLengthW(e);
        wstring cur;
        if (len > 0) {
            cur.resize((size_t)len + 1);
            GetWindowTextW(e, cur.data(), len + 1);
            cur.resize((size_t)len);
        }
        if (cur != (*controls)[i].text) {
            SendMessageW(e, WM_SETTEXT, 0, (LPARAM)(*controls)[i].text.c_str());
        }
    }
    int keep = scroll;
    ComputeLayout();
    SetScroll(keep);
    PositionEdits();
    UpdateChildVisibility();
    InvalidateRect(hwnd, nullptr, FALSE);
}

// ---------------------------------------------------------------- geometry helpers

bool DialogUi::RowAt(POINT pt, int& row) {
    if (pt.x < rcList.left || pt.x >= rcList.right || pt.y < rcList.top || pt.y >= rcList.bottom) return false;
    if (sbNeeded && pt.x >= rcSbTrack.left - S(4)) return false;
    int r = scroll + (pt.y - rcList.top) / rowH;
    if (r < 0 || r >= (int)items.size()) return false;
    row = r;
    return true;
}

// ===== 35_ui_paint.inc =====
// ---------------------------------------------------------------- painting

void DialogUi::DrawButtonOn(HDC dc, COLORREF base, const RECT& r, const wstring& label, int kind, bool hover,
                            bool press, bool focused) {
    int rad = S(8);
    if (kind == 0) {
        COLORREF bg = press ? TWashStrong(base) : hover ? TWash(base) : base;
        FillRound(dc, r, rad, bg, true, TLineStrong(bg));
        DrawStr(dc, label, r, g_fBody, TText(bg), DT_SINGLELINE | DT_VCENTER | DT_CENTER | DT_END_ELLIPSIS);
    } else {
        COLORREF fill;
        if (kind == 2) {
            fill = hover || press ? (g_th.dark ? Mix(g_th.danger, g_th.ground, press ? 0.20f : 0.10f)
                                                : Mix(g_th.danger, RGB(255, 255, 255), press ? 0.16f : 0.08f))
                                  : g_th.danger;
        } else {
            fill = press ? TAccentPressed() : hover ? TAccentHover() : g_th.signal;
        }
        FillRound(dc, r, rad, fill);
        DrawStr(dc, label, r, g_fBody, g_th.onSignal, DT_SINGLELINE | DT_VCENTER | DT_CENTER | DT_END_ELLIPSIS);
    }
    if (focused && kbd) {
        RECT fr{r.left + S(2), r.top + S(2), r.right - S(2), r.bottom - S(2)};
        StrokeRound(dc, fr, std::max(2, rad - S(2)), kind == 0 ? TText(base) : g_th.ink, std::max(1, S(2)));
    }
}

void DialogUi::PaintSidebar(HDC dc) {
    COLORREF g = g_th.ground, paper = g_th.surface;
    COLORREF hereFill = g_th.dark ? Mix(paper, g_th.ink, 0.07f) : paper;
    COLORREF hereLine = g_th.dark ? Mix(paper, g_th.ink, 0.12f) : TLine(paper);

    int saved = SaveDC(dc);
    IntersectClipRect(dc, rcSidebar.left, rcSidebar.top, rcSidebar.right, rcSidebar.bottom);
    for (size_t i = 0; i < sideRows.size(); i++) {
        auto& r = sideRows[i];
        RECT rr = r.rc;
        rr.top -= sideScroll;
        rr.bottom -= sideScroll;
        if (rr.bottom <= 0 || rr.top >= H) continue;
        if (r.title) {
            RECT tr{rr.left, rr.top, rr.right, rr.bottom};
            DrawStr(dc, r.text, tr, g_fBodyStrong, TText(g), DT_SINGLELINE | DT_VCENTER | DT_END_ELLIPSIS);
        } else {
            bool hovered = (hoverSide == (int)i && overlay == Overlay::None);
            if (r.current) FillRound(dc, rr, S(8), hereFill, true, hereLine);
            else if (hovered) FillRound(dc, rr, S(8), TWash(g));
            int isz = S(16);
            DrawIconAt(dc, r.icon, rr.left + S(10), rr.top + (rr.bottom - rr.top - isz) / 2, isz);
            RECT tr{rr.left + S(10) + isz + S(10), rr.top, rr.right - S(8), rr.bottom};
            DrawStr(dc, r.text, tr, g_fBody, TText(g), DT_SINGLELINE | DT_VCENTER | DT_END_ELLIPSIS);
        }
    }
    int viewH = H - S(12);
    if (sideContentH > viewH) {
        int trackTop = S(6), trackH = H - S(12);
        int thumbH = std::max(S(28), (int)((float)trackH * viewH / sideContentH));
        int maxScroll = std::max(1, sideContentH - viewH);
        int ty = trackTop + (int)((float)(trackH - thumbH) * sideScroll / maxScroll);
        RECT tr{SW - S(8), ty, SW - S(3), ty + thumbH};
        FillRound(dc, tr, S(3), Mix(g, g_th.ink, 0.22f));
    }
    RestoreDC(dc, saved);
}

void DialogUi::PaintTop(HDC dc) {
    COLORREF g = g_th.ground;
    DrawStr(dc, DefaultTitle(mode, req.title), rcTitle, g_fTitle, TText(g),
            DT_SINGLELINE | DT_VCENTER | DT_END_ELLIPSIS);

    if (!folderMode) {
        wstring label = req.nameLabel.empty() ? L"File name" : req.nameLabel;
        DrawStr(dc, label, rcNameLabel, g_fSmallStrong, TMuted(g), DT_SINGLELINE | DT_VCENTER | DT_END_ELLIPSIS);
        COLORREF fieldBg = TWash(g);
        bool focused = (focus == Focus::Name);
        FillRound(dc, rcNameField, S(8), fieldBg, true, focused ? Mix(fieldBg, g_th.signal, 0.55f) : TLine(fieldBg));
        if (!errorText.empty())
            DrawStr(dc, errorText, rcCaption, g_fSmall, g_th.danger, DT_SINGLELINE | DT_VCENTER | DT_END_ELLIPSIS);
    }

    if (focus == Focus::Path && hPath && IsWindowVisible(hPath)) {
        FillRound(dc, rcCrumb, S(8), TWash(g), true, Mix(TWash(g), g_th.signal, 0.55f));
    } else {
        COLORREF cb = TWash(g);
        FillRound(dc, rcCrumb, S(8), cb, true, TLine(cb));
        for (size_t i = 0; i < crumbHits.size(); i++) {
            RECT r = crumbHits[i];
            bool isEllipsis = crumbPaths[i].empty();
            if (!isEllipsis && overlay == Overlay::None && hoverCrumb == (int)i)
                FillRound(dc, r, S(6), TWashStrong(cb));
            DrawStr(dc, crumbLabels[i], r, g_fDense, isEllipsis ? TSubtle(cb) : TText(cb),
                    DT_SINGLELINE | DT_VCENTER | DT_CENTER | DT_END_ELLIPSIS);
            if (i + 1 < crumbHits.size() && crumbHits[i + 1].left > r.right) {
                int cx = (r.right + crumbHits[i + 1].left) / 2;
                DrawChevron(dc, cx, (r.top + r.bottom) / 2, S(8), 0, TSubtle(cb), std::max(1, S(1)));
            }
        }
    }
}

void DialogUi::PaintPaper(HDC dc) {
    COLORREF paper = g_th.surface;
    FillRound(dc, rcPaper, S(8), paper, true, TLine(g_th.ground));

    int saved = SaveDC(dc);
    IntersectClipRect(dc, rcPaper.left + 1, rcPaper.top + 1, rcPaper.right - 1, rcPaper.bottom - 1);

    // header
    COLORREF hmuted = TMuted(paper);
    auto headCol = [&](const wstring& label, int x, int right, UINT align, int col) {
        RECT r{x, rcHeader.top, right, rcHeader.bottom};
        DrawStr(dc, label, r, g_fSmall, hmuted, DT_SINGLELINE | DT_VCENTER | align | DT_END_ELLIPSIS);
        if (sortCol == col) {
            int w = MeasureStr(dc, label, g_fSmall);
            int cx = (align == DT_RIGHT) ? (right - w - S(8)) : (x + w + S(8));
            DrawChevron(dc, cx, (r.top + r.bottom) / 2, S(7), sortDesc ? 1 : 3, hmuted, std::max(1, S(1)));
        }
    };
    headCol(L"Name", nameX, nameColRight, DT_LEFT, 0);
    if (showMod) headCol(L"Date modified", modX, modR, DT_LEFT, 1);
    if (showType) headCol(L"Type", typeX, typeR, DT_LEFT, 2);
    headCol(L"Size", sizeX, sizeR, DT_RIGHT, 3);

    // rows
    COLORREF selBg = (focus == Focus::List) ? TSelected(paper) : TWashStrong(paper);
    for (int i = 0; i < visRows; i++) {
        int idx = scroll + i;
        if (idx >= (int)items.size()) break;
        const Entry& e = items[idx];
        int ry = rcList.top + i * rowH;
        if (ry + rowH <= rcList.top || ry >= rcList.bottom) continue;
        bool isSel = picked[idx] != 0;
        bool hovered = (hoverRow == idx && overlay == Overlay::None && !sbDrag);
        if (isSel || hovered) {
            RECT hr{hlLeft, ry + S(2), hlRight, ry + rowH - S(2)};
            FillRound(dc, hr, S(8), isSel ? selBg : TWash(paper));
        }
        int isz = S(16);
        int iy = ry + (rowH - isz) / 2;
        int icon = e.isDir ? FolderIconIndex() : SysIconIndex(e.name, false);
        DrawIconAt(dc, icon, iconX, iy, isz);
        // Hidden entries stay listed (when enabled) but tinted back toward the paper colour.
        bool hiddenRow = (e.attrs & FILE_ATTRIBUTE_HIDDEN) != 0;
        COLORREF textC = hiddenRow ? Mix(TText(paper), paper, 0.45f) : TText(paper);
        COLORREF dimC = hiddenRow ? Mix(TMuted(paper), paper, 0.40f) : TMuted(paper);
        HFONT nameFont = isSel ? g_fBodyStrong : g_fBody;
        RECT nr{nameX, ry, nameColRight, ry + rowH};
        DrawStr(dc, e.name, nr, nameFont, textC, DT_SINGLELINE | DT_VCENTER | DT_END_ELLIPSIS);
        if (showMod) {
            wstring d = FormatDate(e.mtime);
            DrawStr(dc, d, {modX, ry, modR, ry + rowH}, g_fSmall, dimC, DT_SINGLELINE | DT_VCENTER | DT_END_ELLIPSIS);
        }
        if (showType) {
            wstring tn = e.isDir ? wstring(L"File folder") : TypeName(e.name, false);
            DrawStr(dc, tn, {typeX, ry, typeR, ry + rowH}, g_fSmall, dimC, DT_SINGLELINE | DT_VCENTER | DT_END_ELLIPSIS);
        }
        wstring sz = e.isDir ? L"" : FormatSize(e.size);
        DrawStr(dc, sz, {sizeX, ry, sizeR, ry + rowH}, g_fSmall, dimC, DT_SINGLELINE | DT_VCENTER | DT_RIGHT);
    }

    if (items.empty()) {
        wstring msg = errorText.empty() ? wstring(L"This folder is empty") : errorText;
        RECT er = rcList;
        DrawStr(dc, msg, er, g_fBody, TSubtle(paper), DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
    }
    RestoreDC(dc, saved);

    // scrollbar
    sbNeeded = visRows > 0 && (int)items.size() > visRows;
    if (sbNeeded) {
        int viewH = rcList.bottom - rcList.top;
        int contentH = (int)items.size() * rowH;
        int trackX = rcList.right - S(4) - S(8);
        rcSbTrack = {trackX, rcList.top + S(2), trackX + S(8), rcList.bottom - S(2)};
        int avail = rcSbTrack.bottom - rcSbTrack.top;
        int thumbH = std::min(avail, std::max(S(28), (int)((float)avail * viewH / contentH)));
        int maxScroll = (int)items.size() - visRows;
        int ty = rcSbTrack.top + (maxScroll > 0 ? (int)((float)(avail - thumbH) * scroll / maxScroll) : 0);
        rcSbThumb = {rcSbTrack.left + S(1), ty, rcSbTrack.right - S(1), ty + thumbH};
        bool active = sbDrag || hoverScroll;
        FillRound(dc, rcSbThumb, S(3), Mix(paper, g_th.ink, active ? 0.38f : 0.22f));
    } else {
        rcSbTrack = rcSbThumb = {0, 0, 0, 0};
    }
}

void DialogUi::PaintFooter(HDC dc) {
    COLORREF g = g_th.ground;
    if (!req.filters.empty()) {
        bool hov = (hoverFilter && overlay == Overlay::None) || overlay == Overlay::Dropdown;
        COLORREF bg = hov ? TWash(g) : g;
        FillRound(dc, rcFilter, S(8), bg, true, TLineStrong(bg));
        int fi = std::clamp(filterIndex, 0, (int)req.filters.size() - 1);
        RECT tr{rcFilter.left + S(12), rcFilter.top, rcFilter.right - S(28), rcFilter.bottom};
        DrawStr(dc, req.filters[fi].label, tr, g_fBody, TText(g), DT_SINGLELINE | DT_VCENTER | DT_END_ELLIPSIS);
        DrawChevron(dc, rcFilter.right - S(16), (rcFilter.top + rcFilter.bottom) / 2, S(9), overlay == Overlay::Dropdown ? 3 : 1,
                    TMuted(g), std::max(1, S(1)));
    }
    if (rcBtnNew.right > rcBtnNew.left) {
        DrawButtonOn(dc, g, rcBtnNew, L"New Folder", 0, hoverBtn == 1 && overlay == Overlay::None, pressBtn == 1,
                     focus == Focus::NewFolder);
    }
    DrawButtonOn(dc, g, rcBtnCancel, L"Cancel", 0, hoverBtn == 2 && overlay == Overlay::None, pressBtn == 2,
                 focus == Focus::Cancel);
    DrawButtonOn(dc, g, rcBtnOk, DefaultOkLabel(mode, req.okLabel), 1, hoverBtn == 3 && overlay == Overlay::None,
                 pressBtn == 3, focus == Focus::Ok);
}

void DialogUi::PaintDropdown(HDC dc) {
    COLORREF o = g_th.overlay;
    FillRound(dc, rcDdPanel, S(12), o, true, TLineStrong(o));
    int cur = (ddComboCtl >= 0) ? ddSel : filterIndex;
    for (size_t i = 0; i < ddItems.size(); i++) {
        RECT r = ddItems[i];
        bool isCur = (int)i == cur;
        bool hov = (int)i == ddHover || (ddHover < 0 && (int)i == ddSel);
        if (isCur) FillRound(dc, r, S(8), TSignalWash(o));
        else if (hov) FillRound(dc, r, S(8), TWash(o));
        wstring lab;
        if (i < ddLabels.size()) lab = ddLabels[i];
        else if (i < req.filters.size()) lab = req.filters[i].label;
        DrawStr(dc, lab, {r.left + S(12), r.top, r.right - S(12), r.bottom}, g_fBody, TText(o),
                DT_SINGLELINE | DT_VCENTER | DT_END_ELLIPSIS);
    }
}

// App-added controls (IFileDialogCustomize): checkboxes, combos, edits, buttons, text, separators.
void DialogUi::PaintControls(HDC dc) {
    if (!controls || ctlBlockH <= 0) return;
    COLORREF g = g_th.ground;
    for (size_t i = 0; i < controls->size(); i++) {
        const CustControl& c = (*controls)[i];
        if (!CustVisible(c)) continue;
        const RECT& fld = ctlFieldRects[i];
        const RECT& lab = ctlLabelRects[i];
        bool en = CustEnabled(c);
        bool hov = ((int)i == ctlHover && overlay == Overlay::None);
        bool press = ((int)i == ctlPress && overlay == Overlay::None);
        switch (c.kind) {
            case CustKind::Check: {
                COLORREF boxFill;
                if (c.checked) boxFill = en ? g_th.signal : TWashStrong(g);
                else boxFill = (hov && en) ? TWash(g) : g;
                COLORREF boxLine = en ? TLineStrong(boxFill) : TLine(g);
                FillRound(dc, fld, S(4), boxFill, true, boxLine);
                if (c.checked) {
                    COLORREF mk = en ? g_th.onSignal : TMuted(g);
                    int w = fld.right - fld.left, h = fld.bottom - fld.top;
                    POINT pts[3] = {{fld.left + (int)(w * 0.24f), fld.top + (int)(h * 0.52f)},
                                    {fld.left + (int)(w * 0.43f), fld.top + (int)(h * 0.71f)},
                                    {fld.left + (int)(w * 0.78f), fld.top + (int)(h * 0.29f)}};
                    HPEN pen = CreatePen(PS_SOLID, std::max(1, S(2)), mk);
                    HGDIOBJ op = SelectObject(dc, pen);
                    Polyline(dc, pts, 3);
                    SelectObject(dc, op);
                    DeleteObject(pen);
                }
                DrawStr(dc, c.label, lab, g_fBody, en ? TText(g) : TMuted(g),
                        DT_SINGLELINE | DT_VCENTER | DT_END_ELLIPSIS);
                break;
            }
            case CustKind::Combo: {
                FillRound(dc, fld, S(8), (hov || press) ? TWashStrong(g) : TWash(g), true, TLineStrong(g));
                wstring txt;
                for (auto& it : c.items) {
                    if (it.id == c.selected) {
                        txt = it.label;
                        break;
                    }
                }
                if (txt.empty()) txt = c.text;
                RECT tr{fld.left + S(10), fld.top, fld.right - S(26), fld.bottom};
                DrawStr(dc, txt, tr, g_fBody, en ? TText(g) : TMuted(g),
                        DT_SINGLELINE | DT_VCENTER | DT_END_ELLIPSIS);
                DrawChevron(dc, fld.right - S(14), (fld.top + fld.bottom) / 2, S(8), 1,
                            en ? TMuted(g) : TLine(g), std::max(1, S(1)));
                break;
            }
            case CustKind::Edit:
                // The child EDIT sits inside; just draw the rounded field behind it.
                FillRound(dc, fld, S(6), TWash(g), true, TLineStrong(g));
                break;
            case CustKind::Button:
                DrawButtonOn(dc, g, fld, c.label, 0, hov && en, press && en, false);
                break;
            case CustKind::Text:
                DrawStr(dc, c.label, lab, g_fBody, en ? TText(g) : TMuted(g),
                        DT_SINGLELINE | DT_VCENTER | DT_END_ELLIPSIS);
                break;
            case CustKind::Separator: {
                RECT r = fld;
                FillRect(dc, &r, (HBRUSH)GetStockObject(DC_BRUSH));
                break;
            }
        }
    }
}

void DialogUi::LayoutConfirm() {
    HDC dc = GetDC(hwnd);
    int pw = S(420);
    int pad = S(20);
    int contentW = pw - 2 * pad;
    int titleH = S(20);
    int bodyH = 0;
    {
        RECT r{0, 0, contentW, 0};
        HGDIOBJ o = SelectObject(dc, g_fBody);
        DrawTextW(dc, cfBody.c_str(), (int)cfBody.size(), &r, DT_CALCRECT | DT_WORDBREAK | DT_NOPREFIX | DT_EDITCONTROL);
        SelectObject(dc, o);
        bodyH = std::max(S(18), (int)(r.bottom - r.top));
    }
    int btnH = S(32);
    int okW = std::max(S(72), MeasureStr(dc, cfOkLabel, g_fBody) + S(32));
    int cancelW = std::max(S(72), MeasureStr(dc, L"Cancel", g_fBody) + S(32));
    int totalH = pad + titleH + S(12) + bodyH + S(20) + btnH + pad;
    int px = (W - pw) / 2;
    int py = std::max(S(16), (H - totalH) / 2 - S(20));
    rcCfPanel = {px, py, px + pw, py + totalH};
    int y = py + pad;
    rcCfBody = {px + pad, y + titleH + S(12), px + pad + contentW, y + titleH + S(12) + bodyH};
    int by = py + totalH - pad - btnH;
    rcCfOk = {px + pw - pad - okW, by, px + pw - pad, by + btnH};
    rcCfCancel = {rcCfOk.left - S(8) - cancelW, by, rcCfOk.left - S(8), by + btnH};
    ReleaseDC(hwnd, dc);
}

void DialogUi::LayoutPrompt() {
    HDC dc = GetDC(hwnd);
    int pw = S(420);
    int pad = S(20);
    int titleH = S(20);
    int fieldH = S(32);
    int btnH = S(32);
    int errH = prError.empty() ? 0 : S(18);
    int okW = std::max(S(72), MeasureStr(dc, prOkLabel, g_fBody) + S(32));
    int cancelW = std::max(S(72), MeasureStr(dc, L"Cancel", g_fBody) + S(32));
    int totalH = pad + titleH + S(12) + fieldH + (errH ? S(6) + errH : 0) + S(20) + btnH + pad;
    int px = (W - pw) / 2;
    int py = std::max(S(16), (H - totalH) / 2 - S(20));
    rcPrPanel = {px, py, px + pw, py + totalH};
    rcPrField = {px + pad, py + pad + titleH + S(12), px + pw - pad, py + pad + titleH + S(12) + fieldH};
    if (errH)
        rcPrError = {px + pad, rcPrField.bottom + S(6), px + pw - pad, rcPrField.bottom + S(6) + errH};
    else
        rcPrError = {0, 0, 0, 0};
    int by = py + totalH - pad - btnH;
    rcPrOk = {px + pw - pad - okW, by, px + pw - pad, by + btnH};
    rcPrCancel = {rcPrOk.left - S(8) - cancelW, by, rcPrOk.left - S(8), by + btnH};
    ReleaseDC(hwnd, dc);
    if (hPrompt) {
        int inset = S(10);
        int innerH = rcPrField.bottom - rcPrField.top;
        int th = std::max(S(18), std::min(innerH - S(8), S(24)));
        MoveWindow(hPrompt, rcPrField.left + inset, rcPrField.top + (innerH - th) / 2,
                   rcPrField.right - rcPrField.left - 2 * inset, th, TRUE);
    }
}

void DialogUi::PaintConfirm(HDC dc) {
    COLORREF o = g_th.overlay;
    FillRound(dc, rcCfPanel, S(12), o, true, TLineStrong(o));
    RECT tr{rcCfPanel.left + S(20), rcCfPanel.top + S(20), rcCfPanel.right - S(20), rcCfPanel.top + S(20) + S(20)};
    DrawStr(dc, cfTitle, tr, g_fTitle, TText(o), DT_SINGLELINE | DT_VCENTER | DT_END_ELLIPSIS);
    DrawStr(dc, cfBody, rcCfBody, g_fBody, TText(o), DT_WORDBREAK | DT_EDITCONTROL | DT_END_ELLIPSIS);
    DrawButtonOn(dc, o, rcCfCancel, L"Cancel", 0, cfHover == 1, cfPress == 1, false);
    DrawButtonOn(dc, o, rcCfOk, cfOkLabel, cfDanger ? 2 : 1, cfHover == 2, cfPress == 2, false);
}

void DialogUi::PaintPrompt(HDC dc) {
    COLORREF o = g_th.overlay;
    FillRound(dc, rcPrPanel, S(12), o, true, TLineStrong(o));
    RECT tr{rcPrPanel.left + S(20), rcPrPanel.top + S(20), rcPrPanel.right - S(20), rcPrPanel.top + S(20) + S(20)};
    DrawStr(dc, prTitle, tr, g_fTitle, TText(o), DT_SINGLELINE | DT_VCENTER | DT_END_ELLIPSIS);
    COLORREF fieldBg = TWash(o);
    FillRound(dc, rcPrField, S(8), fieldBg, true, prError.empty() ? Mix(fieldBg, g_th.signal, 0.55f) : g_th.danger);
    if (!prError.empty() && rcPrError.right > rcPrError.left)
        DrawStr(dc, prError, rcPrError, g_fSmall, g_th.danger, DT_SINGLELINE | DT_VCENTER | DT_END_ELLIPSIS);
    DrawButtonOn(dc, o, rcPrCancel, L"Cancel", 0, prHover == 1, prPress == 1, false);
    DrawButtonOn(dc, o, rcPrOk, prOkLabel, 1, prHover == 2, prPress == 2, false);
}

void DialogUi::Paint(HDC dc) {
    RECT full{0, 0, W, H};
    FillRect(dc, &full, brGround);
    PaintSidebar(dc);
    PaintTop(dc);
    PaintPaper(dc);
    PaintControls(dc);
    PaintFooter(dc);
    if (overlay == Overlay::Dropdown) {
        PaintDropdown(dc);
    } else if (overlay == Overlay::Confirm || overlay == Overlay::Prompt) {
        DimOver(dc, W, H, 0.32f);
        if (overlay == Overlay::Confirm) PaintConfirm(dc);
        else PaintPrompt(dc);
    }
}

// ===== 40_input.inc =====
// ---------------------------------------------------------------- input & dialog actions

static wstring GetEditText(HWND e) {
    if (!e) return L"";
    int len = GetWindowTextLengthW(e);
    if (len <= 0) return L"";
    wstring s((size_t)len + 1, L'\0');
    GetWindowTextW(e, s.data(), len + 1);
    s.resize((size_t)len);
    return s;
}

static void SelectBaseName(HWND e, const wstring& text) {
    if (!e) return;
    int len = (int)text.size();
    int dot = (int)text.rfind(L'.');
    int end = (dot > 0 && dot < len) ? dot : len;
    SendMessageW(e, EM_SETSEL, 0, end);
}

static vector<wstring> SplitQuotedNames(const wstring& s) {
    vector<wstring> out;
    if (s.find(L'"') == wstring::npos) {
        out.push_back(s);
        return out;
    }
    size_t i = 0;
    while (i < s.size()) {
        while (i < s.size() && (s[i] == L' ' || s[i] == L'\t')) i++;
        if (i >= s.size()) break;
        wstring item;
        if (s[i] == L'"') {
            i++;
            while (i < s.size() && s[i] != L'"') item += s[i++];
            if (i < s.size()) i++;
        } else {
            while (i < s.size() && s[i] != L' ' && s[i] != L'\t') item += s[i++];
        }
        if (!item.empty()) out.push_back(item);
    }
    return out;
}

void DialogUi::SetFocusKind(Focus f, bool keyboard) {
    if (overlay == Overlay::Confirm || overlay == Overlay::Prompt) return;
    focus = f;
    kbd = keyboard;
    UpdateChildVisibility();
    if (f == Focus::Name && hName) {
        SetFocus(hName);
        if (keyboard) SendMessageW(hName, EM_SETSEL, 0, -1);
    } else if (f == Focus::Path && hPath) {
        SetFocus(hPath);
    } else if (hwnd) {
        SetFocus(hwnd);
    }
    if (hwnd) InvalidateRect(hwnd, nullptr, FALSE);
}

void DialogUi::CycleFocus(int dir) {
    vector<Focus> order;
    if (!folderMode) order.push_back(Focus::Name);
    order.push_back(Focus::List);
    if (!req.filters.empty()) order.push_back(Focus::Filter);
    order.push_back(Focus::NewFolder);
    order.push_back(Focus::Cancel);
    order.push_back(Focus::Ok);
    int cur = -1;
    for (int i = 0; i < (int)order.size(); i++)
        if (order[i] == focus) cur = i;
    if (cur < 0)
        cur = 0;
    else
        cur = (cur + (dir >= 0 ? 1 : (int)order.size() - 1)) % (int)order.size();
    SetFocusKind(order[cur], true);
}

void DialogUi::ActivateFocus() {
    switch (focus) {
        case Focus::Name: TryAccept(); break;
        case Focus::List:
            if (mode == Mode::Open && PickedCount() > 1)
                TryAccept();
            else if (sel >= 0 && sel < (int)items.size())
                ActivateListEntry(sel);
            else if (mode == Mode::Save)
                TryAccept();
            break;
        case Focus::Filter: OpenDropdown(); break;
        case Focus::NewFolder: PromptNewFolder(); break;
        case Focus::Cancel: CancelDialog(); break;
        case Focus::Ok: TryAccept(); break;
        case Focus::Path: EndPathEdit(true); break;
        default: break;
    }
}

// ---------------------------------------------------------------- overlays

void DialogUi::OpenDropdown() {
    if (req.filters.empty() || overlay == Overlay::Dropdown) return;
    overlayReturn = focus;
    overlay = Overlay::Dropdown;
    ddComboCtl = -1;
    ddSel = std::clamp(filterIndex, 0, (int)req.filters.size() - 1);
    ddHover = -1;
    ddPress = 0;
    ddLabels.clear();
    for (auto& f : req.filters) ddLabels.push_back(f.label);

    HDC dc = GetDC(hwnd);
    int itemH = S(32);
    int padY = S(6);
    int widest = 0;
    for (auto& f : req.filters) widest = std::max(widest, MeasureStr(dc, f.label, g_fBody));
    ReleaseDC(hwnd, dc);
    int pw = std::max((int)(rcFilter.right - rcFilter.left), widest + S(44));
    pw = std::min(pw, W - S(24));
    int totalH = (int)req.filters.size() * itemH + 2 * padY;
    int px = std::clamp((int)rcFilter.left, S(8), std::max(S(8), W - S(8) - pw));
    int py = rcFilter.top - S(4) - totalH;
    if (py < S(8)) py = S(8);
    rcDdPanel = {px, py, px + pw, py + totalH};
    ddItems.clear();
    int y = py + padY;
    for (size_t i = 0; i < req.filters.size(); i++) {
        ddItems.push_back({px + S(6), y, px + pw - S(6), y + itemH});
        y += itemH;
    }
    if (hwnd) InvalidateRect(hwnd, nullptr, FALSE);
}

// Opens the item list of a combo box control (IFileDialogCustomize) as the dropdown overlay.
void DialogUi::OpenComboDropdown(int ctlIdx) {
    if (overlay == Overlay::Dropdown || !controls || ctlIdx < 0 || ctlIdx >= (int)controls->size()) return;
    CustControl& c = (*controls)[ctlIdx];
    if (!CustEnabled(c)) return;
    ddLabels.clear();
    ddSel = -1;
    vector<DWORD> ids;
    for (auto& it : c.items) {
        if (!(it.state & 2)) continue;  // hidden item
        if (it.id == c.selected) ddSel = (int)ddLabels.size();
        ddLabels.push_back(it.label);
        ids.push_back(it.id);
    }
    if (ddLabels.empty()) return;
    if (ddSel < 0) ddSel = 0;
    overlayReturn = focus;
    overlay = Overlay::Dropdown;
    ddComboCtl = ctlIdx;
    ddHover = -1;
    ddPress = 0;
    const RECT& fld = ctlFieldRects[ctlIdx];
    HDC dc = GetDC(hwnd);
    int itemH = S(32);
    int padY = S(6);
    int widest = 0;
    for (auto& l : ddLabels) widest = std::max(widest, MeasureStr(dc, l, g_fBody));
    ReleaseDC(hwnd, dc);
    int pw = std::min(std::max((int)(fld.right - fld.left), widest + S(44)), W - S(24));
    int totalH = (int)ddLabels.size() * itemH + 2 * padY;
    int px = std::clamp((int)fld.left, S(8), std::max(S(8), W - S(8) - pw));
    int py = fld.bottom + S(4);
    if (py + totalH > H - S(8)) py = std::max(S(8), (int)fld.top - S(4) - totalH);
    rcDdPanel = {px, py, px + pw, py + totalH};
    ddItems.clear();
    int y = py + padY;
    for (size_t i = 0; i < ddLabels.size(); i++) {
        ddItems.push_back({px + S(6), y, px + pw - S(6), y + itemH});
        y += itemH;
    }
    if (hwnd) InvalidateRect(hwnd, nullptr, FALSE);
}

void DialogUi::CloseOverlay() {
    if (overlay == Overlay::None) return;
    Overlay old = overlay;
    overlay = Overlay::None;
    ddComboCtl = -1;
    ddHover = -1;
    ddPress = 0;
    cfHover = cfPress = 0;
    prHover = prPress = 0;
    if (old == Overlay::Prompt) {
        if (hPrompt) SetWindowTextW(hPrompt, L"");
        prError.clear();
    }
    UpdateChildVisibility();
    Focus back = overlayReturn;
    if (back == Focus::Path || back == Focus::None) back = folderMode ? Focus::List : Focus::List;
    if (hwnd) SetFocusKind(back, kbd);
    if (hwnd) InvalidateRect(hwnd, nullptr, FALSE);
}

void DialogUi::ApplyFilterChange(int newIndex) {
    if (newIndex == filterIndex || req.filters.empty()) return;
    wstring keep = (sel >= 0 && sel < (int)items.size()) ? items[sel].name : L"";
    filterIndex = std::clamp(newIndex, 0, (int)req.filters.size() - 1);
    ApplyFilterAndSort(keep);
    if (hwnd) InvalidateRect(hwnd, nullptr, FALSE);
}

void DialogUi::DropdownChoose(int idx) {
    if (ddComboCtl >= 0) {
        int ci = ddComboCtl;
        ddComboCtl = -1;
        overlay = Overlay::None;
        ddPress = 0;
        ddHover = -1;
        DWORD chosen = 0;
        if (controls && ci >= 0 && ci < (int)controls->size()) {
            CustControl& c = (*controls)[ci];
            int visible = 0;
            for (auto& it : c.items) {
                if (!(it.state & 2)) continue;
                if (visible == idx) {
                    chosen = it.id;
                    break;
                }
                visible++;
            }
            if (chosen) c.selected = chosen;
        }
        if (chosen && onControlEvent) onControlEvent(ci, 2);
        if (hwnd) {
            SetFocus(hwnd);
            InvalidateRect(hwnd, nullptr, FALSE);
        }
        return;
    }
    if (idx < 0 || idx >= (int)req.filters.size()) return;
    overlay = Overlay::None;
    ddPress = 0;
    ddHover = -1;
    if (idx != filterIndex) ApplyFilterChange(idx);
    if (hwnd) {
        Focus f = (focus == Focus::None) ? Focus::List : focus;
        SetFocusKind(f, kbd);
        InvalidateRect(hwnd, nullptr, FALSE);
    }
}

void DialogUi::ShowConfirm(const wstring& title, const wstring& body, const wstring& okLabel, int action,
                           const wstring& path, bool danger) {
    overlayReturn = (focus == Focus::Path ? Focus::Name : focus);
    overlay = Overlay::Confirm;
    cfTitle = title;
    cfBody = body;
    cfOkLabel = okLabel;
    cfAction = action;
    cfPath = path;
    cfDanger = danger;
    cfHover = 0;
    cfPress = 0;
    LayoutConfirm();
    UpdateChildVisibility();
    SetFocus(hwnd);
    InvalidateRect(hwnd, nullptr, FALSE);
}

void DialogUi::ConfirmAccept() {
    if (overlay != Overlay::Confirm) return;
    int action = cfAction;
    wstring path = cfPath;
    overlay = Overlay::None;
    cfHover = cfPress = 0;
    UpdateChildVisibility();
    if (action == 1) FinishSavePath(path);
    if (hwnd) InvalidateRect(hwnd, nullptr, FALSE);
}

void DialogUi::ConfirmCancel() {
    if (overlay != Overlay::Confirm) return;
    overlay = Overlay::None;
    cfHover = cfPress = 0;
    UpdateChildVisibility();
    SetFocusKind(Focus::Name, true);
    SelectBaseName(hName, editTextSaved);
    if (hwnd) InvalidateRect(hwnd, nullptr, FALSE);
}

void DialogUi::PromptNewFolder() {
    if (overlay != Overlay::None) return;
    overlayReturn = (focus == Focus::Path) ? Focus::List : focus;
    overlay = Overlay::Prompt;
    prTitle = L"New Folder";
    prOkLabel = L"Create";
    prError.clear();
    prHover = prPress = 0;
    if (hPrompt) SetWindowTextW(hPrompt, L"New Folder");
    LayoutPrompt();
    UpdateChildVisibility();
    if (hPrompt) {
        SetFocus(hPrompt);
        SendMessageW(hPrompt, EM_SETSEL, 0, -1);
    }
    InvalidateRect(hwnd, nullptr, FALSE);
}

void DialogUi::PromptAccept() {
    if (overlay != Overlay::Prompt || !hPrompt) return;
    wstring name = Trim(GetEditText(hPrompt));
    auto fail = [&](const wstring& msg) {
        prError = msg;
        LayoutPrompt();
        if (hPrompt) {
            SetFocus(hPrompt);
            SendMessageW(hPrompt, EM_SETSEL, 0, -1);
        }
        InvalidateRect(hwnd, nullptr, FALSE);
    };
    if (name.empty()) return fail(L"Type a name for the folder.");
    if (name == L"." || name == L".." || name.find_first_of(L"<>:\"/\\|?*") != wstring::npos)
        return fail(L"A folder name can't contain any of these characters: \\ / : * ? \" < > |");
    wstring full = FullPath(folder, name);
    if (PathExists(full)) return fail(L"There is already an item with this name here.");
    if (!CreateDirectoryW(full.c_str(), nullptr)) {
        DWORD e = GetLastError();
        return fail(e == ERROR_ACCESS_DENIED ? L"You don't have permission to create a folder here."
                                             : L"The folder couldn't be created. " + FormatWinError(e));
    }
    overlay = Overlay::None;
    prHover = prPress = 0;
    prError.clear();
    UpdateChildVisibility();
    Refresh();
    if (mode == Mode::Save) {
        GoFolder(full);
        focus = Focus::Name;
        SetFocusKind(Focus::Name, false);
        SelectBaseName(hName, editTextSaved);
    } else {
        for (int i = 0; i < (int)items.size(); i++) {
            if (items[i].isDir && _wcsicmp(items[i].name.c_str(), LeafOf(full).c_str()) == 0) {
                SelectRow(i, 0);
                break;
            }
        }
        SetFocusKind(Focus::List, true);
    }
    InvalidateRect(hwnd, nullptr, FALSE);
}

// ---------------------------------------------------------------- path editor

void DialogUi::BeginPathEdit() {
    if (overlay != Overlay::None || !hPath) return;
    focus = Focus::Path;
    kbd = true;
    SetWindowTextW(hPath, folder.c_str());
    PositionEdits();
    UpdateChildVisibility();
    SetFocus(hPath);
    SendMessageW(hPath, EM_SETSEL, 0, -1);
    InvalidateRect(hwnd, nullptr, FALSE);
}

void DialogUi::EndPathEdit(bool commit) {
    if (focus != Focus::Path) return;
    wstring text = commit ? Trim(GetEditText(hPath)) : L"";
    focus = Focus::List;
    UpdateChildVisibility();
    if (commit && !text.empty()) {
        text = ExpandEnv(text);
        if (text.size() >= 2 && text[1] == L':' && text.size() == 2) text += L"\\";
        wstring full = FullPath(folder, NormalizeSeps(text));
        if (FileExists(full)) {
            wstring dir = ParentPath(full), leaf = LeafOf(full);
            LoadFolder(dir);
            for (int i = 0; i < (int)items.size(); i++) {
                if (_wcsicmp(items[i].name.c_str(), leaf.c_str()) == 0) {
                    SelectRow(i, 0);
                    break;
                }
            }
        } else if (DirExists(full)) {
            LoadFolder(full);
        } else {
            errorText = L"The folder \u201C" + text + L"\u201D doesn't exist.";
        }
    }
    SetFocusKind(Focus::List, true);
    if (hwnd) InvalidateRect(hwnd, nullptr, FALSE);
}

// ---------------------------------------------------------------- accepting

void DialogUi::Finish(bool ok) {
    if (!alive) return;
    if (ok && beforeAccept && !beforeAccept(*this)) return;
    alive = false;
    accepted = ok;
    if (ok) {
        if (resultFolder.empty()) resultFolder = folder;
        RememberFolder(resultFolder);
    } else {
        results.clear();
        resultFolder.clear();
    }
    if (hwnd) PostMessageW(hwnd, WM_CLOSE, 0, 0);
}

void DialogUi::FinishSavePath(const wstring& fullPath) {
    results = {fullPath};
    resultFolder = ParentPath(fullPath);
    Finish(true);
}

void DialogUi::FinishResult(const vector<wstring>& paths, const wstring& resFolder) {
    results = paths;
    resultFolder = resFolder;
    Finish(true);
}

void DialogUi::CancelDialog() {
    Finish(false);
}

void DialogUi::TryAccept() {
    if (!alive || overlay != Overlay::None) return;
    auto setError = [&](const wstring& msg) {
        errorText = msg;
        if (mode != Mode::Save && !folderMode && focus != Focus::Name && hName) {
            // keep the focus where the user is typing
        }
        if (hwnd) InvalidateRect(hwnd, nullptr, FALSE);
    };

    if (folderMode) {
        wstring target = folder;
        for (int i = 0; i < (int)items.size() && i < (int)picked.size(); i++) {
            if (picked[i] && items[i].isDir) {
                target = FullPath(folder, items[i].name);
                break;
            }
        }
        FinishResult({target}, target);
        return;
    }

    if (mode == Mode::Open) {
        vector<wstring> files;
        bool dirPicked = false;
        for (int i = 0; i < (int)items.size() && i < (int)picked.size(); i++) {
            if (!picked[i]) continue;
            if (items[i].isDir) dirPicked = true;
            else files.push_back(FullPath(folder, items[i].name));
        }
        wstring typed = Trim(GetNameText());
        bool useTyped = nameDirty && !typed.empty();
        if (!useTyped && !files.empty()) {
            FinishResult(files, folder);
            return;
        }
        if (!useTyped && dirPicked) {
            for (int i = 0; i < (int)items.size() && i < (int)picked.size(); i++) {
                if (picked[i] && items[i].isDir) {
                    GoFolder(items[i].name);
                    return;
                }
            }
        }
        if (typed.empty()) {
            setError(L"Type a file name to open.");
            if (hName) SetFocusKind(Focus::Name, true);
            return;
        }
        vector<wstring> names = SplitQuotedNames(typed);
        vector<wstring> out;
        bool fileMustExist = (req.options & FOS_FILEMUSTEXIST) != 0;
        for (auto& nm : names) {
            wstring full = FullPath(folder, nm);
            if (DirExists(full)) {
                if (names.size() == 1) {
                    GoFolder(full);
                    return;
                }
                continue;
            }
            if (!FileExists(full) && fileMustExist) {
                setError(L"\u201C" + nm + L"\u201D doesn't exist. Check the file name and try again.");
                return;
            }
            out.push_back(full);
        }
        if (out.empty()) {
            setError(L"Type a file name to open.");
            return;
        }
        FinishResult(out, ParentPath(out[0]));
        return;
    }

    // ---- Save
    wstring text = Trim(GetNameText());
    if (text.empty()) {
        setError(L"Type a file name to save.");
        SetFocusKind(Focus::Name, true);
        return;
    }
    wstring target, leaf;
    if (IsAbsPath(text) || text.find(L'\\') != wstring::npos || text.find(L'/') != wstring::npos) {
        target = FullPath(folder, text);
        wstring parent = ParentPath(target);
        if (!DirExists(parent)) {
            setError(L"The folder \u201C" + parent + L"\u201D doesn't exist.");
            return;
        }
        leaf = LeafOf(target);
    } else {
        leaf = text;
        target = FullPath(folder, leaf);
    }
    if (leaf.empty() || leaf == L"." || leaf == L".." || leaf.find_first_of(L"<>:\"|?*") != wstring::npos) {
        setError(L"A file name can't contain any of these characters: \\ / : * ? \" < > |");
        return;
    }
    if (ExtOf(leaf).empty()) {
        wstring ext = req.defaultExt;
        if (ext.empty() && !req.filters.empty()) {
            int fi = std::clamp(filterIndex, 0, (int)req.filters.size() - 1);
            ext = SpecDefaultExt(req.filters[fi].spec);
        }
        while (!ext.empty() && ext[0] == L'.') ext.erase(ext.begin());
        if (!ext.empty()) {
            leaf += L"." + ext;
            target = FullPath(ParentPath(target), leaf);
        }
    }
    wstring dir = ParentPath(target);
    if (!DirExists(dir)) {
        setError(L"The folder \u201C" + dir + L"\u201D doesn't exist.");
        return;
    }
    if (DirExists(target)) {
        setError(L"\u201C" + leaf + L"\u201D is a folder. Type a file name.");
        return;
    }
    if (FileExists(target) && req.overwritePrompt) {
        wstring body = L"\u201C" + leaf + L"\u201D already exists in \u201C" + LeafOf(dir) +
                       L"\u201D. Do you want to replace it?";
        ShowConfirm(L"Replace existing file?", body, L"Replace", 1, target, true);
        return;
    }
    FinishSavePath(target);
}

// ---------------------------------------------------------------- mouse

void DialogUi::UpdateHover(POINT pt) {
    if (!mouseTrack) {
        TRACKMOUSEEVENT tme{sizeof(tme), TME_LEAVE, hwnd, 0};
        TrackMouseEvent(&tme);
        mouseTrack = true;
    }
    if (overlay == Overlay::Dropdown) {
        int h = -1;
        for (size_t i = 0; i < ddItems.size(); i++)
            if (PtInRect(&ddItems[i], pt)) h = (int)i;
        if (h != ddHover) {
            ddHover = h;
            InvalidateRect(hwnd, nullptr, FALSE);
        }
        return;
    }
    if (overlay == Overlay::Confirm) {
        int h = PtInRect(&rcCfCancel, pt) ? 1 : PtInRect(&rcCfOk, pt) ? 2 : 0;
        if (h != cfHover) {
            cfHover = h;
            InvalidateRect(hwnd, nullptr, FALSE);
        }
        return;
    }
    if (overlay == Overlay::Prompt) {
        int h = PtInRect(&rcPrCancel, pt) ? 1 : PtInRect(&rcPrOk, pt) ? 2 : 0;
        if (h != prHover) {
            prHover = h;
            InvalidateRect(hwnd, nullptr, FALSE);
        }
        return;
    }
    int nRow = -1, nSide = -1, nCrumb = -1, nBtn = 0;
    int nCtl = ControlAt(pt);
    bool nFilter = false, nScroll = false, nSideScroll = false;
    bool inList = PtInRect(&rcList, pt) != 0;
    if (!sbDrag && inList) {
        int r;
        if (RowAt(pt, r)) nRow = r;
    }
    if (inList && sbNeeded && PtInRect(&rcSbThumb, pt)) nScroll = true;
    if (pt.x < SW) nSide = SideRowAt(pt);
    for (size_t i = 0; i < crumbHits.size(); i++)
        if (!crumbPaths[i].empty() && PtInRect(&crumbHits[i], pt)) nCrumb = (int)i;
    if (rcBtnNew.right > rcBtnNew.left && PtInRect(&rcBtnNew, pt)) nBtn = 1;
    else if (PtInRect(&rcBtnCancel, pt)) nBtn = 2;
    else if (PtInRect(&rcBtnOk, pt)) nBtn = 3;
    if (!req.filters.empty() && PtInRect(&rcFilter, pt)) nFilter = true;
    if (sideContentH > H - S(12) && pt.x < SW && pt.x >= SW - S(12)) nSideScroll = true;
    if (nRow != hoverRow || nSide != hoverSide || nCrumb != hoverCrumb || nBtn != hoverBtn || nFilter != hoverFilter ||
        nScroll != hoverScroll || nSideScroll != hoverSideScroll || nCtl != ctlHover) {
        hoverRow = nRow;
        hoverSide = nSide;
        hoverCrumb = nCrumb;
        hoverBtn = nBtn;
        hoverFilter = nFilter;
        hoverScroll = nScroll;
        hoverSideScroll = nSideScroll;
        ctlHover = nCtl;
        InvalidateRect(hwnd, nullptr, FALSE);
    }
}

void DialogUi::OnMouseMove(POINT pt) {
    if (sbDrag) {
        int avail = rcSbTrack.bottom - rcSbTrack.top;
        int thumbH = rcSbThumb.bottom - rcSbThumb.top;
        int span = avail - thumbH;
        int maxScroll = (int)items.size() - visRows;
        if (span > 0 && maxScroll > 0) {
            int ty = std::clamp((int)pt.y - sbGrab, (int)rcSbTrack.top, (int)(rcSbTrack.top + span));
            int ns = (int)lround((float)(ty - rcSbTrack.top) * maxScroll / span);
            SetScroll(ns);
        }
        return;
    }
    UpdateHover(pt);
}

void DialogUi::OnLButtonDown(POINT pt) {
    if (overlay == Overlay::Dropdown) {
        int hit = -1;
        for (size_t i = 0; i < ddItems.size(); i++)
            if (PtInRect(&ddItems[i], pt)) hit = (int)i;
        if (hit >= 0) {
            ddPress = hit + 1;
            SetCapture(hwnd);
        } else if (PtInRect(&rcFilter, pt)) {
            CloseOverlay();
        } else {
            CloseOverlay();
        }
        return;
    }
    if (overlay == Overlay::Confirm) {
        if (PtInRect(&rcCfCancel, pt)) {
            cfPress = 1;
            SetCapture(hwnd);
        } else if (PtInRect(&rcCfOk, pt)) {
            cfPress = 2;
            SetCapture(hwnd);
        }
        return;
    }
    if (overlay == Overlay::Prompt) {
        if (PtInRect(&rcPrOk, pt)) {
            prPress = 2;
            SetCapture(hwnd);
        } else if (PtInRect(&rcPrCancel, pt)) {
            prPress = 1;
            SetCapture(hwnd);
        } else if (PtInRect(&rcPrField, pt)) {
            if (hPrompt) SetFocus(hPrompt);
        }
        return;
    }
    if (focus == Focus::Path) EndPathEdit(false);

    if (pt.x < SW) {
        int idx = SideRowAt(pt);
        if (idx >= 0 && !sideRows[idx].path.empty()) GoFolder(sideRows[idx].path);
        return;
    }
    // App-added controls (buttons, checkboxes, combos)
    {
        int ci = ControlAt(pt);
        if (ci >= 0 && controls && ci < (int)controls->size()) {
            CustControl& c = (*controls)[ci];
            if (c.kind == CustKind::Combo) {
                SetFocus(hwnd);
                OpenComboDropdown(ci);
                return;
            }
            if (c.kind == CustKind::Check || c.kind == CustKind::Button) {
                ctlPress = ci;
                SetFocus(hwnd);
                SetCapture(hwnd);
                InvalidateRect(hwnd, nullptr, FALSE);
                return;
            }
        }
    }
    if (rcBtnNew.right > rcBtnNew.left && PtInRect(&rcBtnNew, pt)) {
        pressBtn = 1;
        focus = Focus::NewFolder;
        SetFocus(hwnd);
        SetCapture(hwnd);
        InvalidateRect(hwnd, nullptr, FALSE);
        return;
    }
    if (PtInRect(&rcBtnCancel, pt)) {
        pressBtn = 2;
        focus = Focus::Cancel;
        SetFocus(hwnd);
        SetCapture(hwnd);
        InvalidateRect(hwnd, nullptr, FALSE);
        return;
    }
    if (PtInRect(&rcBtnOk, pt)) {
        pressBtn = 3;
        focus = Focus::Ok;
        SetFocus(hwnd);
        SetCapture(hwnd);
        InvalidateRect(hwnd, nullptr, FALSE);
        return;
    }
    if (!req.filters.empty() && PtInRect(&rcFilter, pt)) {
        SetFocusKind(Focus::Filter, false);
        OpenDropdown();
        return;
    }
    if (PtInRect(&rcCrumb, pt)) {
        for (size_t i = 0; i < crumbHits.size(); i++) {
            if (PtInRect(&crumbHits[i], pt)) {
                if (!crumbPaths[i].empty()) GoFolder(crumbPaths[i]);
                return;
            }
        }
        BeginPathEdit();
        return;
    }
    if (PtInRect(&rcHeader, pt)) {
        int col;
        if (pt.x < nameColRight + S(4))
            col = 0;
        else if (showMod && pt.x < modR)
            col = 1;
        else if (showType && pt.x < typeR)
            col = 2;
        else
            col = 3;
        wstring keep = (sel >= 0 && sel < (int)items.size()) ? items[sel].name : L"";
        if (sortCol == col)
            sortDesc = !sortDesc;
        else {
            sortCol = col;
            sortDesc = false;
        }
        ApplyFilterAndSort(keep);
        InvalidateRect(hwnd, nullptr, FALSE);
        return;
    }
    if (PtInRect(&rcList, pt)) {
        if (sbNeeded && PtInRect(&rcSbThumb, pt)) {
            sbDrag = true;
            sbGrab = pt.y - rcSbThumb.top;
            SetCapture(hwnd);
            SetFocusKind(Focus::List, false);
            InvalidateRect(hwnd, nullptr, FALSE);
            return;
        }
        if (sbNeeded && PtInRect(&rcSbTrack, pt)) {
            SetFocusKind(Focus::List, false);
            int dir = pt.y < rcSbThumb.top ? -1 : 1;
            SetScroll(scroll + dir * std::max(1, visRows - 1));
            return;
        }
        int row;
        if (RowAt(pt, row)) {
            bool shift = (GetKeyState(VK_SHIFT) & 0x8000) != 0;
            bool ctrl = (GetKeyState(VK_CONTROL) & 0x8000) != 0;
            SetFocusKind(Focus::List, false);
            SelectRow(row, ctrl ? 2 : (shift ? 1 : 0));
        } else {
            bool ctrl = (GetKeyState(VK_CONTROL) & 0x8000) != 0;
            SetFocusKind(Focus::List, false);
            if (!ctrl && PickedCount() > 0) {
                std::fill(picked.begin(), picked.end(), 0);
                sel = -1;
                selAnchor = -1;
                SyncNameFromSelection();
                InvalidateRect(hwnd, nullptr, FALSE);
            }
        }
        return;
    }
}

void DialogUi::OnLButtonUp(POINT pt) {
    if (sbDrag) {
        sbDrag = false;
        ReleaseCapture();
        InvalidateRect(hwnd, nullptr, FALSE);
        return;
    }
    if (GetCapture() == hwnd) ReleaseCapture();
    if (overlay == Overlay::Dropdown && ddPress) {
        int idx = ddPress - 1;
        ddPress = 0;
        int hit = -1;
        for (size_t i = 0; i < ddItems.size(); i++)
            if (PtInRect(&ddItems[i], pt)) hit = (int)i;
        if (hit == idx)
            DropdownChoose(idx);
        else
            InvalidateRect(hwnd, nullptr, FALSE);
        return;
    }
    if (overlay == Overlay::Confirm && cfPress) {
        int p = cfPress;
        cfPress = 0;
        if (p == 1 && PtInRect(&rcCfCancel, pt)) {
            ConfirmCancel();
            return;
        }
        if (p == 2 && PtInRect(&rcCfOk, pt)) {
            ConfirmAccept();
            return;
        }
        InvalidateRect(hwnd, nullptr, FALSE);
        return;
    }
    if (overlay == Overlay::Prompt && prPress) {
        int p = prPress;
        prPress = 0;
        if (p == 1 && PtInRect(&rcPrCancel, pt)) {
            CloseOverlay();
            return;
        }
        if (p == 2 && PtInRect(&rcPrOk, pt)) {
            PromptAccept();
            return;
        }
        InvalidateRect(hwnd, nullptr, FALSE);
        return;
    }
    if (ctlPress >= 0) {
        int ci = ctlPress;
        ctlPress = -1;
        if (controls && ci < (int)controls->size() && ControlAt(pt) == ci) {
            const CustControl& c = (*controls)[ci];
            const RECT& r = (c.kind == CustKind::Check) ? ctlRowRects[ci] : ctlFieldRects[ci];
            if (PtInRect(&r, pt)) {
                ActivateCtl(ci);
                return;
            }
        }
        InvalidateRect(hwnd, nullptr, FALSE);
        return;
    }
    if (pressBtn) {
        int p = pressBtn;
        pressBtn = 0;
        if (p == 1 && PtInRect(&rcBtnNew, pt)) {
            PromptNewFolder();
            return;
        }
        if (p == 2 && PtInRect(&rcBtnCancel, pt)) {
            CancelDialog();
            return;
        }
        if (p == 3 && PtInRect(&rcBtnOk, pt)) {
            TryAccept();
            return;
        }
        InvalidateRect(hwnd, nullptr, FALSE);
    }
}

void DialogUi::OnLButtonDblClk(POINT pt) {
    if (overlay != Overlay::None) return;
    if (PtInRect(&rcList, pt)) {
        if (sbNeeded && pt.x >= rcSbTrack.left - S(4)) return;
        int row;
        if (RowAt(pt, row)) {
            SetFocusKind(Focus::List, false);
            ActivateListEntry(row);
        }
    }
}

void DialogUi::OnMouseWheel(int delta, POINT pt) {
    if (overlay != Overlay::None) return;
    int steps = delta / WHEEL_DELTA;
    if (steps == 0) steps = delta > 0 ? 1 : -1;
    if (pt.x < SW) {
        int viewH = H - S(12);
        int ns = std::clamp(sideScroll - steps * S(56), 0, std::max(0, sideContentH - viewH));
        if (ns != sideScroll) {
            sideScroll = ns;
            InvalidateRect(hwnd, nullptr, FALSE);
        }
    } else {
        SetScroll(scroll - steps * 3);
    }
}

// ---------------------------------------------------------------- keyboard

void DialogUi::OnKeyDown(WPARAM vk) {
    if (overlay == Overlay::Dropdown) {
        if (vk == VK_ESCAPE) {
            CloseOverlay();
        } else if (vk == VK_RETURN || vk == VK_SPACE) {
            DropdownChoose(ddSel);
        } else if (vk == VK_DOWN) {
            if (!ddItems.empty()) ddSel = std::min(ddSel + 1, (int)ddItems.size() - 1);
            InvalidateRect(hwnd, nullptr, FALSE);
        } else if (vk == VK_UP) {
            ddSel = std::max(ddSel - 1, 0);
            InvalidateRect(hwnd, nullptr, FALSE);
        }
        return;
    }
    if (overlay == Overlay::Confirm) {
        if (vk == VK_ESCAPE)
            ConfirmCancel();
        else if (vk == VK_RETURN) {
            if (cfDanger)
                ConfirmCancel();
            else
                ConfirmAccept();
        } else if (vk == VK_TAB || vk == VK_LEFT || vk == VK_RIGHT) {
            cfHover = cfHover == 1 ? 2 : 1;
            InvalidateRect(hwnd, nullptr, FALSE);
        }
        return;
    }
    if (overlay == Overlay::Prompt) {
        if (vk == VK_ESCAPE) CloseOverlay();
        return;
    }

    bool ctrl = (GetKeyState(VK_CONTROL) & 0x8000) != 0;
    bool shift = (GetKeyState(VK_SHIFT) & 0x8000) != 0;
    bool alt = (GetKeyState(VK_MENU) & 0x8000) != 0;
    if (vk == VK_F4 && alt) {
        CancelDialog();
        return;
    }
    if (ctrl) {
        if (vk == 'A' && focus == Focus::List && !items.empty()) {
            if (multiSelect) {
                std::fill(picked.begin(), picked.end(), 1);
                if (sel < 0) sel = 0;
                selAnchor = 0;
                SyncNameFromSelection();
                InvalidateRect(hwnd, nullptr, FALSE);
            }
        } else if (vk == 'L') {
            BeginPathEdit();
        } else if (vk == 'N' && shift) {
            PromptNewFolder();
        }
        return;
    }
    switch (vk) {
        case VK_ESCAPE: CancelDialog(); break;
        case VK_RETURN: ActivateFocus(); break;
        case VK_TAB: CycleFocus(shift ? -1 : 1); break;
        case VK_SPACE:
            if (focus == Focus::NewFolder || focus == Focus::Cancel || focus == Focus::Ok) ActivateFocus();
            break;
        case VK_F5:
            if (focus == Focus::List || focus == Focus::Filter || focus == Focus::NewFolder ||
                focus == Focus::Cancel || focus == Focus::Ok)
                Refresh();
            break;
        case VK_BACK:
            if (focus == Focus::List) GoUp();
            break;
        case VK_LEFT:
            if (focus == Focus::List) {
                if (alt)
                    GoUp();
                else if (sel >= 0 && sel < (int)items.size() && items[sel].isDir)
                    GoFolder(items[sel].name);
            }
            break;
        case VK_RIGHT:
            if (focus == Focus::List && sel >= 0 && sel < (int)items.size() && items[sel].isDir)
                GoFolder(items[sel].name);
            break;
        case VK_UP:
            if (focus == Focus::List) MoveSel(-1);
            break;
        case VK_DOWN:
            if (focus == Focus::List) MoveSel(1);
            break;
        case VK_HOME:
            if (focus == Focus::List && !items.empty()) {
                bool sh = shift && multiSelect;
                int a = selAnchor >= 0 ? selAnchor : 0;
                SelectRow(0, sh ? 1 : 0);
                if (sh) selAnchor = a;
            }
            break;
        case VK_END:
            if (focus == Focus::List && !items.empty()) {
                bool sh = shift && multiSelect;
                int a = selAnchor >= 0 ? selAnchor : 0;
                SelectRow((int)items.size() - 1, sh ? 1 : 0);
                if (sh) selAnchor = a;
            }
            break;
        case VK_PRIOR:
            if (focus == Focus::List) MoveSel(-std::max(1, visRows - 1));
            break;
        case VK_NEXT:
            if (focus == Focus::List) MoveSel(std::max(1, visRows - 1));
            break;
        default: break;
    }
}

void DialogUi::OnChar(wchar_t ch) {
    if (overlay != Overlay::None) return;
    if (ch < 32) return;
    if (focus != Focus::List) return;
    if (items.empty()) return;
    ULONGLONG now = GetTickCount64();
    if (now - typeTime > 900) typeBuf.clear();
    typeTime = now;
    if (typeBuf.size() > 31) typeBuf.clear();
    typeBuf += ch;
    int n = (int)items.size();
    int start = 0;
    if (typeBuf.size() == 1) start = sel >= 0 ? (sel + 1) % n : 0;
    for (int k = 0; k < n; k++) {
        int i = (start + k) % n;
        if (_wcsnicmp(items[i].name.c_str(), typeBuf.c_str(), typeBuf.size()) == 0) {
            SelectRow(i, 0);
            break;
        }
    }
}

bool DialogUi::OnEditKey(WPARAM vk, HWND edit) {
    if (overlay == Overlay::Prompt) {
        if (edit == hPrompt) {
            if (vk == VK_RETURN) {
                PromptAccept();
                return true;
            }
            if (vk == VK_ESCAPE) {
                CloseOverlay();
                return true;
            }
        }
        return false;
    }
    if (overlay != Overlay::None) return false;
    if (CtlEditIndex(edit) >= 0) {
        if (vk == VK_RETURN) {
            TryAccept();
            return true;
        }
        if (vk == VK_ESCAPE) {
            CancelDialog();
            return true;
        }
        if (vk == VK_TAB) {
            SetFocusKind(Focus::List, true);
            return true;
        }
        return false;
    }
    if (edit == hName) {
        bool shift = (GetKeyState(VK_SHIFT) & 0x8000) != 0;
        bool ctrl = (GetKeyState(VK_CONTROL) & 0x8000) != 0;
        if (vk == VK_RETURN) {
            TryAccept();
            return true;
        }
        if (vk == VK_ESCAPE) {
            CancelDialog();
            return true;
        }
        if (vk == VK_TAB) {
            CycleFocus(shift ? -1 : 1);
            if (focus == Focus::Name && hName) SelectBaseName(hName, editTextSaved);
            return true;
        }
        if (vk == 'A' && ctrl) {
            SendMessageW(hName, EM_SETSEL, 0, -1);
            return true;
        }
        if (vk == 'N' && ctrl && shift) {
            PromptNewFolder();
            return true;
        }
        if (vk == 'L' && ctrl) {
            BeginPathEdit();
            return true;
        }
        if (vk == VK_DOWN && !ctrl) {
            if (!items.empty()) {
                if (sel < 0) SelectRow(0, 0);
                SetFocusKind(Focus::List, false);
                return true;
            }
        }
        if (vk == VK_UP && !ctrl) {
            if (!items.empty()) {
                SetFocusKind(Focus::List, false);
                return true;
            }
        }
    } else if (edit == hPath) {
        if (vk == VK_RETURN) {
            EndPathEdit(true);
            return true;
        }
        if (vk == VK_ESCAPE) {
            EndPathEdit(false);
            return true;
        }
        if (vk == VK_TAB) {
            EndPathEdit(false);
            return true;
        }
    }
    return false;
}

// ===== 45_window.inc =====
// ---------------------------------------------------------------- window lifecycle

static const wchar_t* kDlgClass = L"ArkeFileDialogPanel";

#ifndef DWMWA_CAPTION_BUTTON_BOUNDS
#define DWMWA_CAPTION_BUTTON_BOUNDS 5
#endif
#ifndef DWMWA_USE_IMMERSIVE_DARK_MODE
#define DWMWA_USE_IMMERSIVE_DARK_MODE 20
#endif
#ifndef DWMWA_WINDOW_CORNER_PREFERENCE
#define DWMWA_WINDOW_CORNER_PREFERENCE 33
#endif
#ifndef DWMWA_BORDER_COLOR
#define DWMWA_BORDER_COLOR 34
#endif

static HINSTANCE ModuleHandle() {
    return (HINSTANCE)GetModuleHandleW(nullptr);
}

static void ForceForeground(HWND hwnd) {
    if (SetForegroundWindow(hwnd)) return;
    HWND fg = GetForegroundWindow();
    DWORD fgThread = fg ? GetWindowThreadProcessId(fg, nullptr) : 0;
    DWORD myThread = GetCurrentThreadId();
    if (fgThread && fgThread != myThread) {
        AttachThreadInput(myThread, fgThread, TRUE);
        SetForegroundWindow(hwnd);
        SetFocus(hwnd);
        AttachThreadInput(myThread, fgThread, FALSE);
    } else {
        SetWindowPos(hwnd, HWND_TOPMOST, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
        SetWindowPos(hwnd, HWND_NOTOPMOST, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE);
    }
}

void DialogUi::OnPaint(HDC dc) {
    RECT rc{};
    GetClientRect(hwnd, &rc);
    if (rc.right <= 0 || rc.bottom <= 0) return;
    HDC mem = CreateCompatibleDC(dc);
    if (!mem) return;
    BITMAPINFO bi{};
    bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bi.bmiHeader.biWidth = rc.right;
    bi.bmiHeader.biHeight = -rc.bottom;
    bi.bmiHeader.biPlanes = 1;
    bi.bmiHeader.biBitCount = 32;
    bi.bmiHeader.biCompression = BI_RGB;
    void* bits = nullptr;
    HBITMAP bmp = CreateDIBSection(dc, &bi, DIB_RGB_COLORS, &bits, nullptr, 0);
    if (!bmp) {
        DeleteDC(mem);
        return;
    }
    HGDIOBJ old = SelectObject(mem, bmp);
    Paint(mem);
    BitBlt(dc, 0, 0, rc.right, rc.bottom, mem, 0, 0, SRCCOPY);
    SelectObject(mem, old);
    DeleteObject(bmp);
    DeleteDC(mem);
}

void DialogUi::PositionEdits() {
    if (!hwnd) return;
    if (hName && rcNameField.right > rcNameField.left) {
        int ix = S(12);
        int innerH = rcNameField.bottom - rcNameField.top;
        int th = std::max(S(18), std::min(innerH - S(10), S(24)));
        MoveWindow(hName, rcNameField.left + ix, rcNameField.top + (innerH - th) / 2,
                   rcNameField.right - rcNameField.left - 2 * ix, th, TRUE);
    }
    if (hPath && rcCrumb.right > rcCrumb.left) {
        int ix = S(10);
        int innerH = rcCrumb.bottom - rcCrumb.top;
        int th = std::max(S(18), std::min(innerH - S(10), S(24)));
        MoveWindow(hPath, rcCrumb.left + ix, rcCrumb.top + (innerH - th) / 2,
                   rcCrumb.right - rcCrumb.left - 2 * ix, th, TRUE);
    }
    if (controls) {
        for (size_t i = 0; i < ctlEdits.size() && i < controls->size(); i++) {
            HWND e = ctlEdits[i];
            if (!e) continue;
            const RECT& fr = ctlFieldRects[i];
            if (fr.right <= fr.left) continue;
            int ix = S(8);
            int innerH = fr.bottom - fr.top;
            int th = std::max(S(18), std::min(innerH - S(8), S(22)));
            MoveWindow(e, fr.left + ix, fr.top + (innerH - th) / 2, std::max(10, (int)(fr.right - fr.left) - 2 * ix),
                       th, TRUE);
        }
    }
}

void DialogUi::UpdateChildVisibility() {
    if (!hwnd) return;
    bool veil = (overlay == Overlay::Confirm || overlay == Overlay::Prompt);
    if (hName) ShowWindow(hName, (!folderMode && !veil) ? SW_SHOWNA : SW_HIDE);
    if (hPath) ShowWindow(hPath, (focus == Focus::Path && overlay == Overlay::None) ? SW_SHOWNA : SW_HIDE);
    if (hPrompt) ShowWindow(hPrompt, overlay == Overlay::Prompt ? SW_SHOWNA : SW_HIDE);
    if (controls) {
        for (size_t i = 0; i < ctlEdits.size() && i < controls->size(); i++) {
            HWND e = ctlEdits[i];
            if (!e) continue;
            const CustControl& c = (*controls)[i];
            bool show = CustVisible(c) && overlay == Overlay::None && !veil;
            ShowWindow(e, show ? SW_SHOWNA : SW_HIDE);
            EnableWindow(e, CustEnabled(c) ? TRUE : FALSE);
        }
    }
}

void DialogUi::DestroyChildren() {
    if (hName) {
        DestroyWindow(hName);
        hName = nullptr;
    }
    if (hPath) {
        DestroyWindow(hPath);
        hPath = nullptr;
    }
    if (hPrompt) {
        DestroyWindow(hPrompt);
        hPrompt = nullptr;
    }
    for (auto e : ctlEdits)
        if (e) DestroyWindow(e);
    ctlEdits.clear();
    if (brGround) {
        DeleteObject(brGround);
        brGround = nullptr;
    }
    if (brField) {
        DeleteObject(brField);
        brField = nullptr;
    }
    if (brPromptField) {
        DeleteObject(brPromptField);
        brPromptField = nullptr;
    }
}

static LRESULT CALLBACK EditSubclassProc(HWND h, UINT msg, WPARAM wp, LPARAM lp, UINT_PTR id, DWORD_PTR) {
    HWND parent = GetParent(h);
    DialogUi* ui = parent ? (DialogUi*)GetWindowLongPtrW(parent, GWLP_USERDATA) : nullptr;
    if (ui && msg == WM_KEYDOWN && ui->alive) {
        if (ui->OnEditKey(wp, h)) return 0;
    }
    if (msg == WM_CHAR && (wp == L'\r' || wp == L'\n' || wp == 27 || wp == 9)) return 0;
    if (msg == WM_NCDESTROY) RemoveWindowSubclass(h, EditSubclassProc, id);
    return DefSubclassProc(h, msg, wp, lp);
}

bool DialogUi::CreateChildren() {
    HINSTANCE hi = ModuleHandle();
    brGround = CreateSolidBrush(g_th.ground);
    brField = CreateSolidBrush(TWash(g_th.ground));
    brPromptField = CreateSolidBrush(TWash(g_th.overlay));
    auto makeEdit = [&](const wchar_t* text) -> HWND {
        HWND e = CreateWindowExW(0, L"EDIT", text, WS_CHILD | ES_LEFT | ES_AUTOHSCROLL | ES_NOHIDESEL, 0, 0, 10, 10,
                                 hwnd, nullptr, hi, nullptr);
        if (e) {
            SendMessageW(e, WM_SETFONT, (WPARAM)g_fBody, FALSE);
            SetWindowSubclass(e, EditSubclassProc, 1, 0);
            SendMessageW(e, EM_SETMARGINS, EC_LEFTMARGIN | EC_RIGHTMARGIN, MAKELPARAM(0, 0));
        }
        return e;
    };
    hName = makeEdit(editTextSaved.c_str());
    hPath = makeEdit(L"");
    hPrompt = makeEdit(L"New Folder");
    ctlEdits.assign(controls ? controls->size() : 0, nullptr);
    if (controls) {
        for (size_t i = 0; i < controls->size(); i++) {
            const CustControl& c = (*controls)[i];
            if (c.kind == CustKind::Edit) ctlEdits[i] = makeEdit(c.text.c_str());
        }
    }
    PositionEdits();
    UpdateChildVisibility();
    return hName && hPath && hPrompt;
}

void DialogUi::ComputePlacement(int& x, int& y) {
    attached = false;
    if (anchor && IsWindow(anchor) && IsWindowVisible(anchor) && !IsIconic(anchor)) {
        RECT vis{};
        if (FAILED(DwmGetWindowAttribute(anchor, DWMWA_EXTENDED_FRAME_BOUNDS, &vis, sizeof vis)))
            GetWindowRect(anchor, &vis);
        HMONITOR mon = MonitorFromWindow(anchor, MONITOR_DEFAULTTONEAREST);
        MONITORINFO mi{sizeof(mi)};
        GetMonitorInfoW(mon, &mi);
        int cx = (vis.left + vis.right) / 2 - W / 2;
        int minX = mi.rcWork.left;
        int maxX = std::max(minX, (int)mi.rcWork.right - W);
        cx = std::clamp(cx, minX, maxX);
        if (g_cfgSheet) {
            int edge = vis.top + S(32);
            RECT btn{};
            if (SUCCEEDED(DwmGetWindowAttribute(anchor, DWMWA_CAPTION_BUTTON_BOUNDS, &btn, sizeof btn)) &&
                btn.bottom > btn.top)
                edge = std::max(edge, (int)btn.bottom + S(8));
            if (edge + H <= mi.rcWork.bottom) {
                x = cx;
                y = edge;
                attached = true;
                followRect = vis;
                return;
            }
        }
        x = cx;
        y = mi.rcWork.top + std::max(0, ((int)mi.rcWork.bottom - (int)mi.rcWork.top - H) / 2);
        return;
    }
    POINT p{};
    GetCursorPos(&p);
    HMONITOR mon = MonitorFromPoint(p, MONITOR_DEFAULTTOPRIMARY);
    MONITORINFO mi{sizeof(mi)};
    GetMonitorInfoW(mon, &mi);
    x = mi.rcWork.left + std::max(0, ((int)mi.rcWork.right - (int)mi.rcWork.left - W) / 2);
    y = mi.rcWork.top + std::max(0, ((int)mi.rcWork.bottom - (int)mi.rcWork.top - H) / 2);
}

void DialogUi::PlaceSheetOrCenter() {
    int x = 0, y = 0;
    ComputePlacement(x, y);
    if (hwnd) SetWindowPos(hwnd, nullptr, x, y, 0, 0, SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE);
}

void DialogUi::ApplyDwmAttrs() {
    if (!hwnd) return;
    BOOL dark = g_th.dark ? TRUE : FALSE;
    DwmSetWindowAttribute(hwnd, DWMWA_USE_IMMERSIVE_DARK_MODE, &dark, sizeof dark);
    DWORD pref = 2;  // DWMWCP_ROUND
    DwmSetWindowAttribute(hwnd, DWMWA_WINDOW_CORNER_PREFERENCE, &pref, sizeof pref);
    COLORREF bc = g_th.dark ? RGB(0x36, 0x37, 0x3b) : RGB(0xe2, 0xe2, 0xe2);
    DwmSetWindowAttribute(hwnd, DWMWA_BORDER_COLOR, &bc, sizeof bc);
}

static LRESULT CALLBACK DlgWndProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp);

static bool EnsureDialogClass() {
    static bool done = false;
    if (done) return true;
    WNDCLASSEXW wc{};
    wc.cbSize = sizeof(wc);
    wc.style = CS_DBLCLKS | CS_HREDRAW | CS_VREDRAW;
    wc.lpfnWndProc = DlgWndProc;
    wc.hInstance = ModuleHandle();
    wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    wc.hbrBackground = nullptr;
    wc.lpszClassName = kDlgClass;
    if (!RegisterClassExW(&wc)) {
        if (GetLastError() != ERROR_CLASS_ALREADY_EXISTS) return false;
    }
    done = true;
    return true;
}

static LRESULT CALLBACK DlgWndProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    DialogUi* ui = (DialogUi*)GetWindowLongPtrW(hwnd, GWLP_USERDATA);
    switch (msg) {
        case WM_NCCREATE: {
            auto cs = (CREATESTRUCTW*)lp;
            SetWindowLongPtrW(hwnd, GWLP_USERDATA, (LONG_PTR)cs->lpCreateParams);
            return TRUE;
        }
        case WM_CREATE:
            if (ui) {
                ui->hwnd = hwnd;
                if (!ui->CreateChildren()) return -1;
            }
            return 0;
        case WM_DESTROY:
            Dbg(7, (long)(intptr_t)hwnd, (long)(intptr_t)ui, (ui && ui->hwnd == hwnd) ? 1 : 0);
            if (ui) {
                if (ui->hwnd == hwnd) ui->hwnd = nullptr;
                ui->DestroyChildren();
            }
            return 0;
        case WM_NCDESTROY:
            Dbg(8, (long)(intptr_t)hwnd, (long)(intptr_t)ui);
            if (ui) {
                ui->hwnd = nullptr;
                SetWindowLongPtrW(hwnd, GWLP_USERDATA, 0);
            }
            return DefWindowProcW(hwnd, msg, wp, lp);
        case WM_ERASEBKGND:
            return 1;
        case WM_PAINT: {
            PAINTSTRUCT ps;
            HDC dc = BeginPaint(hwnd, &ps);
            if (ui) ui->OnPaint(dc);
            EndPaint(hwnd, &ps);
            return 0;
        }
        case WM_CTLCOLOREDIT: {
            if (ui) {
                HDC dc = (HDC)wp;
                bool prompt = ((HWND)lp == ui->hPrompt);
                COLORREF bg = prompt ? TWash(g_th.overlay) : TWash(g_th.ground);
                SetTextColor(dc, g_th.ink);
                SetBkColor(dc, bg);
                return (LRESULT)(prompt ? ui->brPromptField : ui->brField);
            }
            break;
        }
        case WM_COMMAND:
            if (ui && HIWORD(wp) == EN_CHANGE && lp) {
                HWND e = (HWND)lp;
                if (e == ui->hName) {
                    wstring s = GetEditText(e);
                    if (s != ui->editTextSaved) {
                        ui->editTextSaved = s;
                        if (!ui->nameSyncing) ui->nameDirty = true;
                        if (!ui->errorText.empty()) ui->errorText.clear();
                        InvalidateRect(hwnd, nullptr, FALSE);
                    }
                } else if (e == ui->hPrompt) {
                    if (!ui->prError.empty()) {
                        ui->prError.clear();
                        ui->LayoutPrompt();
                        InvalidateRect(hwnd, nullptr, FALSE);
                    }
                } else {
                    int ci = ui->CtlEditIndex(e);
                    if (ci >= 0 && ui->controls && ci < (int)ui->controls->size()) {
                        (*ui->controls)[ci].text = GetEditText(e);
                    }
                }
            }
            return 0;
        case WM_KEYDOWN:
        case WM_SYSKEYDOWN:
            if (ui && ui->alive) {
                ui->OnKeyDown(wp);
                return 0;
            }
            break;
        case WM_CHAR:
            if (ui && ui->alive) {
                ui->OnChar((wchar_t)wp);
                return 0;
            }
            break;
        case WM_MOUSEMOVE:
            if (ui) {
                POINT pt{(short)LOWORD(lp), (short)HIWORD(lp)};
                ui->OnMouseMove(pt);
            }
            return 0;
        case WM_MOUSELEAVE:
            if (ui) {
                ui->mouseTrack = false;
                ui->hoverRow = ui->hoverSide = ui->hoverCrumb = -1;
                ui->hoverBtn = 0;
                ui->ctlHover = -1;
                ui->hoverFilter = ui->hoverScroll = false;
                InvalidateRect(hwnd, nullptr, FALSE);
            }
            return 0;
        case WM_LBUTTONDOWN:
            if (ui) {
                POINT pt{(short)LOWORD(lp), (short)HIWORD(lp)};
                ui->OnLButtonDown(pt);
            }
            return 0;
        case WM_LBUTTONUP:
            if (ui) {
                POINT pt{(short)LOWORD(lp), (short)HIWORD(lp)};
                ui->OnLButtonUp(pt);
            }
            return 0;
        case WM_LBUTTONDBLCLK:
            if (ui) {
                POINT pt{(short)LOWORD(lp), (short)HIWORD(lp)};
                ui->OnLButtonDblClk(pt);
            }
            return 0;
        case WM_MOUSEWHEEL:
            if (ui) {
                POINT pt{(short)LOWORD(lp), (short)HIWORD(lp)};
                ScreenToClient(hwnd, &pt);
                ui->OnMouseWheel((short)HIWORD(wp), pt);
            }
            return 0;
        case WM_TIMER:
            if (ui && wp == 1) {
                if (ui->anchor && IsWindow(ui->anchor) && IsWindowVisible(ui->anchor) && !IsIconic(ui->anchor)) {
                    RECT vis{};
                    if (FAILED(DwmGetWindowAttribute(ui->anchor, DWMWA_EXTENDED_FRAME_BOUNDS, &vis, sizeof vis)))
                        GetWindowRect(ui->anchor, &vis);
                    if (!ui->attached || !EqualRect(&vis, &ui->followRect)) ui->PlaceSheetOrCenter();
                } else if (ui->attached) {
                    ui->PlaceSheetOrCenter();
                }
            }
            return 0;
        case WM_ACTIVATE:
            if (ui && LOWORD(wp) == WA_INACTIVE && ui->overlay == Overlay::Dropdown) ui->CloseOverlay();
            return 0;
        case WM_CLOSE:
            Dbg(6, (long)(intptr_t)hwnd, (long)(intptr_t)ui);
            DestroyWindow(hwnd);
            Dbg(17, (long)(intptr_t)hwnd, (int)IsWindow(hwnd));
            return 0;
        case WM_SETCURSOR:
            if (ui && LOWORD(lp) == HTCLIENT) {
                SetCursor(LoadCursorW(nullptr, IDC_ARROW));
                return TRUE;
            }
            break;
        default:
            break;
    }
    return DefWindowProcW(hwnd, msg, wp, lp);
}

bool DialogUi::Prepare() {
    HWND a = owner ? owner : GetActiveWindow();
    if (a == hwnd) a = nullptr;
    anchor = (a && IsWindow(a)) ? a : nullptr;

    g_dpi = 96;
    if (anchor) {
        HMODULE u = GetModuleHandleW(L"user32.dll");
        if (u) {
            auto fn = (UINT(WINAPI*)(HWND))GetProcAddress(u, "GetDpiForWindow");
            if (fn) {
                UINT d = fn(anchor);
                if (d >= 72 && d <= 600) g_dpi = (int)d;
            }
        }
    }
    if (g_dpi == 96) {
        HDC sdc = GetDC(nullptr);
        int d = GetDeviceCaps(sdc, LOGPIXELSX);
        ReleaseDC(nullptr, sdc);
        if (d >= 72 && d <= 600) g_dpi = d;
    }

    prefs = g_cfgUseArke ? LoadArkePrefs() : ArkePrefs{};
    g_uiScale = (g_cfgUseArke && prefs.uiScale) ? prefs.uiScale : g_cfgUiScale;
    if (g_uiScale < 60) g_uiScale = 110;
    SetTheme(!SystemUsesLightTheme());
    MakeFonts();
    EnsureSysImageList();

    // App-added controls need room: grow the panel above the usual size (within the work area).
    controls = req.controls;
    W = S(840);
    H = S(540);
    {
        int ctlH = 0;
        if (controls) {
            for (auto& c : *controls)
                if (CustVisible(c)) ctlH += CtlKindHeight(c.kind) + S(2);
            if (ctlH > 0) ctlH += S(10);
        }
        if (ctlH > 0) {
            int maxH = S(780);
            if (anchor) {
                MONITORINFO mi{sizeof(mi)};
                HMONITOR mon = MonitorFromWindow(anchor, MONITOR_DEFAULTTONEAREST);
                if (GetMonitorInfoW(mon, &mi)) maxH = std::min(maxH, (int)(mi.rcWork.bottom - mi.rcWork.top) - S(48));
            }
            H = std::min(H + ctlH, std::max(H, maxH));
        }
    }
    SW = S(224);
    mode = req.mode;
    folderMode = (mode == Mode::Folder);
    if (folderMode) {
        req.filters.clear();
        req.filterIndex = 0;
    }
    if (req.filters.empty())
        filterIndex = 0;
    else
        filterIndex = std::clamp(req.filterIndex, 0, (int)req.filters.size() - 1);
    multiSelect = (mode == Mode::Open) && req.multiSelect && !folderMode;

    wstring fld = ExpandEnv(Trim(req.folder));
    if (fld.empty()) fld = ExpandEnv(Trim(req.defaultFolder));
    if (fld.empty() && g_cfgRemember) fld = RememberedFolder();
    if (fld.empty()) fld = SpecialFolder(CSIDL_PERSONAL);
    fld = NormalizeSeps(fld);
    wstring nm = Trim(req.fileName);
    if (!nm.empty()) {
        if (IsAbsPath(nm) || nm.find(L'\\') != wstring::npos || nm.find(L'/') != wstring::npos) {
            wstring full = FullPath(fld, nm);
            wstring dir = ParentPath(full);
            if (DirExists(dir)) {
                fld = dir;
                nm = LeafOf(full);
            }
        }
    }
    if (!DirExists(fld)) {
        wstring parent = ParentPath(fld);
        if (DirExists(parent))
            fld = parent;
        else
            fld = SpecialFolder(CSIDL_PERSONAL);
    }
    if (fld.empty()) return false;
    folder = StripTrailingSep(fld);
    editTextSaved = (mode == Mode::Folder) ? L"" : nm;
    nameDirty = false;

    ComputeLayout();
    LoadFolder(folder);
    if (!nm.empty() && mode != Mode::Folder) {
        for (int i = 0; i < (int)items.size(); i++) {
            if (_wcsicmp(items[i].name.c_str(), nm.c_str()) == 0) {
                sel = i;
                picked[i] = 1;
                selAnchor = i;
                EnsureVisible(i);
                break;
            }
        }
    }
    focus = (mode == Mode::Save) ? Focus::Name : Focus::List;
    return true;
}

void DialogUi::Cleanup() {
    if (hwnd && IsWindow(hwnd)) DestroyWindow(hwnd);
    hwnd = nullptr;
    DestroyChildren();
}

// Returns 1 when accepted, 0 when cancelled, -1 when the panel could not be shown at all
// (nested dialog, no usable folder, window creation failure) so callers can fall back.
int DialogUi::RunModal() {
    Dbg(1, (long)(intptr_t)this, g_openDialogs.load(), owner ? (long)(intptr_t)owner : 0);
    if (g_openDialogs.fetch_add(1) != 0) {
        g_openDialogs--;
        Dbg(14);
        return -1;
    }
    struct Guard {
        ~Guard() { g_openDialogs--; }
    } guard;
    if (!Prepare()) {
        Cleanup();
        return -1;
    }
    if (!EnsureDialogClass()) {
        Cleanup();
        return -1;
    }
    int px = 0, py = 0;
    ComputePlacement(px, py);
    hwnd = CreateWindowExW(WS_EX_TOOLWINDOW, kDlgClass, L"", WS_POPUP | WS_CLIPCHILDREN, px, py, W, H, owner, nullptr,
                           ModuleHandle(), this);
    if (!hwnd) {
        Dbg(2, GetLastError());
        Cleanup();
        return -1;
    }
    ApplyDwmAttrs();
    g_activeUi.store(this);
    Dbg(3, (long)(intptr_t)hwnd, owner ? (long)(intptr_t)owner : 0, owner && IsWindow(owner));
    if (owner && IsWindow(owner)) ownerDisabled = EnableWindow(owner, FALSE) != FALSE;
    ShowWindow(hwnd, SW_SHOW);
    ForceForeground(hwnd);
    UpdateChildVisibility();
    Dbg(4, ownerDisabled, owner && IsWindow(owner) ? IsWindowEnabled(owner) : -1,
        (long)GetWindowLongPtrW(hwnd, GWLP_USERDATA));
    if (focus == Focus::Name && hName) {
        SetFocus(hName);
        SelectBaseName(hName, editTextSaved);
    } else {
        SetFocus(hwnd);
    }
    if (g_cfgSheet && anchor) SetTimer(hwnd, 1, 30, nullptr);
    InvalidateRect(hwnd, nullptr, FALSE);

    MSG msg{};
    bool quit = false;
    WPARAM qcode = 0;
    while (IsWindow(hwnd)) {
        BOOL r = GetMessageW(&msg, nullptr, 0, 0);
        if (r == 0) {
            quit = true;
            qcode = msg.wParam;
            break;
        }
        if (r < 0) break;
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }
    Dbg(9, msg.message, msg.hwnd ? (long)(intptr_t)msg.hwnd : 0, quit);
    if (quit) PostQuitMessage((int)qcode);
    if (hwnd && IsWindow(hwnd)) DestroyWindow(hwnd);
    DialogUi* expected = this;
    g_activeUi.compare_exchange_strong(expected, nullptr);
    if (ownerDisabled && owner && IsWindow(owner)) EnableWindow(owner, TRUE);
    Dbg(10, ownerDisabled, owner ? (long)(intptr_t)owner : 0, owner && IsWindow(owner) ? IsWindowEnabled(owner) : -1);
    if (owner && IsWindow(owner)) SetForegroundWindow(owner);
    Cleanup();
    Dbg(11, accepted ? 1 : 0);
    return accepted ? 1 : 0;
}

// ===== 50_com.inc =====
// ---------------------------------------------------------------- COM: our file dialog object

using CoCreateInstanceFn = HRESULT(WINAPI*)(REFCLSID, LPUNKNOWN, DWORD, REFIID, LPVOID*);
using CoCreateInstanceExFn = HRESULT(WINAPI*)(REFCLSID, LPUNKNOWN, DWORD, COSERVERINFO*, ULONG, MULTI_QI*);
using CoGetClassObjectFn = HRESULT(WINAPI*)(REFCLSID, DWORD, LPVOID, REFIID, LPVOID*);

static CoCreateInstanceFn g_origCoCreateInstance = nullptr;
static CoCreateInstanceExFn g_origCoCreateInstanceEx = nullptr;
static CoGetClassObjectFn g_origCoGetClassObject = nullptr;
static thread_local bool g_inLegacyOriginal = false;

static const GUID kIID_IShellItem = {0x43826d1e, 0xe718, 0x42ee, {0xbc, 0x55, 0xa1, 0xe2, 0x61, 0xc3, 0x7b, 0xfe}};
static const GUID kIID_IShellItemArray = {0xb63ea76d, 0x1f85, 0x456f, {0xa1, 0x9c, 0x48, 0x15, 0x9e, 0xfa, 0x85, 0x8b}};
static const GUID kIID_IFileDialog2 = {0x61744fc7, 0x85b5, 0x4791, {0xa9, 0xb0, 0x27, 0x22, 0x76, 0x30, 0x9b, 0x13}};
static const GUID kIID_IFileDialogCustomize = {0xe6fdd21a, 0x163f, 0x4975, {0x9c, 0x8c, 0xa6, 0x9f, 0x1b, 0xa3, 0x70, 0x34}};
static const GUID kIID_IFileDialogControlEvents = {0x36116642, 0xd713, 0x4b97, {0x9b, 0x83, 0x74, 0x84, 0xa9, 0xd0, 0x04, 0x33}};

static HRESULT CreateNativeDialog(REFCLSID clsid, REFIID riid, void** ppv) {
    if (!g_origCoCreateInstance) return E_FAIL;
    return g_origCoCreateInstance(clsid, nullptr, CLSCTX_INPROC_SERVER, riid, ppv);
}

static wstring ShellItemPath(IShellItem* psi) {
    if (!psi) return L"";
    PWSTR p = nullptr;
    wstring out;
    if (SUCCEEDED(psi->GetDisplayName(SIGDN_FILESYSPATH, &p)) && p) out = p;
    if (p) CoTaskMemFree(p);
    return out;
}

// Creates a shell item for a file-system path. Unlike SHCreateItemFromParsingName this also
// works for a Save path that doesn't exist yet (ILCreateFromPath doesn't touch the disk).
static HRESULT MakeShellItem(const wstring& path, IShellItem** out) {
    if (!out) return E_POINTER;
    *out = nullptr;
    if (path.empty()) return E_INVALIDARG;
    PIDLIST_ABSOLUTE pidl = SHSimpleIDListFromPath(path.c_str());
    if (pidl) {
        HRESULT hr = SHCreateItemFromIDList(pidl, kIID_IShellItem, (void**)out);
        ILFree(pidl);
        if (SUCCEEDED(hr) && *out) return hr;
    }
    return SHCreateItemFromParsingName(path.c_str(), nullptr, kIID_IShellItem, (void**)out);
}

static HRESULT MakeItemArray(const vector<wstring>& paths, IShellItemArray** out);

struct DialogAlloc;

struct FileDialogState {
    LONG refs = 1;
    bool save = false;
    Request req;
    FILEOPENDIALOGOPTIONS options = 0;
    wstring defaultFolder;
    wstring clientGuid;
    bool shown = false;
    bool accepted = false;
    vector<wstring> results;
    wstring resultFolder;
    IFileDialog* self = nullptr;
    std::map<DWORD, IFileDialogEvents*> events;
    DWORD nextCookie = 1;
    // native fallback object (created lazily when the app asks for something we don't implement)
    IFileDialog* native = nullptr;
    IFileOpenDialog* nativeOpen = nullptr;
    IFileSaveDialog* nativeSave = nullptr;
    IPropertyStore* props = nullptr;
    IShellItem* saveAsItem = nullptr;
    IPropertyDescriptionList* collectedList = nullptr;
    BOOL collectedAppend = FALSE;
    IShellItemFilter* filter = nullptr;
    DialogAlloc* alloc = nullptr;
    // app-added controls (IFileDialogCustomize)
    vector<CustControl> controls;
    IFileDialogCustomize* cust = nullptr;  // the FileDialogCustomize object (owned by DialogAlloc)
    DialogUi* ui = nullptr;                // panel currently showing for this object
};

static void DestroyInstance(FileDialogState* st);
static void EnsureNativeImpl(FileDialogState* st);
static bool EnsureNative(FileDialogState* st) {
    if (!st) return false;
    if (st->native) return true;
    EnsureNativeImpl(st);
    return st->native != nullptr;
}

static void ApplyRequestToNative(FileDialogState* st) {
    IFileDialog* d = st->native;
    if (!d) return;
    if (!st->req.filters.empty()) {
        vector<COMDLG_FILTERSPEC> specs;
        specs.reserve(st->req.filters.size());
        for (auto& f : st->req.filters) specs.push_back({f.label.c_str(), f.spec.c_str()});
        d->SetFileTypes((UINT)specs.size(), specs.data());
        d->SetFileTypeIndex((UINT)st->req.filterIndex + 1);
    }
    d->SetOptions(st->options);
    if (!st->req.title.empty()) d->SetTitle(st->req.title.c_str());
    if (!st->req.okLabel.empty()) d->SetOkButtonLabel(st->req.okLabel.c_str());
    if (!st->req.nameLabel.empty()) d->SetFileNameLabel(st->req.nameLabel.c_str());
    if (!st->req.defaultExt.empty()) d->SetDefaultExtension(st->req.defaultExt.c_str());
    IShellItem* item = nullptr;
    if (!st->defaultFolder.empty() && SUCCEEDED(MakeShellItem(st->defaultFolder, &item)) && item) {
        d->SetDefaultFolder(item);
        item->Release();
        item = nullptr;
    }
    if (!st->req.folder.empty() && SUCCEEDED(MakeShellItem(st->req.folder, &item)) && item) {
        d->SetFolder(item);
        item->Release();
        item = nullptr;
    }
    if (!st->req.fileName.empty()) d->SetFileName(st->req.fileName.c_str());
    if (st->nativeSave) {
        if (st->props) st->nativeSave->SetProperties(st->props);
        if (st->saveAsItem) st->nativeSave->SetSaveAsItem(st->saveAsItem);
        if (st->collectedList) st->nativeSave->SetCollectedProperties(st->collectedList, st->collectedAppend);
    }
    if (st->filter) d->SetFilter(st->filter);
}

static void EnsureNativeImpl(FileDialogState* st) {
    if (!st || st->native) return;
    const GUID& clsid = st->save ? kCLSID_FileSaveDialog : kCLSID_FileOpenDialog;
    IFileDialog* d = nullptr;
    HRESULT hr = CreateNativeDialog(clsid, kIID_IFileDialog, (void**)&d);
    if (FAILED(hr) || !d) return;
    st->native = d;
    d->QueryInterface(kIID_IFileSaveDialog, (void**)&st->nativeSave);
    d->QueryInterface(kIID_IFileOpenDialog, (void**)&st->nativeOpen);
    ApplyRequestToNative(st);
}

static void ReleaseState(FileDialogState* st) {
    for (auto& kv : st->events)
        if (kv.second) kv.second->Release();
    st->events.clear();
    if (st->props) {
        st->props->Release();
        st->props = nullptr;
    }
    if (st->saveAsItem) {
        st->saveAsItem->Release();
        st->saveAsItem = nullptr;
    }
    if (st->collectedList) {
        st->collectedList->Release();
        st->collectedList = nullptr;
    }
    if (st->filter) {
        st->filter->Release();
        st->filter = nullptr;
    }
    if (st->nativeOpen) {
        st->nativeOpen->Release();
        st->nativeOpen = nullptr;
    }
    if (st->nativeSave) {
        st->nativeSave->Release();
        st->nativeSave = nullptr;
    }
    if (st->native) {
        st->native->Release();
        st->native = nullptr;
    }
}

// Interfaces only the system dialog provides. A QueryInterface for anything else
// (IMarshal, IAgileObject, ITypeInfo, the opposite dialog interface, ...) must be
// refused as-is: probing must never create and switch to the native dialog behind
// the application's back. When one of these is requested and the fallback setting
// is on, the native dialog is created and the request onwards uses it.
static bool NeedsNativeFallback(REFIID riid) {
    return IsEqualIID(riid, kIID_IFileDialog2);
}

static HRESULT FallbackQuery(FileDialogState* st, REFIID riid, void** ppv) {
    *ppv = nullptr;
    if (!st || !NeedsNativeFallback(riid)) return E_NOINTERFACE;
    if (!g_cfgFallback) return E_NOINTERFACE;
    if (!EnsureNative(st)) return E_NOINTERFACE;
    IUnknown* unk = nullptr;
    if (st->save) {
        if (st->nativeSave) st->nativeSave->QueryInterface(riid, (void**)&unk);
    } else {
        if (st->nativeOpen) st->nativeOpen->QueryInterface(riid, (void**)&unk);
    }
    if (!unk && st->native) st->native->QueryInterface(riid, (void**)&unk);
    if (!unk) return E_NOINTERFACE;
    *ppv = unk;
    return S_OK;
}

// ---------------------------------------------------------------- IFileDialogCustomize

// App-added controls (REAPER's "Save project" options: Create subdirectory, Copy all media,
// Format..., Trim media, ...). They are stored on the state and drawn by the panel.
class FileDialogCustomize final : public IFileDialogCustomize {
public:
    FileDialogState* st = nullptr;

    ULONG STDMETHODCALLTYPE AddRef() override { return (ULONG)InterlockedIncrement(&st->refs); }
    ULONG STDMETHODCALLTYPE Release() override {
        LONG r = InterlockedDecrement(&st->refs);
        if (r == 0) DestroyInstance(st);
        return (ULONG)r;
    }
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID riid, void** ppv) override {
        if (!ppv) return E_POINTER;
        *ppv = nullptr;
        if (IsEqualIID(riid, kIID_IUnknown) || IsEqualIID(riid, kIID_IFileDialogCustomize)) {
            *ppv = static_cast<IFileDialogCustomize*>(this);
            AddRef();
            return S_OK;
        }
        return E_NOINTERFACE;
    }

    CustControl* Find(DWORD id) {
        for (auto& c : st->controls)
            if (c.id == id) return &c;
        return nullptr;
    }
    static CustItem* FindItem(CustControl* c, DWORD id) {
        if (!c) return nullptr;
        for (auto& it : c->items)
            if (it.id == id) return &it;
        return nullptr;
    }
    CustControl* Add(DWORD id, CustKind kind, const wchar_t* label = L"") {
        CustControl* c = Find(id);
        if (c) return c;
        CustControl nc;
        nc.id = id;
        nc.kind = kind;
        nc.label = label ? label : L"";
        st->controls.push_back(nc);
        return &st->controls.back();
    }
    void Changed() {
        if (st && st->ui) st->ui->ControlsChanged();
    }

    HRESULT STDMETHODCALLTYPE EnableOpenDropDown(DWORD) override { return S_OK; }
    HRESULT STDMETHODCALLTYPE AddMenu(DWORD id, LPCWSTR label) override {
        Add(id, CustKind::Combo, label);
        Changed();
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE AddPushButton(DWORD id, LPCWSTR label) override {
        Add(id, CustKind::Button, label);
        Changed();
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE AddComboBox(DWORD id) override {
        Add(id, CustKind::Combo);
        Changed();
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE AddRadioButtonList(DWORD id) override {
        Add(id, CustKind::Combo);
        Changed();
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE AddCheckButton(DWORD id, LPCWSTR label, BOOL checked) override {
        CustControl* c = Add(id, CustKind::Check, label);
        c->checked = checked != FALSE;
        Changed();
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE AddEditBox(DWORD id, LPCWSTR text) override {
        CustControl* c = Add(id, CustKind::Edit);
        c->text = text ? text : L"";
        Changed();
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE AddSeparator(DWORD id) override {
        Add(id, CustKind::Separator);
        Changed();
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE AddText(DWORD id, LPCWSTR text) override {
        Add(id, CustKind::Text, text);
        Changed();
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE SetControlLabel(DWORD id, LPCWSTR label) override {
        CustControl* c = Find(id);
        if (!c) return E_INVALIDARG;
        c->label = label ? label : L"";
        Changed();
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE GetControlState(DWORD id, CDCONTROLSTATEF* state) override {
        if (!state) return E_POINTER;
        CustControl* c = Find(id);
        *state = c ? (CDCONTROLSTATEF)c->state : CDCS_INACTIVE;
        return c ? S_OK : E_INVALIDARG;
    }
    HRESULT STDMETHODCALLTYPE SetControlState(DWORD id, CDCONTROLSTATEF state) override {
        CustControl* c = Find(id);
        if (!c) return E_INVALIDARG;
        c->state = (DWORD)state;
        Changed();
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE GetEditBoxText(DWORD id, WCHAR** text) override {
        if (!text) return E_POINTER;
        *text = nullptr;
        CustControl* c = Find(id);
        if (!c) return E_INVALIDARG;
        size_t n = c->text.size() + 1;
        WCHAR* p = (WCHAR*)CoTaskMemAlloc(n * sizeof(WCHAR));
        if (!p) return E_OUTOFMEMORY;
        memcpy(p, c->text.c_str(), n * sizeof(WCHAR));
        *text = p;
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE SetEditBoxText(DWORD id, LPCWSTR text) override {
        CustControl* c = Find(id);
        if (!c) return E_INVALIDARG;
        c->text = text ? text : L"";
        Changed();
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE GetCheckButtonState(DWORD id, BOOL* checked) override {
        if (!checked) return E_POINTER;
        *checked = FALSE;
        CustControl* c = Find(id);
        if (!c) return E_INVALIDARG;
        *checked = c->checked ? TRUE : FALSE;
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE SetCheckButtonState(DWORD id, BOOL checked) override {
        CustControl* c = Find(id);
        if (!c) return E_INVALIDARG;
        c->checked = checked != FALSE;
        Changed();
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE AddControlItem(DWORD idCtl, DWORD idItem, LPCWSTR label) override {
        CustControl* c = Find(idCtl);
        if (!c) return E_INVALIDARG;
        if (!FindItem(c, idItem)) {
            CustItem it;
            it.id = idItem;
            it.label = label ? label : L"";
            c->items.push_back(it);
        }
        Changed();
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE RemoveControlItem(DWORD idCtl, DWORD idItem) override {
        CustControl* c = Find(idCtl);
        if (!c) return E_INVALIDARG;
        for (size_t i = 0; i < c->items.size(); i++) {
            if (c->items[i].id == idItem) {
                c->items.erase(c->items.begin() + i);
                if (c->selected == idItem) c->selected = 0;
                break;
            }
        }
        Changed();
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE RemoveAllControlItems(DWORD idCtl) override {
        CustControl* c = Find(idCtl);
        if (!c) return E_INVALIDARG;
        c->items.clear();
        c->selected = 0;
        Changed();
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE GetControlItemState(DWORD idCtl, DWORD idItem, CDCONTROLSTATEF* state) override {
        if (!state) return E_POINTER;
        CustControl* c = Find(idCtl);
        CustItem* it = FindItem(c, idItem);
        if (!it) return E_INVALIDARG;
        *state = (CDCONTROLSTATEF)it->state;
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE SetControlItemState(DWORD idCtl, DWORD idItem, CDCONTROLSTATEF state) override {
        CustControl* c = Find(idCtl);
        CustItem* it = FindItem(c, idItem);
        if (!it) return E_INVALIDARG;
        it->state = (DWORD)state;
        Changed();
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE GetSelectedControlItem(DWORD idCtl, DWORD* idItem) override {
        if (!idItem) return E_POINTER;
        *idItem = 0;
        CustControl* c = Find(idCtl);
        if (!c) return E_INVALIDARG;
        *idItem = c->selected;
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE SetSelectedControlItem(DWORD idCtl, DWORD idItem) override {
        CustControl* c = Find(idCtl);
        if (!c) return E_INVALIDARG;
        if (idItem == 0 || FindItem(c, idItem)) c->selected = idItem;
        Changed();
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE StartVisualGroup(DWORD, LPCWSTR) override { return S_OK; }
    HRESULT STDMETHODCALLTYPE EndVisualGroup() override { return S_OK; }
    HRESULT STDMETHODCALLTYPE MakeProminent(DWORD) override { return S_OK; }
    HRESULT STDMETHODCALLTYPE SetControlItemText(DWORD idCtl, DWORD idItem, LPCWSTR label) override {
        CustControl* c = Find(idCtl);
        CustItem* it = FindItem(c, idItem);
        if (!it) return E_INVALIDARG;
        it->label = label ? label : L"";
        Changed();
        return S_OK;
    }
};

// Raises IFileDialogControlEvents on the app's IFileDialogEvents sinks (they usually also
// implement IFileDialogControlEvents). what: 0 = check button toggled, 1 = button clicked,
// 2 = combo item selected.
static void NotifyControlEvent(FileDialogState* st, int index, int what) {
    if (!st || index < 0 || index >= (int)st->controls.size()) return;
    DWORD ctlId = st->controls[index].id;
    BOOL checked = st->controls[index].checked ? TRUE : FALSE;
    DWORD itemId = st->controls[index].selected;
    vector<IFileDialogControlEvents*> sinks;
    for (auto& kv : st->events) {
        if (!kv.second) continue;
        IFileDialogControlEvents* ce = nullptr;
        if (SUCCEEDED(kv.second->QueryInterface(kIID_IFileDialogControlEvents, (void**)&ce)) && ce)
            sinks.push_back(ce);
    }
    IFileDialogCustomize* cust = st->cust;
    for (auto* s : sinks) {
        if (what == 0) s->OnCheckButtonToggled(cust, ctlId, checked);
        else if (what == 1) s->OnButtonClicked(cust, ctlId);
        else if (what == 2) s->OnItemSelected(cust, ctlId, itemId);
    }
    for (auto* s : sinks) s->Release();
    if (st->ui) st->ui->ControlsChanged();
}

static bool InvokeOnFileOk(FileDialogState* st) {
    if (!st || !st->self) return true;
    vector<IFileDialogEvents*> sinks;
    for (auto& kv : st->events)
        if (kv.second) {
            kv.second->AddRef();
            sinks.push_back(kv.second);
        }
    bool ok = true;
    for (auto* s : sinks) {
        if (ok) {
            HRESULT hr = s->OnFileOk(st->self);
            if (hr == S_FALSE) ok = false;
        }
        s->Release();
    }
    return ok;
}

static HRESULT ShowOurs(FileDialogState* st, HWND owner, IFileDialog* self) {
    if (!st) return E_UNEXPECTED;
    if (st->shown) return E_UNEXPECTED;
    st->accepted = false;
    st->results.clear();
    st->self = self;
    Request r;
    r.mode = st->save ? Mode::Save : ((st->options & FOS_PICKFOLDERS) ? Mode::Folder : Mode::Open);
    r.overwritePrompt = st->save && ((st->options & FOS_OVERWRITEPROMPT) != 0);
    r.noChangeDir = (st->options & FOS_NOCHANGEDIR) != 0;
    r.multiSelect = !st->save && ((st->options & FOS_ALLOWMULTISELECT) != 0);
    r.title = st->req.title;
    r.okLabel = st->req.okLabel;
    r.nameLabel = st->req.nameLabel;
    r.fileName = st->req.fileName;
    r.folder = st->req.folder;
    r.defaultFolder = st->defaultFolder;
    r.defaultExt = st->req.defaultExt;
    r.filters = st->req.filters;
    r.filterIndex = st->req.filterIndex;
    r.options = st->options;
    r.controls = &st->controls;

    DialogUi ui;
    ui.owner = owner;
    ui.req = r;
    st->ui = &ui;
    ui.onControlEvent = [st](int idx, int what) { NotifyControlEvent(st, idx, what); };
    ui.beforeAccept = [st](DialogUi& dlg) -> bool {
        wstring nm = dlg.GetNameText();
        if (!nm.empty()) st->req.fileName = nm;
        st->results = dlg.results;
        st->resultFolder = dlg.resultFolder;
        return InvokeOnFileOk(st);
    };
    st->shown = true;
    Dbg(12, owner ? (long)(intptr_t)owner : 0, st->save ? 1 : 0, (long)(intptr_t)self);
    int rc = ui.RunModal();
    Dbg(13, rc, st->accepted ? 1 : 0);
    st->ui = nullptr;
    st->shown = false;
    st->self = nullptr;
    if (rc < 0) {
        // The panel could not be shown (nested dialog, window creation failure); show the system dialog.
        if (EnsureNative(st) && st->native) return st->native->Show(owner);
        return E_FAIL;
    }
    if (rc == 1) {
        st->accepted = true;
        return S_OK;
    }
    st->results.clear();
    return HRESULT_FROM_WIN32(ERROR_CANCELLED);
}

// ---------------------------------------------------------------- interfaces

template <class Base>
class FileDialogBase : public Base {
public:
    FileDialogState* st = nullptr;
    IFileDialog* N() const { return st ? st->native : nullptr; }

    HRESULT STDMETHODCALLTYPE Show(HWND hwndOwner) override {
        if (N()) return N()->Show(hwndOwner);
        return ShowOurs(st, hwndOwner, static_cast<IFileDialog*>(this));
    }
    HRESULT STDMETHODCALLTYPE SetFileTypes(UINT c, const COMDLG_FILTERSPEC* specs) override {
        if (N()) return N()->SetFileTypes(c, specs);
        st->req.filters.clear();
        for (UINT i = 0; i < c && specs; i++) {
            Filter f;
            f.label = specs[i].pszName ? specs[i].pszName : L"";
            f.spec = specs[i].pszSpec ? specs[i].pszSpec : L"*.*";
            st->req.filters.push_back(f);
        }
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE SetFileTypeIndex(UINT i) override {
        if (N()) return N()->SetFileTypeIndex(i);
        st->req.filterIndex = i > 0 ? (int)i - 1 : 0;
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE GetFileTypeIndex(UINT* pi) override {
        if (N()) return N()->GetFileTypeIndex(pi);
        if (!pi) return E_POINTER;
        *pi = (UINT)st->req.filterIndex + 1;
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE Advise(IFileDialogEvents* pfde, DWORD* cookie) override {
        if (N()) return N()->Advise(pfde, cookie);
        if (!cookie) return E_POINTER;
        if (!pfde) {
            *cookie = 0;
            return S_OK;
        }
        pfde->AddRef();
        DWORD c = st->nextCookie++;
        if (c == 0) c = st->nextCookie++;
        st->events[c] = pfde;
        *cookie = c;
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE Unadvise(DWORD c) override {
        if (N()) return N()->Unadvise(c);
        auto it = st->events.find(c);
        if (it == st->events.end()) return E_INVALIDARG;
        if (it->second) it->second->Release();
        st->events.erase(it);
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE SetOptions(FILEOPENDIALOGOPTIONS fos) override {
        if (N()) return N()->SetOptions(fos);
        st->options = fos;
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE GetOptions(FILEOPENDIALOGOPTIONS* pfos) override {
        if (N()) return N()->GetOptions(pfos);
        if (!pfos) return E_POINTER;
        *pfos = st->options;
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE SetDefaultFolder(IShellItem* psi) override {
        if (N()) return N()->SetDefaultFolder(psi);
        st->defaultFolder = ShellItemPath(psi);
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE SetFolder(IShellItem* psi) override {
        if (N()) return N()->SetFolder(psi);
        st->req.folder = ShellItemPath(psi);
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE GetFolder(IShellItem** ppsi) override {
        if (N()) return N()->GetFolder(ppsi);
        if (!ppsi) return E_POINTER;
        *ppsi = nullptr;
        wstring p = !st->resultFolder.empty() ? st->resultFolder
                                              : (!st->req.folder.empty() ? st->req.folder : st->defaultFolder);
        if (p.empty()) return E_FAIL;
        return MakeShellItem(p, ppsi);
    }
    HRESULT STDMETHODCALLTYPE GetCurrentSelection(IShellItem** ppsi) override {
        if (N()) return N()->GetCurrentSelection(ppsi);
        if (!ppsi) return E_POINTER;
        *ppsi = nullptr;
        if (!st->accepted || st->results.empty()) return E_UNEXPECTED;
        return MakeShellItem(st->results[0], ppsi);
    }
    HRESULT STDMETHODCALLTYPE SetFileName(LPCWSTR name) override {
        if (N()) return N()->SetFileName(name);
        st->req.fileName = name ? name : L"";
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE GetFileName(LPWSTR* psz) override {
        if (N()) return N()->GetFileName(psz);
        if (!psz) return E_POINTER;
        *psz = nullptr;
        wstring name;
        if (st->accepted && !st->results.empty())
            name = LeafOf(st->results[0]);
        else
            name = st->req.fileName;
        return SHStrDupW(name.c_str(), psz);
    }
    HRESULT STDMETHODCALLTYPE SetTitle(LPCWSTR t) override {
        if (N()) return N()->SetTitle(t);
        st->req.title = t ? t : L"";
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE SetOkButtonLabel(LPCWSTR t) override {
        if (N()) return N()->SetOkButtonLabel(t);
        st->req.okLabel = t ? t : L"";
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE SetFileNameLabel(LPCWSTR t) override {
        if (N()) return N()->SetFileNameLabel(t);
        st->req.nameLabel = t ? t : L"";
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE GetResult(IShellItem** ppsi) override {
        if (N()) return N()->GetResult(ppsi);
        if (!ppsi) return E_POINTER;
        *ppsi = nullptr;
        if (!st->accepted || st->results.empty()) return E_UNEXPECTED;
        return MakeShellItem(st->results[0], ppsi);
    }
    HRESULT STDMETHODCALLTYPE AddPlace(IShellItem* psi, FDAP fdap) override {
        if (N()) return N()->AddPlace(psi, fdap);
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE SetDefaultExtension(LPCWSTR ext) override {
        if (N()) return N()->SetDefaultExtension(ext);
        wstring e = ext ? ext : L"";
        while (!e.empty() && e[0] == L'.') e.erase(e.begin());
        st->req.defaultExt = e;
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE Close(HRESULT hr) override {
        if (N()) return N()->Close(hr);
        DialogUi* active = g_activeUi.load();
        if (st->shown && active && active->hwnd) PostMessageW(active->hwnd, WM_CLOSE, 0, 0);
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE SetClientGuid(REFGUID g) override {
        if (N()) return N()->SetClientGuid(g);
        wchar_t buf[64] = L"";
        StringFromGUID2(g, buf, 64);
        st->clientGuid = buf;
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE ClearClientData() override {
        if (N()) return N()->ClearClientData();
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE SetFilter(IShellItemFilter* f) override {
        if (N()) return N()->SetFilter(f);
        if (st->filter) {
            st->filter->Release();
            st->filter = nullptr;
        }
        if (f) {
            f->AddRef();
            st->filter = f;
            if (g_cfgFallback) EnsureNative(st);
        }
        return S_OK;
    }
};

class SaveDialog final : public FileDialogBase<IFileSaveDialog> {
public:
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID riid, void** ppv) override {
        if (!ppv) return E_POINTER;
        *ppv = nullptr;
        if (IsEqualIID(riid, kIID_IUnknown) || IsEqualIID(riid, kIID_IFileDialog) || IsEqualIID(riid, kIID_IModalWindow)) {
            *ppv = static_cast<IFileDialog*>(this);
            AddRef();
            return S_OK;
        }
        if (IsEqualIID(riid, kIID_IFileSaveDialog)) {
            *ppv = static_cast<IFileSaveDialog*>(this);
            AddRef();
            return S_OK;
        }
        if (IsEqualIID(riid, kIID_IFileDialogCustomize)) {
            if (st->native) return st->native->QueryInterface(riid, ppv);
            if (st->cust) {
                *ppv = st->cust;
                st->cust->AddRef();
                return S_OK;
            }
        }
        return FallbackQuery(st, riid, ppv);
    }
    ULONG STDMETHODCALLTYPE AddRef() override { return (ULONG)InterlockedIncrement(&st->refs); }
    ULONG STDMETHODCALLTYPE Release() override {
        LONG r = InterlockedDecrement(&st->refs);
        if (r == 0) DestroyInstance(st);
        return (ULONG)r;
    }
    HRESULT STDMETHODCALLTYPE SetSaveAsItem(IShellItem* psi) override {
        if (st->nativeSave) return st->nativeSave->SetSaveAsItem(psi);
        if (st->saveAsItem) {
            st->saveAsItem->Release();
            st->saveAsItem = nullptr;
        }
        if (psi) {
            psi->AddRef();
            st->saveAsItem = psi;
            wstring p = ShellItemPath(psi);
            if (!p.empty()) {
                wstring dir = ParentPath(p);
                if (DirExists(dir)) {
                    st->req.folder = dir;
                    st->req.fileName = LeafOf(p);
                } else {
                    st->req.fileName = LeafOf(p);
                }
            }
        }
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE SetProperties(IPropertyStore* p) override {
        if (st->nativeSave) return st->nativeSave->SetProperties(p);
        if (st->props) {
            st->props->Release();
            st->props = nullptr;
        }
        if (p) {
            p->AddRef();
            st->props = p;
            if (g_cfgFallback) EnsureNative(st);
        }
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE SetCollectedProperties(IPropertyDescriptionList* pList, WINBOOL fAppendDefault) override {
        if (st->nativeSave) return st->nativeSave->SetCollectedProperties(pList, fAppendDefault);
        if (st->collectedList) {
            st->collectedList->Release();
            st->collectedList = nullptr;
        }
        if (pList) {
            pList->AddRef();
            st->collectedList = pList;
            st->collectedAppend = fAppendDefault;
            if (g_cfgFallback) EnsureNative(st);
        }
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE GetProperties(IPropertyStore** pp) override {
        if (st->nativeSave) return st->nativeSave->GetProperties(pp);
        if (!pp) return E_POINTER;
        *pp = nullptr;
        return E_NOTIMPL;
    }
    HRESULT STDMETHODCALLTYPE ApplyProperties(IShellItem* psi, IPropertyStore* ps, HWND hwnd,
                                              IFileOperationProgressSink* sink) override {
        if (st->nativeSave) return st->nativeSave->ApplyProperties(psi, ps, hwnd, sink);
        return S_OK;
    }
};

class OpenDialog final : public FileDialogBase<IFileOpenDialog> {
public:
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID riid, void** ppv) override {
        if (!ppv) return E_POINTER;
        *ppv = nullptr;
        if (IsEqualIID(riid, kIID_IUnknown) || IsEqualIID(riid, kIID_IFileDialog) || IsEqualIID(riid, kIID_IModalWindow)) {
            *ppv = static_cast<IFileDialog*>(this);
            AddRef();
            return S_OK;
        }
        if (IsEqualIID(riid, kIID_IFileOpenDialog)) {
            *ppv = static_cast<IFileOpenDialog*>(this);
            AddRef();
            return S_OK;
        }
        if (IsEqualIID(riid, kIID_IFileDialogCustomize)) {
            if (st->native) return st->native->QueryInterface(riid, ppv);
            if (st->cust) {
                *ppv = st->cust;
                st->cust->AddRef();
                return S_OK;
            }
        }
        return FallbackQuery(st, riid, ppv);
    }
    ULONG STDMETHODCALLTYPE AddRef() override { return (ULONG)InterlockedIncrement(&st->refs); }
    ULONG STDMETHODCALLTYPE Release() override {
        LONG r = InterlockedDecrement(&st->refs);
        if (r == 0) DestroyInstance(st);
        return (ULONG)r;
    }
    HRESULT STDMETHODCALLTYPE GetResults(IShellItemArray** ppenum) override {
        if (st->nativeOpen) return st->nativeOpen->GetResults(ppenum);
        if (!ppenum) return E_POINTER;
        *ppenum = nullptr;
        if (!st->accepted) return E_UNEXPECTED;
        return MakeItemArray(st->results, ppenum);
    }
    HRESULT STDMETHODCALLTYPE GetSelectedItems(IShellItemArray** ppsai) override {
        if (st->nativeOpen) return st->nativeOpen->GetSelectedItems(ppsai);
        return GetResults(ppsai);
    }
};

static HRESULT MakeItemArray(const vector<wstring>& paths, IShellItemArray** out) {
    *out = nullptr;
    if (paths.empty()) return E_UNEXPECTED;
    vector<PIDLIST_ABSOLUTE> pidls;
    for (auto& p : paths) {
        PIDLIST_ABSOLUTE pidl = nullptr;
        if (SUCCEEDED(SHParseDisplayName(p.c_str(), nullptr, &pidl, 0, nullptr)) && pidl) pidls.push_back(pidl);
    }
    if (pidls.empty()) return E_FAIL;
    HRESULT hr = SHCreateShellItemArrayFromIDLists((UINT)pidls.size(), (PCIDLIST_ABSOLUTE_ARRAY)pidls.data(), out);
    for (auto p : pidls) CoTaskMemFree(p);
    return hr;
}

struct DialogAlloc {
    FileDialogState st;
    SaveDialog save;
    OpenDialog open;
    FileDialogCustomize cust;
};

static void DestroyInstance(FileDialogState* st) {
    DialogAlloc* alloc = st->alloc;
    ReleaseState(st);
    delete alloc;
}

static void InitState(FileDialogState* st, bool save) {
    st->save = save;
    st->options = save ? (FOS_OVERWRITEPROMPT | FOS_NOREADONLYRETURN | FOS_PATHMUSTEXIST | FOS_NOCHANGEDIR)
                       : (FOS_PATHMUSTEXIST | FOS_FILEMUSTEXIST | FOS_NOCHANGEDIR);
    st->req.mode = save ? Mode::Save : Mode::Open;
}

static HRESULT CreateOurDialog(REFCLSID clsid, REFIID riid, void** ppv) {
    if (!ppv) return E_POINTER;
    *ppv = nullptr;
    bool save = IsEqualGUID(clsid, kCLSID_FileSaveDialog);
    bool open = IsEqualGUID(clsid, kCLSID_FileOpenDialog);
    if (!save && !open) return E_NOINTERFACE;
    DialogAlloc* alloc = new (std::nothrow) DialogAlloc();
    if (!alloc) return E_OUTOFMEMORY;
    alloc->st.alloc = alloc;
    InitState(&alloc->st, save);
    alloc->save.st = &alloc->st;
    alloc->open.st = &alloc->st;
    alloc->cust.st = &alloc->st;
    alloc->st.cust = &alloc->cust;
    IUnknown* unk = save ? static_cast<IUnknown*>(&alloc->save) : static_cast<IUnknown*>(&alloc->open);
    HRESULT hr = unk->QueryInterface(riid, ppv);
    unk->Release();
    return hr;
}

class OurClassFactory final : public IClassFactory {
public:
    LONG refs = 1;
    bool save = false;
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID riid, void** ppv) override {
        if (!ppv) return E_POINTER;
        if (IsEqualIID(riid, kIID_IUnknown) || IsEqualIID(riid, kIID_IClassFactory)) {
            *ppv = static_cast<IClassFactory*>(this);
            AddRef();
            return S_OK;
        }
        *ppv = nullptr;
        return E_NOINTERFACE;
    }
    ULONG STDMETHODCALLTYPE AddRef() override { return (ULONG)InterlockedIncrement(&refs); }
    ULONG STDMETHODCALLTYPE Release() override {
        LONG r = InterlockedDecrement(&refs);
        if (r == 0) delete this;
        return (ULONG)r;
    }
    HRESULT STDMETHODCALLTYPE CreateInstance(IUnknown* outer, REFIID riid, void** ppv) override {
        if (outer) return CLASS_E_NOAGGREGATION;
        return CreateOurDialog(save ? kCLSID_FileSaveDialog : kCLSID_FileOpenDialog, riid, ppv);
    }
    HRESULT STDMETHODCALLTYPE LockServer(BOOL) override { return S_OK; }
};

// ---------------------------------------------------------------- COM entry point hooks

static bool IsSupportedOurIid(REFIID riid, bool save) {
    if (IsEqualIID(riid, kIID_IUnknown) || IsEqualIID(riid, kIID_IModalWindow) || IsEqualIID(riid, kIID_IFileDialog) ||
        IsEqualIID(riid, kIID_IFileDialogCustomize))
        return true;
    return save ? IsEqualIID(riid, kIID_IFileSaveDialog) : IsEqualIID(riid, kIID_IFileOpenDialog);
}

static bool InterceptCom(REFCLSID clsid, REFIID riid) {
    if (g_inLegacyOriginal) return false;
    bool save = IsEqualGUID(clsid, kCLSID_FileSaveDialog);
    bool open = IsEqualGUID(clsid, kCLSID_FileOpenDialog);
    if (!save && !open) return false;
    if (save && !g_cfgSave) return false;
    if (open && !g_cfgOpen) return false;
    return IsSupportedOurIid(riid, save) || g_cfgFallback;
}

static HRESULT WINAPI CoCreateInstanceHook(REFCLSID clsid, LPUNKNOWN outer, DWORD ctx, REFIID riid, LPVOID* ppv) {
    if (!outer && ppv && InterceptCom(clsid, riid)) {
        HRESULT hr = CreateOurDialog(clsid, riid, ppv);
        if (SUCCEEDED(hr)) return hr;
        if (!g_cfgFallback || hr == E_OUTOFMEMORY) return hr;
    }
    return g_origCoCreateInstance(clsid, outer, ctx, riid, ppv);
}

static HRESULT WINAPI CoCreateInstanceExHook(REFCLSID clsid, LPUNKNOWN outer, DWORD ctx, COSERVERINFO* server,
                                             ULONG count, MULTI_QI* results) {
    bool save = IsEqualGUID(clsid, kCLSID_FileSaveDialog);
    bool open = IsEqualGUID(clsid, kCLSID_FileOpenDialog);
    if (!g_inLegacyOriginal && !outer && !server && results && count > 0 && (save || open) &&
        (save ? g_cfgSave : g_cfgOpen)) {
        IUnknown* first = nullptr;
        HRESULT overall = S_OK;
        for (ULONG i = 0; i < count; i++) {
            results[i].pItf = nullptr;
            results[i].hr = E_NOINTERFACE;
            if (!results[i].pIID) {
                results[i].hr = E_INVALIDARG;
                if (SUCCEEDED(overall)) overall = E_INVALIDARG;
                continue;
            }
            REFIID riid = *results[i].pIID;
            if (!IsSupportedOurIid(riid, save) && !g_cfgFallback) {
                if (SUCCEEDED(overall)) overall = E_NOINTERFACE;
                continue;
            }
            void* pv = nullptr;
            HRESULT hr;
            if (!first) {
                hr = CreateOurDialog(clsid, riid, &pv);
                if (SUCCEEDED(hr)) first = (IUnknown*)pv;
            } else {
                hr = first->QueryInterface(riid, &pv);
            }
            results[i].pItf = (IUnknown*)pv;
            results[i].hr = hr;
            if (FAILED(hr) && SUCCEEDED(overall)) overall = hr;
        }
        // Every results[i].pItf holds its own reference; `first` only aliases results[0]'s.
        return overall;
    }
    return g_origCoCreateInstanceEx(clsid, outer, ctx, server, count, results);
}

static HRESULT WINAPI CoGetClassObjectHook(REFCLSID clsid, DWORD ctx, LPVOID reserved, REFIID riid, LPVOID* ppv) {
    if (ppv) *ppv = nullptr;
    bool save = IsEqualGUID(clsid, kCLSID_FileSaveDialog);
    bool open = IsEqualGUID(clsid, kCLSID_FileOpenDialog);
    if (!g_inLegacyOriginal && !reserved && ppv && (save || open) && (save ? g_cfgSave : g_cfgOpen)) {
        OurClassFactory* f = new (std::nothrow) OurClassFactory();
        if (!f) return E_OUTOFMEMORY;
        f->save = save;
        HRESULT hr = f->QueryInterface(riid, ppv);
        f->Release();
        return hr;
    }
    return g_origCoGetClassObject(clsid, ctx, reserved, riid, ppv);
}

// ===== 60_hooks.inc =====
}  // namespace afd

using namespace afd;

// ---------------------------------------------------------------- legacy common dialogs (comdlg32)

static thread_local bool g_ourLast = false;
static thread_local DWORD g_cdErr = 0;

static decltype(&GetOpenFileNameW) g_origOpenW = nullptr;
static decltype(&GetSaveFileNameW) g_origSaveW = nullptr;
static decltype(&GetOpenFileNameA) g_origOpenA = nullptr;
static decltype(&GetSaveFileNameA) g_origSaveA = nullptr;
static decltype(&CommDlgExtendedError) g_origCdErr = nullptr;

struct OfnCtx {
    bool save = false;
    DWORD flags = 0;
    HWND owner = nullptr;
    Request req;
};

struct OfnOut {
    wstring fileBuf;
    wstring fileTitle;
    WORD offset = 0;
    WORD extOffset = 0;
};

static OfnOut BuildOfnOut(const OfnCtx& ctx, DialogUi& ui) {
    OfnOut o;
    if (ui.results.empty()) return o;
    DWORD fl = ctx.flags;
    bool explorer = (fl & OFN_EXPLORER) != 0;
    bool multi = ((fl & OFN_ALLOWMULTISELECT) != 0) && ui.results.size() > 1;
    if (multi && explorer) {
        wstring dir = ParentPath(ui.results[0]);
        o.fileBuf = dir;
        o.fileBuf.push_back(L'\0');
        o.offset = (WORD)o.fileBuf.size();
        for (size_t i = 0; i < ui.results.size(); i++) {
            wstring leaf = LeafOf(ui.results[i]);
            if (i == 0) {
                size_t dot = leaf.rfind(L'.');
                size_t rel = (dot == wstring::npos || dot == 0) ? leaf.size() : dot;
                o.extOffset = (WORD)(o.offset + rel);
            }
            o.fileBuf += leaf;
            o.fileBuf.push_back(L'\0');
        }
        o.fileBuf.push_back(L'\0');
        o.fileTitle = LeafOf(ui.results[0]);
    } else {
        const wstring& full = ui.results[0];
        wstring leaf = LeafOf(full);
        o.fileBuf = full;
        size_t start = full.size() - leaf.size();
        o.offset = (WORD)start;
        size_t dot = leaf.rfind(L'.');
        o.extOffset = (dot == wstring::npos || dot == 0) ? (WORD)(start + leaf.size()) : (WORD)(start + dot);
        o.fileTitle = leaf;
    }
    return o;
}

static wstring AnsiToWide(const char* s) {
    if (!s || !*s) return L"";
    int n = MultiByteToWideChar(CP_ACP, 0, s, -1, nullptr, 0);
    if (n <= 1) return L"";
    wstring w((size_t)n - 1, L'\0');
    MultiByteToWideChar(CP_ACP, 0, s, -1, w.data(), n);
    return w;
}

static BOOL HandleOfnW(LPOPENFILENAMEW pn, bool save, BOOL& result) {
    result = FALSE;
    if (!pn) return FALSE;
    if (pn->lStructSize < OPENFILENAME_SIZE_VERSION_400W) return FALSE;
    DWORD fl = pn->Flags;
    if (fl & (OFN_ENABLEHOOK | OFN_ENABLETEMPLATE | OFN_ENABLETEMPLATEHANDLE)) return FALSE;
    if ((fl & OFN_ALLOWMULTISELECT) && !(fl & OFN_EXPLORER)) return FALSE;

    OfnCtx ctx;
    ctx.save = save;
    ctx.flags = fl;
    ctx.owner = pn->hwndOwner;
    Request& r = ctx.req;
    r.mode = save ? Mode::Save : Mode::Open;
    r.overwritePrompt = save && (fl & OFN_OVERWRITEPROMPT) != 0;
    r.noChangeDir = (fl & OFN_NOCHANGEDIR) != 0;
    r.multiSelect = !save && (fl & OFN_ALLOWMULTISELECT) != 0;
    r.title = pn->lpstrTitle ? pn->lpstrTitle : L"";
    r.folder = pn->lpstrInitialDir ? pn->lpstrInitialDir : L"";
    r.defaultExt = pn->lpstrDefExt ? pn->lpstrDefExt : L"";
    if (pn->lpstrFile && pn->nMaxFile) r.fileName = pn->lpstrFile;
    if (pn->lpstrFilter) {
        const wchar_t* q = pn->lpstrFilter;
        for (int guard = 0; guard < 64; guard++) {
            wstring label = q;
            if (label.empty()) break;
            q += label.size() + 1;
            wstring spec = q;
            if (spec.empty()) break;
            q += spec.size() + 1;
            Filter f;
            f.label = label;
            f.spec = spec;
            r.filters.push_back(f);
        }
    }
    r.filterIndex = pn->nFilterIndex > 0 ? (int)pn->nFilterIndex - 1 : 0;
    r.options = FOS_FORCEFILESYSTEM | FOS_PATHMUSTEXIST;
    if ((fl & OFN_FILEMUSTEXIST) && !(fl & OFN_NOVALIDATE)) r.options |= FOS_FILEMUSTEXIST;

    DialogUi ui;
    ui.owner = pn->hwndOwner;
    ui.req = r;
    int rc = ui.RunModal();
    if (rc < 0) return FALSE;  // could not show the panel: let comdlg32 handle this call
    g_ourLast = true;
    g_cdErr = 0;
    if (rc != 1) return TRUE;

    OfnOut o = BuildOfnOut(ctx, ui);
    if (o.fileBuf.empty()) return TRUE;
    size_t needed = o.fileBuf.size() + (o.fileBuf.back() == L'\0' ? 0 : 1);
    if (!pn->lpstrFile || pn->nMaxFile < needed) {
        g_cdErr = FNERR_BUFFERTOOSMALL;
        return TRUE;
    }
    memcpy(pn->lpstrFile, o.fileBuf.c_str(), needed * sizeof(wchar_t));
    if (pn->lpstrFileTitle && pn->nMaxFileTitle) {
        if (o.fileTitle.size() + 1 > pn->nMaxFileTitle) {
            g_cdErr = FNERR_BUFFERTOOSMALL;
            return TRUE;
        }
        wcscpy(pn->lpstrFileTitle, o.fileTitle.c_str());
    }
    pn->nFileOffset = o.offset;
    pn->nFileExtension = o.extOffset;
    if (!r.filters.empty()) pn->nFilterIndex = (DWORD)(ui.filterIndex + 1);
    if (!r.noChangeDir && !ui.results.empty()) {
        wstring dir = ParentPath(ui.results[0]);
        if (!dir.empty()) SetCurrentDirectoryW(dir.c_str());
    }
    result = TRUE;
    return TRUE;
}

static BOOL HandleOfnA(LPOPENFILENAMEA pa, bool save, BOOL& result) {
    result = FALSE;
    if (!pa) return FALSE;
    if (pa->lStructSize < OPENFILENAME_SIZE_VERSION_400A) return FALSE;
    DWORD fl = pa->Flags;
    if (fl & (OFN_ENABLEHOOK | OFN_ENABLETEMPLATE | OFN_ENABLETEMPLATEHANDLE)) return FALSE;
    if ((fl & OFN_ALLOWMULTISELECT) && !(fl & OFN_EXPLORER)) return FALSE;

    OfnCtx ctx;
    ctx.save = save;
    ctx.flags = fl;
    ctx.owner = pa->hwndOwner;
    Request& r = ctx.req;
    r.mode = save ? Mode::Save : Mode::Open;
    r.overwritePrompt = save && (fl & OFN_OVERWRITEPROMPT) != 0;
    r.noChangeDir = (fl & OFN_NOCHANGEDIR) != 0;
    r.multiSelect = !save && (fl & OFN_ALLOWMULTISELECT) != 0;
    r.title = AnsiToWide(pa->lpstrTitle);
    r.folder = AnsiToWide(pa->lpstrInitialDir);
    r.defaultExt = AnsiToWide(pa->lpstrDefExt);
    if (pa->lpstrFile && pa->nMaxFile) r.fileName = AnsiToWide(pa->lpstrFile);
    if (pa->lpstrFilter) {
        const char* q = pa->lpstrFilter;
        for (int guard = 0; guard < 64 && *q; guard++) {
            wstring label = AnsiToWide(q);
            q += strlen(q) + 1;
            if (!*q) break;
            wstring spec = AnsiToWide(q);
            q += strlen(q) + 1;
            Filter f;
            f.label = label;
            f.spec = spec;
            r.filters.push_back(f);
        }
    }
    r.filterIndex = pa->nFilterIndex > 0 ? (int)pa->nFilterIndex - 1 : 0;
    r.options = FOS_FORCEFILESYSTEM | FOS_PATHMUSTEXIST;
    if ((fl & OFN_FILEMUSTEXIST) && !(fl & OFN_NOVALIDATE)) r.options |= FOS_FILEMUSTEXIST;

    DialogUi ui;
    ui.owner = pa->hwndOwner;
    ui.req = r;
    int rc = ui.RunModal();
    if (rc < 0) return FALSE;
    g_ourLast = true;
    g_cdErr = 0;
    if (rc != 1) return TRUE;

    OfnOut o = BuildOfnOut(ctx, ui);
    if (o.fileBuf.empty()) return TRUE;
    bool endsNull = !o.fileBuf.empty() && o.fileBuf.back() == L'\0';
    int wideLen = (int)o.fileBuf.size();
    int converted = WideCharToMultiByte(CP_ACP, 0, o.fileBuf.c_str(), wideLen, nullptr, 0, nullptr, nullptr);
    int bytesNeeded = converted + (endsNull ? 0 : 1);
    if (converted <= 0 || bytesNeeded <= 0 || !pa->lpstrFile || pa->nMaxFile < (DWORD)bytesNeeded) {
        g_cdErr = FNERR_BUFFERTOOSMALL;
        return TRUE;
    }
    WideCharToMultiByte(CP_ACP, 0, o.fileBuf.c_str(), wideLen, pa->lpstrFile, converted, nullptr, nullptr);
    if (!endsNull) pa->lpstrFile[converted] = 0;
    if (pa->lpstrFileTitle && pa->nMaxFileTitle) {
        int tconv = WideCharToMultiByte(CP_ACP, 0, o.fileTitle.c_str(), (int)o.fileTitle.size(), nullptr, 0, nullptr, nullptr);
        if (tconv + 1 > (int)pa->nMaxFileTitle) {
            g_cdErr = FNERR_BUFFERTOOSMALL;
            return TRUE;
        }
        WideCharToMultiByte(CP_ACP, 0, o.fileTitle.c_str(), (int)o.fileTitle.size(), pa->lpstrFileTitle, tconv, nullptr,
                            nullptr);
        pa->lpstrFileTitle[tconv] = 0;
    }
    // Offsets in bytes for the ANSI buffer.
    {
        bool multi = ((fl & OFN_ALLOWMULTISELECT) != 0) && ui.results.size() > 1 && ((fl & OFN_EXPLORER) != 0);
        const wstring& first = ui.results[0];
        wstring leaf = LeafOf(first);
        int leafLen = WideCharToMultiByte(CP_ACP, 0, leaf.c_str(), (int)leaf.size(), nullptr, 0, nullptr, nullptr);
        size_t dot = leaf.rfind(L'.');
        size_t rel = (dot == wstring::npos || dot == 0) ? leaf.size() : dot;
        if (multi) {
            wstring dir = ParentPath(first);
            int dirLen = WideCharToMultiByte(CP_ACP, 0, dir.c_str(), (int)dir.size(), nullptr, 0, nullptr, nullptr);
            pa->nFileOffset = (WORD)(dirLen + 1);
            int pre = WideCharToMultiByte(CP_ACP, 0, leaf.c_str(), (int)rel, nullptr, 0, nullptr, nullptr);
            pa->nFileExtension = (WORD)(pa->nFileOffset + pre);
        } else {
            int fullLen = WideCharToMultiByte(CP_ACP, 0, first.c_str(), (int)first.size(), nullptr, 0, nullptr, nullptr);
            pa->nFileOffset = (WORD)std::max(0, fullLen - leafLen);
            int pre = WideCharToMultiByte(CP_ACP, 0, leaf.c_str(), (int)rel, nullptr, 0, nullptr, nullptr);
            pa->nFileExtension = (WORD)(pa->nFileOffset + pre);
        }
    }
    if (!r.filters.empty()) pa->nFilterIndex = (DWORD)(ui.filterIndex + 1);
    if (!r.noChangeDir && !ui.results.empty()) {
        wstring dir = ParentPath(ui.results[0]);
        if (!dir.empty()) SetCurrentDirectoryW(dir.c_str());
    }
    result = TRUE;
    return TRUE;
}

static BOOL WINAPI OpenHookW(LPOPENFILENAMEW pn) {
    if (!g_cfgOpen || !g_origOpenW) return g_origOpenW ? g_origOpenW(pn) : FALSE;
    g_ourLast = false;
    g_cdErr = 0;
    BOOL res = FALSE;
    if (HandleOfnW(pn, false, res)) return res;
    g_inLegacyOriginal = true;
    BOOL r = g_origOpenW(pn);
    g_inLegacyOriginal = false;
    return r;
}

static BOOL WINAPI SaveHookW(LPOPENFILENAMEW pn) {
    if (!g_cfgSave || !g_origSaveW) return g_origSaveW ? g_origSaveW(pn) : FALSE;
    g_ourLast = false;
    g_cdErr = 0;
    BOOL res = FALSE;
    if (HandleOfnW(pn, true, res)) return res;
    g_inLegacyOriginal = true;
    BOOL r = g_origSaveW(pn);
    g_inLegacyOriginal = false;
    return r;
}

static BOOL WINAPI OpenHookA(LPOPENFILENAMEA pn) {
    if (!g_cfgOpen || !g_origOpenA) return g_origOpenA ? g_origOpenA(pn) : FALSE;
    g_ourLast = false;
    g_cdErr = 0;
    BOOL res = FALSE;
    if (HandleOfnA(pn, false, res)) return res;
    g_inLegacyOriginal = true;
    BOOL r = g_origOpenA(pn);
    g_inLegacyOriginal = false;
    return r;
}

static BOOL WINAPI SaveHookA(LPOPENFILENAMEA pn) {
    if (!g_cfgSave || !g_origSaveA) return g_origSaveA ? g_origSaveA(pn) : FALSE;
    g_ourLast = false;
    g_cdErr = 0;
    BOOL res = FALSE;
    if (HandleOfnA(pn, true, res)) return res;
    g_inLegacyOriginal = true;
    BOOL r = g_origSaveA(pn);
    g_inLegacyOriginal = false;
    return r;
}

static DWORD WINAPI CdErrHook() {
    if (g_ourLast) {
        g_ourLast = false;
        return g_cdErr;
    }
    return g_origCdErr ? g_origCdErr() : 0;
}

// ---------------------------------------------------------------- hook installation

static HINSTANCE g_mod = nullptr;
static std::atomic<bool> g_unloading{false};
static std::atomic<int> g_comdlgState{0};  // 0 = pending, 1 = installing, 2 = done
static std::atomic<int> g_comState{0};     // 0 = pending, 1 = installing, 2 = done
static decltype(&LoadLibraryExW) g_origLoadLibrary = nullptr;

template <class T>
static bool HookProc(HMODULE mod, const char* name, T hook, T* orig) {
    if (!mod) return false;
    T target = (T)GetProcAddress(mod, name);
    if (!target) return false;
    return Wh_SetFunctionHook((void*)target, (void*)hook, (void**)orig) != FALSE;
}

static bool InstallComdlg(bool apply) {
    if (g_unloading || g_comdlgState.load(std::memory_order_acquire) == 2) return true;
    int expected = 0;
    // Only one thread installs; a concurrent loader keeps the un-hooked comdlg32 for now.
    if (!g_comdlgState.compare_exchange_strong(expected, 1, std::memory_order_acq_rel)) return true;
    HMODULE comdlg = GetModuleHandleW(L"comdlg32.dll");
    if (!comdlg) {
        g_comdlgState.store(0, std::memory_order_release);
        return true;
    }
    // Pin comdlg32 so the addresses we hook cannot go away.
    HMODULE pinned = nullptr;
    if (auto anyProc = GetProcAddress(comdlg, "GetOpenFileNameW"))
        GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS, (LPCWSTR)anyProc, &pinned);
    (void)pinned;
    bool ok = true;
    if (!g_origOpenW) ok = HookProc(comdlg, "GetOpenFileNameW", OpenHookW, &g_origOpenW) && ok;
    if (!g_origSaveW) ok = HookProc(comdlg, "GetSaveFileNameW", SaveHookW, &g_origSaveW) && ok;
    if (!g_origOpenA) ok = HookProc(comdlg, "GetOpenFileNameA", OpenHookA, &g_origOpenA) && ok;
    if (!g_origSaveA) ok = HookProc(comdlg, "GetSaveFileNameA", SaveHookA, &g_origSaveA) && ok;
    if (!g_origCdErr) ok = HookProc(comdlg, "CommDlgExtendedError", CdErrHook, &g_origCdErr) && ok;
    if (apply) ok = Wh_ApplyHookOperations() && ok;
    g_comdlgState.store(2, std::memory_order_release);
    if (!ok) Wh_Log(L"ArkeFileDialog: some comdlg32 hooks could not be installed");
    return ok;
}

template <class T>
static bool HookAddr(const void* target, T hook, T* orig) {
    if (!target) return false;
    return Wh_SetFunctionHook((void*)target, (void*)hook, (void**)orig) != FALSE;
}

static bool InstallComHooks(bool apply) {
    if (g_unloading || g_comState.load(std::memory_order_acquire) == 2) return true;
    int expected = 0;
    if (!g_comState.compare_exchange_strong(expected, 1, std::memory_order_acq_rel)) return true;
    HMODULE ole = GetModuleHandleW(L"ole32.dll");
    // Taking the addresses of the COM entry points creates real imports in this DLL, so the
    // loader brings in ole32 and combase with the mod. That matters for apps whose own imports
    // pull in ole32 (e.g. the .NET runtime) without ever going through LoadLibraryExW.
    void* create = (void*)(CoCreateInstanceFn)&CoCreateInstance;
    void* createEx = (void*)(CoCreateInstanceExFn)&CoCreateInstanceEx;
    void* getClass = (void*)(CoGetClassObjectFn)&CoGetClassObject;
    if (ole) {
        // CoCreateInstance & friends are forwarders to combase; GetProcAddress resolves them there.
        if (auto p = (void*)GetProcAddress(ole, "CoCreateInstance")) create = p;
        if (auto p = (void*)GetProcAddress(ole, "CoCreateInstanceEx")) createEx = p;
        if (auto p = (void*)GetProcAddress(ole, "CoGetClassObject")) getClass = p;
    }
    if (!create || !createEx || !getClass) {
        g_comState.store(0, std::memory_order_release);
        return true;
    }
    // Pin the module implementing the addresses (combase) so the hooks stay valid.
    HMODULE pinned = nullptr;
    GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS, (LPCWSTR)create, &pinned);
    bool ok = true;
    if (!g_origCoCreateInstance) ok = HookAddr(create, CoCreateInstanceHook, &g_origCoCreateInstance) && ok;
    if (!g_origCoCreateInstanceEx) ok = HookAddr(createEx, CoCreateInstanceExHook, &g_origCoCreateInstanceEx) && ok;
    if (!g_origCoGetClassObject) ok = HookAddr(getClass, CoGetClassObjectHook, &g_origCoGetClassObject) && ok;
    if (apply) ok = Wh_ApplyHookOperations() && ok;
    g_comState.store(2, std::memory_order_release);
    if (!ok) Wh_Log(L"ArkeFileDialog: some COM entry point hooks could not be installed");
    return ok;
}

static HMODULE WINAPI LoadLibraryHook(LPCWSTR name, HANDLE file, DWORD flags) {
    if (!g_origLoadLibrary) return nullptr;
    bool needCom = g_comState.load(std::memory_order_acquire) != 2;
    bool needComdlg = g_comdlgState.load(std::memory_order_acquire) != 2;
    if ((needCom || needComdlg) && !g_unloading) {
        HMODULE m = g_origLoadLibrary(name, file, flags);
        if (m && !g_unloading &&
            !(flags & (LOAD_LIBRARY_AS_DATAFILE | LOAD_LIBRARY_AS_DATAFILE_EXCLUSIVE | LOAD_LIBRARY_AS_IMAGE_RESOURCE |
                       DONT_RESOLVE_DLL_REFERENCES))) {
            if (g_comState.load(std::memory_order_acquire) != 2) InstallComHooks(true);
            if (g_comdlgState.load(std::memory_order_acquire) != 2) InstallComdlg(true);
        }
        return m;
    }
    [[clang::musttail]] return g_origLoadLibrary(name, file, flags);
}

static bool InteractiveProcess() {
    DWORD session = 0;
    if (!ProcessIdToSessionId(GetCurrentProcessId(), &session) || session == 0) return false;
    using CriticalFn = BOOL(WINAPI*)(HANDLE, PBOOL);
    auto isCritical = (CriticalFn)GetProcAddress(GetModuleHandleW(L"kernel32.dll"), "IsProcessCritical");
    if (isCritical) {
        BOOL critical = FALSE;
        if (isCritical(GetCurrentProcess(), &critical) && critical) return false;
    }
    HANDLE tok = nullptr;
    if (!OpenProcessToken(GetCurrentProcess(), TOKEN_QUERY, &tok)) return false;
    DWORD appContainer = 0, bytes = 0;
    BOOL ok = GetTokenInformation(tok, TokenIsAppContainer, &appContainer, sizeof(appContainer), &bytes);
    CloseHandle(tok);
    if (ok && appContainer) return false;
    return true;
}

static bool ShouldRunInProcess() {
    if (!InteractiveProcess()) return false;
    wstring exe(32768, L'\0');
    DWORD len = GetModuleFileNameW(nullptr, exe.data(), (DWORD)exe.size());
    if (!len || len >= exe.size()) return false;
    exe.resize(len);
    const wchar_t* name = PathFindFileNameW(exe.c_str());
    static const wchar_t* skip[] = {L"windhawk.exe",       L"windhawk-cli.exe", L"csrss.exe",   L"wininit.exe",
                                    L"services.exe",       L"lsass.exe",        L"smss.exe",    L"winlogon.exe",
                                    L"dwm.exe",            L"fontdrvhost.exe",  L"sihost.exe",  L"consent.exe",
                                    L"LogonUI.exe",        L"SecurityHealthService.exe"};
    for (auto s : skip)
        if (!_wcsicmp(name, s)) return false;
    const wchar_t* cmd = GetCommandLineW();
    if (cmd && wcsstr(cmd, L" --type=") && !wcsstr(cmd, L"--utility-sub-type=chrome.mojom.UtilWin")) return false;
    return true;
}

BOOL Wh_ModInit() {
    if (!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                            (LPCWSTR)&Wh_ModInit, &g_mod))
        g_mod = nullptr;
    if (!ShouldRunInProcess()) return FALSE;
    LoadSettings();
    if (!g_cfgOpen && !g_cfgSave) return FALSE;
    InstallComHooks(false);
    InstallComdlg(false);
    // comdlg32 or ole32 is often loaded lazily; catch the load so the hooks can be installed then.
    if (g_comdlgState.load() != 2 || g_comState.load() != 2) {
        HMODULE kb = GetModuleHandleW(L"kernelbase.dll");
        auto fn = kb ? (decltype(&LoadLibraryExW))GetProcAddress(kb, "LoadLibraryExW") : nullptr;
        if (fn) Wh_SetFunctionHook((void*)fn, (void*)LoadLibraryHook, (void**)&g_origLoadLibrary);
    }
    Wh_Log(L"Arke-style File Dialog initialized");
    return TRUE;
}

void Wh_ModBeforeUninit() {
    g_unloading = true;
    // Close an open panel so no window procedure or UI state outlives the mod.
    DialogUi* ui = g_activeUi.load();
    if (ui && ui->hwnd) PostMessageW(ui->hwnd, WM_CLOSE, 0, 0);
    for (int i = 0; i < 300 && g_openDialogs.load() > 0; i++) Sleep(10);
}

void Wh_ModUninit() {}

BOOL Wh_ModSettingsChanged(BOOL* reload) {
    LoadSettings();
    if (reload) *reload = FALSE;
    return TRUE;
}

