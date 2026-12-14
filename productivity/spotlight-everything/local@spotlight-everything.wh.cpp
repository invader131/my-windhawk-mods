// ==WindhawkMod==
// @id              spotlight-everything
// @name            Spotlight for Windows (Everything)
// @description     macOS Spotlight clone: Top Hit, grouped results, preview pane, apps/files via Everything, System Settings, commands (shut down, restart...), web search, calculator
// @version         2.5.0
// @author          you
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -lgdi32 -luser32 -ldwmapi -lshell32 -lole32 -lshlwapi -lcomctl32 -ladvapi32 -luuid -lmsimg32 -lversion
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Spotlight for Windows (Everything)

A floating, rounded Spotlight bar with the same structure as macOS:

* **Top Hit** first, then grouped sections: Applications, System Settings, Commands, Folders, Documents, Web Search.
* A **preview pane** on the right for the selected result (big icon, kind, location, size, dates).
* **Smart ranking**: all apps rank above settings, commands and files. Things you launch often rise higher
  (usage history, can be turned off in settings). Fuzzy matching: initials (`vsc` -> Visual Studio Code) and
  loose letter order work for Store apps, System Settings and Commands.
* **Calculator**: type `12*(3+4)` or `2^10`, the result is the Top Hit, Enter copies it.
* **Web search**: the last row searches the web in your browser. Typing a URL (`github.com`, `https://...`) makes "Open ..." the Top Hit.
* **Commands**: Shut Down, Restart, Sleep, Hibernate, Lock Screen, Sign Out, Advanced Startup, Empty Recycle Bin,
  Toggle Dark Mode, Take Screenshot, Mute, Volume, Media keys, Show Desktop, Restart Explorer.
* **System Settings**: ~60 Settings pages plus classic tools (Task Manager, Device Manager, Services, Registry Editor...).
  English names, with Russian keywords too (e.g. "звук", "обои", "блютуз").

## Keys
Hotkey (default Alt+Space) opens/closes. Up / Down / Tab move, Enter opens, Ctrl+Enter reveals in Explorer,
Ctrl+1..9 opens the n-th result, Esc closes immediately.

* **Right click** a result (or press the Menu key / Shift+F10) for the real Explorer context menu on files, folders
  and apps (Open with, Send to, Properties, Cut/Copy, ...) plus "Show in Explorer" and "Copy path".
  Settings, commands and web results get a small Open / Copy menu.
* **Space** previews the selected file/folder/app (Quick Look: images, PDFs, videos, Office files via the shell
  thumbnail, text files as text). Space only previews after you moved in the list with the arrows/Tab, otherwise it is
  a normal space in the search text. Ctrl+Y always toggles the preview. Up/Down keep previewing, Esc closes it.
* **...** button on a section header shows all results of that category (scrollable). Click it again (or Ctrl+E on a
  result of that section) to collapse.

## Scrolling
The mouse wheel and precision touchpad scroll the result list with smooth, animated scrolling (the list shows
"Visible rows" at a time, the rest is scrolled).

## System files
System and tooling noise is hidden by default: the Windows folder (WinSxS and its `amd64_...` / `x86_...` /
`wow64_...` / `msil_...` entries), `win32` items, binaries such as `.dll` / `.sys` / `.mui`, the Recycle Bin,
`AppData`, `node_modules`, `.git`, hidden and system-attribute files. A hint at the bottom of the window says so.
Press **Ctrl+H** (or click the hint) to show them, press again to hide. Typing an extension like `.dll` in the query
also lifts the binary filter.

