// ==WindhawkMod==
// @id              smart-clipboard-sanitizer
// @name            Smart URL & Text Sanitizer on Copy
// @description     Strips tracking params from copied URLs, trims trailing newlines from terminal copies, normalizes curly quotes
// @version         1.0.0
// @author          you
// @include         chrome.exe
// @include         msedge.exe
// @include         firefox.exe
// @include         brave.exe
// @include         vivaldi.exe
// @include         opera.exe
// @include         WindowsTerminal.exe
// @include         OpenConsole.exe
// @include         conhost.exe
// @include         cmd.exe
// @include         powershell.exe
// @include         pwsh.exe
// @include         mintty.exe
// @include         wezterm-gui.exe
// @include         alacritty.exe
// @compilerOptions -luser32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Smart URL & Text Sanitizer on Copy

Hooks `SetClipboardData` inside browsers and terminals and cleans text *before* it
reaches the clipboard, so every app pastes the sanitized version.

- **Tracking parameters**: removes `utm_*`, `fbclid`, `gclid`, `msclkid`, `igshid`, `mc_eid`,
  etc. from any http(s) URL in the copied text. `si=` is removed only on YouTube/Spotify links.
- **Trailing newlines**: stripped for terminal processes only.
- **Curly quotes**: `‘ ’ “ ”` become `' "`.

OLE clipboard (delayed rendering, used by Firefox/Chromium for some formats) ends up calling
`SetClipboardData` when the data is rendered, so it is covered too.

To add more apps, add `@include` lines in the Source code tab.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- stripTracking: true
  $name: Strip tracking parameters from URLs
- trimTrailingNewlines: true
  $name: Trim trailing newlines (terminals only)
- normalizeQuotes: true
  $name: Normalize curly quotes to straight quotes
*/
// ==/WindhawkModSettings==

#include <windows.h>
#include <string>
#include <vector>
#include <algorithm>

struct {
    bool stripTracking;
    bool trimNewlines;
    bool normalizeQuotes;
} g_settings;

bool g_isTerminal = false;

// ---------------------------------------------------------------- helpers

static std::wstring ToLower(std::wstring s) {
    std::transform(s.begin(), s.end(), s.begin(),
                   [](wchar_t c) { return (wchar_t)towlower(c); });
    return s;
}

static bool EndsWith(const std::wstring& s, const std::wstring& suffix) {
    return s.size() >= suffix.size() &&
           s.compare(s.size() - suffix.size(), suffix.size(), suffix) == 0;
}

static bool IsTrackingParam(const std::wstring& rawName, const std::wstring& host) {
    static const wchar_t* prefixes[] = {L"utm_", L"pk_", L"mtm_", L"hsa_"};
    static const wchar_t* exact[] = {
        L"fbclid", L"gclid", L"gclsrc", L"dclid", L"gbraid", L"wbraid", L"msclkid",
        L"igshid", L"igsh", L"mc_eid", L"mc_cid", L"yclid", L"twclid", L"ttclid",
        L"li_fat_id", L"_hsenc", L"_hsmi", L"__hssc", L"__hstc", L"__hsfp",
        L"vero_id", L"oly_enc_id", L"oly_anon_id", L"ref_src", L"ref_url",
        L"s_cid", L"ocid", L"cvid", L"spm", L"_ga", L"_gl", L"mkt_tok"
    };

    std::wstring name = ToLower(rawName);

    for (auto p : prefixes)
        if (name.compare(0, wcslen(p), p) == 0) return true;
    for (auto e : exact)
        if (name == e) return true;

    // "si" is a share-id on these sites, but a legitimate param elsewhere.
    if (name == L"si" &&
        (EndsWith(host, L"youtube.com") || EndsWith(host, L"youtu.be") ||
         EndsWith(host, L"spotify.com")))
        return true;

    return false;
}

static std::wstring SanitizeUrl(const std::wstring& url) {
    size_t hashPos = url.find(L'#');
    size_t end = (hashPos == std::wstring::npos) ? url.size() : hashPos;

    size_t q = url.find(L'?');
    if (q == std::wstring::npos || q >= end) return url;

    // Extract host
    size_t schemeEnd = url.find(L"://");
    size_t hostStart = (schemeEnd == std::wstring::npos) ? 0 : schemeEnd + 3;
    size_t hostEnd = url.find_first_of(L"/?#:", hostStart);
    if (hostEnd == std::wstring::npos) hostEnd = url.size();
    std::wstring host = ToLower(url.substr(hostStart, hostEnd - hostStart));

    std::wstring base = url.substr(0, q);
    std::wstring query = url.substr(q + 1, end - q - 1);
    std::wstring fragment = (hashPos == std::wstring::npos) ? L"" : url.substr(hashPos);

    std::wstring kept;
    size_t pos = 0;
    while (pos <= query.size()) {
        size_t amp = query.find(L'&', pos);
        if (amp == std::wstring::npos) amp = query.size();
        std::wstring part = query.substr(pos, amp - pos);

        if (!part.empty()) {
            size_t eq = part.find(L'=');
            std::wstring name = (eq == std::wstring::npos) ? part : part.substr(0, eq);
            if (!IsTrackingParam(name, host)) {
                if (!kept.empty()) kept += L'&';
                kept += part;
            }
        }
        pos = amp + 1;
    }

    std::wstring result = base;
    if (!kept.empty()) result += L'?' + kept;
    result += fragment;
    return result;
}