## Requirements
[Everything](https://www.voidtools.com/) running at the same elevation as Explorer. Apps come from the shell `shell:AppsFolder` (the same list the Start menu uses), so Everything is only needed for files and folders.
Without Everything you still get settings, commands, calculator and web search.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- hotkey: Alt+Space
  $name: Hotkey
  $description: Modifiers and key joined by +, e.g. Alt+Space, Ctrl+Space, Ctrl+Alt+K, Win+Shift+F1
- searchEngine: google
  $name: Web search engine
  $options:
  - google: Google
  - bing: Bing
  - duckduckgo: DuckDuckGo
  - yandex: Yandex
  - custom: Custom (set URL below)
- customSearchUrl: https://example.com/search?q=%s
  $name: Custom search URL
  $description: Use %s where the query goes
- enableSettings: true
  $name: Search System Settings
- enableCommands: true
  $name: Enable commands (shut down, restart, ...)
- confirmPower: true
  $name: Ask for confirmation before shut down / restart / sign out / empty bin
- maxRows: 14
  $name: Visible rows before the list scrolls (6-20)
- showSystemFiles: false
  $name: Show system files by default
  $description: Windows folder, WinSxS, drivers, AppData, hidden/system files... (toggle with Ctrl+H while searching)
- useHistory: true
  $name: Learn from usage
  $description: Apps, settings and commands you open often rank higher
- darkTheme: true
  $name: Dark theme
- opacity: 245
  $name: Window opacity (100-255)
*/
// ==/WindhawkModSettings==

#include <windhawk_api.h>
#include <windows.h>
#include <objbase.h>
#include <commctrl.h>
#include <dwmapi.h>
#include <shellapi.h>
#include <shlwapi.h>
#include <shlobj.h>
#include <cwctype>
#include <cmath>
#include <algorithm>
#include <map>
#include <new>
#include <set>
#include <string>
#include <utility>
#include <vector>

#ifndef GET_X_LPARAM
#define GET_X_LPARAM(lp) ((int)(short)LOWORD(lp))
#endif
#ifndef GET_Y_LPARAM
#define GET_Y_LPARAM(lp) ((int)(short)HIWORD(lp))
#endif
#ifndef WM_POINTERWHEEL
#define WM_POINTERWHEEL 0x024E  // precision touchpads scroll with this instead of WM_MOUSEWHEEL
#endif
#ifndef WM_MOUSEHWHEEL
#define WM_MOUSEHWHEEL 0x020E
#endif
#ifndef WM_POINTERHWHEEL
#define WM_POINTERHWHEEL 0x024F
#endif
#ifndef EM_SETCUEBANNER
#define EM_SETCUEBANNER 0x1501
#endif
#ifndef DWMWA_WINDOW_CORNER_PREFERENCE
#define DWMWA_WINDOW_CORNER_PREFERENCE 33
#endif

// ================================================================ Everything IPC (v1, WM_COPYDATA)
#define EVERYTHING_IPC_COPYDATAQUERYW 2
#define EVERYTHING_IPC_FOLDER 0x1
#define EVERYTHING_IPC_DRIVE 0x2

struct EV_QUERYW {
    DWORD reply_hwnd;
    DWORD reply_copydata_message;
    DWORD search_flags;
    DWORD offset;
    DWORD max_results;
    WCHAR search_string[1];
};
struct EV_ITEMW {
    DWORD flags;
    DWORD filename_offset;
    DWORD path_offset;
};
struct EV_LISTW {
    DWORD totfolders, totfiles, totitems;
    DWORD numfolders, numfiles, numitems;
    DWORD offset;
    EV_ITEMW items[1];
};

// ================================================================ model
enum { KIND_CALC = 0, KIND_APP, KIND_SETTING, KIND_COMMAND, KIND_FOLDER, KIND_FILE, KIND_WEB, KIND_INFO };
enum { SEC_TOP = 0, SEC_APPS, SEC_EXE, SEC_SETTINGS, SEC_COMMANDS, SEC_FOLDERS, SEC_DOCS, SEC_WEB, SEC_COUNT };

static const wchar_t* kSecTitle[SEC_COUNT] = {L"Top Hit", L"Applications", L"Programs", L"System Settings",
                                              L"Commands", L"Folders",  L"Documents",    L"Web Search"};
static const int kSecCap[SEC_COUNT] = {1, 60, 5, 8, 6, 5, 5, 2};  // Folders and Documents: 5 until "..." expands  // the list scrolls, so these can be generous
static const int kExpandCap = 40;  // rows shown for a category after pressing "..."

enum {
    CMD_SHUTDOWN = 1, CMD_RESTART, CMD_SLEEP, CMD_HIBERNATE, CMD_LOCK, CMD_SIGNOUT, CMD_ADVBOOT,
    CMD_EMPTYBIN, CMD_OPENBIN, CMD_DARKMODE, CMD_SCREENSHOT, CMD_MUTE, CMD_VOLUP, CMD_VOLDOWN,
    CMD_PLAYPAUSE, CMD_NEXT, CMD_PREV, CMD_SHOWDESKTOP, CMD_RESTART_EXPLORER
};

struct Item {
    int kind = KIND_FILE;
    std::wstring name, sub, full, dir, typeName, expr;
    const wchar_t* glyph = nullptr;
    int cmd = 0;
    bool confirm = false;
    int score = 0;
    HICON icon = nullptr, big = nullptr;
    HBITMAP thumb = nullptr;
    bool iconTried = false, bigTried = false, infoTried = false, thumbTried = false, textTried = false;
    int fmt = 0;  // file format priority, only used to order files inside their category
    std::wstring text, subline;
    std::vector<std::pair<std::wstring, std::wstring>> info;
};
struct Row {
    bool header;
    int item;
    const wchar_t* title;
    int sec;
};

// Shell icon extraction can block for a noticeable amount of time. Keep it off
// the UI thread and return the result through WM_APP_ICON.
struct IconRequest {
    HWND target = nullptr;
    std::wstring key;
    Item item;
};
struct IconResult {
    std::wstring key;
    HICON icon = nullptr;
    HICON big = nullptr;
    std::wstring typeName;
};
struct InfoRequest {
    HWND target = nullptr;
    std::wstring key;
    Item item;
    bool confirmSetting = true;
};
struct InfoResult {
    std::wstring key;
    int kind = KIND_FILE;
    std::wstring typeName, subline;
    std::vector<std::pair<std::wstring, std::wstring>> info;
    ULONGLONG cachedAt = 0; // UI cache timestamp; worker results leave this at zero
};
struct QuickRequest {
    HWND target = nullptr;
    LONG generation = 0;
    std::wstring key, name, full;
    int kind = KIND_FILE;
    int width = 0, height = 0;
};
struct QuickResult {
    LONG generation = 0;
    std::wstring key, text;
    HBITMAP thumb = nullptr;
    bool textTried = false, thumbTried = false;
};

// ---- built-in catalogs
struct SettingEntry { const wchar_t *name, *kw, *target, *cat; };
struct CommandEntry { const wchar_t *name, *kw, *desc, *glyph; int cmd; bool confirm; };

static const SettingEntry kSettings[] = {
    {L"Display", L"screen monitor resolution scale brightness refresh rate hdr экран дисплей яркость разрешение монитор масштаб", L"ms-settings:display", L"System"},
    {L"Sound", L"volume audio speakers microphone output input звук громкость динамики микрофон", L"ms-settings:sound", L"System"},
    {L"Notifications", L"alerts banners уведомления", L"ms-settings:notifications", L"System"},
    {L"Focus", L"do not disturb quiet hours focus assist не беспокоить фокусировка", L"ms-settings:quiethours", L"System"},
    {L"Power & Battery", L"sleep battery saver energy power plan screen timeout питание батарея сон энергосбережение", L"ms-settings:powersleep", L"System"},
    {L"Storage", L"disk space cleanup storage sense drives память диск хранилище очистка", L"ms-settings:storagesense", L"System"},
    {L"Multitasking", L"snap windows desktops многозадачность", L"ms-settings:multitasking", L"System"},
    {L"About", L"pc name specs version device info windows version о системе имя характеристики версия", L"ms-settings:about", L"System"},
    {L"Clipboard", L"history paste буфер обмена", L"ms-settings:clipboard", L"System"},
    {L"Troubleshoot", L"fix problems устранение неполадок", L"ms-settings:troubleshoot", L"System"},
    {L"Recovery", L"reset pc advanced startup восстановление сброс", L"ms-settings:recovery", L"System"},
    {L"Activation", L"product key license активация ключ", L"ms-settings:activation", L"System"},
    {L"Remote Desktop", L"rdp удаленный рабочий стол", L"ms-settings:remotedesktop", L"System"},
    {L"Night Light", L"blue light warm color ночной свет", L"ms-settings:nightlight", L"System"},
    {L"Bluetooth & Devices", L"pair devices bluetooth блютуз устройства", L"ms-settings:bluetooth", L"Bluetooth & devices"},
    {L"Printers & Scanners", L"printer scanner принтеры сканеры", L"ms-settings:printers", L"Bluetooth & devices"},
    {L"Mouse", L"pointer cursor speed buttons мышь указатель", L"ms-settings:mousetouchpad", L"Bluetooth & devices"},
    {L"Touchpad", L"gestures scroll tap тачпад жесты", L"ms-settings:devices-touchpad", L"Bluetooth & devices"},
    {L"Typing", L"autocorrect text suggestions ввод", L"ms-settings:typing", L"Bluetooth & devices"},
    {L"AutoPlay", L"removable drive автозапуск", L"ms-settings:autoplay", L"Bluetooth & devices"},
    {L"USB", L"usb devices", L"ms-settings:usb", L"Bluetooth & devices"},
    {L"Camera", L"webcam камера", L"ms-settings:camera", L"Bluetooth & devices"},
    {L"Network & Internet", L"status connection сеть интернет подключение", L"ms-settings:network-status", L"Network & internet"},
    {L"Wi-Fi", L"wireless network wifi вайфай сеть", L"ms-settings:network-wifi", L"Network & internet"},
    {L"Ethernet", L"wired lan кабель", L"ms-settings:network-ethernet", L"Network & internet"},
    {L"VPN", L"virtual private network впн", L"ms-settings:network-vpn", L"Network & internet"},
    {L"Airplane Mode", L"flight wireless авиарежим", L"ms-settings:network-airplanemode", L"Network & internet"},
    {L"Proxy", L"proxy server прокси", L"ms-settings:network-proxy", L"Network & internet"},
    {L"Mobile Hotspot", L"share internet tethering точка доступа", L"ms-settings:network-mobilehotspot", L"Network & internet"},
    {L"Data Usage", L"traffic bandwidth трафик", L"ms-settings:datausage", L"Network & internet"},
    {L"Personalization", L"customize персонализация", L"ms-settings:personalization", L"Personalization"},
    {L"Background", L"wallpaper desktop picture обои фон", L"ms-settings:personalization-background", L"Personalization"},
    {L"Colors", L"accent color dark mode light mode цвета тема тёмная режим", L"ms-settings:colors", L"Personalization"},
    {L"Themes", L"theme темы", L"ms-settings:themes", L"Personalization"},
    {L"Lock Screen", L"lock screen экран блокировки", L"ms-settings:lockscreen", L"Personalization"},
    {L"Taskbar", L"taskbar панель задач", L"ms-settings:taskbar", L"Personalization"},
    {L"Start", L"start menu пуск", L"ms-settings:personalization-start", L"Personalization"},
    {L"Fonts", L"typeface шрифты", L"ms-settings:fonts", L"Personalization"},
    {L"Apps & Features", L"installed apps uninstall programs приложения программы удалить", L"ms-settings:appsfeatures", L"Apps"},
    {L"Default Apps", L"file associations default browser приложения по умолчанию браузер", L"ms-settings:defaultapps", L"Apps"},
    {L"Optional Features", L"windows features дополнительные компоненты", L"ms-settings:optionalfeatures", L"Apps"},
    {L"Startup Apps", L"autostart autorun login items автозагрузка", L"ms-settings:startupapps", L"Apps"},
    {L"Your Info", L"profile picture account информация профиль", L"ms-settings:yourinfo", L"Accounts"},
    {L"Sign-in Options", L"password pin windows hello fingerprint вход пароль пин", L"ms-settings:signinoptions", L"Accounts"},
    {L"Email & Accounts", L"mail accounts почта учетные записи", L"ms-settings:emailandaccounts", L"Accounts"},
    {L"Other Users", L"family users add user пользователи семья", L"ms-settings:otherusers", L"Accounts"},
    {L"Access Work or School", L"workplace work school доступ к учебной или рабочей", L"ms-settings:workplace", L"Accounts"},
    {L"Date & Time", L"clock time zone дата время часовой пояс", L"ms-settings:dateandtime", L"Time & language"},
    {L"Language & Region", L"keyboard layout input language язык регион раскладка", L"ms-settings:regionlanguage", L"Time & language"},
    {L"Speech", L"voice голос речь", L"ms-settings:speech", L"Time & language"},
    {L"Game Bar", L"xbox capture gaming игровая панель", L"ms-settings:gaming-gamebar", L"Gaming"},
    {L"Game Mode", L"gaming performance игровой режим", L"ms-settings:gaming-gamemode", L"Gaming"},
    {L"Accessibility", L"ease of access специальные возможности", L"ms-settings:easeofaccess", L"Accessibility"},
    {L"Narrator", L"screen reader экранный диктор", L"ms-settings:easeofaccess-narrator", L"Accessibility"},
    {L"Magnifier", L"zoom lupa экранная лупа", L"ms-settings:easeofaccess-magnifier", L"Accessibility"},
    {L"Color Filters", L"colorblind high contrast цветовые фильтры", L"ms-settings:easeofaccess-colorfilter", L"Accessibility"},
    {L"Text Size", L"font size bigger text размер текста", L"ms-settings:easeofaccess-display", L"Accessibility"},
    {L"Windows Update", L"updates upgrade patch обновление центр обновления", L"ms-settings:windowsupdate", L"Windows Update"},
    {L"Windows Security", L"defender antivirus firewall защитник безопасность антивирус", L"ms-settings:windowsdefender", L"Privacy & security"},
    {L"Privacy & Security", L"privacy конфиденциальность", L"ms-settings:privacy", L"Privacy & security"},
    {L"Location Privacy", L"gps location местоположение", L"ms-settings:privacy-location", L"Privacy & security"},
    {L"Camera Privacy", L"webcam permissions камера разрешения", L"ms-settings:privacy-webcam", L"Privacy & security"},
    {L"Microphone Privacy", L"mic permissions микрофон разрешения", L"ms-settings:privacy-microphone", L"Privacy & security"},
    {L"Find My Device", L"track locate найти устройство", L"ms-settings:findmydevice", L"Privacy & security"},
    {L"For Developers", L"developer mode для разработчиков", L"ms-settings:developers", L"Privacy & security"},
    // classic tools
    {L"Task Manager", L"processes cpu memory performance диспетчер задач процессы", L"taskmgr.exe", L"Tool"},
    {L"Control Panel", L"classic панель управления", L"control.exe", L"Tool"},
    {L"Device Manager", L"drivers hardware диспетчер устройств драйверы", L"devmgmt.msc", L"Tool"},
    {L"Disk Management", L"partitions volumes управление дисками разделы", L"diskmgmt.msc", L"Tool"},
    {L"Services", L"windows services службы", L"services.msc", L"Tool"},
    {L"Event Viewer", L"logs errors просмотр событий журнал", L"eventvwr.msc", L"Tool"},
    {L"Computer Management", L"управление компьютером", L"compmgmt.msc", L"Tool"},
    {L"Registry Editor", L"regedit реестр", L"regedit.exe", L"Tool"},
    {L"Network Connections", L"adapters сетевые подключения адаптеры", L"ncpa.cpl", L"Tool"},
    {L"System Properties", L"environment variables advanced свойства системы переменные среды", L"sysdm.cpl", L"Tool"},
    {L"Programs and Features", L"classic uninstall программы и компоненты", L"appwiz.cpl", L"Tool"},
    {L"Power Options", L"power plan электропитание", L"powercfg.cpl", L"Tool"},
    {L"Resource Monitor", L"performance монитор ресурсов", L"resmon.exe", L"Tool"},
    {L"System Information", L"msinfo32 сведения о системе", L"msinfo32.exe", L"Tool"},
    {L"Command Prompt", L"cmd terminal командная строка", L"cmd.exe", L"Tool"},
    {L"PowerShell", L"pwsh terminal", L"powershell.exe", L"Tool"},
    {L"Windows Terminal", L"wt терминал", L"wt.exe", L"Tool"},
};

static const CommandEntry kCommands[] = {
    {L"Shut Down", L"power off turn off выключить завершение работы выключение", L"Turn off the computer", L"\uE7E8", CMD_SHUTDOWN, true},
    {L"Restart", L"reboot перезагрузить перезагрузка", L"Restart the computer", L"\uE72C", CMD_RESTART, true},
    {L"Sleep", L"suspend standby сон спящий режим", L"Put the computer to sleep", L"\uE708", CMD_SLEEP, false},
    {L"Hibernate", L"гибернация", L"Save the session to disk and power off", L"\uE708", CMD_HIBERNATE, true},
    {L"Lock Screen", L"lock pc заблокировать блокировка", L"Lock this computer", L"\uE72E", CMD_LOCK, false},
    {L"Sign Out", L"log off logout выйти выход из системы", L"Sign out of Windows", L"\uE77B", CMD_SIGNOUT, true},
    {L"Restart to Advanced Startup", L"boot options recovery safe mode дополнительные параметры загрузки", L"Restart into the recovery menu", L"\uE72C", CMD_ADVBOOT, true},
    {L"Empty Recycle Bin", L"trash delete очистить корзину", L"Permanently delete everything in the Recycle Bin", L"\uE74D", CMD_EMPTYBIN, true},
    {L"Open Recycle Bin", L"trash корзина", L"Open the Recycle Bin", L"\uE74D", CMD_OPENBIN, false},
    {L"Toggle Dark Mode", L"theme light dark appearance тёмная тема переключить", L"Switch between light and dark mode", L"\uE706", CMD_DARKMODE, false},
    {L"Take Screenshot", L"snip capture screen скриншот снимок экрана", L"Open the screen snipping overlay", L"\uE722", CMD_SCREENSHOT, false},
    {L"Mute / Unmute", L"volume sound выключить звук", L"Toggle system mute", L"\uE74F", CMD_MUTE, false},
    {L"Volume Up", L"louder громче", L"Raise the system volume", L"\uE767", CMD_VOLUP, false},
    {L"Volume Down", L"quieter тише", L"Lower the system volume", L"\uE767", CMD_VOLDOWN, false},
    {L"Play / Pause", L"music media пауза воспроизведение", L"Toggle media playback", L"\uE768", CMD_PLAYPAUSE, false},
    {L"Next Track", L"skip следующий трек", L"Skip to the next track", L"\uE893", CMD_NEXT, false},
    {L"Previous Track", L"предыдущий трек", L"Go back to the previous track", L"\uE892", CMD_PREV, false},
    {L"Show Desktop", L"minimize all windows рабочий стол свернуть все", L"Minimize all windows", L"\uE7F4", CMD_SHOWDESKTOP, false},
    {L"Restart Explorer", L"taskbar fix explorer.exe перезапустить проводник панель задач", L"Restart the Windows shell (taskbar, desktop)", L"\uE72C", CMD_RESTART_EXPLORER, true},
};

// ================================================================ layout constants
static const int WIN_W = 700, LIST_W = 310, HEADER_H = 62, SEC_H = 26, ROW_H = 32, MIN_BODY = 340, QUICK_BODY = 440, FOOT_H = 26;
static const UINT WM_APP_RELOAD = WM_APP + 1;
static const UINT WM_APP_WHEEL = WM_APP + 2;
static const UINT WM_APP_APPS = WM_APP + 3;
static const UINT WM_APP_DISMISS = WM_APP + 4;
static const UINT WM_APP_ICON = WM_APP + 5;
static const UINT WM_APP_INFO = WM_APP + 6;
static const UINT WM_APP_LIST = WM_APP + 7;  // filtered Everything results from a worker
static const UINT WM_APP_QUICK = WM_APP + 8; // Quick Look file/thumbnail data from a worker
static const UINT_PTR TIMER_QUERY = 1, TIMER_SCROLL = 2, TIMER_REBUILD = 3, TIMER_INFO = 4;
static const DWORD MSG_BASE = 0x53500000;

// ================================================================ state
static HANDLE g_mutex, g_thread, g_ready;
static HWND g_hwnd, g_edit;
static WNDPROC g_oldEditProc;
static HFONT g_fEdit, g_fName, g_fSub, g_fHdr, g_fBig, g_fHuge, g_fGlyphSm, g_fGlyphBig, g_fIcon, g_fMono;
static HFONT* const kFonts[] = {&g_fEdit, &g_fName, &g_fSub, &g_fHdr, &g_fBig, &g_fHuge, &g_fGlyphSm, &g_fGlyphBig, &g_fIcon, &g_fMono};
static HBRUSH g_bgBrush;
static COLORREF g_cBg, g_cText, g_cSub, g_cSep, g_cAccent;
static UINT g_dpi = 96;
static int g_x, g_y;
static int g_logH = -1;                       // visible (logical) height; the real window is always full height
static int g_lw = -1, g_lh = -1, g_lx = -1, g_ly = -1;  // last applied window rect
static bool g_dwmRound;

static std::wstring g_hotkeyStr = L"Alt+Space", g_engine = L"google", g_customUrl;
static int g_maxRows = 14, g_opacity = 245;
static bool g_useHistory = true;
static bool g_dark = true, g_enSettings = true, g_enCommands = true, g_confirm = true;
static UINT g_hkMods, g_hkVk;

static std::wstring g_query;
static std::vector<Item> g_apps, g_dirs, g_files, g_items;
static std::vector<Row> g_rows;
static std::vector<int> g_rowY;
static int g_listH, g_viewH, g_scroll, g_sel = -1;
static DWORD g_seq;
static bool g_evMissing;
static bool g_expanded[SEC_COUNT];          // category shows all its results
static int g_secTotal[SEC_COUNT], g_secShown[SEC_COUNT];
static int g_hotMore = -1;                  // category whose "..." button is hovered
static bool g_quick;                        // Quick Look preview is on
static bool g_navigated;                    // user moved in the list since the last keystroke in the box
static bool g_eatChar;                      // swallow the WM_CHAR of a Space that toggled the preview
static bool g_inMenu;                       // a context menu is open: do not hide on deactivate
static double g_wheelAcc;                   // leftover wheel delta (precision touchpads send tiny steps)
static double g_scrollPos;                  // animated scroll position (sub-pixel)
static int g_scrollTarget;                  // where the animation is heading
static ULONGLONG g_scrollTick;
static bool g_scrollAnim, g_animMoveSel, g_lastAtEnd;
static bool g_staleDirs, g_staleFiles;      // lists still belong to the previous query
static std::map<std::wstring, std::pair<HICON, std::wstring>> g_iconCache;  // UI-thread-owned, shared across result rebuilds
static std::set<std::wstring> g_iconPending;  // icon keys currently being loaded
static std::vector<HANDLE> g_iconThreads;     // bounded icon workers, joined before mod unload
static std::map<std::wstring, HICON> g_bigIconCache;
static std::set<std::wstring> g_infoPending;  // preview metadata keys currently being loaded
static std::vector<HANDLE> g_infoThreads;     // bounded metadata workers, joined before mod unload
static std::map<std::wstring, InfoResult> g_infoCache; // bounded metadata cache, UI-thread-owned
static std::set<std::wstring> g_quickPending;
static std::vector<HANDLE> g_quickThreads;    // one-at-a-time Quick Look workers
static HBITMAP g_backBmp;                   // cached back buffer
static int g_backW, g_backH;
static HANDLE g_appsThread;
static volatile LONG g_appsLoading;
static volatile LONG g_shuttingDown;
static volatile LONG g_searchGeneration;  // invalidates obsolete search and preview work
static volatile LONG g_queryWorkerCount;
static volatile LONG g_listWorkerCount;
static volatile LONG g_iconWorkerCount;
static volatile LONG g_infoWorkerCount;
static volatile LONG g_quickWorkerCount;
static std::vector<HANDLE> g_queryThreads;  // query IPC and result parsing; UI-thread-owned handle list
static HWND g_sb;                           // native vertical scrollbar of the result list
static IContextMenu2* g_cm2;
static IContextMenu3* g_cm3;
static bool g_showSys, g_defShowSys;        // show system files (session toggle / default from settings)
static bool g_extBypass;                    // the query itself names a binary extension (.dll ...): do not filter by it
static bool g_hotFoot;                      // footer hint is hovered
static std::wstring g_winDirL;              // lower-case Windows directory, e.g. c:\windows

static int S(int v) { return MulDiv(v, (int)g_dpi, 96); }
static int ListTop() { return S(HEADER_H) + S(6); }
static int FootH() { return g_rows.empty() ? 0 : S(FOOT_H); }

static void Hide();
static void Activate(int row, bool reveal);
static void Relayout();
static void DoQuery();

// All worker classes are deliberately bounded. This avoids creating a new OS thread for
// every keystroke, visible icon, metadata request or Quick Look repaint.
static bool TryAcquireWorkerSlot(volatile LONG* active, LONG limit) {
    LONG current = InterlockedCompareExchange(active, 0, 0);
    while (current < limit) {
        LONG observed = InterlockedCompareExchange(active, current + 1, current);
        if (observed == current) return true;
        current = observed;
    }
    return false;
}
static void ReleaseWorkerSlot(volatile LONG* active) {
    InterlockedDecrement(active);
}
static bool IsSearchWorkCurrent(LONG generation) {
    return InterlockedCompareExchange(&g_shuttingDown, 0, 0) == 0 &&
           InterlockedCompareExchange(&g_searchGeneration, 0, 0) == generation;
}

// ================================================================ helpers
static std::wstring Lower(std::wstring s) {
    for (auto& c : s) c = (wchar_t)towlower(c);
    return s;
}
static std::wstring Trim(const std::wstring& s) {
    size_t a = 0, b = s.size();
    while (a < b && iswspace(s[a])) a++;
    while (b > a && iswspace(s[b - 1])) b--;
    return s.substr(a, b - a);
}
static std::vector<std::wstring> Tokens(const std::wstring& s) {
    std::vector<std::wstring> out;
    std::wstring cur;
    for (wchar_t c : s) {
        if (iswspace(c)) { if (!cur.empty()) { out.push_back(cur); cur.clear(); } }
        else cur += c;
    }
    if (!cur.empty()) out.push_back(cur);
    return out;
}
static bool EndsWithNoCase(const std::wstring& s, const wchar_t* suf) {
    size_t n = wcslen(suf);
    return s.size() >= n && _wcsicmp(s.c_str() + s.size() - n, suf) == 0;
}
static std::wstring UrlEncode(const std::wstring& s) {
    int n = WideCharToMultiByte(CP_UTF8, 0, s.c_str(), (int)s.size(), nullptr, 0, nullptr, nullptr);
    std::string u(n, '\0');
    WideCharToMultiByte(CP_UTF8, 0, s.c_str(), (int)s.size(), &u[0], n, nullptr, nullptr);
    std::wstring o;
    for (unsigned char c : u) {
        if ((c >= '0' && c <= '9') || (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || c == '-' || c == '_' ||
            c == '.' || c == '~')
            o += (wchar_t)c;
        else if (c == ' ') o += L'+';
        else { wchar_t b[4]; _snwprintf(b, 4, L"%%%02X", c); o += b; }
    }
    return o;
}

static bool ParseHotkey(const std::wstring& s, UINT& mods, UINT& vk) {
    mods = MOD_NOREPEAT;
    vk = 0;
    size_t i = 0;
    while (i <= s.size()) {
        size_t j = s.find(L'+', i);
        if (j == std::wstring::npos) j = s.size();
        std::wstring t = Lower(Trim(s.substr(i, j - i)));
        i = j + 1;
        if (t.empty()) continue;
        if (t == L"ctrl" || t == L"control") mods |= MOD_CONTROL;
        else if (t == L"alt") mods |= MOD_ALT;
        else if (t == L"shift") mods |= MOD_SHIFT;
        else if (t == L"win" || t == L"super" || t == L"meta") mods |= MOD_WIN;
        else if (t == L"space") vk = VK_SPACE;
        else if (t == L"tab") vk = VK_TAB;
        else if (t == L"enter" || t == L"return") vk = VK_RETURN;
        else if (t == L"grave" || t == L"`") vk = VK_OEM_3;
        else if (t[0] == L'f' && t.size() > 1 && iswdigit(t[1])) vk = VK_F1 + (_wtoi(t.c_str() + 1) - 1);
        else if (t.size() == 1 && iswalnum(t[0])) vk = (UINT)towupper(t[0]);
    }
    return vk != 0;
}

static std::wstring GetStr(const wchar_t* key, const wchar_t* def) {
    PCWSTR v = Wh_GetStringSetting(key);
    std::wstring r = (v && *v) ? v : def;
    Wh_FreeStringSetting(v);
    return r;
}

static void LoadSettings() {
    g_hotkeyStr = GetStr(L"hotkey", L"Alt+Space");
    g_engine = GetStr(L"searchEngine", L"google");
    g_customUrl = GetStr(L"customSearchUrl", L"");
    g_enSettings = Wh_GetIntSetting(L"enableSettings") != 0;
    g_enCommands = Wh_GetIntSetting(L"enableCommands") != 0;
    g_confirm = Wh_GetIntSetting(L"confirmPower") != 0;
    g_maxRows = std::clamp((int)Wh_GetIntSetting(L"maxRows"), 6, 20);
    g_useHistory = Wh_GetIntSetting(L"useHistory") != 0;
    g_dark = Wh_GetIntSetting(L"darkTheme") != 0;
    g_opacity = std::clamp((int)Wh_GetIntSetting(L"opacity"), 100, 255);
    g_defShowSys = Wh_GetIntSetting(L"showSystemFiles") != 0;
    wchar_t wd[MAX_PATH] = {};
    UINT wn = GetWindowsDirectoryW(wd, MAX_PATH);
    g_winDirL = (wn && wn < MAX_PATH) ? Lower(wd) : L"";
}

static bool RegisterHotkeyNow() {
    if (!g_hwnd) return false;
    UnregisterHotKey(g_hwnd, 1);
    if (!ParseHotkey(g_hotkeyStr, g_hkMods, g_hkVk)) {
        Wh_Log(L"Invalid hotkey: %s", g_hotkeyStr.c_str());
        return false;
    }
    if (!RegisterHotKey(g_hwnd, 1, g_hkMods, g_hkVk)) {
        Wh_Log(L"RegisterHotKey failed (%lu) - hotkey already in use?", GetLastError());
        return false;
    }
    return true;
}

// ================================================================ calculator
struct Calc {
    const wchar_t* p;
    bool ok = true;
    void ws() { while (*p == L' ') ++p; }
    double expr() {
        double v = term();
        for (;;) {
            ws();
            if (*p == L'+') { ++p; v += term(); }
            else if (*p == L'-') { ++p; v -= term(); }
            else return v;
        }
    }
    double term() {
        double v = unary();
        for (;;) {
            ws();
            if (*p == L'*') { ++p; v *= unary(); }
            else if (*p == L'/') { ++p; v /= unary(); }
            else return v;
        }
    }
    double unary() {
        ws();
        if (*p == L'-') { ++p; return -unary(); }
        if (*p == L'+') { ++p; return unary(); }
        return power();
    }
    double power() {
        double b = prim();
        ws();
        if (*p == L'^') { ++p; return std::pow(b, unary()); }
        return b;
    }
    double prim() {
        ws();
        if (*p == L'(') {
            ++p;
            double v = expr();
            ws();
            if (*p == L')') ++p; else ok = false;
            return v;
        }
        wchar_t* e;
        double v = wcstod(p, &e);
        if (e == p) { ok = false; return 0; }
        p = e;
        return v;
    }
};

static bool TryCalc(const std::wstring& q, double& out) {
    bool digit = false, op = false;
    for (wchar_t c : q) {
        if (c >= L'0' && c <= L'9') digit = true;
        else if (wcschr(L"+-*/^", c)) op = true;
        else if (!wcschr(L" .()", c)) return false;
    }
    if (!digit || !op) return false;
    Calc c;
    c.p = q.c_str();
    double v = c.expr();
    c.ws();
    if (!c.ok || *c.p || !std::isfinite(v)) return false;
    out = v;
    return true;
}

// ================================================================ web search
static std::wstring EngineTemplate(std::wstring& label) {
    if (g_engine == L"bing") { label = L"Bing"; return L"https://www.bing.com/search?q=%s"; }
    if (g_engine == L"duckduckgo") { label = L"DuckDuckGo"; return L"https://duckduckgo.com/?q=%s"; }
    if (g_engine == L"yandex") { label = L"Yandex"; return L"https://yandex.com/search/?text=%s"; }
    if (g_engine == L"custom" && g_customUrl.find(L"%s") != std::wstring::npos) {
        label = L"Custom search";
        return g_customUrl;
    }
    label = L"Google";
    return L"https://www.google.com/search?q=%s";
}

static bool TryUrl(const std::wstring& q, std::wstring& url) {
    if (q.empty() || q.find(L' ') != std::wstring::npos) return false;
    std::wstring l = Lower(q);
    if (l.rfind(L"http://", 0) == 0 || l.rfind(L"https://", 0) == 0) { url = q; return true; }
    if (l.rfind(L"www.", 0) == 0 && q.size() > 5) { url = L"https://" + q; return true; }
    size_t slash = q.find(L'/');
    std::wstring host = Lower(q.substr(0, slash));
    size_t dot = host.rfind(L'.');
    if (dot == std::wstring::npos || dot == 0) return false;
    static const wchar_t* tlds[] = {L"com", L"org", L"net", L"io", L"dev", L"app", L"ai", L"co", L"me", L"tv",
                                    L"info", L"xyz", L"edu", L"gov", L"ru", L"de", L"uk", L"fr", L"it", L"es",
                                    L"nl", L"pl", L"ua", L"by", L"kz", L"jp", L"cn", L"ch", L"se", L"us"};
    std::wstring tld = host.substr(dot + 1);
    for (auto t : tlds)
        if (tld == t) { url = L"https://" + q; return true; }
    return false;
}

// ================================================================ Everything
static HWND FindEverything() {
    static const wchar_t* classes[] = {L"EVERYTHING_TASKBAR_NOTIFICATION",
                                       L"EVERYTHING_TASKBAR_NOTIFICATION_(1.5a)"};
    for (auto c : classes)
        if (HWND h = FindWindowW(c, nullptr)) return h;
    return nullptr;
}

static void SendQuery(HWND ev, HWND target, DWORD msgId, const std::wstring& q, DWORD maxRes) {
    size_t cb = sizeof(EV_QUERYW) + q.size() * sizeof(WCHAR);
    std::vector<BYTE> buf(cb, 0);
    auto* qq = (EV_QUERYW*)buf.data();
    qq->reply_hwnd = (DWORD)(ULONG_PTR)target;
    qq->reply_copydata_message = msgId;
    qq->search_flags = 0;
    qq->offset = 0;
    qq->max_results = maxRes;
    memcpy(qq->search_string, q.c_str(), (q.size() + 1) * sizeof(WCHAR));
    COPYDATASTRUCT cds;
    cds.dwData = EVERYTHING_IPC_COPYDATAQUERYW;
    cds.cbData = (DWORD)cb;
    cds.lpData = qq;
    DWORD_PTR res = 0;
    // This call can wait up to a second if Everything is busy, so it is only used by QueryWorker.
    SendMessageTimeoutW(ev, WM_COPYDATA, (WPARAM)target, (LPARAM)&cds, SMTO_ABORTIFHUNG, 1000, &res);
}

struct QueryRequest {
    HWND ev;
    HWND target;
    DWORD base;
    LONG generation;
    std::wstring query;
    std::wstring excludeDirs;
    std::wstring excludeAll;
    bool showSystemFiles;
};

static DWORD WINAPI QueryWorker(LPVOID param) {
    QueryRequest* r = (QueryRequest*)param;
    if (!r) return 0;

    if (IsSearchWorkCurrent(r->generation)) {
        SendQuery(r->ev, r->target, r->base | 1,
                  L"folder: <" + r->query + L">" + r->excludeDirs, 150);
        // Typing a new character invalidates this request; do not send its second query.
        if (IsSearchWorkCurrent(r->generation)) {
            SendQuery(r->ev, r->target, r->base | 2,
                      r->showSystemFiles ? r->query : L"<" + r->query + L">" + r->excludeAll, 200);
        }
    }

    delete r;
    ReleaseWorkerSlot(&g_queryWorkerCount);
    return 0;
}

// Called only on the UI thread; completed handles are safe to close here.
static void ReapQueryThreads() {
    for (size_t i = 0; i < g_queryThreads.size();) {
        if (WaitForSingleObject(g_queryThreads[i], 0) == WAIT_OBJECT_0) {
            CloseHandle(g_queryThreads[i]);
            g_queryThreads.erase(g_queryThreads.begin() + i);
        } else {
            ++i;
        }
    }
}

// ================================================================ system file filtering
// folder fragments (matched against the full path) that only hold system / tooling noise
static const wchar_t* kNoiseDirs[] = {
    L"\\windows.old\\", L"\\system volume information\\", L"\\winsxs\\", L"\\windowsapps\\", L"\\driverstore\\",
    L"\\package cache\\", L"\\config.msi\\", L"\\appdata\\", L"\\programdata\\microsoft\\", L"\\windows kits\\",
    L"\\node_modules\\", L"\\.git\\", L"\\__pycache__\\", L"\\win32\\"};
// binaries / metadata that are never something you search for in a launcher
static const wchar_t* kNoiseExt[] = {L"dll", L"sys", L"mui", L"cat", L"manifest", L"mum", L"pnf", L"etl", L"tmp",
                                     L"cab", L"nls", L"ocx", L"drv", L"winmd", L"lib", L"pdb", L"obj", L"pyc",
                                     L"pyd", L"tlb", L"mof", L"rll"};

static bool IsNoiseExt(const std::wstring& ln) {
    size_t d = ln.rfind(L'.');
    if (d == std::wstring::npos) return false;
    for (auto e : kNoiseExt)
        if (ln.compare(d + 1, std::wstring::npos, e) == 0) return true;
    return false;
}
// WinSxS style: amd64_microsoft-windows-foo_31bf3856ad364e35_10.0.19041.1_none_hash (needs 3+ underscores so that
// a normal file such as "x86_setup.exe" is kept)
static bool IsSxsName(const std::wstring& ln) {
    static const wchar_t* pre[] = {L"amd64_", L"x86_", L"wow64_", L"msil_", L"arm64_", L"x64_", L"ia64_"};
    bool hit = false;
    for (auto p : pre)
        if (ln.compare(0, wcslen(p), p) == 0) { hit = true; break; }
    return hit && std::count(ln.begin(), ln.end(), L'_') >= 3;
}
// win32k.sys, win32u.dll, win32 (folder), Microsoft.Win32.Registry... ; names with spaces are user documents
static bool IsWin32Name(const std::wstring& ln) {
    if (ln.compare(0, 5, L"win32") == 0 && ln.find(L' ') == std::wstring::npos) return true;
    return ln.find(L".win32.") != std::wstring::npos;
}
static bool IsNoiseName(const std::wstring& ln) {
    static const wchar_t* exact[] = {L"desktop.ini", L"thumbs.db", L"ehthumbs.db", L"iconcache.db", L"pagefile.sys",
                                     L"hiberfil.sys", L"swapfile.sys", L".ds_store"};
    for (auto e : exact)
        if (ln == e) return true;
    return ln.compare(0, 7, L"ntuser.") == 0 || ln.compare(0, 2, L"~$") == 0;
}
static bool IsSystemNoise(const std::wstring& name, const std::wstring& full, bool isFolder, bool extBypass) {
    std::wstring ln = Lower(name), lf = Lower(full);
    if (isFolder && !lf.empty() && lf.back() != L'\\') lf += L'\\';
    size_t n = g_winDirL.size();
    if (n && lf.size() > n && lf.compare(0, n, g_winDirL) == 0 && lf[n] == L'\\') return true;
    if (lf.find(L"\\$") != std::wstring::npos) return true;  // $Recycle.Bin, $WinREAgent, $Windows.~BT ...
    for (auto d : kNoiseDirs)
        if (lf.find(d) != std::wstring::npos) return true;
    if (IsSxsName(ln) || IsWin32Name(ln) || IsNoiseName(ln)) return true;
    if (!isFolder && !extBypass && IsNoiseExt(ln)) return true;
    // The attribute lookup touches the disk (sleeping HDD, USB, OneDrive...). It only ever runs on a worker
    // thread, and never for network paths, so a slow volume can not freeze the launcher or the pointer.
    if (full.compare(0, 2, L"\\\\") == 0) return false;
    if (InterlockedCompareExchange(&g_shuttingDown, 0, 0) != 0) return false;
    DWORD a = GetFileAttributesW(full.c_str());
    return a != INVALID_FILE_ATTRIBUTES && (a & (FILE_ATTRIBUTE_HIDDEN | FILE_ATTRIBUTE_SYSTEM)) != 0;
}
// the same rules as Everything search terms, so the result limit is not eaten by noise
static std::wstring ExcludeTerms(bool withExt) {
    std::wstring t;
    if (!g_winDirL.empty()) t += L" !\"" + g_winDirL + L"\\\"";
    for (auto d : kNoiseDirs) { t += L" !\""; t += d; t += L"\""; }
    t += L" !\"\\$\"";
    if (withExt) {
        t += L" !ext:";
        bool first = true;
        for (auto e : kNoiseExt) { if (!first) t += L";"; t += e; first = false; }
    }
    return t;
}

// which: 0 = Start Menu apps, 1 = folders, 2 = general (files + folders)
static void ParseList(const COPYDATASTRUCT* cds, int which, std::vector<Item>& out, bool showSys, bool extBypass,
                       LONG generation) {
    out.clear();
    const size_t hdr = offsetof(EV_LISTW, items);
    if (cds->cbData < hdr) return;
    auto* l = (const EV_LISTW*)cds->lpData;
    if (l->numitems > 5000 || hdr + (size_t)l->numitems * sizeof(EV_ITEMW) > cds->cbData) return;
    for (DWORD i = 0; i < l->numitems; i++) {
        if ((i & 0x0F) == 0 && !IsSearchWorkCurrent(generation)) {
            out.clear();
            return;
        }
        const EV_ITEMW& it = l->items[i];
        if (it.filename_offset >= cds->cbData || it.path_offset >= cds->cbData ||
            (it.filename_offset % alignof(WCHAR)) != 0 || (it.path_offset % alignof(WCHAR)) != 0) continue;
        const WCHAR* fn = (const WCHAR*)((const BYTE*)l + it.filename_offset);
        const WCHAR* pa = (const WCHAR*)((const BYTE*)l + it.path_offset);
        const size_t fnAvail = (cds->cbData - it.filename_offset) / sizeof(WCHAR);
        const size_t paAvail = (cds->cbData - it.path_offset) / sizeof(WCHAR);
        size_t fnLen = 0, paLen = 0;
        while (fnLen < fnAvail && fn[fnLen]) ++fnLen;
        while (paLen < paAvail && pa[paLen]) ++paLen;
        if (fnLen == fnAvail || paLen == paAvail) continue; // malformed / unterminated IPC string
        bool isFolder = (it.flags & (EVERYTHING_IPC_FOLDER | EVERYTHING_IPC_DRIVE)) != 0;
        Item x;
        x.name.assign(fn, fnLen);
        x.dir.assign(pa, paLen);
        x.full = paLen ? x.dir + L"\\" + x.name : x.name + L"\\";
        if (which != 0 && !showSys && IsSystemNoise(x.name, x.full, isFolder, extBypass)) continue;
        if (which == 0) {
            if (isFolder) continue;
            if (EndsWithNoCase(x.name, L".lnk")) x.name.resize(x.name.size() - 4);
            if (Lower(x.name).find(L"uninstall") != std::wstring::npos) continue;
            x.kind = KIND_APP;
            x.sub = L"Application";
        } else if (isFolder) {
            x.kind = KIND_FOLDER;
        } else {
            if (which == 1) continue;
            std::wstring lf = Lower(x.full);
            if (lf.find(L"\\start menu\\") != std::wstring::npos && EndsWithNoCase(x.name, L".lnk")) continue;
            if (lf.find(L"\\$recycle.bin\\") != std::wstring::npos) continue;
            x.kind = KIND_FILE;
        }
        out.push_back(std::move(x));
    }
}

// Everything replies on the UI thread (WM_COPYDATA). Parsing and filtering up to ~350 paths, including one
// GetFileAttributesW each, used to run right there and froze the launcher (and, through the low-level mouse hook,
// the whole pointer) on slow disks. The reply is copied and filtered on a worker instead.
struct ListJob {
    HWND target = nullptr;
    DWORD tag = 0;
    LONG generation = 0;
    int which = 0;
    bool showSys = false, extBypass = false;
    std::vector<BYTE> data;
};
struct ListResult {
    DWORD tag = 0;
    int which = 0;
    std::vector<Item> items;
};

static DWORD WINAPI ListWorker(LPVOID param) {
    ListJob* j = (ListJob*)param;
    if (!j) return 0;
    if (IsSearchWorkCurrent(j->generation)) {
        COPYDATASTRUCT cds = {};
        cds.cbData = (DWORD)j->data.size();
        cds.lpData = j->data.data();
        ListResult* r = new (std::nothrow) ListResult();
        if (r) {
            r->tag = j->tag;
            r->which = j->which;
            ParseList(&cds, j->which, r->items, j->showSys, j->extBypass, j->generation);
            if (IsSearchWorkCurrent(j->generation) && IsWindow(j->target) &&
                PostMessageW(j->target, WM_APP_LIST, 0, (LPARAM)r)) {
                r = nullptr;
            }
            delete r;
        }
    }
    delete j;
    ReleaseWorkerSlot(&g_listWorkerCount);
    return 0;
}

// ================================================================ Applications (shell:AppsFolder)
// The AppsFolder is what the Start menu lists: classic programs, Store apps and system apps, all launchable with
// "shell:AppsFolder\<parsing name>". It is enumerated on a worker thread so the launcher never stalls.
static std::vector<Item> g_uwp;  // every app of the AppsFolder (name kept for history)
static ULONGLONG g_uwpTime;

static std::vector<Item>* EnumerateAppsFolder() {
    static const GUID kAppsFolder = {0x1e87508d, 0x89c2, 0x42f0, {0x8a, 0x7e, 0x64, 0x5a, 0x0f, 0x50, 0xca, 0x58}};
    auto* list = new std::vector<Item>();
    PIDLIST_ABSOLUTE pidl = nullptr;
    IShellFolder *desktop = nullptr, *apps = nullptr;
    IEnumIDList* en = nullptr;
    if (SUCCEEDED(SHGetKnownFolderIDList(kAppsFolder, 0, nullptr, &pidl)) && pidl &&
        SUCCEEDED(SHGetDesktopFolder(&desktop)) && desktop &&
        SUCCEEDED(desktop->BindToObject(pidl, nullptr, IID_IShellFolder, (void**)&apps)) && apps &&
        SUCCEEDED(apps->EnumObjects(nullptr, SHCONTF_NONFOLDERS | SHCONTF_FOLDERS, &en)) && en) {
        PITEMID_CHILD child = nullptr;
        ULONG got = 0;
        std::set<std::wstring> seen;
        while (InterlockedCompareExchange(&g_shuttingDown, 0, 0) == 0 &&
               en->Next(1, &child, &got) == S_OK && child) {
            STRRET sr = {};
            wchar_t name[260] = {}, parse[1200] = {};
            bool ok = false;
            if (SUCCEEDED(apps->GetDisplayNameOf(child, SHGDN_NORMAL, &sr))) StrRetToBufW(&sr, child, name, 260);
            sr = STRRET{};
            if (SUCCEEDED(apps->GetDisplayNameOf(child, SHGDN_FORPARSING, &sr))) {
                StrRetToBufW(&sr, child, parse, 1200);
                ok = parse[0] != 0;
            }
            CoTaskMemFree(child);
            child = nullptr;
            if (!ok || !name[0]) continue;
            std::wstring ln = Lower(name);
            if (ln.find(L"uninstall") != std::wstring::npos) continue;
            if (!seen.insert(ln).second) continue;  // same display name twice: keep the first
            Item x;
            x.kind = KIND_APP;
            x.name = name;
            x.full = std::wstring(L"shell:AppsFolder\\") + parse;
            x.sub = L"Application";
            list->push_back(std::move(x));
        }
    }
    if (en) en->Release();
    if (apps) apps->Release();
    if (desktop) desktop->Release();
    if (pidl) CoTaskMemFree(pidl);
    return list;
}

static DWORD WINAPI AppsThread(LPVOID p) {
    HWND target = (HWND)p;
    bool coInit = SUCCEEDED(CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED));
    std::vector<Item>* list = EnumerateAppsFolder();
    if (coInit) CoUninitialize();
    if (InterlockedCompareExchange(&g_shuttingDown, 0, 0) == 0 && IsWindow(target) &&
        PostMessageW(target, WM_APP_APPS, 0, (LPARAM)list)) {
        list = nullptr;
    }
    delete list;
    InterlockedExchange(&g_appsLoading, 0);
    return 0;
}

static void LoadStoreApps(bool force) {
    if (!g_hwnd) return;
    if (!force && g_uwpTime && GetTickCount64() - g_uwpTime < 5 * 60 * 1000) return;
    if (InterlockedCompareExchange(&g_appsLoading, 1, 0) != 0) return;  // already running
    // Do not discard a still-running thread handle; unload must be able to join every worker.
    if (g_appsThread) {
        if (WaitForSingleObject(g_appsThread, 0) != WAIT_OBJECT_0) {
            InterlockedExchange(&g_appsLoading, 0);
            return;
        }
        CloseHandle(g_appsThread);
        g_appsThread = nullptr;
    }
    g_uwpTime = GetTickCount64();
    g_appsThread = CreateThread(nullptr, 0, AppsThread, g_hwnd, 0, nullptr);
    if (!g_appsThread) {
        g_uwpTime = 0;
        InterlockedExchange(&g_appsLoading, 0);
    }
}

// ================================================================ file format priority
// exe first, then the formats people open most; unknown formats keep their normal order
static int FormatRank(const std::wstring& name) {
    size_t d = name.rfind(L'.');
    if (d == std::wstring::npos) return 0;
    std::wstring e = Lower(name.substr(d + 1));
    static const struct { const wchar_t* ext; int rank; } tbl[] = {
        {L"exe", 2000}, {L"msi", 1500},
        {L"pdf", 600}, {L"docx", 600}, {L"doc", 600}, {L"xlsx", 600}, {L"xls", 600}, {L"pptx", 600}, {L"ppt", 600},
        {L"txt", 400}, {L"md", 400}, {L"rtf", 400}, {L"odt", 400}, {L"csv", 400},
        {L"jpg", 300}, {L"jpeg", 300}, {L"png", 300}, {L"gif", 300}, {L"webp", 300}, {L"svg", 300}, {L"heic", 300},
        {L"mp4", 200}, {L"mkv", 200}, {L"mov", 200}, {L"avi", 200}, {L"mp3", 200}, {L"flac", 200}, {L"wav", 200},
        {L"zip", 150}, {L"rar", 150}, {L"7z", 150}, {L"iso", 150},
        {L"py", 100}, {L"js", 100}, {L"ts", 100}, {L"cpp", 100}, {L"c", 100}, {L"h", 100}, {L"cs", 100}, {L"java", 100},
        {L"json", 100}, {L"html", 100}, {L"bat", 100}, {L"ps1", 100}};
    for (auto& t : tbl)
        if (e == t.ext) return t.rank;
    return 0;
}

// ================================================================ scoring
// fuzzy fallback when the token is not a substring: initials ("vsc" -> visual studio code), then loose subsequence
static int FuzzyTok(const std::wstring& text, const std::wstring& t) {
    if (t.size() < 2) return 0;
    std::wstring ini;
    for (size_t i = 0; i < text.size(); i++)
        if (iswalnum(text[i]) && (i == 0 || !iswalnum(text[i - 1]))) ini += text[i];
    if (ini == t) return 75;
    if (ini.size() > t.size() && ini.compare(0, t.size(), t) == 0) return 65;
    if (t.size() >= 3) {
        size_t k = 0;
        for (wchar_t c : text)
            if (k < t.size() && c == t[k]) k++;
        if (k == t.size()) return 18;  // below the settings/commands threshold (20), so only apps/files use it
    }
    return 0;
}
static int MatchTok(const std::wstring& text, const std::wstring& t, bool fuzzy = false) {
    if (text.empty()) return 0;
    if (text == t) return 100;
    size_t p = text.find(t);
    if (p == std::wstring::npos) return fuzzy ? FuzzyTok(text, t) : 0;
    if (p == 0) return 80;
    if (!iswalnum(text[p - 1])) return 60;
    return 30;
}
static int MatchScore(const std::wstring& name, const std::wstring& kw, const std::vector<std::wstring>& toks,
                      const std::wstring& ql) {
    if (toks.empty()) return -1;
    int total = 0;
    for (auto& t : toks) {
        int s = std::max(MatchTok(name, t, true), MatchTok(kw, t) / 2);
        if (!s) return -1;
        total += s;
    }
    total /= (int)toks.size();
    if (name == ql) total += 50;
    return total;
}
static int NoisePenalty(const std::wstring& dir) {
    std::wstring d = Lower(dir);
    if (d.find(L"\\windows\\") != std::wstring::npos || d.find(L"\\appdata\\") != std::wstring::npos ||
        d.find(L"\\node_modules") != std::wstring::npos)
        return 250;
    return 0;
}
static int SectionOf(const Item& it) {
    if (it.kind == KIND_FILE && EndsWithNoCase(it.name, L".exe")) return SEC_EXE;  // .exe files get their own category, before Folders
    switch (it.kind) {
        case KIND_APP: return SEC_APPS;
        case KIND_SETTING: return SEC_SETTINGS;
        case KIND_COMMAND: return SEC_COMMANDS;
        case KIND_FOLDER: return SEC_FOLDERS;
        case KIND_WEB: return SEC_WEB;
        default: return SEC_DOCS;
    }
}
static bool UsesTile(int kind) {
    return kind == KIND_CALC || kind == KIND_SETTING || kind == KIND_COMMAND || kind == KIND_WEB || kind == KIND_INFO;
}
static bool IsQuickable(const Item& it) {
    return it.kind == KIND_FILE || it.kind == KIND_FOLDER || it.kind == KIND_APP;
}

// ================================================================ results
static void ClearItems() {
    for (auto& it : g_items) {
        if (it.big) DestroyIcon(it.big);  // it.icon is owned by g_iconCache
        if (it.thumb) DeleteObject(it.thumb);
    }
    g_items.clear();
    g_rows.clear();
    g_rowY.clear();
    g_listH = 0;
    g_viewH = 0;
    g_scroll = 0;
    g_scrollPos = 0;
    g_scrollTarget = 0;
    g_sel = -1;
    for (int s = 0; s < SEC_COUNT; s++) g_secTotal[s] = g_secShown[s] = 0;
}

static void ClampScroll() {
    int mx = std::max(0, g_listH - g_viewH);
    g_scroll = std::clamp(g_scroll, 0, mx);
    g_scrollTarget = std::clamp(g_scrollTarget, 0, mx);
    if (g_sb && GetScrollPos(g_sb, SB_CTL) != g_scroll) SetScrollPos(g_sb, SB_CTL, g_scroll, TRUE);
}
// jump without animation (thumb drag, new result list, expand/collapse)
static void SnapScroll(int pos) {
    g_scroll = g_scrollTarget = pos;
    ClampScroll();
    g_scrollPos = g_scroll;
}

// shows the native scrollbar at the right edge of the list when the list is taller than its view
static void SyncScrollbar() {
    if (!g_sb) return;
    if (g_listH <= g_viewH || g_viewH <= 0) { ShowWindow(g_sb, SW_HIDE); return; }
    SetWindowPos(g_sb, HWND_TOP, S(LIST_W) - S(15), ListTop(), S(14), g_viewH, SWP_NOACTIVATE | SWP_SHOWWINDOW);
    SCROLLINFO si = {sizeof(si)};
    si.fMask = SIF_RANGE | SIF_PAGE | SIF_POS;
    si.nMin = 0;
    si.nMax = g_listH - 1;
    si.nPage = (UINT)g_viewH;
    si.nPos = g_scroll;
    SetScrollInfo(g_sb, SB_CTL, &si, TRUE);
}

static void ComputeGeometry() {
    g_rowY.clear();
    int y = 0;
    for (auto& r : g_rows) {
        g_rowY.push_back(y);
        y += r.header ? S(SEC_H) : S(ROW_H);
    }
    g_listH = y;
    g_viewH = std::min(g_listH, S(ROW_H) * g_maxRows);  // taller lists (expanded categories) scroll
    ClampScroll();
    SyncScrollbar();
}

// ---- usage history (persisted with Windhawk's per-mod storage, one counter per launched item)
static std::map<std::wstring, int> g_useCache;
static std::wstring UsageKeyOf(const Item& it) {
    std::wstring k;
    if (it.kind == KIND_COMMAND) k = L"cmd:" + it.name;
    else if (it.kind == KIND_APP || it.kind == KIND_SETTING) k = Lower(it.full);
    if (k.empty()) return L"";
    unsigned long long h = 1469598103934665603ULL;  // FNV-1a
    for (wchar_t c : k) { h ^= (unsigned long long)c; h *= 1099511628211ULL; }
    wchar_t b[40];
    _snwprintf(b, 40, L"u%016llx", h);
    return b;
}
static int UsageCount(const Item& it) {
    if (!g_useHistory) return 0;
    std::wstring key = UsageKeyOf(it);
    if (key.empty()) return 0;
    auto f = g_useCache.find(key);
    if (f != g_useCache.end()) return f->second;
    int c = Wh_GetIntValue(key.c_str(), 0);
    g_useCache[key] = c;
    return c;
}
static int UsageBoost(const Item& it) {
    int c = std::min(UsageCount(it), 20);
    return c * (it.kind == KIND_APP ? 15 : 8);  // at most +300 for apps: reorders close matches, never beats a better match by much
}
static void RecordUsage(const Item& it) {
    if (!g_useHistory) return;
    std::wstring key = UsageKeyOf(it);
    if (key.empty()) return;
    int c = UsageCount(it);
    if (c < 1000) {
        c++;
        Wh_SetIntValue(key.c_str(), c);
        g_useCache[key] = c;
    }
}

static void RebuildItems() {
    // when results trickle in while the user is browsing, keep the selected result and the scroll position
    std::wstring keepKey;
    int keepKind = -1, keepScroll = 0;
    if (g_navigated && g_sel >= 0 && g_sel < (int)g_rows.size() && !g_rows[g_sel].header) {
        const Item& k = g_items[g_rows[g_sel].item];
        keepKey = k.full.empty() ? k.name : k.full;
        keepKind = k.kind;
        keepScroll = g_scroll;
    }
    ClearItems();
    std::vector<Item> cand;
    const std::wstring& q = g_query;
    if (!q.empty()) {
        std::wstring ql = Lower(q);
        std::vector<std::wstring> toks = Tokens(ql);

        double v;
        if (TryCalc(q, v)) {
            wchar_t b[64];
            _snwprintf(b, 64, L"%.10g", v);
            Item c;
            c.kind = KIND_CALC;
            c.name = b;
            c.expr = q;
            c.sub = L"Calculator";
            c.glyph = L"\uE8EF";
            c.score = 1000000;
            cand.push_back(std::move(c));
        }
        std::wstring url;
        if (TryUrl(q, url)) {
            Item u;
            u.kind = KIND_WEB;
            u.name = L"Open " + url;
            u.full = url;
            u.sub = L"Website";
            u.glyph = L"\uE774";
            u.score = 90000;
            cand.push_back(std::move(u));
        }
        if (g_enSettings) {
            for (auto& e : kSettings) {
                int ms = MatchScore(Lower(e.name), Lower(e.kw), toks, ql);
                if (ms < 20) continue;
                Item s;
                s.kind = KIND_SETTING;
                s.name = e.name;
                s.full = e.target;
                s.sub = wcscmp(e.cat, L"Tool") == 0 ? L"Tool" : std::wstring(L"System Settings \u00B7 ") + e.cat;
                s.glyph = L"\uE713";
                s.score = ms * 10 + 250;
                s.score += UsageBoost(s);
                cand.push_back(std::move(s));
            }
        }
        if (g_enCommands) {
            for (auto& e : kCommands) {
                int ms = MatchScore(Lower(e.name), Lower(e.kw), toks, ql);
                if (ms < 20) continue;
                Item c;
                c.kind = KIND_COMMAND;
                c.name = e.name;
                c.sub = e.desc;
                c.glyph = e.glyph;
                c.cmd = e.cmd;
                c.confirm = e.confirm;
                c.score = ms * 10 + 300;
                c.score += UsageBoost(c);
                cand.push_back(std::move(c));
            }
        }
        std::set<std::wstring> seenApps, seenDirs;
        for (auto& a : g_uwp) {  // all apps come from shell:AppsFolder
            int ms = MatchScore(Lower(a.name), L"", toks, ql);
            if (ms < 0) continue;
            if (!seenApps.insert(Lower(a.name)).second) continue;
            Item i = a;
            i.score = 20000 + ms * 10;
            i.score += UsageBoost(i);
            cand.push_back(std::move(i));
        }
        auto addDirOrFile = [&](const Item& src, bool stale) {
            Item i = src;
            if (i.kind == KIND_FOLDER && !seenDirs.insert(Lower(i.full)).second) return;
            int ms = MatchScore(Lower(i.name), L"", toks, ql);
            if (ms < 0) {
                if (stale) return;  // leftover from the previous query and no longer matching
                ms = 5;
            }
            i.score = ms * 10 + (i.kind == KIND_FOLDER ? 100 : 0) - NoisePenalty(i.dir);
            if (i.kind == KIND_FILE && EndsWithNoCase(i.name, L".exe")) i.score += 20000;  // .exe programs rank like apps
            if (i.kind == KIND_FILE) i.fmt = FormatRank(i.name);  // orders files inside Documents, never the Top Hit
            cand.push_back(std::move(i));
        };
        for (auto& d : g_dirs) addDirOrFile(d, g_staleDirs);
        for (auto& f : g_files) addDirOrFile(f, g_staleFiles);
        if (g_evMissing) {
            Item i;
            i.kind = KIND_INFO;
            i.name = L"Everything is not running";
            i.sub = L"Start Everything to search files";
            i.glyph = L"\uE946";
            i.score = -2;
            cand.push_back(std::move(i));
        }
        {
            std::wstring label;
            std::wstring tpl = EngineTemplate(label);
            size_t p = tpl.find(L"%s");
            Item w;
            w.kind = KIND_WEB;
            w.name = L"Search the web for \u201C" + q + L"\u201D";
            w.full = tpl.replace(p, 2, UrlEncode(q));
            w.sub = L"Web Search \u00B7 " + label;
            w.glyph = L"\uE774";
            w.score = -1;
            cand.push_back(std::move(w));
        }
    }

    if (!cand.empty()) {
        size_t best = 0;
        for (size_t i = 1; i < cand.size(); i++)
            if (cand[i].score > cand[best].score) best = i;
        Item top = std::move(cand[best]);
        cand.erase(cand.begin() + best);

        std::vector<Item> sec[SEC_COUNT];
        for (auto& c : cand) sec[SectionOf(c)].push_back(std::move(c));

        std::vector<Item> items;
        std::vector<Row> rows;
        auto push = [&](Item&& it, int sc) {
            items.push_back(std::move(it));
            rows.push_back({false, (int)items.size() - 1, nullptr, sc});
        };
        rows.push_back({true, -1, kSecTitle[SEC_TOP], SEC_TOP});
        push(std::move(top), SEC_TOP);
        for (int s = 1; s < SEC_COUNT; s++) {
            auto& v = sec[s];
            if (v.empty()) continue;
            std::stable_sort(v.begin(), v.end(), [](const Item& a, const Item& b) {
                if (a.score + a.fmt != b.score + b.fmt) return a.score + a.fmt > b.score + b.fmt;
                return a.name.size() < b.name.size();
            });
            // no row budget: the list scrolls (mouse wheel / scrollbar) when it is taller than the view
            int n = std::min(g_expanded[s] ? kExpandCap : kSecCap[s], (int)v.size());
            if (n <= 0) continue;
            g_secTotal[s] = (int)v.size();
            g_secShown[s] = n;
            rows.push_back({true, -1, kSecTitle[s], s});
            for (int i = 0; i < n; i++) push(std::move(v[i]), s);
        }
        g_items = std::move(items);
        g_rows = std::move(rows);
        g_sel = 1;
        if (!keepKey.empty()) {
            for (int i = 0; i < (int)g_rows.size(); i++) {
                if (g_rows[i].header) continue;
                const Item& k = g_items[g_rows[i].item];
                if (k.kind == keepKind && (k.full.empty() ? k.name : k.full) == keepKey) { g_sel = i; break; }
            }
            g_scroll = g_scrollPos = g_scrollTarget = keepScroll;
        }
    }
    ComputeGeometry();
    Relayout();
    if (g_hwnd) {
        InvalidateRect(g_hwnd, nullptr, FALSE);
        if (IsWindowVisible(g_hwnd) && !g_query.empty()) SetTimer(g_hwnd, TIMER_INFO, 220, nullptr);
    }
}

static void DoQuery() {
    ReapQueryThreads();
    if (InterlockedCompareExchange(&g_shuttingDown, 0, 0) != 0) return;

    wchar_t buf[512] = {};
    GetWindowTextW(g_edit, buf, 512);
    g_query = Trim(buf);
    g_extBypass = false;
    {
        std::wstring ql = Lower(g_query);
        for (auto e : kNoiseExt)
            if (ql.find(std::wstring(L".") + e) != std::wstring::npos) { g_extBypass = true; break; }
    }
    g_apps.clear();
    // keep the previous file results (marked stale) until the new ones arrive: no empty flash while typing
    g_staleDirs = !g_dirs.empty();
    g_staleFiles = !g_files.empty();
    ++g_seq;
    const LONG generation = InterlockedIncrement(&g_searchGeneration);
    g_quickPending.clear();
    g_evMissing = false;
    for (auto& e : g_expanded) e = false;
    if (g_query.empty()) { g_dirs.clear(); g_files.clear(); g_staleDirs = g_staleFiles = false; }
    if (!g_query.empty()) {
        HWND ev = FindEverything();
        if (!ev) {
            g_evMissing = true;
        } else {
            DWORD base = MSG_BASE | ((g_seq & 0x3FFF) << 2);
            QueryRequest* request = new (std::nothrow) QueryRequest();
            if (request) {
                request->ev = ev;
                request->target = g_hwnd;
                request->base = base;
                request->generation = generation;
                request->query = g_query;
                request->excludeDirs = g_showSys ? L"" : ExcludeTerms(false);
                request->excludeAll = g_showSys ? L"" : ExcludeTerms(!g_extBypass);
                request->showSystemFiles = g_showSys;

                if (!TryAcquireWorkerSlot(&g_queryWorkerCount, 2)) {
                    // Coalesce to the latest edit instead of spawning an unbounded backlog.
                    delete request;
                    SetTimer(g_hwnd, TIMER_QUERY, 90, nullptr);
                } else {
                    HANDLE thread = CreateThread(nullptr, 0, QueryWorker, request, 0, nullptr);
                    if (thread) {
                        g_queryThreads.push_back(thread);
                    } else {
                        ReleaseWorkerSlot(&g_queryWorkerCount);
                        delete request;
                        Wh_Log(L"Spotlight: couldn't start the Everything query worker (%lu)", GetLastError());
                    }
                }
            }
        }
    }
    RebuildItems();
}

// ================================================================ actions
static void CopyToClipboard(const std::wstring& s) {
    if (!OpenClipboard(g_hwnd)) return;
    EmptyClipboard();
    size_t bytes = (s.size() + 1) * sizeof(wchar_t);
    if (HGLOBAL h = GlobalAlloc(GMEM_MOVEABLE, bytes)) {
        memcpy(GlobalLock(h), s.c_str(), bytes);
        GlobalUnlock(h);
        if (!SetClipboardData(CF_UNICODETEXT, h)) GlobalFree(h);
    }
    CloseClipboard();
}

static void Tap(WORD vk, int times = 1) {
    for (int i = 0; i < times; i++) {
        keybd_event((BYTE)vk, 0, 0, 0);
        keybd_event((BYTE)vk, 0, KEYEVENTF_KEYUP, 0);
    }
}

static void ToggleDarkMode() {
    const wchar_t* key = L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize";
    DWORD cur = 1, sz = sizeof(cur);
    RegGetValueW(HKEY_CURRENT_USER, key, L"AppsUseLightTheme", RRF_RT_REG_DWORD, nullptr, &cur, &sz);
    DWORD nv = cur ? 0 : 1;
    HKEY hk;
    if (RegOpenKeyExW(HKEY_CURRENT_USER, key, 0, KEY_SET_VALUE, &hk) == ERROR_SUCCESS) {
        RegSetValueExW(hk, L"AppsUseLightTheme", 0, REG_DWORD, (const BYTE*)&nv, sizeof(nv));
        RegSetValueExW(hk, L"SystemUsesLightTheme", 0, REG_DWORD, (const BYTE*)&nv, sizeof(nv));
        RegCloseKey(hk);
    }
    SendMessageTimeoutW(HWND_BROADCAST, WM_SETTINGCHANGE, 0, (LPARAM)L"ImmersiveColorSet", SMTO_ABORTIFHUNG, 2000,
                        nullptr);
}

static void RunCommand(int cmd) {
    switch (cmd) {
        case CMD_SHUTDOWN: ShellExecuteW(nullptr, L"open", L"shutdown.exe", L"/s /t 0", nullptr, SW_HIDE); break;
        case CMD_RESTART: ShellExecuteW(nullptr, L"open", L"shutdown.exe", L"/r /t 0", nullptr, SW_HIDE); break;
        case CMD_HIBERNATE: ShellExecuteW(nullptr, L"open", L"shutdown.exe", L"/h", nullptr, SW_HIDE); break;
        case CMD_SIGNOUT: ShellExecuteW(nullptr, L"open", L"shutdown.exe", L"/l", nullptr, SW_HIDE); break;
        case CMD_ADVBOOT: ShellExecuteW(nullptr, L"open", L"shutdown.exe", L"/r /o /t 0", nullptr, SW_HIDE); break;
        case CMD_SLEEP: {
            typedef BOOLEAN(WINAPI * PFN)(BOOLEAN, BOOLEAN, BOOLEAN);
            if (HMODULE m = LoadLibraryW(L"powrprof.dll")) {
                if (auto f = (PFN)GetProcAddress(m, "SetSuspendState")) f(FALSE, FALSE, FALSE);
                FreeLibrary(m);
            }
            break;
        }
        case CMD_LOCK: LockWorkStation(); break;
        case CMD_EMPTYBIN:
            SHEmptyRecycleBinW(nullptr, nullptr, SHERB_NOCONFIRMATION | SHERB_NOPROGRESSUI | SHERB_NOSOUND);
            break;
        case CMD_OPENBIN: ShellExecuteW(nullptr, L"open", L"shell:RecycleBinFolder", nullptr, nullptr, SW_SHOWNORMAL); break;
        case CMD_DARKMODE: ToggleDarkMode(); break;
        case CMD_SCREENSHOT: ShellExecuteW(nullptr, L"open", L"ms-screenclip:", nullptr, nullptr, SW_SHOWNORMAL); break;
        case CMD_MUTE: Tap(VK_VOLUME_MUTE); break;
        case CMD_VOLUP: Tap(VK_VOLUME_UP, 5); break;
        case CMD_VOLDOWN: Tap(VK_VOLUME_DOWN, 5); break;
        case CMD_PLAYPAUSE: Tap(VK_MEDIA_PLAY_PAUSE); break;
        case CMD_NEXT: Tap(VK_MEDIA_NEXT_TRACK); break;
        case CMD_PREV: Tap(VK_MEDIA_PREV_TRACK); break;
        case CMD_SHOWDESKTOP:
            keybd_event(VK_LWIN, 0, 0, 0);
            keybd_event('D', 0, 0, 0);
            keybd_event('D', 0, KEYEVENTF_KEYUP, 0);
            keybd_event(VK_LWIN, 0, KEYEVENTF_KEYUP, 0);
            break;
        case CMD_RESTART_EXPLORER:
            ShellExecuteW(nullptr, L"open", L"taskkill.exe", L"/f /im explorer.exe", nullptr, SW_HIDE);
            break;
    }
}

static void Activate(int row, bool reveal) {
    if (row < 0 || row >= (int)g_rows.size() || g_rows[row].header) return;
    Item it = g_items[g_rows[row].item];
    it.icon = nullptr;
    it.big = nullptr;
    it.thumb = nullptr;
    if (it.kind == KIND_INFO) return;
    RecordUsage(it);
    Hide();
    switch (it.kind) {
        case KIND_CALC: CopyToClipboard(it.name); break;
        case KIND_COMMAND:
            if (it.confirm && g_confirm) {
                std::wstring msg = it.name + L"?";
                if (MessageBoxW(nullptr, msg.c_str(), L"Spotlight",
                                MB_YESNO | MB_ICONQUESTION | MB_DEFBUTTON2 | MB_TOPMOST | MB_SETFOREGROUND) != IDYES)
                    break;
            }
            RunCommand(it.cmd);
            break;
        default:
            if (reveal && (it.kind == KIND_APP || it.kind == KIND_FOLDER || it.kind == KIND_FILE)) {
                std::wstring a = L"/select,\"" + it.full + L"\"";
                ShellExecuteW(nullptr, L"open", L"explorer.exe", a.c_str(), nullptr, SW_SHOWNORMAL);
            } else {
                ShellExecuteW(nullptr, L"open", it.full.c_str(), nullptr, nullptr, SW_SHOWNORMAL);
            }
    }
}

static void ActivateNth(int n) {
    int k = 0;
    for (int i = 0; i < (int)g_rows.size(); i++) {
        if (g_rows[i].header) continue;
        if (++k == n) { Activate(i, false); return; }
    }
}

static void InvalidateList() {
    if (!g_hwnd) return;
    RECT r = {0, S(HEADER_H), S(LIST_W), g_logH > 0 ? g_logH : S(HEADER_H) + g_viewH + S(12)};
    InvalidateRect(g_hwnd, &r, FALSE);
}

static void StartScrollAnim() {
    if (!g_hwnd || g_scrollAnim) return;
    g_scrollAnim = true;
    g_scrollTick = GetTickCount64();
    SetTimer(g_hwnd, TIMER_SCROLL, 10, nullptr);
}

// while the wheel scrolls, the selection follows the view so it never sits off screen
static bool SyncSelectionToView() {
    if (g_sel < 0 || g_sel >= (int)g_rows.size() || g_sel >= (int)g_rowY.size()) return false;
    int top = g_rowY[g_sel], bot = top + S(ROW_H);
    if (top >= g_scroll && bot <= g_scroll + g_viewH) return false;
    int pick = -1;
    for (int i = 0; i < (int)g_rows.size(); i++) {
        if (g_rows[i].header) continue;
        int t = g_rowY[i], b = t + S(ROW_H);
        if (t >= g_scroll && b <= g_scroll + g_viewH) {
            pick = i;
            if (top < g_scroll) break;  // selection went off the top: first visible row
        }
    }
    if (pick >= 0 && pick != g_sel) {
        g_sel = pick;
        if (g_hwnd) SetTimer(g_hwnd, TIMER_INFO, 140, nullptr);
        return true;
    }
    return false;
}

static void StepScroll() {
    ULONGLONG now = GetTickCount64();
    double dt = std::clamp((double)(now - g_scrollTick), 1.0, 50.0);
    g_scrollTick = now;
    double k = 1.0 - std::exp(-dt / 55.0);  // frame-rate independent ease-out
    g_scrollPos += (g_scrollTarget - g_scrollPos) * k;
    if (std::fabs(g_scrollTarget - g_scrollPos) < 0.6) g_scrollPos = g_scrollTarget;
    int np = (int)std::floor(g_scrollPos + 0.5);
    if (np != g_scroll) {
        g_scroll = np;
        ClampScroll();
        bool selChanged = g_animMoveSel && SyncSelectionToView();
        bool atEnd = g_scroll >= g_listH - g_viewH;
        if (selChanged || atEnd != g_lastAtEnd) InvalidateRect(g_hwnd, nullptr, FALSE);
        else InvalidateList();
        g_lastAtEnd = atEnd;
    }
    if (g_scrollPos == (double)g_scrollTarget && g_scroll == g_scrollTarget) {
        KillTimer(g_hwnd, TIMER_SCROLL);
        g_scrollAnim = false;
    }
}

static void EnsureVisible() {
    if (g_sel < 0 || g_sel >= (int)g_rows.size() || g_sel >= (int)g_rowY.size()) return;
    int top = g_rowY[g_sel], bot = top + S(ROW_H);
    if (g_sel > 0 && g_rows[g_sel - 1].header) top = g_rowY[g_sel - 1];  // keep the section title in view
    int want = g_scrollTarget;
    if (top < want) want = top;
    else if (bot > want + g_viewH) want = bot - g_viewH;
    want = std::clamp(want, 0, std::max(0, g_listH - g_viewH));
    if (want != g_scrollTarget) {
        g_scrollTarget = want;
        g_animMoveSel = false;  // the selection is the reason for this scroll, do not move it
        StartScrollAnim();
    }
}

static void ScrollBy(int dy, bool moveSel = true) {
    int old = g_scrollTarget;
    g_scrollTarget = std::clamp(g_scrollTarget + dy, 0, std::max(0, g_listH - g_viewH));
    if (g_scrollTarget != old) {
        g_animMoveSel = moveSel;
        StartScrollAnim();
    }
}

static void WheelDelta(int delta) {
    if (g_listH <= g_viewH) return;
    // 120 = one notch = 3 rows; precision touchpads send small deltas, so keep the fractional part
    g_wheelAcc += -(double)delta * S(ROW_H) * 3.0 / 120.0;
    int dy = (int)g_wheelAcc;
    g_wheelAcc -= dy;
    if (dy) ScrollBy(dy, true);
}
static void WheelScroll(WPARAM w) { WheelDelta((int)(short)HIWORD(w)); }

static void Move(int d) {
    int n = (int)g_rows.size();
    if (!n) return;
    int i = g_sel < 0 ? 0 : g_sel;
    for (int k = 0; k < n; k++) {
        i = (i + d + n) % n;
        if (!g_rows[i].header) { g_sel = i; break; }
    }
    g_navigated = true;
    EnsureVisible();
    SetTimer(g_hwnd, TIMER_INFO, 140, nullptr);
    InvalidateRect(g_hwnd, nullptr, FALSE);
}

// ================================================================ quick look, category expand, context menu
static bool SetQuick(bool on) {
    if (on) {
        if (g_sel < 0 || g_sel >= (int)g_rows.size() || g_rows[g_sel].header) return false;
        if (!IsQuickable(g_items[g_rows[g_sel].item])) return false;
    }
    g_quick = on;
    Relayout();
    InvalidateRect(g_hwnd, nullptr, FALSE);
    return true;
}
static bool ToggleQuick() { return SetQuick(!g_quick); }

static void ToggleSection(int s) {
    if (s <= 0 || s >= SEC_COUNT) return;
    g_expanded[s] = !g_expanded[s];
    RebuildItems();  // resets selection and scroll
    int hdr = -1;
    for (int i = 0; i < (int)g_rows.size(); i++) {
        if (g_rows[i].sec != s) continue;
        if (g_rows[i].header) hdr = i;
        else { g_sel = i; break; }
    }
    g_navigated = true;
    if (g_expanded[s] && hdr >= 0 && hdr < (int)g_rowY.size()) SnapScroll(g_rowY[hdr]);
    else EnsureVisible();
    InvalidateRect(g_hwnd, nullptr, FALSE);
}

static void ToggleSystemFiles() {
    g_showSys = !g_showSys;
    if (g_hwnd && IsWindowVisible(g_hwnd)) {
        DoQuery();
        if (g_edit) SetFocus(g_edit);
    }
}

enum { ID_REVEAL = 0x8001, ID_COPYPATH, ID_OPEN, ID_COPYTEXT };

static void ShowRowMenu(int row, POINT pt) {
    if (row < 0 || row >= (int)g_rows.size() || g_rows[row].header) return;
    Item it = g_items[g_rows[row].item];
    it.icon = nullptr;
    it.big = nullptr;
    it.thumb = nullptr;
    if (it.kind == KIND_INFO) return;

    g_inMenu = true;
    HMENU menu = CreatePopupMenu();
    IShellFolder* sf = nullptr;
    IContextMenu* cm = nullptr;
    PIDLIST_ABSOLUTE pidl = nullptr;

    if (it.kind == KIND_APP || it.kind == KIND_FILE || it.kind == KIND_FOLDER) {
        PCUITEMID_CHILD child = nullptr;
        if (SUCCEEDED(SHParseDisplayName(it.full.c_str(), nullptr, &pidl, 0, nullptr)) && pidl &&
            SUCCEEDED(SHBindToParent(pidl, IID_IShellFolder, (void**)&sf, &child)) && sf &&
            SUCCEEDED(sf->GetUIObjectOf(g_hwnd, 1, &child, IID_IContextMenu, nullptr, (void**)&cm)) && cm) {
            UINT fl = CMF_NORMAL;
            if (GetKeyState(VK_SHIFT) & 0x8000) fl |= CMF_EXTENDEDVERBS;
            cm->QueryContextMenu(menu, 0, 1, 0x7FFF, fl);
            cm->QueryInterface(IID_IContextMenu2, (void**)&g_cm2);
            cm->QueryInterface(IID_IContextMenu3, (void**)&g_cm3);
            InsertMenuW(menu, 0, MF_BYPOSITION | MF_STRING, ID_REVEAL, L"Show in Explorer");
            InsertMenuW(menu, 1, MF_BYPOSITION | MF_STRING, ID_COPYPATH, L"Copy path");
            InsertMenuW(menu, 2, MF_BYPOSITION | MF_SEPARATOR, 0, nullptr);
        }
    }
    if (!cm) {
        const wchar_t* openLbl = it.kind == KIND_COMMAND ? L"Run" : it.kind == KIND_CALC ? L"Copy result" : L"Open";
        const wchar_t* copyLbl = it.kind == KIND_CALC ? L"Copy expression"
                                 : it.kind == KIND_COMMAND ? L"Copy name"
                                 : (it.kind == KIND_SETTING || it.kind == KIND_WEB) ? L"Copy link" : L"Copy path";
        AppendMenuW(menu, MF_STRING, ID_OPEN, openLbl);
        AppendMenuW(menu, MF_STRING, ID_COPYTEXT, copyLbl);
    }

    int cmd = (int)TrackPopupMenuEx(menu, TPM_RETURNCMD | TPM_RIGHTBUTTON, pt.x, pt.y, g_hwnd, nullptr);
    bool done = false;
    if (cmd == ID_REVEAL) {
        g_inMenu = false;
        Hide();  // close the launcher first, then open Explorer
        std::wstring a = L"/select,\"" + it.full + L"\"";
        ShellExecuteW(nullptr, L"open", L"explorer.exe", a.c_str(), nullptr, SW_SHOWNORMAL);
        done = true;
    } else if (cmd == ID_COPYPATH) {
        CopyToClipboard(it.full);
        done = true;
    } else if (cmd == ID_COPYTEXT) {
        CopyToClipboard(it.kind == KIND_CALC ? it.expr : it.kind == KIND_COMMAND ? it.name : it.full);
        done = true;
    } else if (cmd == ID_OPEN) {
        Activate(row, false);  // hides the window itself
    } else if (cmd > 0 && cmd < 0x7FFF && cm) {
        // Shell verbs such as "Open file location" or "Properties" can take a while to return. The launcher must
        // already be gone by then (it used to stay on screen until the verb finished).
        g_inMenu = false;
        Hide();
        CMINVOKECOMMANDINFOEX ci = {};
        ci.cbSize = sizeof(ci);
        ci.fMask = CMIC_MASK_UNICODE | CMIC_MASK_PTINVOKE;
        ci.hwnd = nullptr;  // not our window: it is about to be hidden and would hide its dialogs
        ci.lpVerb = MAKEINTRESOURCEA(cmd - 1);
        ci.lpVerbW = MAKEINTRESOURCEW(cmd - 1);
        ci.nShow = SW_SHOWNORMAL;
        ci.ptInvoke = pt;
        cm->InvokeCommand((CMINVOKECOMMANDINFO*)&ci);
        done = true;
    }

    if (g_cm2) { g_cm2->Release(); g_cm2 = nullptr; }
    if (g_cm3) { g_cm3->Release(); g_cm3 = nullptr; }
    DestroyMenu(menu);
    if (cm) cm->Release();
    if (sf) sf->Release();
    if (pidl) CoTaskMemFree(pidl);
    g_inMenu = false;

    if (done) Hide();
    else if (cmd == 0 && g_hwnd && IsWindowVisible(g_hwnd)) SetFocus(g_edit);
}

// ================================================================ UI: theme, fonts, layout
static void ApplyTheme() {
    if (g_dark) {
        g_cBg = RGB(38, 38, 42); g_cText = RGB(245, 245, 247); g_cSub = RGB(150, 150, 158); g_cSep = RGB(64, 64, 70);
    } else {
        g_cBg = RGB(246, 246, 248); g_cText = RGB(28, 28, 30); g_cSub = RGB(110, 110, 118); g_cSep = RGB(218, 218, 224);
    }
    g_cAccent = RGB(10, 115, 235);
    if (g_bgBrush) DeleteObject(g_bgBrush);
    g_bgBrush = CreateSolidBrush(g_cBg);
    if (g_sb) {  // dark scrollbar (best effort)
        if (HMODULE ux = LoadLibraryW(L"uxtheme.dll")) {
            typedef HRESULT(WINAPI * PFN_SWT)(HWND, LPCWSTR, LPCWSTR);
            if (auto f = (PFN_SWT)GetProcAddress(ux, "SetWindowTheme"))
                f(g_sb, g_dark ? L"DarkMode_Explorer" : L"Explorer", nullptr);
            FreeLibrary(ux);
        }
    }
}

static HFONT MakeFont(int px, int weight, const wchar_t* face) {
    return CreateFontW(-px, 0, 0, 0, weight, FALSE, FALSE, FALSE, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS,
                       CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY, DEFAULT_PITCH, face);
}

static void DeleteFonts() {
    for (HFONT* f : kFonts)
        if (*f) { DeleteObject(*f); *f = nullptr; }
}

static void RebuildFonts() {
    DeleteFonts();
    g_fEdit = MakeFont(S(24), FW_NORMAL, L"Segoe UI");
    g_fName = MakeFont(S(14), FW_NORMAL, L"Segoe UI");
    g_fSub = MakeFont(S(12), FW_NORMAL, L"Segoe UI");
    g_fHdr = MakeFont(S(12), FW_SEMIBOLD, L"Segoe UI");
    g_fBig = MakeFont(S(17), FW_SEMIBOLD, L"Segoe UI");
    g_fHuge = MakeFont(S(44), FW_LIGHT, L"Segoe UI");
    g_fGlyphSm = MakeFont(S(13), FW_NORMAL, L"Segoe MDL2 Assets");
    g_fGlyphBig = MakeFont(S(34), FW_NORMAL, L"Segoe MDL2 Assets");
    g_fIcon = MakeFont(S(22), FW_NORMAL, L"Segoe MDL2 Assets");
    g_fMono = MakeFont(S(12), FW_NORMAL, L"Consolas");
    if (g_edit) SendMessageW(g_edit, WM_SETFONT, (WPARAM)g_fEdit, TRUE);
}

static void LayoutEdit() {
    if (g_edit) MoveWindow(g_edit, S(58), S(15), S(WIN_W) - S(58) - S(22), S(34), FALSE);
}

static int MaxH() {
    return S(HEADER_H) + std::max(S(ROW_H) * g_maxRows + S(12), S(QUICK_BODY)) + S(FOOT_H);
}

// The native window NEVER changes size while typing (resizing a layered window shows black for a frame).
// It is created at full height; the visible part is clipped with a window region instead.
static void Relayout() {
    if (!g_hwnd) return;
    int w = S(WIN_W);
    int fullH = MaxH();
    int h = S(HEADER_H);
    if (!g_rows.empty()) h += std::max(g_viewH + S(6) + S(6), S(g_quick ? QUICK_BODY : MIN_BODY)) + S(FOOT_H);
    h = std::min(h, fullH);
    bool resized = false;
    if (w != g_lw || fullH != g_lh || g_x != g_lx || g_ly != g_y) {
        SetWindowPos(g_hwnd, HWND_TOPMOST, g_x, g_y, w, fullH, SWP_NOACTIVATE | SWP_NOREDRAW);
        LayoutEdit();
        g_lw = w; g_lh = fullH; g_lx = g_x; g_ly = g_y;
        resized = true;
    }
    if (resized || h != g_logH) {
        g_logH = h;
        SetWindowRgn(g_hwnd, CreateRoundRectRgn(0, 0, w + 1, h + 1, S(24), S(24)), FALSE);

        // Immediately paint the background color so DWM never sees uninitialized black memory
        HDC dc = GetDC(g_hwnd);
        if (dc) {
            RECT rc = {0, 0, w, h};
            HBRUSH bg = CreateSolidBrush(g_cBg);
            FillRect(dc, &rc, bg);
            DeleteObject(bg);
            ReleaseDC(g_hwnd, dc);
        }

        if (IsWindowVisible(g_hwnd))
            RedrawWindow(g_hwnd, nullptr, nullptr, RDW_INVALIDATE | RDW_UPDATENOW | RDW_ALLCHILDREN);
    }
}

// ================================================================ icons & info
static bool AttrOnly(const Item& it, DWORD& attr) {
    if (it.kind == KIND_FOLDER) { attr = FILE_ATTRIBUTE_DIRECTORY; return true; }
    if (it.kind == KIND_FILE && !EndsWithNoCase(it.full, L".exe") && !EndsWithNoCase(it.full, L".lnk") &&
        !EndsWithNoCase(it.full, L".ico")) {
        attr = FILE_ATTRIBUTE_NORMAL;
        return true;
    }
    return false;
}

// shell:AppsFolder\\... items have no file path: ask the shell through a PIDL
static DWORD_PTR InfoFor(const Item& it, DWORD attr, SHFILEINFOW* sfi, UINT flags) {
    if (it.full.rfind(L"shell:", 0) == 0) {
        PIDLIST_ABSOLUTE pidl = nullptr;
        DWORD_PTR r = 0;
        if (SUCCEEDED(SHParseDisplayName(it.full.c_str(), nullptr, &pidl, 0, nullptr)) && pidl) {
            r = SHGetFileInfoW((LPCWSTR)pidl, 0, sfi, sizeof(*sfi), (flags & ~SHGFI_USEFILEATTRIBUTES) | SHGFI_PIDL);
            CoTaskMemFree(pidl);
        }
        return r;
    }
    return SHGetFileInfoW(it.full.c_str(), attr, sfi, sizeof(*sfi), flags);
}

static void ReapIconThreads() {
    for (size_t i = 0; i < g_iconThreads.size();) {
        if (WaitForSingleObject(g_iconThreads[i], 0) == WAIT_OBJECT_0) {
            CloseHandle(g_iconThreads[i]);
            g_iconThreads.erase(g_iconThreads.begin() + i);
        } else {
            ++i;
        }
    }
}

static HICON LoadBigIcon(const Item& it);

static DWORD WINAPI IconWorker(LPVOID param) {
    IconRequest* req = (IconRequest*)param;
    if (!req) return 0;

    HWND target = req->target;
    bool coInit = SUCCEEDED(CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED));
    IconResult* result = new (std::nothrow) IconResult();
    if (result) {
        result->key = req->key;
        if (InterlockedCompareExchange(&g_shuttingDown, 0, 0) == 0) {
            SHFILEINFOW sfi = {};
            UINT flags = SHGFI_ICON | SHGFI_LARGEICON | SHGFI_TYPENAME;
            DWORD attr = 0;
            if (AttrOnly(req->item, attr)) flags |= SHGFI_USEFILEATTRIBUTES;
            if (InfoFor(req->item, attr, &sfi, flags) && sfi.hIcon) {
                result->icon = sfi.hIcon;
                result->typeName = sfi.szTypeName;
            }
            if (InterlockedCompareExchange(&g_shuttingDown, 0, 0) == 0)
                result->big = LoadBigIcon(req->item);
        }

    }

    if (coInit) CoUninitialize();
    delete req;
    ReleaseWorkerSlot(&g_iconWorkerCount);
    if (result && InterlockedCompareExchange(&g_shuttingDown, 0, 0) == 0 &&
        IsWindow(target) && PostMessageW(target, WM_APP_ICON, 0, (LPARAM)result)) {
        result = nullptr; // ownership passed to the UI thread
    }
    if (result) {
        if (result->icon) DestroyIcon(result->icon);
        if (result->big) DestroyIcon(result->big);
        delete result;
    }
    return 0;
}

static std::wstring IconKey(const Item& it) {
    DWORD a = 0;
    if (AttrOnly(it, a)) {  // generic icons: one per extension / folders
        if (it.kind == KIND_FOLDER) return L"*dir";
        size_t d = it.name.rfind(L'.');
        return L"*." + (d == std::wstring::npos ? std::wstring() : Lower(it.name.substr(d + 1)));
    }
    return Lower(it.full);
}
static void EnsureIcon(Item& it) {
    if (it.iconTried) return;
    it.iconTried = true;
    std::wstring key = IconKey(it);
    auto f = g_iconCache.find(key);
    if (f != g_iconCache.end()) {
        it.icon = f->second.first;
        it.typeName = f->second.second;
        return;
    }

    // Never call SHGetFileInfo/SHParseDisplayName while painting. Both can
    // block on shell extensions, cloud files, or slow drives.
    if (!g_hwnd || InterlockedCompareExchange(&g_shuttingDown, 0, 0) != 0) return;
    if (!g_iconPending.insert(key).second) return;  // another row is loading this icon

    IconRequest* req = new (std::nothrow) IconRequest();
    if (!req) {
        g_iconPending.erase(key);
        return;
    }
    req->target = g_hwnd;
    req->key = key;
    req->item.kind = it.kind;
    req->item.name = it.name;
    req->item.full = it.full;

    ReapIconThreads();
    if (!TryAcquireWorkerSlot(&g_iconWorkerCount, 4)) {
        it.iconTried = false;
        g_iconPending.erase(key);
        delete req;
        return;
    }
    HANDLE thread = CreateThread(nullptr, 0, IconWorker, req, 0, nullptr);
    if (thread) {
        g_iconThreads.push_back(thread);
    } else {
        ReleaseWorkerSlot(&g_iconWorkerCount);
        it.iconTried = false;
        g_iconPending.erase(key);
        delete req;
    }
}
static void FreeIconCache() {
    for (auto& kv : g_iconCache)
        if (kv.second.first) DestroyIcon(kv.second.first);
    g_iconCache.clear();
    for (auto& kv : g_bigIconCache)
        if (kv.second) DestroyIcon(kv.second);
    g_bigIconCache.clear();
}