static std::wstring SanitizeUrlsInText(const std::wstring& s) {
    std::wstring out;
    size_t i = 0;
    while (i < s.size()) {
        bool isUrl = s.compare(i, 7, L"http://") == 0 ||
                     s.compare(i, 8, L"https://") == 0;
        if (!isUrl) {
            out += s[i++];
            continue;
        }
        size_t j = i;
        while (j < s.size() && !iswspace(s[j])) j++;
        out += SanitizeUrl(s.substr(i, j - i));
        i = j;
    }
    return out;
}

static std::wstring SanitizeText(std::wstring s) {
    if (g_settings.normalizeQuotes) {
        for (auto& c : s) {
            switch (c) {
                case L'\u2018': case L'\u2019': case L'\u201A': case L'\u201B': c = L'\''; break;
                case L'\u201C': case L'\u201D': case L'\u201E': case L'\u201F': c = L'"'; break;
            }
        }
    }

    if (g_settings.stripTracking)
        s = SanitizeUrlsInText(s);

    if (g_settings.trimNewlines && g_isTerminal) {
        while (!s.empty() && (s.back() == L'\n' || s.back() == L'\r'))
            s.pop_back();
    }
    return s;
}

// ------------------------------------------------------- clipboard handling

// Returns a NEW HGLOBAL with sanitized text, or nullptr if nothing changed / failed.
static HGLOBAL BuildSanitizedHandle(UINT format, HANDLE hMem) {
    SIZE_T size = GlobalSize(hMem);
    if (!size) return nullptr;

    void* p = GlobalLock(hMem);
    if (!p) return nullptr;

    std::wstring original;
    if (format == CF_UNICODETEXT) {
        original.assign((const wchar_t*)p, wcsnlen((const wchar_t*)p, size / sizeof(wchar_t)));
    } else { // CF_TEXT
        size_t len = strnlen((const char*)p, size);
        int n = MultiByteToWideChar(CP_ACP, 0, (const char*)p, (int)len, nullptr, 0);
        original.resize(n);
        if (n) MultiByteToWideChar(CP_ACP, 0, (const char*)p, (int)len, &original[0], n);
    }
    GlobalUnlock(hMem);

    std::wstring cleaned = SanitizeText(original);
    if (cleaned == original) return nullptr;

    HGLOBAL hNew = nullptr;
    if (format == CF_UNICODETEXT) {
        SIZE_T bytes = (cleaned.size() + 1) * sizeof(wchar_t);
        hNew = GlobalAlloc(GMEM_MOVEABLE, bytes);
        if (!hNew) return nullptr;
        wchar_t* dst = (wchar_t*)GlobalLock(hNew);
        memcpy(dst, cleaned.c_str(), bytes);
        GlobalUnlock(hNew);
    } else {
        int n = WideCharToMultiByte(CP_ACP, 0, cleaned.c_str(), (int)cleaned.size(),
                                    nullptr, 0, nullptr, nullptr);
        hNew = GlobalAlloc(GMEM_MOVEABLE, (SIZE_T)n + 1);
        if (!hNew) return nullptr;
        char* dst = (char*)GlobalLock(hNew);
        WideCharToMultiByte(CP_ACP, 0, cleaned.c_str(), (int)cleaned.size(),
                            dst, n, nullptr, nullptr);
        dst[n] = '\0';
        GlobalUnlock(hNew);
    }
    return hNew;
}

using SetClipboardData_t = HANDLE(WINAPI*)(UINT, HANDLE);
SetClipboardData_t SetClipboardData_Original;

HANDLE WINAPI SetClipboardData_Hook(UINT uFormat, HANDLE hMem) {
    // hMem == NULL means delayed rendering: nothing to sanitize yet.
    if (hMem && (uFormat == CF_UNICODETEXT || uFormat == CF_TEXT)) {
        HGLOBAL hNew = BuildSanitizedHandle(uFormat, hMem);
        if (hNew) {
            HANDLE r = SetClipboardData_Original(uFormat, hNew);
            if (r) {
                // The clipboard now owns hNew; the caller's handle is orphaned.
                GlobalFree(hMem);
                return r;
            }
            GlobalFree(hNew);
            // fall through and pass the original through untouched
        }
    }
    return SetClipboardData_Original(uFormat, hMem);
}

// ------------------------------------------------------------ mod lifecycle

static void LoadSettings() {
    g_settings.stripTracking   = Wh_GetIntSetting(L"stripTracking") != 0;
    g_settings.trimNewlines    = Wh_GetIntSetting(L"trimTrailingNewlines") != 0;
    g_settings.normalizeQuotes = Wh_GetIntSetting(L"normalizeQuotes") != 0;
}

static bool DetectTerminalProcess() {
    wchar_t path[MAX_PATH];
    if (!GetModuleFileNameW(nullptr, path, MAX_PATH)) return false;
    const wchar_t* name = wcsrchr(path, L'\\');
    name = name ? name + 1 : path;

    static const wchar_t* terminals[] = {
        L"windowsterminal.exe", L"openconsole.exe", L"conhost.exe", L"cmd.exe",
        L"powershell.exe", L"pwsh.exe", L"mintty.exe", L"wezterm-gui.exe", L"alacritty.exe"
    };
    for (auto t : terminals)
        if (_wcsicmp(name, t) == 0) return true;
    return false;
}

BOOL Wh_ModInit() {
    LoadSettings();
    g_isTerminal = DetectTerminalProcess();

    Wh_SetFunctionHook((void*)SetClipboardData,
                       (void*)SetClipboardData_Hook,
                       (void**)&SetClipboardData_Original);
    return TRUE;
}

void Wh_ModSettingsChanged() {
    LoadSettings();
}

void Wh_ModUninit() {}