typedef HRESULT(WINAPI* PFN_SHGetImageList)(int, REFIID, void**);
static HICON LoadBigIcon(const Item& it) {
    SHFILEINFOW sfi = {};
    UINT flags = SHGFI_SYSICONINDEX;
    DWORD attr = 0;
    if (AttrOnly(it, attr)) flags |= SHGFI_USEFILEATTRIBUTES;
    if (!InfoFor(it, attr, &sfi, flags)) return nullptr;
    HMODULE sh = GetModuleHandleW(L"shell32.dll");
    auto pf = sh ? (PFN_SHGetImageList)GetProcAddress(sh, MAKEINTRESOURCEA(727)) : nullptr;
    if (!pf) return nullptr;
    static const GUID iid = {0x46EB5926, 0x582E, 0x4017, {0x9F, 0xDF, 0xE8, 0x99, 0x8D, 0xAA, 0x09, 0x50}};
    void* il = nullptr;
    if (FAILED(pf(4 /*SHIL_JUMBO*/, iid, &il)) || !il) return nullptr;
    HICON ic = ImageList_GetIcon((HIMAGELIST)il, sfi.iIcon, ILD_TRANSPARENT);
    ((IUnknown*)il)->Release();
    return ic;
}

static std::wstring FormatTime(const FILETIME& ft) {
    FILETIME lt;
    SYSTEMTIME st;
    if (!FileTimeToLocalFileTime(&ft, &lt) || !FileTimeToSystemTime(&lt, &st)) return L"";
    wchar_t d[64] = {}, t[64] = {};
    GetDateFormatW(LOCALE_USER_DEFAULT, DATE_SHORTDATE, &st, nullptr, d, 64);
    GetTimeFormatW(LOCALE_USER_DEFAULT, TIME_NOSECONDS, &st, nullptr, t, 64);
    return std::wstring(d) + L", " + t;
}

// ---- info helpers
static std::wstring ThousandsSep(unsigned long long n) {
    wchar_t d[32] = {};
    _snwprintf(d, 32, L"%llu", n);
    std::wstring digits = d, out;
    int c = 0;
    for (int i = (int)digits.size() - 1; i >= 0; i--) {
        out.insert(out.begin(), digits[i]);
        if (++c % 3 == 0 && i > 0) out.insert(out.begin(), L',');
    }
    return out;
}
static std::wstring ShortSize(unsigned long long n) {
    wchar_t b[40] = {};
    StrFormatByteSizeW((LONGLONG)n, b, 40);
    return b;
}
static std::wstring FullSize(unsigned long long n) {
    std::wstring s = ShortSize(n);
    if (n >= 1024) s += L" (" + ThousandsSep(n) + L" bytes)";
    return s;
}

static std::wstring VerString(const void* data, const wchar_t* lang, const wchar_t* key) {
    wchar_t sub[96];
    _snwprintf(sub, 96, L"\\StringFileInfo\\%ls\\%ls", lang, key);
    void* p = nullptr;
    UINT len = 0;
    if (!VerQueryValueW(data, sub, &p, &len) || !p || len < 2) return L"";
    return Trim(std::wstring((const wchar_t*)p));
}
// out: version, company, description, product, copyright
static bool ReadVersion(const std::wstring& path, std::wstring out[5]) {
    DWORD dummy = 0;
    DWORD sz = GetFileVersionInfoSizeW(path.c_str(), &dummy);
    if (!sz) return false;
    std::vector<BYTE> buf(sz);
    if (!GetFileVersionInfoW(path.c_str(), 0, sz, buf.data())) return false;
    struct Tr { WORD lang, cp; };
    Tr* tr = nullptr;
    UINT tl = 0;
    wchar_t lang[16] = L"040904B0";
    if (VerQueryValueW(buf.data(), L"\\VarFileInfo\\Translation", (LPVOID*)&tr, &tl) && tr && tl >= sizeof(Tr))
        _snwprintf(lang, 16, L"%04X%04X", tr[0].lang, tr[0].cp);
    out[0] = VerString(buf.data(), lang, L"FileVersion");
    out[1] = VerString(buf.data(), lang, L"CompanyName");
    out[2] = VerString(buf.data(), lang, L"FileDescription");
    out[3] = VerString(buf.data(), lang, L"ProductName");
    out[4] = VerString(buf.data(), lang, L"LegalCopyright");
    if (out[0].empty()) {
        VS_FIXEDFILEINFO* fi = nullptr;
        UINT fl = 0;
        if (VerQueryValueW(buf.data(), L"\\", (LPVOID*)&fi, &fl) && fi && fi->dwSignature == 0xFEEF04BD) {
            wchar_t b[64];
            _snwprintf(b, 64, L"%u.%u.%u.%u", (unsigned)HIWORD(fi->dwFileVersionMS), (unsigned)LOWORD(fi->dwFileVersionMS),
                       (unsigned)HIWORD(fi->dwFileVersionLS), (unsigned)LOWORD(fi->dwFileVersionLS));
            out[0] = b;
        }
    }
    return !(out[0].empty() && out[1].empty() && out[2].empty() && out[3].empty());
}

static bool ResolveLink(const std::wstring& lnk, std::wstring& target) {
    bool ok = false;
    IShellLinkW* sl = nullptr;
    if (SUCCEEDED(CoCreateInstance(CLSID_ShellLink, nullptr, CLSCTX_INPROC_SERVER, IID_IShellLinkW, (void**)&sl)) && sl) {
        IPersistFile* pf = nullptr;
        if (SUCCEEDED(sl->QueryInterface(IID_IPersistFile, (void**)&pf)) && pf) {
            if (SUCCEEDED(pf->Load(lnk.c_str(), STGM_READ))) {
                wchar_t buf[MAX_PATH * 2] = {};
                WIN32_FIND_DATAW fd;
                if (SUCCEEDED(sl->GetPath(buf, MAX_PATH * 2, &fd, 0)) && buf[0]) {
                    target = buf;
                    ok = true;
                }
            }
            pf->Release();
        }
        sl->Release();
    }
    return ok;
}

static bool IsImageExt(const std::wstring& n) {
    return EndsWithNoCase(n, L".png") || EndsWithNoCase(n, L".jpg") || EndsWithNoCase(n, L".jpeg") ||
           EndsWithNoCase(n, L".gif") || EndsWithNoCase(n, L".bmp");
}
static bool IsBinaryExt(const std::wstring& n) {
    return EndsWithNoCase(n, L".exe") || EndsWithNoCase(n, L".dll") || EndsWithNoCase(n, L".scr") ||
           EndsWithNoCase(n, L".ocx") || EndsWithNoCase(n, L".sys");
}
// pixel size of png / jpeg / gif / bmp read straight from the header
static bool ImageSize(const std::wstring& path, int& w, int& h) {
    HANDLE f = CreateFileW(path.c_str(), GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, nullptr,
                           OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (f == INVALID_HANDLE_VALUE) return false;
    std::vector<BYTE> b(262144);
    DWORD got = 0;
    if (!ReadFile(f, b.data(), (DWORD)b.size(), &got, nullptr)) got = 0;
    CloseHandle(f);
    if (got < 26) return false;
    if (b[0] == 0x89 && b[1] == 'P' && b[2] == 'N' && b[3] == 'G') {
        w = (b[16] << 24) | (b[17] << 16) | (b[18] << 8) | b[19];
        h = (b[20] << 24) | (b[21] << 16) | (b[22] << 8) | b[23];
        return w > 0 && h > 0;
    }
    if (b[0] == 'G' && b[1] == 'I' && b[2] == 'F') {
        w = b[6] | (b[7] << 8);
        h = b[8] | (b[9] << 8);
        return w > 0 && h > 0;
    }
    if (b[0] == 'B' && b[1] == 'M') {
        w = (int)(b[18] | (b[19] << 8) | (b[20] << 16) | (b[21] << 24));
        h = (int)(b[22] | (b[23] << 8) | (b[24] << 16) | (b[25] << 24));
        if (h < 0) h = -h;
        return w > 0 && h > 0;
    }
    if (b[0] == 0xFF && b[1] == 0xD8) {
        size_t i = 2;
        while (i + 9 < got) {
            if (b[i] != 0xFF) { i++; continue; }
            BYTE m = b[i + 1];
            if (m == 0xFF) { i++; continue; }
            if (m == 0xD8 || m == 0x01 || (m >= 0xD0 && m <= 0xD7)) { i += 2; continue; }
            int len = (b[i + 2] << 8) | b[i + 3];
            if (m >= 0xC0 && m <= 0xCF && m != 0xC4 && m != 0xC8 && m != 0xCC) {
                h = (b[i + 5] << 8) | b[i + 6];
                w = (b[i + 7] << 8) | b[i + 8];
                return w > 0 && h > 0;
            }
            i += 2 + (size_t)len;
        }
    }
    return false;
}
static int CountChildren(const std::wstring& dir, bool& more) {
    more = false;
    WIN32_FIND_DATAW fd;
    HANDLE h = FindFirstFileExW((dir + L"\\*").c_str(), FindExInfoBasic, &fd, FindExSearchNameMatch, nullptr,
                                FIND_FIRST_EX_LARGE_FETCH);
    if (h == INVALID_HANDLE_VALUE) return -1;
    int n = 0;
    do {
        if (wcscmp(fd.cFileName, L".") == 0 || wcscmp(fd.cFileName, L"..") == 0) continue;
        if (++n >= 1000) { more = true; break; }
    } while (FindNextFileW(h, &fd));
    FindClose(h);
    return n;
}

static void EnsureInfo(Item& it, bool confirmSetting) {
    if (it.infoTried) return;
    it.infoTried = true;
    auto add = [&](const wchar_t* k, const std::wstring& v) {
        if (!v.empty()) it.info.push_back({k, v});
    };
    switch (it.kind) {
        case KIND_APP: {
            std::wstring target = it.full;
            if (EndsWithNoCase(it.full, L".lnk") && !ResolveLink(it.full, target)) target.clear();
            bool store = it.full.rfind(L"shell:", 0) == 0;
            if (store) target.clear();
            std::wstring v[5];
            bool hasVer = !target.empty() && ReadVersion(target, v);
            it.subline = store ? L"Microsoft Store app" : L"Application";
            if (hasVer && !v[0].empty()) it.subline += L"  \u00B7  Version " + v[0];
            if (hasVer) {
                add(L"Version", v[0]);
                add(L"Developer", v[1]);
                if (_wcsicmp(v[2].c_str(), it.name.c_str()) != 0) add(L"Description", v[2]);
            }
            if (!target.empty()) {
                std::wstring dir = target;
                size_t sl = dir.find_last_of(L"\\/");
                if (sl != std::wstring::npos) dir.resize(sl);
                add(L"Location", dir);
                WIN32_FILE_ATTRIBUTE_DATA d;
                if (GetFileAttributesExW(target.c_str(), GetFileExInfoStandard, &d)) {
                    if (!(d.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)) {
                        ULARGE_INTEGER sz;
                        sz.LowPart = d.nFileSizeLow;
                        sz.HighPart = d.nFileSizeHigh;
                        add(L"Size", ShortSize(sz.QuadPart));
                    }
                    add(L"Modified", FormatTime(d.ftLastWriteTime));
                }
            } else if (store) {
                add(L"App ID", it.full.substr(wcslen(L"shell:AppsFolder\\")));
            } else {
                add(L"Shortcut", it.dir);
            }
            if (hasVer) add(L"Copyright", v[4]);
            break;
        }
        case KIND_SETTING: {
            it.subline = it.sub;
            size_t p = it.sub.find(L'\u00B7');
            add(L"Kind", p == std::wstring::npos ? it.sub : Trim(it.sub.substr(0, p)));
            if (p != std::wstring::npos) add(L"Category", Trim(it.sub.substr(p + 1)));
            add(L"Opens", it.full);
            break;
        }
        case KIND_COMMAND:
            it.subline = it.sub;
            add(L"Kind", L"Command");
            add(L"Confirmation", (it.confirm && confirmSetting) ? L"Asks before running" : L"Runs immediately");
            break;
        case KIND_WEB:
            it.subline = it.sub;
            add(L"Address", it.full);
            add(L"Opens in", L"Default browser");
            break;
        case KIND_FILE:
        case KIND_FOLDER: {
            if (it.typeName.empty()) {
                SHFILEINFOW sfi = {};
                DWORD attr = 0;
                UINT flags = SHGFI_TYPENAME;
                if (AttrOnly(it, attr)) flags |= SHGFI_USEFILEATTRIBUTES;
                if (InfoFor(it, attr, &sfi, flags)) it.typeName = sfi.szTypeName;
            }
            if (!it.typeName.empty()) it.subline = it.typeName;
            else it.subline = it.kind == KIND_FOLDER ? L"Folder" : L"File";
            add(L"Where", it.dir);
            WIN32_FILE_ATTRIBUTE_DATA d;
            if (GetFileAttributesExW(it.full.c_str(), GetFileExInfoStandard, &d)) {
                if (it.kind == KIND_FILE) {
                    ULARGE_INTEGER sz;
                    sz.LowPart = d.nFileSizeLow;
                    sz.HighPart = d.nFileSizeHigh;
                    add(L"Size", FullSize(sz.QuadPart));
                    it.subline += L"  \u00B7  " + ShortSize(sz.QuadPart);
                    int iw = 0, ih = 0;
                    if (IsImageExt(it.name) && ImageSize(it.full, iw, ih)) {
                        wchar_t b[48];
                        _snwprintf(b, 48, L"%d \u00D7 %d pixels", iw, ih);
                        add(L"Dimensions", b);
                    }
                    if (IsBinaryExt(it.name)) {
                        std::wstring v[5];
                        if (ReadVersion(it.full, v)) {
                            add(L"Version", v[0]);
                            add(L"Developer", v[1]);
                            add(L"Description", v[2]);
                        }
                    }
                } else {
                    bool more = false;
                    int n = CountChildren(it.full, more);
                    if (n >= 0) {
                        std::wstring c = std::to_wstring(n) + (more ? L"+ items" : (n == 1 ? L" item" : L" items"));
                        add(L"Contains", c);
                        it.subline += L"  \u00B7  " + c;
                    }
                }
                add(L"Created", FormatTime(d.ftCreationTime));
                add(L"Modified", FormatTime(d.ftLastWriteTime));
                std::wstring at;
                if (d.dwFileAttributes & FILE_ATTRIBUTE_READONLY) at += L"Read-only";
                if (d.dwFileAttributes & FILE_ATTRIBUTE_HIDDEN) at += (at.empty() ? L"" : L", ") + std::wstring(L"Hidden");
                if (d.dwFileAttributes & FILE_ATTRIBUTE_SYSTEM) at += (at.empty() ? L"" : L", ") + std::wstring(L"System");
                add(L"Attributes", at);
            }
            break;
        }
    }
}

static std::wstring InfoKey(const Item& it) {
    std::wstring key = std::to_wstring(it.kind);
    key += L"|";
    key += it.full.empty() ? it.name : it.full;
    return key;
}

static void ReapInfoThreads() {
    for (size_t i = 0; i < g_infoThreads.size();) {
        if (WaitForSingleObject(g_infoThreads[i], 0) == WAIT_OBJECT_0) {
            CloseHandle(g_infoThreads[i]);
            g_infoThreads.erase(g_infoThreads.begin() + i);
        } else {
            ++i;
        }
    }
}

static DWORD WINAPI InfoWorker(LPVOID param) {
    InfoRequest* req = (InfoRequest*)param;
    if (!req) return 0;

    HWND target = req->target;
    bool coInit = SUCCEEDED(CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED));
    InfoResult* result = new (std::nothrow) InfoResult();
    if (result) {
        result->key = req->key;
        result->kind = req->item.kind;
        if (InterlockedCompareExchange(&g_shuttingDown, 0, 0) == 0) {
            EnsureInfo(req->item, req->confirmSetting);
            result->typeName = std::move(req->item.typeName);
            result->subline = std::move(req->item.subline);
            result->info = std::move(req->item.info);
        }
    }

    if (coInit) CoUninitialize();
    delete req;
    ReleaseWorkerSlot(&g_infoWorkerCount);
    if (result && InterlockedCompareExchange(&g_shuttingDown, 0, 0) == 0 &&
        IsWindow(target) && PostMessageW(target, WM_APP_INFO, 0, (LPARAM)result)) {
        result = nullptr; // ownership passed to the UI thread
    }
    delete result;
    return 0;
}

static void EnsureInfoAsync(Item& it) {
    if (it.infoTried) return;
    it.infoTried = true;  // prevent repeated requests from paint messages
    if (!g_hwnd || InterlockedCompareExchange(&g_shuttingDown, 0, 0) != 0) return;

    std::wstring key = InfoKey(it);
    auto cached = g_infoCache.find(key);
    if (cached != g_infoCache.end()) {
        if (cached->second.cachedAt && GetTickCount64() - cached->second.cachedAt < 30000) {
            it.typeName = cached->second.typeName;
            it.subline = cached->second.subline;
            it.info = cached->second.info;
            return;
        }
        g_infoCache.erase(cached); // file metadata is allowed to refresh after 30 seconds
    }
    if (!g_infoPending.insert(key).second) return;

    InfoRequest* req = new (std::nothrow) InfoRequest();
    if (!req) {
        g_infoPending.erase(key);
        return;
    }
    req->target = g_hwnd;
    req->key = key;
    req->confirmSetting = g_confirm;
    req->item.kind = it.kind;
    req->item.name = it.name;
    req->item.sub = it.sub;
    req->item.full = it.full;
    req->item.dir = it.dir;
    req->item.typeName = it.typeName;
    req->item.cmd = it.cmd;
    req->item.confirm = it.confirm;
    req->item.infoTried = false;

    ReapInfoThreads();
    if (!TryAcquireWorkerSlot(&g_infoWorkerCount, 2)) {
        g_infoPending.erase(key);
        it.infoTried = false;
        delete req;
        SetTimer(g_hwnd, TIMER_INFO, 100, nullptr);
        return;
    }
    HANDLE thread = CreateThread(nullptr, 0, InfoWorker, req, 0, nullptr);
    if (thread) {
        g_infoThreads.push_back(thread);
    } else {
        ReleaseWorkerSlot(&g_infoWorkerCount);
        g_infoPending.erase(key);
        it.infoTried = false;
        delete req;
    }
}

static void QueueSelectedInfo() {
    if (!g_hwnd || !IsWindowVisible(g_hwnd) || g_sel < 0 || g_sel >= (int)g_rows.size() ||
        g_rows[g_sel].header) return;
    EnsureInfoAsync(g_items[g_rows[g_sel].item]);
}

// ================================================================ painting
static COLORREF TileColor(int kind) {
    switch (kind) {
        case KIND_COMMAND: return RGB(232, 74, 66);
        case KIND_WEB: return RGB(10, 132, 255);
        case KIND_SETTING: return RGB(120, 124, 138);
        default: return RGB(100, 100, 112);
    }
}

static void DrawTile(HDC dc, RECT r, const Item& it, HFONT font, int radius) {
    HBRUSH b = CreateSolidBrush(TileColor(it.kind));
    HGDIOBJ ob = SelectObject(dc, b);
    HGDIOBJ op = SelectObject(dc, GetStockObject(NULL_PEN));
    RoundRect(dc, r.left, r.top, r.right + 1, r.bottom + 1, radius, radius);
    SelectObject(dc, op);
    SelectObject(dc, ob);
    DeleteObject(b);
    SelectObject(dc, font);
    SetTextColor(dc, RGB(255, 255, 255));
    DrawTextW(dc, it.glyph ? it.glyph : L"\uE713", -1, &r, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
}

static bool IsTextExt(const std::wstring& n) {
    static const wchar_t* ext[] = {L".txt", L".md", L".log", L".json", L".xml", L".csv", L".ini", L".cfg", L".yaml",
                                   L".yml", L".toml", L".c", L".cpp", L".h", L".hpp", L".cs", L".py", L".js", L".ts",
                                   L".html", L".css", L".bat", L".ps1", L".sh", L".rs", L".go", L".java", L".sql",
                                   L".reg", L".srt"};
    for (auto e : ext)
        if (EndsWithNoCase(n, e)) return true;
    return false;
}

static void LoadText(Item& it) {
    if (it.textTried) return;
    it.textTried = true;
    HANDLE f = CreateFileW(it.full.c_str(), GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
                           nullptr, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (f == INVALID_HANDLE_VALUE) return;
    const DWORD cap = 8192;
    char buf[cap + 2] = {};
    DWORD got = 0;
    if (!ReadFile(f, buf, cap, &got, nullptr)) got = 0;
    CloseHandle(f);
    if (!got) return;
    if (got >= 2 && (BYTE)buf[0] == 0xFF && (BYTE)buf[1] == 0xFE) {  // UTF-16 LE
        std::wstring w((got - 2) / 2, L'\0');
        if (!w.empty()) memcpy(&w[0], buf + 2, w.size() * 2);
        it.text = w;
    } else {
        if (got == cap) {  // do not cut a UTF-8 sequence in half
            int k = 0;
            while (got > 0 && k < 4 && ((BYTE)buf[got - 1] & 0xC0) == 0x80) { got--; k++; }
            if (got > 0 && (BYTE)buf[got - 1] >= 0xC0) got--;
        }
        int off = (got >= 3 && (BYTE)buf[0] == 0xEF && (BYTE)buf[1] == 0xBB && (BYTE)buf[2] == 0xBF) ? 3 : 0;
        UINT cp = CP_UTF8;
        DWORD fl = MB_ERR_INVALID_CHARS;
        int n = MultiByteToWideChar(cp, fl, buf + off, (int)got - off, nullptr, 0);
        if (n <= 0) { cp = CP_ACP; fl = 0; n = MultiByteToWideChar(cp, fl, buf + off, (int)got - off, nullptr, 0); }
        if (n > 0) {
            it.text.resize(n);
            MultiByteToWideChar(cp, fl, buf + off, (int)got - off, &it.text[0], n);
        }
    }
    if (it.text.size() > 3000) it.text.resize(3000);
}

static const GUID kIidShellItem = {0x43826d1e, 0xe718, 0x42ee, {0xbc, 0x55, 0xa1, 0xe2, 0x61, 0xc3, 0x7b, 0xfe}};
static const GUID kIidImageFactory = {0xbcc18b79, 0xba16, 0x442f, {0x80, 0xc4, 0x8a, 0x59, 0xc3, 0x0c, 0x46, 0x3b}};

static HBITMAP LoadThumb(const std::wstring& path, int w, int h) {
    IShellItem* si = nullptr;
    if (FAILED(SHCreateItemFromParsingName(path.c_str(), nullptr, kIidShellItem, (void**)&si)) || !si) return nullptr;
    HBITMAP hb = nullptr;
    IShellItemImageFactory* f = nullptr;
    if (SUCCEEDED(si->QueryInterface(kIidImageFactory, (void**)&f)) && f) {
        SIZE sz = {std::max(w, 64), std::max(h, 64)};
        if (FAILED(f->GetImage(sz, SIIGBF_BIGGERSIZEOK, &hb))) hb = nullptr;
        f->Release();
    }
    si->Release();
    return hb;
}

static void ReapQuickThreads() {
    for (size_t i = 0; i < g_quickThreads.size();) {
        if (WaitForSingleObject(g_quickThreads[i], 0) == WAIT_OBJECT_0) {
            CloseHandle(g_quickThreads[i]);
            g_quickThreads.erase(g_quickThreads.begin() + i);
        } else {
            ++i;
        }
    }
}

static DWORD WINAPI QuickWorker(LPVOID param) {
    QuickRequest* req = (QuickRequest*)param;
    if (!req) return 0;

    HWND target = req->target;
    bool coInit = SUCCEEDED(CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED));
    QuickResult* result = new (std::nothrow) QuickResult();
    if (result) {
        result->key = req->key;
        result->generation = req->generation;
        Item item;
        item.kind = req->kind;
        item.name = req->name;
        item.full = req->full;

        if (IsSearchWorkCurrent(req->generation)) {
            const bool textFile = item.kind == KIND_FILE && IsTextExt(item.name);
            if (textFile) LoadText(item);
            result->textTried = textFile;
            result->text = std::move(item.text);

            // Preserve the old behavior: use a shell thumbnail when the text preview is empty.
            if ((!textFile || result->text.empty()) && IsSearchWorkCurrent(req->generation)) {
                result->thumbTried = true;
                result->thumb = LoadThumb(item.full, req->width, req->height);
            }
        }

        // Always notify the UI when the worker finishes, even for stale work. This frees
        // the pending key and lets the current selection retry if it was waiting for the slot.
    }

    if (coInit) CoUninitialize();
    delete req;
    // Release the expensive-work slot before notifying the UI, so a repaint can
    // immediately queue the next selected preview without racing this worker's epilogue.
    ReleaseWorkerSlot(&g_quickWorkerCount);
    if (result && IsWindow(target) && PostMessageW(target, WM_APP_QUICK, 0, (LPARAM)result)) {
        result = nullptr;
    }
    if (result) {
        if (result->thumb) DeleteObject(result->thumb);
        delete result;
    }
    return 0;
}

static void EnsureQuickAsync(Item& it, int width, int height) {
    const bool textFile = it.kind == KIND_FILE && IsTextExt(it.name);
    if (textFile) {
        if (it.textTried && (!it.text.empty() || it.thumbTried)) return;
    } else if (it.thumbTried) {
        return;
    }

    std::wstring key = InfoKey(it);
    if (g_quickPending.find(key) != g_quickPending.end()) return;
    if (!g_hwnd || InterlockedCompareExchange(&g_shuttingDown, 0, 0) != 0) return;
    if (!TryAcquireWorkerSlot(&g_quickWorkerCount, 1)) return;

    QuickRequest* req = new (std::nothrow) QuickRequest();
    if (!req) {
        ReleaseWorkerSlot(&g_quickWorkerCount);
        return;
    }
    req->target = g_hwnd;
    req->generation = InterlockedCompareExchange(&g_searchGeneration, 0, 0);
    req->key = key;
    req->kind = it.kind;
    req->name = it.name;
    req->full = it.full;
    req->width = std::max(width, 64);
    req->height = std::max(height, 64);
    g_quickPending.insert(key);

    ReapQuickThreads();
    HANDLE thread = CreateThread(nullptr, 0, QuickWorker, req, 0, nullptr);
    if (thread) {
        g_quickThreads.push_back(thread);
    } else {
        ReleaseWorkerSlot(&g_quickWorkerCount);
        g_quickPending.erase(key);
        delete req;
    }
}

static void PaintQuick(HDC dc, int W, int H, Item& it) {  // H = bottom of the content area
    int px = S(LIST_W), top = S(HEADER_H);
    int padL = px + S(18), padR = W - S(18);

    RECT nr = {padL, top + S(12), padR, top + S(34)};
    SelectObject(dc, g_fBig);
    SetTextColor(dc, g_cText);
    DrawTextW(dc, it.name.c_str(), -1, &nr, DT_CENTER | DT_SINGLELINE | DT_END_ELLIPSIS | DT_NOPREFIX);

    RECT ar = {padL, top + S(42), padR, H - S(40)};
    int aw = ar.right - ar.left, ah = ar.bottom - ar.top;
    EnsureIcon(it);
    EnsureQuickAsync(it, aw, ah);
    bool drawn = false;
    const bool textFile = it.kind == KIND_FILE && IsTextExt(it.name);

    if (textFile && !it.text.empty()) {
        HBRUSH pb = CreateSolidBrush(g_dark ? RGB(30, 30, 34) : RGB(255, 255, 255));
        FillRect(dc, &ar, pb);
        DeleteObject(pb);
        RECT tr = {ar.left + S(10), ar.top + S(8), ar.right - S(10), ar.bottom - S(8)};
        SelectObject(dc, g_fMono);
        SetTextColor(dc, g_cText);
        DrawTextW(dc, it.text.c_str(), -1, &tr, DT_LEFT | DT_TOP | DT_NOPREFIX | DT_EXPANDTABS | DT_WORDBREAK);
        drawn = true;
    }

    if (!drawn && it.thumb) {
        BITMAP bm = {};
        GetObjectW(it.thumb, sizeof(bm), &bm);
        if (bm.bmWidth > 0 && bm.bmHeight > 0) {
            double sc = std::min((double)aw / bm.bmWidth, (double)ah / bm.bmHeight);
            if (sc > 1.0) sc = 1.0;
            int dw = std::max(1, (int)(bm.bmWidth * sc)), dh = std::max(1, (int)(bm.bmHeight * sc));
            int dx = ar.left + (aw - dw) / 2, dy = ar.top + (ah - dh) / 2;
            HDC mdc = CreateCompatibleDC(dc);
            HGDIOBJ ob = SelectObject(mdc, it.thumb);
            if (bm.bmBitsPixel == 32) {
                BLENDFUNCTION bf = {AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
                AlphaBlend(dc, dx, dy, dw, dh, mdc, 0, 0, bm.bmWidth, bm.bmHeight, bf);
            } else {
                SetStretchBltMode(dc, HALFTONE);
                StretchBlt(dc, dx, dy, dw, dh, mdc, 0, 0, bm.bmWidth, bm.bmHeight, SRCCOPY);
            }
            SelectObject(mdc, ob);
            DeleteDC(mdc);
            drawn = true;
        }
    }

    if (!drawn) {
        auto big = g_bigIconCache.find(IconKey(it));
        HICON hi = (big != g_bigIconCache.end() && big->second) ? big->second : it.icon;
        int isz = S(80);
        if (hi) DrawIconEx(dc, ar.left + (aw - isz) / 2, ar.top + (ah - isz) / 2, hi, isz, isz, 0, nullptr, DI_NORMAL);
        RECT pr = {ar.left + S(8), ar.bottom - S(26), ar.right - S(8), ar.bottom - S(6)};
        SelectObject(dc, g_fSub);
        SetTextColor(dc, g_cSub);
        const bool pending = (textFile && !it.textTried) || !it.thumbTried;
        DrawTextW(dc, pending ? L"Loading preview..." : L"Preview unavailable", -1, &pr,
                  DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS | DT_NOPREFIX);
    }

    EnsureInfoAsync(it);
    std::wstring line = it.subline;
    for (auto& kv : it.info)
        if (kv.first == L"Modified") line += L"  ·  " + kv.second;
    RECT fr = {padL, H - S(32), padR, H - S(10)};
    SelectObject(dc, g_fSub);
    SetTextColor(dc, g_cSub);
    DrawTextW(dc, line.c_str(), -1, &fr, DT_CENTER | DT_SINGLELINE | DT_END_ELLIPSIS | DT_NOPREFIX);
}

struct Hint { const wchar_t *key, *label; };
// macOS style key caps ("Enter  Open   Space  Quick Look") centered on cy
static void DrawHints(HDC dc, int left, int right, int cy, const Hint* h, int n) {
    SelectObject(dc, g_fSub);
    int kw[4], lw[4], total = 0;
    int gap = S(16), capPad = S(14), sp = S(6);
    for (int i = 0; i < n; i++) {
        SIZE a = {}, b = {};
        GetTextExtentPoint32W(dc, h[i].key, (int)wcslen(h[i].key), &a);
        GetTextExtentPoint32W(dc, h[i].label, (int)wcslen(h[i].label), &b);
        kw[i] = a.cx + capPad;
        lw[i] = b.cx + S(2);
        total += kw[i] + sp + lw[i] + (i ? gap : 0);
    }
    int x = left + std::max(0, (right - left - total) / 2);
    int ch = S(18);
    for (int i = 0; i < n; i++) {
        RECT cr = {x, cy - ch / 2, x + kw[i], cy + ch / 2};
        HBRUSH b = CreateSolidBrush(g_cSep);
        HGDIOBJ ob = SelectObject(dc, b);
        HGDIOBJ op = SelectObject(dc, GetStockObject(NULL_PEN));
        RoundRect(dc, cr.left, cr.top, cr.right + 1, cr.bottom + 1, S(7), S(7));
        SelectObject(dc, op);
        SelectObject(dc, ob);
        DeleteObject(b);
        SetTextColor(dc, g_cText);
        DrawTextW(dc, h[i].key, -1, &cr, DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);
        x += kw[i] + sp;
        RECT lr = {x, cy - S(10), x + lw[i], cy + S(10)};
        SetTextColor(dc, g_cSub);
        DrawTextW(dc, h[i].label, -1, &lr, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);
        x += lw[i] + gap;
    }
}

static void PaintPreview(HDC dc, int W, int H) {  // H = bottom of the content area (above the footer)
    if (g_sel < 0 || g_sel >= (int)g_rows.size() || g_rows[g_sel].header) return;
    Item& it = g_items[g_rows[g_sel].item];
    int px = S(LIST_W), top = S(HEADER_H);
    int cx = px + (W - px) / 2;
    int padL = px + S(22), padR = W - S(22);

    HPEN sep = CreatePen(PS_SOLID, 1, g_cSep);
    HGDIOBJ op = SelectObject(dc, sep);
    MoveToEx(dc, px, top + S(8), nullptr);
    LineTo(dc, px, H - S(8));
    SelectObject(dc, op);
    DeleteObject(sep);

    if (g_quick && IsQuickable(it)) {
        PaintQuick(dc, W, H, it);
        return;
    }

    if (it.kind == KIND_CALC) {
        RECT er = {padL, top + S(40), padR, top + S(66)};
        SelectObject(dc, g_fBig);
        SetTextColor(dc, g_cSub);
        DrawTextW(dc, it.expr.c_str(), -1, &er, DT_RIGHT | DT_SINGLELINE | DT_END_ELLIPSIS | DT_NOPREFIX);
        RECT rr = {padL, top + S(76), padR, top + S(150)};
        SelectObject(dc, g_fHuge);
        SetTextColor(dc, g_cText);
        DrawTextW(dc, it.name.c_str(), -1, &rr, DT_RIGHT | DT_SINGLELINE | DT_END_ELLIPSIS | DT_NOPREFIX);
        Hint hh[] = {{L"Enter", L"Copy result"}};
        DrawHints(dc, px, W, H - S(24), hh, 1);
        return;
    }

    // Metadata is loaded by TIMER_INFO on a worker, not during WM_PAINT.
    int isz = S(64);
    RECT ir = {cx - isz / 2, top + S(20), cx + isz / 2, top + S(20) + isz};
    if (UsesTile(it.kind)) {
        DrawTile(dc, ir, it, g_fGlyphBig, S(15));
    } else {
        EnsureIcon(it);
        HICON hi = it.icon;
        auto big = g_bigIconCache.find(IconKey(it));
        if (big != g_bigIconCache.end() && big->second) hi = big->second;
        if (hi) DrawIconEx(dc, ir.left, ir.top, hi, isz, isz, 0, nullptr, DI_NORMAL);
    }

    // name: up to two lines, sized to its text
    RECT nr = {padL, ir.bottom + S(10), padR, ir.bottom + S(10)};
    SelectObject(dc, g_fBig);
    DrawTextW(dc, it.name.c_str(), -1, &nr, DT_CENTER | DT_WORDBREAK | DT_NOPREFIX | DT_CALCRECT);
    if (nr.bottom - nr.top > S(44)) nr.bottom = nr.top + S(44);
    nr.left = padL;
    nr.right = padR;
    SetTextColor(dc, g_cText);
    DrawTextW(dc, it.name.c_str(), -1, &nr, DT_CENTER | DT_WORDBREAK | DT_END_ELLIPSIS | DT_NOPREFIX);

    const std::wstring& sub = it.subline.empty() ? it.sub : it.subline;
    RECT sr = {padL, nr.bottom + S(2), padR, nr.bottom + S(2) + S(18)};
    SelectObject(dc, g_fSub);
    SetTextColor(dc, g_cSub);
    DrawTextW(dc, sub.c_str(), -1, &sr, DT_CENTER | DT_SINGLELINE | DT_END_ELLIPSIS | DT_NOPREFIX);

    int bottom = H - S(46);
    if (!it.info.empty()) {
        int ly = sr.bottom + S(12);
        HPEN sep2 = CreatePen(PS_SOLID, 1, g_cSep);
        HGDIOBJ op2 = SelectObject(dc, sep2);
        MoveToEx(dc, padL, ly, nullptr);
        LineTo(dc, padR, ly);
        SelectObject(dc, op2);
        DeleteObject(sep2);
        int y = ly + S(10), labW = S(80);
        for (auto& kv : it.info) {
            if (y + S(18) > bottom) break;
            RECT kr = {padL, y, padL + labW, y + S(18)};
            SelectObject(dc, g_fSub);
            SetTextColor(dc, g_cSub);
            DrawTextW(dc, kv.first.c_str(), -1, &kr, DT_RIGHT | DT_SINGLELINE | DT_NOPREFIX);
            RECT vr = {padL + labW + S(10), y, padR, y + S(18)};
            SetTextColor(dc, g_cText);
            bool isPath = kv.first == L"Where" || kv.first == L"Location" || kv.first == L"Shortcut";
            DrawTextW(dc, kv.second.c_str(), -1, &vr,
                      DT_LEFT | DT_SINGLELINE | DT_NOPREFIX | (isPath ? DT_PATH_ELLIPSIS : DT_END_ELLIPSIS));
            y += S(22);
        }
    }

    Hint hs[3];
    int hn = 0;
    if (it.kind == KIND_COMMAND) {
        hs[hn++] = {L"Enter", L"Run"};
    } else if (it.kind != KIND_INFO) {
        hs[hn++] = {L"Enter", L"Open"};
        if (IsQuickable(it)) hs[hn++] = {L"Space", L"Quick Look"};
    }
    if (hn) DrawHints(dc, px, W, H - S(22), hs, hn);
}

static void Paint(HDC hdc, const RECT& clip) {
    RECT rc;
    GetClientRect(g_hwnd, &rc);
    int W = rc.right, fullH = rc.bottom;
    int H = (g_logH > 0) ? std::min(g_logH, fullH) : fullH;  // logical height used for layout
    if (clip.right <= clip.left || clip.bottom <= clip.top || W <= 0 || fullH <= 0) return;
    HDC dc = CreateCompatibleDC(hdc);
    if (!g_backBmp || g_backW != W || g_backH != fullH) {  // the back buffer is reused between frames
        if (g_backBmp) DeleteObject(g_backBmp);
        g_backBmp = CreateCompatibleBitmap(hdc, W, fullH);
        g_backW = W;
        g_backH = fullH;
    }
    HGDIOBJ oldBmp = SelectObject(dc, g_backBmp);
    IntersectClipRect(dc, clip.left, clip.top, clip.right, clip.bottom);  // only redraw what changed

    HBRUSH bg = CreateSolidBrush(g_cBg);
    FillRect(dc, &rc, bg);
    DeleteObject(bg);
    SetBkMode(dc, TRANSPARENT);

    SelectObject(dc, g_fIcon);
    SetTextColor(dc, g_cSub);
    RECT mr = {S(18), 0, S(54), S(HEADER_H)};
    DrawTextW(dc, L"\uE721", -1, &mr, DT_CENTER | DT_VCENTER | DT_SINGLELINE);

    if (!g_rows.empty()) {
        HPEN sep = CreatePen(PS_SOLID, 1, g_cSep);
        HGDIOBJ op = SelectObject(dc, sep);
        MoveToEx(dc, 0, S(HEADER_H), nullptr);
        LineTo(dc, W, S(HEADER_H));
        SelectObject(dc, op);
        DeleteObject(sep);

        int lt = ListTop();
        int fh = FootH();
        int Hc = H - fh;  // content bottom, the footer hint lives below it
        int saved = SaveDC(dc);
        IntersectClipRect(dc, 0, S(HEADER_H) + 1, S(LIST_W), Hc);
        for (int i = 0; i < (int)g_rows.size(); i++) {
            int ry = lt + g_rowY[i] - g_scroll;
            if (ry + S(ROW_H) < S(HEADER_H) || ry > H) continue;
            if (g_rows[i].header) {
                RECT hr = {S(20), ry, S(LIST_W) - S(60), ry + S(SEC_H)};
                SelectObject(dc, g_fHdr);
                SetTextColor(dc, g_cSub);
                DrawTextW(dc, g_rows[i].title, -1, &hr, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);
                int sc = g_rows[i].sec;
                if (sc > 0 && (g_expanded[sc] || g_secTotal[sc] > g_secShown[sc])) {
                    int py = ry + (S(SEC_H) - S(18)) / 2;
                    RECT pr = {S(LIST_W) - S(54), py, S(LIST_W) - S(18), py + S(18)};
                    bool hot = (g_hotMore == sc);
                    HBRUSH pb = CreateSolidBrush(hot ? g_cAccent : g_cSep);
                    HGDIOBJ ob = SelectObject(dc, pb);
                    HGDIOBJ opn = SelectObject(dc, GetStockObject(NULL_PEN));
                    RoundRect(dc, pr.left, pr.top, pr.right + 1, pr.bottom + 1, S(18), S(18));
                    SelectObject(dc, opn);
                    SelectObject(dc, ob);
                    DeleteObject(pb);
                    SelectObject(dc, g_fGlyphSm);
                    SetTextColor(dc, hot ? RGB(255, 255, 255) : g_cSub);
                    DrawTextW(dc, g_expanded[sc] ? L"\uE70E" : L"\uE712", -1, &pr,
                              DT_CENTER | DT_VCENTER | DT_SINGLELINE);
                }
                continue;
            }
            Item& it = g_items[g_rows[i].item];
            bool sel = (i == g_sel);
            int rowR = S(LIST_W) - (g_listH > g_viewH ? S(18) : S(8));  // keep clear of the scrollbar
            if (sel) {
                HBRUSH b = CreateSolidBrush(g_cAccent);
                HGDIOBJ ob = SelectObject(dc, b);
                HGDIOBJ opn = SelectObject(dc, GetStockObject(NULL_PEN));
                RoundRect(dc, S(8), ry, rowR + 1, ry + S(ROW_H) + 1, S(10), S(10));
                SelectObject(dc, opn);
                SelectObject(dc, ob);
                DeleteObject(b);
            }
            int isz = S(22), ix = S(18), iy = ry + (S(ROW_H) - isz) / 2;
            RECT ir = {ix, iy, ix + isz, iy + isz};
            if (UsesTile(it.kind)) {
                DrawTile(dc, ir, it, g_fGlyphSm, S(6));
            } else {
                EnsureIcon(it);
                if (it.icon) DrawIconEx(dc, ix, iy, it.icon, isz, isz, 0, nullptr, DI_NORMAL);
            }
            RECT nr = {S(50), ry, rowR - S(6), ry + S(ROW_H)};
            SelectObject(dc, g_fName);
            SetTextColor(dc, sel ? RGB(255, 255, 255) : g_cText);
            DrawTextW(dc, it.name.c_str(), -1, &nr,
                      DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS | DT_NOPREFIX);
        }
        RestoreDC(dc, saved);
        PaintPreview(dc, W, Hc);
        if (fh) {
            HPEN fp = CreatePen(PS_SOLID, 1, g_cSep);
            HGDIOBJ fo = SelectObject(dc, fp);
            MoveToEx(dc, 0, Hc, nullptr);
            LineTo(dc, W, Hc);
            SelectObject(dc, fo);
            DeleteObject(fp);
            SelectObject(dc, g_fSub);
            RECT fr = {S(18), Hc, W - S(18), H};
            SetTextColor(dc, g_hotFoot ? g_cAccent : g_cSub);
            DrawTextW(dc, g_showSys ? L"Showing system files  \u00B7  Ctrl+H to hide"
                                    : L"System files are hidden  \u00B7  Ctrl+H to show",
                      -1, &fr, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);
            if (g_listH > g_viewH && g_scroll < g_listH - g_viewH) {
                SetTextColor(dc, g_cSub);
                DrawTextW(dc, L"Scroll for more", -1, &fr, DT_RIGHT | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);
            }
        }
    }
    BitBlt(hdc, clip.left, clip.top, clip.right - clip.left, clip.bottom - clip.top, dc, clip.left, clip.top, SRCCOPY);
    SelectObject(dc, oldBmp);
    DeleteDC(dc);
}

static bool InFooter(int y) {
    int fh = FootH();
    return fh && g_hwnd && g_logH > 0 && y >= g_logH - fh;
}

static int HitMore(int x, int y) {
    if (x < S(LIST_W) - S(58) || x >= S(LIST_W) - S(14) || y < S(HEADER_H) || y >= ListTop() + g_viewH) return -1;
    int rel = y - ListTop() + g_scroll;
    for (int i = 0; i < (int)g_rows.size(); i++) {
        int sc = g_rows[i].sec;
        if (!g_rows[i].header || sc <= 0) continue;
        if (!(g_expanded[sc] || g_secTotal[sc] > g_secShown[sc])) continue;
        if (rel >= g_rowY[i] && rel < g_rowY[i] + S(SEC_H)) return sc;
    }
    return -1;
}

static int HitRow(int x, int y) {
    if (x >= S(LIST_W) || y < S(HEADER_H) || y >= ListTop() + g_viewH) return -1;
    int rel = y - ListTop() + g_scroll;
    if (rel < 0) return -1;
    for (int i = 0; i < (int)g_rows.size(); i++) {
        int h = g_rows[i].header ? S(SEC_H) : S(ROW_H);
        if (rel >= g_rowY[i] && rel < g_rowY[i] + h) return g_rows[i].header ? -1 : i;
    }
    return -1;
}

// ================================================================ show / hide / window procs
// Wheel messages are routed to whichever window Windows picks (focus window or the one under the pointer), which
// is unreliable for this popup, so the wheel is also caught with a low-level hook while the launcher is open.
static HHOOK g_mouseHook;
static HHOOK g_keyboardHook;

static bool PointInsideVisibleLauncher(POINT pt) {
    RECT rc;
    if (!g_hwnd || !GetWindowRect(g_hwnd, &rc)) return false;
    if (g_logH > 0) rc.bottom = std::min(rc.bottom, rc.top + g_logH);
    return PtInRect(&rc, pt) != FALSE;
}

static LRESULT CALLBACK MouseLL(int code, WPARAM w, LPARAM l) {
    if (code == HC_ACTION && g_hwnd && !g_inMenu && IsWindowVisible(g_hwnd)) {
        auto* ms = (const MSLLHOOKSTRUCT*)l;
        const bool buttonDown = w == WM_LBUTTONDOWN || w == WM_RBUTTONDOWN || w == WM_MBUTTONDOWN ||
                                w == WM_XBUTTONDOWN;
        if (buttonDown && !PointInsideVisibleLauncher(ms->pt)) {
            // Keep the click going to the window underneath, but dismiss the launcher even if activation is missed.
            PostMessageW(g_hwnd, WM_APP_DISMISS, 0, 0);
        }

        if (w == WM_MOUSEWHEEL || w == WM_MOUSEHWHEEL) {
            if (PointInsideVisibleLauncher(ms->pt)) {
                // Vertical wheel (mouse and touchpad) scrolls the list; horizontal scroll is swallowed too.
                if (w == WM_MOUSEWHEEL)
                    PostMessageW(g_hwnd, WM_APP_WHEEL, 0, (LPARAM)(int)(short)HIWORD(ms->mouseData));
                return 1;  // handled: nothing else gets the message, so nothing can beep
            }
        }
    }
    return CallNextHookEx(nullptr, code, w, l);
}

static LRESULT CALLBACK KeyboardLL(int code, WPARAM w, LPARAM l) {
    if (code == HC_ACTION && (w == WM_KEYDOWN || w == WM_SYSKEYDOWN) && g_hwnd && !g_inMenu &&
        IsWindowVisible(g_hwnd)) {
        const auto* key = (const KBDLLHOOKSTRUCT*)l;
        if (key->vkCode == VK_ESCAPE) {
            // Handle Escape regardless of whether focus ended up in the edit box or another child/window.
            PostMessageW(g_hwnd, WM_APP_DISMISS, 0, 0);
            return 1;
        }
    }
    return CallNextHookEx(nullptr, code, w, l);
}

// The low-level hooks live on their own thread. A WH_MOUSE_LL hook is called on the thread that installed it, so
// when it shared the UI thread, any pause there (icons, shell calls, painting) made the pointer stop system-wide.
static HANDLE g_hookThread;
static DWORD g_hookTid;
static const UINT WM_HK_ON = WM_APP + 40, WM_HK_OFF = WM_APP + 41, WM_HK_QUIT = WM_APP + 42;

static DWORD WINAPI HookThread(LPVOID ev) {
    MSG msg;
    PeekMessageW(&msg, nullptr, WM_USER, WM_USER, PM_NOREMOVE);  // create the message queue
    SetEvent((HANDLE)ev);
    auto off = [] {
        if (g_mouseHook) { UnhookWindowsHookEx(g_mouseHook); g_mouseHook = nullptr; }
        if (g_keyboardHook) { UnhookWindowsHookEx(g_keyboardHook); g_keyboardHook = nullptr; }
    };
    while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
        if (msg.message == WM_HK_ON) {
            if (!g_mouseHook) {
                g_mouseHook = SetWindowsHookExW(WH_MOUSE_LL, MouseLL, GetModuleHandleW(nullptr), 0);
                if (!g_mouseHook) Wh_Log(L"Spotlight: mouse hook failed (%lu)", GetLastError());
            }
            if (!g_keyboardHook) {
                g_keyboardHook = SetWindowsHookExW(WH_KEYBOARD_LL, KeyboardLL, GetModuleHandleW(nullptr), 0);
                if (!g_keyboardHook) Wh_Log(L"Spotlight: keyboard hook failed (%lu)", GetLastError());
            }
        } else if (msg.message == WM_HK_OFF) {
            off();
        } else if (msg.message == WM_HK_QUIT) {
            break;
        }
    }
    off();
    return 0;
}

static void StartHookThread() {
    HANDLE ev = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!ev) return;
    g_hookThread = CreateThread(nullptr, 0, HookThread, ev, 0, &g_hookTid);
    if (g_hookThread) WaitForSingleObject(ev, 2000);
    else g_hookTid = 0;
    CloseHandle(ev);
}
static void StopHookThread() {
    if (!g_hookThread) return;
    if (g_hookTid) PostThreadMessageW(g_hookTid, WM_HK_QUIT, 0, 0);
    WaitForSingleObject(g_hookThread, INFINITE);
    CloseHandle(g_hookThread);
    g_hookThread = nullptr;
    g_hookTid = 0;
}
static void InstallHooks() { if (g_hookTid) PostThreadMessageW(g_hookTid, WM_HK_ON, 0, 0); }
static void RemoveHooks() { if (g_hookTid) PostThreadMessageW(g_hookTid, WM_HK_OFF, 0, 0); }

static void ShowSpotlight() {
    POINT pt;
    GetCursorPos(&pt);
    MONITORINFO mi = {sizeof(mi)};
    GetMonitorInfoW(MonitorFromPoint(pt, MONITOR_DEFAULTTOPRIMARY), &mi);

    SetWindowPos(g_hwnd, HWND_TOPMOST, mi.rcWork.left + 50, mi.rcWork.top + 50, 10, 10, SWP_NOACTIVATE);
    g_lw = g_lh = g_lx = g_ly = -1;
    g_logH = -1;
    UINT dpi = GetDpiForWindow(g_hwnd);
    if (dpi && dpi != g_dpi) { g_dpi = dpi; RebuildFonts(); }

    g_query.clear();
    g_apps.clear();
    g_dirs.clear();
    g_files.clear();
    ++g_seq;
    InterlockedIncrement(&g_searchGeneration);
    g_quickPending.clear();
    ClearItems();
    for (auto& e : g_expanded) e = false;
    g_quick = false;
    g_navigated = false;
    g_hotMore = -1;
    g_hotFoot = false;
    g_showSys = g_defShowSys;
    SetWindowTextW(g_edit, L"");
    KillTimer(g_hwnd, TIMER_QUERY);
    KillTimer(g_hwnd, TIMER_SCROLL);
    KillTimer(g_hwnd, TIMER_REBUILD);
    KillTimer(g_hwnd, TIMER_INFO);
    g_scrollAnim = false;
    g_wheelAcc = 0;
    g_staleDirs = g_staleFiles = false;

    int w = S(WIN_W);
    g_x = mi.rcWork.left + ((mi.rcWork.right - mi.rcWork.left) - w) / 2;
    g_y = mi.rcWork.top + (mi.rcWork.bottom - mi.rcWork.top) / 6;
    Relayout();
    SetLayeredWindowAttributes(g_hwnd, 0, 0, LWA_ALPHA);  // invisible until the first frame is painted
    ShowWindow(g_hwnd, SW_SHOWNA);
    RedrawWindow(g_hwnd, nullptr, nullptr, RDW_INVALIDATE | RDW_UPDATENOW | RDW_ALLCHILDREN);
    SetLayeredWindowAttributes(g_hwnd, 0, (BYTE)g_opacity, LWA_ALPHA);
    SetForegroundWindow(g_hwnd);
    InstallHooks();
    SetFocus(g_edit);
    LoadStoreApps(false);  // refreshes at most every 5 minutes
}

static void Hide() {
    KillTimer(g_hwnd, TIMER_QUERY);
    KillTimer(g_hwnd, TIMER_SCROLL);
    KillTimer(g_hwnd, TIMER_REBUILD);
    KillTimer(g_hwnd, TIMER_INFO);
    g_scrollAnim = false;
    ++g_seq;
    InterlockedIncrement(&g_searchGeneration);
    g_quickPending.clear();
    g_quick = false;
    ReapQueryThreads();
    ReapIconThreads();
    ReapInfoThreads();
    ReapQuickThreads();
    RemoveHooks();
    ShowWindow(g_hwnd, SW_HIDE);
    if (g_sb) ShowWindow(g_sb, SW_HIDE);
    ClearItems();
    if (g_iconCache.size() > 400) FreeIconCache();
    g_apps.clear();
    g_dirs.clear();
    g_files.clear();
}

static LRESULT CALLBACK EditProc(HWND h, UINT m, WPARAM w, LPARAM l) {
    switch (m) {
        case WM_KEYDOWN: {
            bool ctrl = (GetKeyState(VK_CONTROL) & 0x8000) != 0;
            if (ctrl && w >= '1' && w <= '9') { ActivateNth((int)(w - '0')); return 0; }
            if (ctrl && w == 'E') {  // expand / collapse the category of the selected result
                if (g_sel >= 0 && g_sel < (int)g_rows.size()) ToggleSection(g_rows[g_sel].sec);
                return 0;
            }
            if (ctrl && w == 'Y') { ToggleQuick(); return 0; }
            if (ctrl && w == 'H') { ToggleSystemFiles(); return 0; }
            switch (w) {
                case VK_DOWN: Move(+1); return 0;
                case VK_UP: Move(-1); return 0;
                case VK_NEXT: ScrollBy(std::max(S(ROW_H), g_viewH - S(ROW_H))); return 0;
                case VK_PRIOR: ScrollBy(-std::max(S(ROW_H), g_viewH - S(ROW_H))); return 0;
                case VK_TAB: Move((GetKeyState(VK_SHIFT) & 0x8000) ? -1 : +1); return 0;
                case VK_ESCAPE:
                    Hide();
                    return 0;
                case VK_RETURN: Activate(g_sel, ctrl); return 0;
                case VK_SPACE:
                    // Quick Look once the user is browsing the list; otherwise Space is a normal character
                    if ((g_navigated || g_quick) && ToggleQuick()) { g_eatChar = true; return 0; }
                    break;
                case 'A':
                    if (ctrl) { SendMessageW(h, EM_SETSEL, 0, -1); return 0; }
                    break;
            }
            break;
        }
        case WM_CHAR:
            if (w == VK_SPACE && g_eatChar) { g_eatChar = false; return 0; }
            if (w == 8 && (GetKeyState(VK_CONTROL) & 0x8000)) return 0;  // Ctrl+H, not Backspace
            if (w == VK_RETURN || w == VK_ESCAPE || w == VK_TAB || w == 1 || w == 5 || w == 25) return 0;
            break;
        case WM_MOUSEWHEEL:
        case WM_POINTERWHEEL:
            WheelScroll(w);
            return 0;
        case WM_MOUSEHWHEEL:
        case WM_POINTERHWHEEL:
            return 0;
        case WM_SYSCHAR:    // Alt+Space / Alt release would otherwise ding or open a menu
        case WM_SYSKEYUP:
            return 0;
        case WM_CONTEXTMENU:
            if ((int)(short)LOWORD(l) == -1 && (int)(short)HIWORD(l) == -1) {  // Menu key / Shift+F10
                if (g_sel >= 0 && g_sel < (int)g_rows.size() && !g_rows[g_sel].header) {
                    POINT pt = {S(70), ListTop() + g_rowY[g_sel] - g_scroll + S(ROW_H)};
                    ClientToScreen(g_hwnd, &pt);
                    ShowRowMenu(g_sel, pt);
                }
                return 0;
            } else {  // the text box's own menu
                g_inMenu = true;
                LRESULT r = CallWindowProcW(g_oldEditProc, h, m, w, l);
                g_inMenu = false;
                return r;
            }
    }
    return CallWindowProcW(g_oldEditProc, h, m, w, l);
}

static WNDPROC g_oldSbProc;
static LRESULT CALLBACK SbProc(HWND h, UINT m, WPARAM w, LPARAM l) {
    switch (m) {
        case WM_MOUSEWHEEL:
        case WM_POINTERWHEEL:
            WheelScroll(w);
            return 0;
        case WM_MOUSEHWHEEL:
        case WM_POINTERHWHEEL:
        case WM_SYSCHAR:
        case WM_SYSKEYUP:
            return 0;
        case WM_KEYDOWN:
        case WM_KEYUP:
        case WM_CHAR:  // typing while the scrollbar has focus goes to the search box
            if (g_edit) {
                SetFocus(g_edit);
                PostMessageW(g_edit, m, w, l);
            }
            return 0;
    }
    return CallWindowProcW(g_oldSbProc, h, m, w, l);
}

static LRESULT CALLBACK WndProc(HWND h, UINT m, WPARAM w, LPARAM l) {
    switch (m) {
        case WM_CREATE: {
            g_hwnd = h;
            g_edit = CreateWindowExW(0, L"EDIT", L"", WS_CHILD | WS_VISIBLE | ES_AUTOHSCROLL, 0, 0, 10, 10, h,
                                     (HMENU)1, nullptr, nullptr);
            g_oldEditProc = (WNDPROC)SetWindowLongPtrW(g_edit, GWLP_WNDPROC, (LONG_PTR)EditProc);
            SendMessageW(g_edit, EM_SETCUEBANNER, TRUE, (LPARAM)L"Spotlight Search");
            g_sb = CreateWindowExW(0, L"SCROLLBAR", L"", WS_CHILD | SBS_VERT, 0, 0, 10, 10, h, (HMENU)2, nullptr,
                                   nullptr);
            g_oldSbProc = (WNDPROC)SetWindowLongPtrW(g_sb, GWLP_WNDPROC, (LONG_PTR)SbProc);
            g_dpi = GetDpiForWindow(h);
            if (!g_dpi) g_dpi = 96;
            ApplyTheme();
            RebuildFonts();
            LayoutEdit();
            DWORD pref = 1;  // DWMWCP_DONOTROUND: the window region rounds the visible part
            DwmSetWindowAttribute(h, DWMWA_WINDOW_CORNER_PREFERENCE, &pref, sizeof(pref));
            g_dwmRound = false;
            return 0;
        }
        case WM_HOTKEY:
            if (IsWindowVisible(h)) Hide(); else ShowSpotlight();
            return 0;
        case WM_APP_DISMISS:
            if (IsWindowVisible(h) && !g_inMenu) Hide();
            return 0;
        case WM_ACTIVATE:
            if (LOWORD(w) == WA_INACTIVE && IsWindowVisible(h) && !g_inMenu) Hide();
            return 0;
        case WM_COMMAND:
            if (LOWORD(w) == 1 && HIWORD(w) == EN_CHANGE) {
                g_navigated = false;
                g_quick = false;
                // Invalidate old Everything replies immediately; the debounce only delays new work.
                ++g_seq;
                InterlockedIncrement(&g_searchGeneration);
                g_quickPending.clear();
                // A short debounce reduces repeated full searches while typing quickly.
                SetTimer(h, TIMER_QUERY, 60, nullptr);
                SetTimer(h, TIMER_INFO, 260, nullptr);
            }
            return 0;
        case WM_TIMER:
            if (w == TIMER_QUERY) { KillTimer(h, TIMER_QUERY); DoQuery(); }
            else if (w == TIMER_SCROLL) StepScroll();
            else if (w == TIMER_REBUILD) { KillTimer(h, TIMER_REBUILD); RebuildItems(); }
            else if (w == TIMER_INFO) { KillTimer(h, TIMER_INFO); QueueSelectedInfo(); }
            return 0;
        case WM_APP_APPS: {
            auto* list = (std::vector<Item>*)l;
            if (list) {
                if (!list->empty()) g_uwp = std::move(*list);
                delete list;
            }
            if (IsWindowVisible(h) && !g_query.empty())
                SetTimer(h, TIMER_REBUILD, 20, nullptr);  // coalesce with any pending Everything results
            return 0;
        }
        case WM_CTLCOLOREDIT:
            SetTextColor((HDC)w, g_cText);
            SetBkColor((HDC)w, g_cBg);
            return (LRESULT)g_bgBrush;
        case WM_COPYDATA: {
            auto* cds = (COPYDATASTRUCT*)l;
            DWORD d = (DWORD)cds->dwData;
            if ((d & 0xFFFF0000) == MSG_BASE && ((d >> 2) & 0x3FFF) == (g_seq & 0x3FFF) && IsWindowVisible(h) &&
                (d & 3) <= 2 && cds->lpData && cds->cbData && cds->cbData <= 8 * 1024 * 1024) {
                // Only copy the bytes here; the slow filtering happens on a worker (see ListWorker).
                ListJob* job = new (std::nothrow) ListJob();
                if (job) {
                    job->target = h;
                    job->tag = d;
                    job->generation = InterlockedCompareExchange(&g_searchGeneration, 0, 0);
                    job->which = (int)(d & 3);
                    job->showSys = g_showSys;
                    job->extBypass = g_extBypass;
                    job->data.assign((const BYTE*)cds->lpData, (const BYTE*)cds->lpData + cds->cbData);
                    if (TryAcquireWorkerSlot(&g_listWorkerCount, 8)) {
                        HANDLE t = CreateThread(nullptr, 0, ListWorker, job, 0, nullptr);
                        if (t) g_queryThreads.push_back(t);
                        else {
                            ReleaseWorkerSlot(&g_listWorkerCount);
                            delete job;
                        }
                    } else {
                        delete job; // bounded queue: newer search replies will supersede this result
                    }
                }
            }
            return TRUE;
        }
        case WM_APP_LIST: {
            ListResult* r = (ListResult*)l;
            if (!r) return 0;
            if (((r->tag >> 2) & 0x3FFF) == (g_seq & 0x3FFF) && IsWindowVisible(h)) {
                std::vector<Item>& dst = r->which == 0 ? g_apps : r->which == 1 ? g_dirs : g_files;
                dst = std::move(r->items);
                // Everything replies to folders/files separately. Defer the rebuild
                // so those replies usually produce one result-list update, not two.
                SetTimer(h, TIMER_REBUILD, 20, nullptr);
            }
            delete r;
            ReapQueryThreads();
            return 0;
        }
        case WM_APP_WHEEL:
            WheelDelta((int)l);
            return 0;
        case WM_APP_ICON: {
            IconResult* result = (IconResult*)l;
            if (!result) return 0;
            g_iconPending.erase(result->key);

            auto cached = g_iconCache.find(result->key);
            if (cached == g_iconCache.end()) {
                // Cache negative results too, so unsupported shell items don't
                // trigger a new worker every time the query is rebuilt.
                g_iconCache.emplace(result->key, std::make_pair(result->icon, result->typeName));
                result->icon = nullptr;  // ownership transferred to g_iconCache
            }
            if (result->icon) DestroyIcon(result->icon);

            if (result->big) {
                auto big = g_bigIconCache.find(result->key);
                if (big == g_bigIconCache.end()) {
                    g_bigIconCache.emplace(result->key, result->big);
                    result->big = nullptr;  // ownership transferred to g_bigIconCache
                } else {
                    DestroyIcon(result->big);
                    result->big = nullptr;
                }
            }

            auto loaded = g_iconCache.find(result->key);
            if (loaded != g_iconCache.end()) {
                for (auto& item : g_items) {
                    if (IconKey(item) == result->key) {
                        item.icon = loaded->second.first;
                        item.typeName = loaded->second.second;
                        item.iconTried = true;
                    }
                }
            }
            delete result;
            ReapIconThreads();
            InvalidateRect(h, nullptr, FALSE);
            return 0;
        }
        case WM_APP_INFO: {
            InfoResult* result = (InfoResult*)l;
            if (!result) return 0;
            g_infoPending.erase(result->key);
            if (g_infoCache.size() >= 256 && g_infoCache.find(result->key) == g_infoCache.end())
                g_infoCache.clear(); // bounded cache; items keep their own copies
            InfoResult cacheCopy = *result;
            cacheCopy.cachedAt = GetTickCount64();
            g_infoCache[result->key] = std::move(cacheCopy); // also cache negative metadata results
            for (auto& item : g_items) {
                if (item.kind == result->kind && InfoKey(item) == result->key) {
                    item.typeName = result->typeName;
                    item.subline = result->subline;
                    item.info = result->info;
                    item.infoTried = true;
                }
            }
            delete result;
            ReapInfoThreads();
            if (IsWindowVisible(h) && g_sel >= 0) SetTimer(h, TIMER_INFO, 90, nullptr);
            InvalidateRect(h, nullptr, FALSE);
            return 0;
        }
        case WM_APP_QUICK: {
            QuickResult* result = (QuickResult*)l;
            if (!result) return 0;
            const bool current = IsSearchWorkCurrent(result->generation);
            if (current) g_quickPending.erase(result->key);
            if (current) {
                for (auto& item : g_items) {
                    if (InfoKey(item) == result->key) {
                        item.text = std::move(result->text);
                        item.textTried = result->textTried;
                        item.thumbTried = result->thumbTried;
                        if (result->thumb) {
                            if (item.thumb) DeleteObject(item.thumb);
                            item.thumb = result->thumb;
                            result->thumb = nullptr;
                        }
                        break;
                    }
                }
            }
            if (result->thumb) DeleteObject(result->thumb);
            delete result;
            ReapQuickThreads();
            InvalidateRect(h, nullptr, FALSE);
            return 0;
        }
        case WM_APP_RELOAD:
            LoadSettings();
            ApplyTheme();
            RegisterHotkeyNow();
            SetLayeredWindowAttributes(h, 0, (BYTE)g_opacity, LWA_ALPHA);
            InvalidateRect(h, nullptr, TRUE);
            return 0;
        case WM_MOUSEMOVE: {
            int mo = HitMore(GET_X_LPARAM(l), GET_Y_LPARAM(l));
            if (mo != g_hotMore) { g_hotMore = mo; InvalidateRect(h, nullptr, FALSE); }
            bool hf = InFooter(GET_Y_LPARAM(l));
            if (hf != g_hotFoot) { g_hotFoot = hf; InvalidateRect(h, nullptr, FALSE); }
            int i = HitRow(GET_X_LPARAM(l), GET_Y_LPARAM(l));
            if (i >= 0 && i != g_sel) {
                g_sel = i;
                SetTimer(h, TIMER_INFO, 140, nullptr);
                InvalidateRect(h, nullptr, FALSE);
            }
            return 0;
        }
        case WM_VSCROLL: {
            if ((HWND)l != g_sb) break;
            SCROLLINFO si = {sizeof(si)};
            si.fMask = SIF_ALL;
            GetScrollInfo(g_sb, SB_CTL, &si);
            int pos = si.nPos;
            switch (LOWORD(w)) {
                case SB_LINEUP: pos -= S(ROW_H); break;
                case SB_LINEDOWN: pos += S(ROW_H); break;
                case SB_PAGEUP: pos -= (int)si.nPage; break;
                case SB_PAGEDOWN: pos += (int)si.nPage; break;
                case SB_THUMBTRACK:
                case SB_THUMBPOSITION: pos = si.nTrackPos; break;
                case SB_TOP: pos = 0; break;
                case SB_BOTTOM: pos = si.nMax; break;
                case SB_ENDSCROLL: SetFocus(g_edit); return 0;  // give typing back to the search box
            }
            SnapScroll(pos);
            InvalidateRect(h, nullptr, FALSE);
            return 0;
        }
        case WM_LBUTTONUP: {
            int mo = HitMore(GET_X_LPARAM(l), GET_Y_LPARAM(l));
            if (InFooter(GET_Y_LPARAM(l))) { ToggleSystemFiles(); return 0; }
            if (mo > 0) { ToggleSection(mo); return 0; }
            int i = HitRow(GET_X_LPARAM(l), GET_Y_LPARAM(l));
            if (i >= 0) Activate(i, false);
            return 0;
        }
        case WM_RBUTTONUP: {
            int i = HitRow(GET_X_LPARAM(l), GET_Y_LPARAM(l));
            if (i >= 0) {
                g_sel = i;
                InvalidateRect(h, nullptr, FALSE);
                UpdateWindow(h);
                POINT pt = {GET_X_LPARAM(l), GET_Y_LPARAM(l)};
                ClientToScreen(h, &pt);
                ShowRowMenu(i, pt);
            }
            return 0;
        }
        case WM_MOUSEWHEEL:
        case WM_POINTERWHEEL:
            WheelScroll(w);
            return 0;
        case WM_MOUSEHWHEEL:
        case WM_POINTERHWHEEL:
        case WM_SYSCHAR:
        case WM_SYSKEYUP:
            return 0;
        case WM_SYSCOMMAND:
            if ((w & 0xFFF0) == SC_KEYMENU) return 0;  // no menu mode, no beep
            break;
        case WM_INITMENUPOPUP:
        case WM_DRAWITEM:
        case WM_MEASUREITEM:
        case WM_MENUCHAR:
            if (g_inMenu && (g_cm3 || g_cm2)) {  // owner-drawn items of the shell menu (Send to, Open with...)
                LRESULT res = 0;
                if (g_cm3) g_cm3->HandleMenuMsg2(m, w, l, &res);
                else g_cm2->HandleMenuMsg(m, w, l);
                return m == WM_MENUCHAR ? res : (m == WM_INITMENUPOPUP ? 0 : TRUE);
            }
            if (m == WM_MENUCHAR) return MAKELRESULT(0, MNC_CLOSE);  // unhandled menu char: close quietly instead of beeping
            break;
        case WM_ERASEBKGND: {
            HDC hdc = (HDC)w;
            RECT rc;
            GetClientRect(h, &rc);
            if (g_logH > 0 && g_logH < rc.bottom) rc.bottom = g_logH;
            HBRUSH bg = CreateSolidBrush(g_cBg);
            FillRect(hdc, &rc, bg);
            DeleteObject(bg);
            return 1;
        }
        case WM_PAINT: {
            PAINTSTRUCT ps;
            HDC hdc = BeginPaint(h, &ps);
            Paint(hdc, ps.rcPaint);
            EndPaint(h, &ps);
            return 0;
        }
        case WM_CLOSE:
            DestroyWindow(h);
            return 0;
        case WM_DESTROY:
            UnregisterHotKey(h, 1);
            KillTimer(h, TIMER_QUERY);
            KillTimer(h, TIMER_SCROLL);
            KillTimer(h, TIMER_REBUILD);
            KillTimer(h, TIMER_INFO);
            RemoveHooks();
            ClearItems();
            FreeIconCache();
            g_infoCache.clear();
            g_iconPending.clear();
            g_infoPending.clear();
            g_quickPending.clear();
            if (g_backBmp) { DeleteObject(g_backBmp); g_backBmp = nullptr; }
            DeleteFonts();
            if (g_bgBrush) { DeleteObject(g_bgBrush); g_bgBrush = nullptr; }
            g_sb = nullptr;
            g_hwnd = nullptr;
            PostQuitMessage(0);
            return 0;
    }
    return DefWindowProcW(h, m, w, l);
}

static DWORD WINAPI UiThread(LPVOID) {
    CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    WNDCLASSEXW wc = {sizeof(wc)};
    wc.style = CS_DROPSHADOW;
    wc.lpfnWndProc = WndProc;
    wc.hInstance = GetModuleHandleW(nullptr);
    wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    wc.lpszClassName = L"WH_SpotlightEverything";
    RegisterClassExW(&wc);

    HWND h = CreateWindowExW(WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_LAYERED, wc.lpszClassName, L"Spotlight",
                             WS_POPUP | WS_CLIPCHILDREN, 0, 0, 100, 100, nullptr, nullptr, wc.hInstance, nullptr);
    if (h) {
        SetLayeredWindowAttributes(h, 0, (BYTE)g_opacity, LWA_ALPHA);
        RegisterHotkeyNow();
    }
    SetEvent(g_ready);
    if (h) LoadStoreApps(true);

    MSG msg;
    while (h && GetMessageW(&msg, nullptr, 0, 0) > 0) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }
    // A worker may have posted an icon result immediately before WM_CLOSE.
    // Dispose of any such payloads left in the queue after the window exits.
    while (PeekMessageW(&msg, h, WM_APP_ICON, WM_APP_ICON, PM_REMOVE)) {
        IconResult* result = (IconResult*)msg.lParam;
        if (result) {
            if (result->icon) DestroyIcon(result->icon);
            if (result->big) DestroyIcon(result->big);
            delete result;
        }
    }
    while (PeekMessageW(&msg, h, WM_APP_INFO, WM_APP_INFO, PM_REMOVE)) {
        delete (InfoResult*)msg.lParam;
    }
    while (PeekMessageW(&msg, h, WM_APP_QUICK, WM_APP_QUICK, PM_REMOVE)) {
        QuickResult* result = (QuickResult*)msg.lParam;
        if (result && result->thumb) DeleteObject(result->thumb);
        delete result;
    }
    while (PeekMessageW(&msg, h, WM_APP_LIST, WM_APP_LIST, PM_REMOVE)) {
        delete (ListResult*)msg.lParam;
    }
    while (PeekMessageW(&msg, h, WM_APP_APPS, WM_APP_APPS, PM_REMOVE)) {
        delete (std::vector<Item>*)msg.lParam;
    }
    UnregisterClassW(wc.lpszClassName, wc.hInstance);
    CoUninitialize();
    return 0;
}

// ================================================================ Windhawk entry points
BOOL Wh_ModInit() {
    // explorer.exe can have several processes; only one of them hosts the launcher
    g_mutex = CreateMutexW(nullptr, TRUE, L"Local\\WH_Spotlight_Everything_Mutex");
    if (GetLastError() == ERROR_ALREADY_EXISTS) {
        CloseHandle(g_mutex);
        g_mutex = nullptr;
        return TRUE;
    }
    LoadSettings();
    g_ready = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    StartHookThread();
    g_thread = CreateThread(nullptr, 0, UiThread, nullptr, 0, nullptr);
    return TRUE;
}

void Wh_ModSettingsChanged() {
    if (g_hwnd) PostMessageW(g_hwnd, WM_APP_RELOAD, 0, 0);
}

void Wh_ModUninit() {
    InterlockedExchange(&g_shuttingDown, 1);
    if (g_ready) WaitForSingleObject(g_ready, 5000);
    if (g_hwnd) PostMessageW(g_hwnd, WM_CLOSE, 0, 0);
    if (g_thread) WaitForSingleObject(g_thread, INFINITE);
    StopHookThread();

    if (g_thread) {
        // Do not unload while any worker can still execute code from this module.
        for (HANDLE worker : g_queryThreads) {
            if (worker) {
                WaitForSingleObject(worker, INFINITE);
                CloseHandle(worker);
            }
        }
        g_queryThreads.clear();

        // Icon workers call into this mod; wait for them before unloading it.
        for (HANDLE worker : g_iconThreads) {
            if (worker) {
                WaitForSingleObject(worker, INFINITE);
                CloseHandle(worker);
            }
        }
        g_iconThreads.clear();

        for (HANDLE worker : g_infoThreads) {
            if (worker) {
                WaitForSingleObject(worker, INFINITE);
                CloseHandle(worker);
            }
        }
        g_infoThreads.clear();

        for (HANDLE worker : g_quickThreads) {
            if (worker) {
                WaitForSingleObject(worker, INFINITE);
                CloseHandle(worker);
            }
        }
        g_quickThreads.clear();

        if (g_appsThread) {
            WaitForSingleObject(g_appsThread, INFINITE);
            CloseHandle(g_appsThread);
            g_appsThread = nullptr;
        }
        CloseHandle(g_thread);
        g_thread = nullptr;
    }
    if (g_ready) {
        CloseHandle(g_ready);
        g_ready = nullptr;
    }
    if (g_mutex) {
        CloseHandle(g_mutex);
        g_mutex = nullptr;
    }
}