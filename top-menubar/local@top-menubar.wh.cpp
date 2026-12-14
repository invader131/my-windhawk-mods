// ==WindhawkMod==
// @id              top-menubar
// @name            Top Menu Bar
// @description     macOS-style menu bar with status items; per-app hooks detach native Win32 menu bars
// @version         0.41.0
// @author          Okan
// @include         *
// @exclude         windhawk.exe
// @compilerOptions -lshell32 -lgdi32 -luser32 -lversion -lole32 -lwlanapi -liphlpapi -lcomctl32 -lcomdlg32 -ladvapi32 -ldwmapi -lgdiplus -lbthprops -luxtheme -loleaut32 -lruntimeobject -lsetupapi
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Top Menu Bar
A macOS-style menu bar for Windows 11. It sits at the top of the screen and
reserves its space, so maximized windows start below it.

**Right-click the bar → "Menu bar settings…"** opens the settings window.
All changes are applied and saved immediately. The UI language follows the
Windows display language (German or English).

## Left side
- **Logo:** Windows logo, a circle or your own image (PNG, ICO, JPG). Custom
  images are always drawn in the bar's text color.
- **App name** of the active window.
- **App menus** like on macOS: *File · Edit · View · Go · Window · Help*.
  - Classic programs with a real menu bar show their own menus (items,
    shortcuts, check marks and disabled states included).
  - Modern apps get standard menus that send the usual keyboard shortcuts.
  - Desktop and File Explorer get Finder-like menus, including **Go** with
    quick access to Desktop, Documents, Downloads, This PC, Recycle Bin …
- **Move app menus to the top bar / hide native menu bars** (off by default, *Bar → Left*):
  a lightweight companion hook runs inside each targeted app process and intercepts its own
  `SetMenu`, `GetMenu` and window-creation calls. Process-scoped WinEvent notifications discover
  newly shown and destroyed windows without recurring desktop-wide scans. This prevents apps such as REAPER from
  immediately re-attaching their native menu bar. The Explorer process receives the detached
  menu and displays its real titles and commands in the top bar. It also works with custom-frame
  top-level windows. Nested menu levels are exposed in the top-bar popup. Menus are restored
  when the option is turned off, when the app is listed under *Exceptions* (exe names separated
  by `;`) or when the mod is unloaded. Windhawk process exclusions, unsupported apps, and
  protected/elevated processes may still prevent the hook from being loaded.

## Right side
Every item can be shown or hidden and reordered:
Clock, calendar week, Control Center, search, battery, volume, Wi-Fi,
Bluetooth, tray icons, keyboard layout, network speed, RAM, CPU, disk space
and uptime.

Each item opens its own menu on click (or on hover, if enabled):
- **Clock:** calendar with week numbers, notifications
- **Wi-Fi:** available networks, connect / disconnect
- **Volume:** slider, mute, switch output device
- **Bluetooth:** paired devices and their status
- **Battery, keyboard layout, system** (CPU, RAM, drives)
- **Tray:** all tray icons, drawn smoothly (see *Tray icon quality*); click, right-click and
  double-click are passed to the app
- **Control Center:** tiles for Wi-Fi, Bluetooth, media playback, lock,
  screenshot, project, touchpad switch, notifications, plus sound and battery

Scroll over the speaker to change the volume, middle-click to mute.

**Output device icon:** an icon for the default output device appears next to the speaker:
headphones / headset, speakers, a monitor (HDMI / DisplayPort), line out, digital out (S/PDIF),
a network / remote device or a phone handset. The same icons are used in the sound menus.

**Switch overlay:** when you switch the output device with Win+Alt+Space, a small overlay shows
the icon and name of the new device (plus one dot per device in the cycle list). It is only shown
when more than one device is selected for switching. Can be turned off in the settings.

**Media buttons:** *previous · pause/play · next* buttons stay next to the speaker
(the middle icon switches between pause and play depending on playback).

## Control Center
- **Wi-Fi / Bluetooth tiles:** like on macOS – click the round icon to switch the radio on/off,
  click the rest of the tile to open the network / device list.
- **Media tile:** shows the cover, title and artist of the current media session (Spotify, browser,
  media player …) and the play / pause state. Needs the Windows media session API (C++/WinRT headers);
  if they are not available the tile falls back to the plain "Media" look.

## Appearance
- **macOS menus:** in the macOS icon style the menus are flat panels like on a Mac: thin separators,
  small corner radius and a solid, rounded accent highlight with white text on hover. Control Center and the
  clock keep their card layout. The hover color is the Windows accent color (Highlight = Windows accent),
  your custom color, or macOS blue; "off" disables the hover highlight.
- **Theme:** light, dark, like Windows (switches automatically) or custom colors
- **Scaling:** 75–200 % for the bar and all menus
- **Font weight:** automatic, light, regular, medium, semibold or bold
- **Effects:** opacity from 0–100 %, blur, acrylic or adjustable blur
- **Icon style:** Windows 11 (Segoe icons) or macOS style (custom vector icons)
- **Menus:** translucent with tiles/cards, adjustable highlight color
  (Windows accent color, custom color or off) and intensity
- **Monitors:** all monitors, main monitor only or a specific monitor

## Behavior
- **Auto-hide when window is maximized** (off by default): while the active window is
  maximized, the bar on that monitor is hidden *and* its reserved space is released,
  so the window uses the full screen height. Push the pointer against the top edge of the
  screen (GNOME-style) to show the bar again. The **Edge push strength** setting decides how
  hard you have to push (0 = the bar appears the moment the pointer touches the edge). Works
  side by side with the "MacOS Style Dock" mod's push to show (the two share the mouse's raw
  input, so each needs its own push on its own edge). While
  shown it overlays the window without reserving space, then slides away once the pointer leaves it. The bar returns
  permanently as soon as no visible maximized window is left on that monitor
  (restored, minimized, closed or moved to another virtual desktop). The state is
  evaluated per monitor and re-checked every 250 ms, so it can never get stuck.

## Tray icon quality (0.41.0)
Apps give the tray icons that rarely match the size shown in the tray menu (a 32x32 icon in a
14x14 slot, for example). Windows shrinks those with a coarse filter, so they look jagged.
The tray menu now scales every icon itself with a high-quality filter (premultiplied alpha, so
transparent edges get no dark halos). Scaled icons are cached, so hovering stays cheap.
- **Setting:** *Status items → Tray icons → Icon quality (tray menu)*: Lanczos 3 (default, sharpest),
  Lanczos 2 (less ringing at small sizes), Mitchell (smooth), Area (box) or Off (Windows default).
- Adapted from the *Smooth Tray Icons* mod by frankinyu_SKETCH. That mod additionally smooths
  the icons of the real Windows taskbar, which this mod does not touch.

## Performance (0.40.4)
- Slow Wi-Fi, Bluetooth, network-rate and drive-inventory queries run in a demand-driven worker.
- Network rates are sampled once per second; full drive information is refreshed every 10 seconds
  and only while the System menu is needed.
- The default audio endpoint and volume interface are cached; media-session/metre checks run once per second.
- Popups refresh when their displayed state changes, with action-specific fallback intervals for lists
  that Windows does not notify about.
*/
// ==/WindhawkModReadme==

// Windhawk bindet windows.h bereits vorher ein – Zielversion auf Windows 10
// anheben, damit die verwendeten Windows-10-APIs deklariert werden.
#undef _WIN32_WINNT
#define _WIN32_WINNT 0x0A00
#ifndef NTDDI_VERSION
#define NTDDI_VERSION 0x0A000000
#endif
#undef _WIN32_IE
#define _WIN32_IE 0x0A00

#include <windows.h>
#include <tlhelp32.h>
#include <setupapi.h>
#include <iphlpapi.h>
#include <shellapi.h>
#include <commctrl.h>
#include <commdlg.h>
#include <wlanapi.h>
#include <mmdeviceapi.h>
#include <endpointvolume.h>
#include <audiopolicy.h>
#include <netlistmgr.h>
#include <wincodec.h>
#include <propsys.h>
#include <dwmapi.h>
#include <functional>
#include <cstddef>
#include <algorithm>
#include <cmath>
namespace Gdiplus { using std::min; using std::max; }  // NOLINT(misc-unused-using-decls) – von gdiplus.h benötigt (NOMINMAX)
#include <gdiplus.h>
#include <uxtheme.h>
#include <bluetoothapis.h>
#include <string>
#include <vector>
#include <cwchar>
#include <cstring>
#include <initializer_list>
#include <unordered_map>
#include <unordered_set>

// C++/WinRT: Medien-Sitzung (Cover/Titel) und Funkgeräte (WLAN/Bluetooth ein-/ausschalten).
// Fehlen die Header, kompiliert die Mod trotzdem – nur diese Funktionen entfallen.
#if __has_include(<winrt/Windows.Media.Control.h>) && __has_include(<winrt/Windows.Devices.Radios.h>) && __has_include(<winrt/Windows.Storage.Streams.h>)
#define TMB_WINRT 1
#include <winrt/base.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.Media.Control.h>
#include <winrt/Windows.Storage.Streams.h>
#include <winrt/Windows.Devices.Radios.h>
#endif

extern "C" IMAGE_DOS_HEADER __ImageBase;

// Debug: logs functions that block the bar thread for >= 30 ms (see Windhawk mod log).
// Set to 0 to disable.
#define TMB_PERF_LOG 1
#if TMB_PERF_LOG
struct PerfScope {
    const char* n;
    ULONGLONG t0 = GetTickCount64();
    explicit PerfScope(const char* name) : n(name) {}
    ~PerfScope() {
        ULONGLONG d = GetTickCount64() - t0;
        if (d >= 30) Wh_Log(L"[slow] %S: %llu ms", n, (unsigned long long)d);
    }
};
#define PERF() PerfScope _ps(__func__)
#else
#define PERF() ((void)0)
#endif

// ======================================================================
// Sprache: Deutsch bei deutscher Systemsprache, sonst Englisch
// ======================================================================
bool g_de = true;

struct TrEntry { const wchar_t* de; const wchar_t* en; };
static const TrEntry kTr[] = {
    // Module / Statusanzeigen
    {L"Uptime", L"Uptime"}, {L"Speicherplatz", L"Disk space"}, {L"Netzwerk-Speed", L"Network speed"},
    {L"Tastaturlayout", L"Keyboard layout"}, {L"Tray-Symbole", L"Tray icons"}, {L"WLAN", L"Wi-Fi"},
    {L"Lautstärke", L"Volume"}, {L"Akku", L"Battery"}, {L"Suche", L"Search"},
    {L"Kontrollzentrum", L"Control Center"}, {L"Kalenderwoche", L"Calendar week"}, {L"Uhr", L"Clock"},
    {L"Windows-Logo", L"Windows logo"}, {L"Name der aktiven App", L"Name of the active app"},
    {L"Uhr anzeigen", L"Show clock"}, {L"WLAN / Netzwerk", L"Wi-Fi / network"}, {L"Akku-Prozent", L"Battery percentage"},
    {L"Akku-Restzeit", L"Battery time remaining"}, {L"Netzwerk-Geschwindigkeit", L"Network speed"},
    {L"CPU-Auslastung", L"CPU usage"}, {L"RAM-Auslastung", L"RAM usage"}, {L"Freier Speicherplatz", L"Free disk space"},
    {L"Tray-Symbole (Menü)", L"Tray icons (menu)"}, {L"Eigene Menüs beim Klicken", L"Custom menus on click"},
    {L"Menüs schon beim Überfahren öffnen", L"Open menus on hover"}, {L"Suche (Lupe)", L"Search (magnifier)"},
    {L"App-Menüs (Datei, Bearbeiten …)", L"App menus (File, Edit …)"}, {L"Datumsformat", L"Date format"},
    {L"Zeitformat", L"Time format"}, {L"Laufwerk", L"Drive"}, {L"Bilddatei", L"Image file"},
    {L"KW", L"W"},
    {L"Medien-Tasten (bei Wiedergabe)", L"Media buttons (while playing)"},
    {L"Symbol für Ausgabegerät", L"Output device icon"},
    {L"Tastenkürzel Win+Alt+Leertaste", L"Hotkey Win+Alt+Space"},
    {L"Anzeige beim Umschalten", L"Overlay when switching"},
    {L"App-Menüs in obere Leiste verschieben", L"Move app menus to the top bar (hide native menu bars)"},
    {L"Ausnahmen (z. B. app.exe; foo.exe)", L"Exceptions (e.g. app.exe; foo.exe)"},
    {L"Tastenkürzel Shift+T+P (Touchpad)", L"Hotkey Shift+T+P (touchpad)"},
    {L"Touchpad ein", L"Touchpad on"}, {L"Touchpad aus", L"Touchpad off"},
    {L"Umschalten mit Win+Alt+Leertaste", L"Cycle with Win+Alt+Space"},
    // Einstellungsfenster
    {L"Menüleiste", L"Menu Bar"}, {L"Menüleiste – Einstellungen", L"Menu Bar – Settings"},
    {L"Allgemein", L"General"}, {L"Darstellung", L"Appearance"}, {L"Leiste", L"Bar"},
    {L"Statusanzeigen", L"Status items"}, {L"Menüs", L"Menus"}, {L"Info", L"About"},
    {L"Verhalten", L"Behavior"}, {L"Leiste anzeigen auf", L"Show bar on"}, {L"Zurücksetzen", L"Reset"},
    {L"Automatisch ausblenden bei maximierten Fenstern", L"Auto-hide when window is maximized"},
    {L"Alle Einstellungen auf Standard zurücksetzen", L"Reset all settings to default"},
    {L"Alle Einstellungen auf Standard zurücksetzen?", L"Reset all settings to default?"},
    {L"Schwarz bei maximierten Fenstern", L"Black when a window is maximized"},
    {L"Anstoßstärke am Rand (0 = sofort)", L"Edge push strength (0 = instant)"}, {L"Sofort", L"Instant"},
    {L"Farben", L"Colors"}, {L"Design", L"Theme"}, {L"Schriftfarbe der Leiste", L"Bar text color"},
    {L"Hintergrundfarbe", L"Background color"}, {L"Textfarbe", L"Text color"}, {L"Höhe", L"Height"},
    {L"Deckkraft", L"Opacity"}, {L"Skalierung (Leiste und Menüs)", L"Scaling (bar and menus)"}, {L"Schriftstärke", L"Font weight"},
    {L"Dünn", L"Light"}, {L"Normal", L"Regular"}, {L"Mittel", L"Medium"}, {L"Halbfett", L"Semibold"}, {L"Fett", L"Bold"}, {L"Effekt", L"Effect"},
    {L"Blur-Stärke (nur Blur einstellbar)", L"Blur strength (adjustable blur only)"},
    {L"Links", L"Left"}, {L"Logo anzeigen", L"Show logo"}, {L"Logo", L"Logo"},
    {L"Eigenes Logo (Bilddatei)", L"Custom logo (image file)"}, {L"Rechts", L"Right"}, {L"Symbol-Stil", L"Icon style"},
    {L"Abstand zwischen den Symbolen", L"Spacing between icons"},
    {L"Reihenfolge der Symbole (links → rechts)", L"Icon order (left → right)"}, {L"Anzeigen", L"Show"},
    {L"Kalenderwoche anzeigen", L"Show calendar week"},
    {L"Beispiele:  dd.MM.yyyy  ·  ddd d. MMM  ·  dddd, d. MMMM\nHH:mm  ·  HH:mm:ss  ·  h:mm tt   (Datum leer = nur Uhrzeit)",
     L"Examples:  MM/dd/yyyy  ·  ddd d MMM  ·  dddd, MMMM d\nHH:mm  ·  HH:mm:ss  ·  h:mm tt   (empty date = time only)"},
    {L"Aussehen", L"Look"}, {L"Kacheln", L"Tiles"}, {L"Hervorhebung", L"Highlight"}, {L"Farbe", L"Color"},
    {L"Eigene Farbe", L"Custom color"}, {L"Intensität", L"Intensity"},
    {L"macOS-artige Menüleiste für Windows 11\nAlle Änderungen werden sofort übernommen und gespeichert.",
     L"macOS-style menu bar for Windows 11\nAll changes are applied and saved immediately."},
    {L"Rechtsklick auf die Leiste öffnet dieses Fenster.\nMausrad über dem Lautsprecher ändert die Lautstärke, Mittelklick schaltet stumm.",
     L"Right-click the bar to open this window.\nScroll over the speaker to change the volume, middle-click to mute."},
    {L"Allen Monitoren", L"All monitors"}, {L"Hauptmonitor", L"Main monitor"},
    {L"Monitor %d  (%d × %d)%s", L"Display %d  (%d × %d)%s"}, {L" – Haupt", L" – main"},
    {L"Eigene Farben", L"Custom colors"}, {L"Hell", L"Light"}, {L"Dunkel", L"Dark"}, {L"Wie Windows", L"Like Windows"},
    {L"Automatisch", L"Automatic"}, {L"Weiß", L"White"}, {L"Schwarz", L"Black"}, {L"Kein Effekt", L"No effect"},
    {L"Unschärfe (Blur)", L"Blur"}, {L"Acryl", L"Acrylic"}, {L"Blur einstellbar", L"Adjustable blur"},
    {L"Kreis", L"Circle"}, {L"Eigenes Bild", L"Custom image"}, {L"macOS-Stil", L"macOS style"},
    {L"Windows-Akzentfarbe", L"Windows accent color"}, {L"Aus", L"Off"}, {L"Ein", L"On"},
    {L"▲  Nach oben", L"▲  Move up"}, {L"▼  Nach unten", L"▼  Move down"}, {L"Standard", L"Default"},
    // Menüs
    {L"Klick: öffnen  ·  Rechtsklick: Menü", L"Click: open  ·  Right-click: menu"},
    {L"Über diesen PC", L"About this PC"}, {L"Systemeinstellungen…", L"System settings…"},
    {L"Menüleiste einstellen…", L"Menu bar settings…"}, {L"Task-Manager", L"Task Manager"},
    {L"Energie sparen", L"Sleep"}, {L"Neu starten…", L"Restart…"}, {L"Neu starten", L"Restart"},
    {L"Möchtest du den Computer jetzt neu starten?", L"Do you want to restart the computer now?"},
    {L"Herunterfahren…", L"Shut down…"}, {L"Herunterfahren", L"Shut down"},
    {L"Möchtest du den Computer jetzt herunterfahren?", L"Do you want to shut down the computer now?"},
    {L"Bildschirm sperren", L"Lock screen"}, {L"Abmelden…", L"Sign out…"}, {L"Abmelden", L"Sign out"},
    {L"Möchtest du dich jetzt abmelden?", L"Do you want to sign out now?"},
    {L"Datei-Explorer öffnen", L"Open File Explorer"}, {L"Alle Fenster anzeigen", L"Show all windows"},
    {L"Minimieren", L"Minimize"}, {L"Wiederherstellen", L"Restore"}, {L"Maximieren", L"Maximize"},
    {L"Immer im Vordergrund", L"Always on top"}, {L"Dateispeicherort öffnen", L"Open file location"},
    {L"Fenster schließen", L"Close window"}, {L"Sofort beenden…", L"Force quit…"}, {L"Sofort beenden", L"Force quit"},
    {L"%s sofort beenden?\nNicht gespeicherte Daten gehen verloren.", L"Force quit %s?\nUnsaved data will be lost."},
    {L"Benachrichtigungen", L"Notifications"}, {L"Datum und Uhrzeit…", L"Date & time…"},
    {L"Kein Akku gefunden", L"No battery found"}, {L"Voll geladen", L"Fully charged"}, {L"Wird geladen", L"Charging"},
    {L"Akkubetrieb", L"On battery"}, {L"Restlaufzeit", L"Time remaining"}, {L"Energiequelle", L"Power source"},
    {L"Netzteil", L"Power adapter"}, {L"Energiesparmodus", L"Energy saver"}, {L"Energiesparmodus…", L"Energy saver…"},
    {L"Netzbetrieb und Energiesparen…", L"Power & sleep…"}, {L"Ton", L"Sound"}, {L"Kein Ausgabegerät", L"No output device"},
    {L"Stumm", L"Mute"}, {L"Ausgabegerät", L"Output device"}, {L"Lautstärkemixer…", L"Volume mixer…"},
    {L"Soundeinstellungen…", L"Sound settings…"}, {L"Verbunden", L"Connected"}, {L"Trennen", L"Disconnect"},
    {L"Nicht verbunden", L"Not connected"}, {L"Andere Netzwerke", L"Other networks"}, {L"Netzwerk", L"Network"},
    {L"Status", L"Status"}, {L"Verbunden (LAN)", L"Connected (LAN)"}, {L"Weitere Netzwerke…", L"More networks…"},
    {L"Netzwerkeinstellungen…", L"Network settings…"}, {L"Eingabequelle", L"Input source"},
    {L"Nächste Eingabequelle", L"Next input source"}, {L"Spracheinstellungen…", L"Language settings…"},
    {L"Arbeitsspeicher", L"Memory"}, {L" von ", L" of "}, {L"Laufzeit", L"Uptime"}, {L"Laufwerke", L"Drives"},
    {L" frei von ", L" free of "}, {L"Ressourcenmonitor", L"Resource Monitor"},
    {L"Tray konnte nicht gelesen werden", L"Could not read the tray"}, {L"Keine Symbole vorhanden", L"No icons"},
    {L"Taskleisten-Einstellungen…", L"Taskbar settings…"}, {L" verbunden", L" connected"}, {L"Medien", L"Media"},
    {L"Wiedergabe steuern", L"Playback"}, {L"Sperren", L"Lock"}, {L"Mitteilungen", L"Notifications"},
    {L"Akku (lädt)", L"Battery (charging)"}, {L"Getrennt", L"Disconnected"}, {L"Einstellungen", L"Settings"},
    {L"Windows-Schnelleinstellungen", L"Windows Quick Settings"}, {L"Unbekanntes Gerät", L"Unknown device"},
    {L"Bluetooth ist aus oder nicht vorhanden", L"Bluetooth is off or unavailable"},
    {L"Keine gekoppelten Geräte", L"No paired devices"}, {L"Gekoppelt", L"Paired"},
    {L"Gerät hinzufügen…", L"Add device…"}, {L"Bluetooth-Einstellungen…", L"Bluetooth settings…"},
    {L"Audiogerät", L"Audio device"},
    {L"Symbolqualität (Tray-Menü)", L"Icon quality (tray menu)"},
    {L"Lanczos 3 (am schärfsten)", L"Lanczos 3 (sharpest)"},
    {L"Lanczos 2 (scharf, weniger Überschwingen)", L"Lanczos 2 (sharp, less ringing)"},
    {L"Mitchell (weich)", L"Mitchell (smooth)"},
    {L"Fläche (Box)", L"Area (box)"},
    {L"Aus (Windows-Standard)", L"Off (Windows default)"},
    // App-Menüs
    {L"Datei", L"File"}, {L"Bearbeiten", L"Edit"}, {L"Ansicht", L"View"}, {L"Gehe zu", L"Go"},
    {L"Fenster", L"Window"}, {L"Hilfe", L"Help"}, {L"Zurück", L"Back"}, {L"Vorwärts", L"Forward"},
    {L"Übergeordneter Ordner", L"Enclosing folder"}, {L"Startseite", L"Home"}, {L"Dokumente", L"Documents"},
    {L"Bilder", L"Pictures"}, {L"Musik", L"Music"}, {L"Dieser PC", L"This PC"}, {L"Papierkorb", L"Recycle Bin"},
    {L"Gehe zu Ordner…", L"Go to folder…"}, {L"Neues Fenster", L"New window"}, {L"Neuer Ordner", L"New folder"},
    {L"Öffnen", L"Open"}, {L"Eigenschaften", L"Properties"}, {L"Papierkorb leeren…", L"Empty Recycle Bin…"},
    {L"Rückgängig", L"Undo"}, {L"Wiederholen", L"Redo"}, {L"Ausschneiden", L"Cut"}, {L"Kopieren", L"Copy"},
    {L"Einfügen", L"Paste"}, {L"Alles auswählen", L"Select all"}, {L"Umbenennen", L"Rename"}, {L"Löschen", L"Delete"},
    {L"Suchen…", L"Find…"}, {L"Große Symbole", L"Large icons"}, {L"Mittelgroße Symbole", L"Medium icons"},
    {L"Kleine Symbole", L"Small icons"}, {L"Liste", L"List"}, {L"Vorschaufenster", L"Preview pane"},
    {L"Detailbereich", L"Details pane"}, {L"Aktualisieren", L"Refresh"}, {L"Explorer-Fenster", L"Explorer windows"},
    {L"Desktop anzeigen", L"Show desktop"}, {L"Windows-Hilfe", L"Windows help"}, {L"(leer)", L"(empty)"},
    {L"Neu", L"New"}, {L"Öffnen…", L"Open…"}, {L"Schließen", L"Close"}, {L"Speichern", L"Save"},
    {L"Speichern unter…", L"Save as…"}, {L"Drucken…", L"Print…"}, {L"Beenden", L"Quit"}, {L"Ersetzen…", L"Replace…"},
    {L"Vergrößern", L"Zoom in"}, {L"Verkleinern", L"Zoom out"}, {L"Originalgröße", L"Actual size"},
    {L"Vollbild", L"Full screen"}, {L"Links andocken", L"Snap left"}, {L"Rechts andocken", L"Snap right"},
    {L"Online-Hilfe suchen", L"Search online help"}, {L"Tastenkombinationen", L"Keyboard shortcuts"},
    {L"Über Windows", L"About Windows"}, {L"Windows-Einstellungen", L"Windows settings"},
    {L" Hilfe", L" help"}, {L" Tastenkombinationen", L" keyboard shortcuts"},
    // Zeitangaben
    {L"%d Tage, %d Std.", L"%d days, %d h"}, {L"%d Std., %d Min.", L"%d h, %d min"}, {L"%d:%02d Std.", L"%d:%02d h"},
};

const wchar_t* T(const wchar_t* de) {
    if (g_de || !de) return de;
    static std::unordered_map<std::wstring, const wchar_t*> map;
    if (map.empty())
        for (auto& t : kTr) map[t.de] = t.en;
    auto it = map.find(de);
    return it != map.end() ? it->second : de;
}

std::wstring T(const std::wstring& de) {
    if (g_de || de.empty()) return de;
    const wchar_t* r = T(de.c_str());
    if (r != de.c_str()) return r;
    // Tastenkürzel übersetzen (Strg+Umschalt+S → Ctrl+Shift+S …)
    std::wstring s = de;
    static const TrEntry keys[] = {{L"Strg", L"Ctrl"}, {L"Umschalt", L"Shift"}, {L"Leertaste", L"Space"},
                                   {L"Eingabe", L"Enter"}, {L"Entf", L"Del"}};
    for (auto& k : keys) {
        size_t pos = 0, n = wcslen(k.de);
        while ((pos = s.find(k.de, pos)) != std::wstring::npos) {
            s.replace(pos, n, k.en);
            pos += wcslen(k.en);
        }
    }
    return s;
}


#define WM_APPBAR_CB   (WM_APP + 1)
#define TIMER_TICK     1
#define TIMER_TRAY     2
#define TIMER_HOVER    3
#define TIMER_HOVERCLOSE 4
#define TIMER_SYNC     5
#define TIMER_KEYS     6
#define TIMER_AUTOHIDE 7  // einmaliger Kurz-Timer für das Auto-Ausblenden
#define TIMER_GAP      9  // kurz nach dem Ausblenden: maximierte Fenster nach oben ziehen
#define TIMER_VEIL     10 // Schleier: Leiste bleibt schwarz sichtbar, bis das Fenster den Platz eingenommen hat
#define TIMER_EDGE     11 // Fallback: Zeiger-Polling am Rand, wenn Raw Input blockiert ist (Admin-Fenster / UIPI)
#define TIMER_OSD      12 // Umschalt-Anzeige: Anzeigedauer
#define TIMER_OSDFADE  13 // Umschalt-Anzeige: Ausblenden
#define TIMER_PEEK     8  // läuft nur, solange eine ausgeblendete Leiste per Maus eingeblendet ist
#define TIMER_SLIDE    14 // Auto-hide: Leiste ein-/ausfahren

static const wchar_t* kClassName = L"WhTopMenuBar";
static const wchar_t* kSettingsClass = L"WhTopMenuBarSettings";
static const wchar_t* kCtrlClass = L"WhTopMenuBarCtrl";
static const wchar_t* kTrigClass = L"WhTopMenuBarEdge";

// App-process menu hooks send HWND/HMENU pairs to the Explorer-side control window.
#define WM_TMB_NATIVE_MENU (WM_APP + 0x53A)
#define WM_TMB_STATUS (WM_APP + 0x53C)  // Status-Poller -> UI: langsame Quellen haben sich geaendert
#define WM_TMB_RENDER (WM_APP + 0x53D)  // gebuendelte Neuzeichnen-Anforderung (siehe RequestRender)
struct SharedNativeMenuState { volatile LONG enabled; };
static HANDLE g_sharedNativeMenuMap = nullptr;
static SharedNativeMenuState* g_sharedNativeMenuState = nullptr;
static bool g_processMenuOnly = false;
void UpdateSharedNativeMenuFlag();
static const wchar_t* kOsdClass = L"WhTopMenuBarOsd";

static const GUID kCLSID_MMDeviceEnumerator =
    {0xBCDE0395, 0xE52F, 0x467C, {0x8E, 0x3D, 0xC4, 0x57, 0x92, 0x91, 0x69, 0x2E}};
static const GUID kIID_IMMDeviceEnumerator =
    {0xA95664D2, 0x9614, 0x4F35, {0xA7, 0x46, 0xDE, 0x8D, 0xB6, 0x36, 0x17, 0xE6}};
static const GUID kIID_IAudioEndpointVolume =
    {0x5CDF2C82, 0x841E, 0x4546, {0x97, 0x22, 0x0C, 0xF7, 0x40, 0x78, 0x22, 0x9A}};
static const GUID kIID_IAudioSessionManager2 =
    {0x77AA99A0, 0x1BD6, 0x484F, {0x8B, 0xC7, 0x2C, 0x65, 0x4C, 0x9A, 0x9B, 0x6F}};
static const GUID kIID_IAudioSessionControl2 =
    {0xBFB7FF88, 0x7239, 0x4FC9, {0x8F, 0xA2, 0x07, 0xC9, 0x50, 0xBE, 0x9C, 0x6D}};
static const GUID kIID_IAudioMeterInformation =
    {0xC02216F6, 0x8C67, 0x4B5B, {0x9D, 0x00, 0xD0, 0x08, 0xE7, 0x3E, 0x00, 0x64}};
static const GUID kCLSID_NetworkListManager =
    {0xDCB00C01, 0x570F, 0x4A9B, {0x8D, 0x69, 0x19, 0x9F, 0xDB, 0xA5, 0x72, 0x3B}};
static const GUID kIID_INetworkListManager =
    {0xDCB00000, 0x570F, 0x4A9B, {0x8D, 0x69, 0x19, 0x9F, 0xDB, 0xA5, 0x72, 0x3B}};

static const GUID kCLSID_WICImagingFactory =
    {0xcacaf262, 0x9370, 0x4615, {0xa1, 0x3b, 0x9f, 0x55, 0x39, 0xda, 0x4c, 0x0a}};
static const GUID kIID_IWICImagingFactory =
    {0xec5ec8a9, 0xc395, 0x4314, {0x9c, 0x77, 0x54, 0xd7, 0xa9, 0x35, 0xff, 0x70}};
static const GUID kFmt32bppPBGRA =
    {0x6fddc324, 0x4e03, 0x4bfe, {0xb1, 0x85, 0x3d, 0x77, 0x76, 0x8d, 0xc9, 0x10}};

enum Action { ACT_NONE, ACT_LOGO, ACT_APP, ACT_CLOCK, ACT_BATTERY, ACT_VOLUME, ACT_WIFI, ACT_TRAY, ACT_KBD, ACT_SYSTEM,
              ACT_SEARCH, ACT_CONTROL, ACT_BLUETOOTH, ACT_APPMENU,
              ACT_MEDIA_PREV, ACT_MEDIA_PLAY, ACT_MEDIA_NEXT, ACT_OUTPUT };

// Module der rechten Seite (Reihenfolge einstellbar)
enum ModId { M_UPTIME, M_DISK, M_CPU, M_RAM, M_NET, M_KBD, M_TRAY, M_BT, M_WIFI, M_VOLUME, M_BATTERY,
             M_SEARCH, M_CONTROL, M_WEEK, M_CLOCK, M_COUNT };
static const wchar_t* kModNames[M_COUNT] = {L"Uptime", L"Speicherplatz", L"CPU", L"RAM", L"Netzwerk-Speed",
    L"Tastaturlayout", L"Tray-Symbole", L"Bluetooth", L"WLAN", L"Lautstärke", L"Akku", L"Suche",
    L"Kontrollzentrum", L"Kalenderwoche", L"Uhr"};
std::vector<int> g_order;  // links → rechts
enum Effect { FX_NONE = 0, FX_BLUR = 1, FX_ACRYLIC = 2, FX_CUSTOM = 3 };
enum Theme { THEME_CUSTOM = 0, THEME_LIGHT = 1, THEME_DARK = 2, THEME_SYSTEM = 3 };
// Filter for scaling tray icons in the tray menu (TF_OFF = plain Windows scaling)
enum TrayFilter { TF_LANCZOS3 = 0, TF_LANCZOS2 = 1, TF_MITCHELL = 2, TF_AREA = 3, TF_OFF = 4 };

// ======================================================================
// Einstellungen
// ======================================================================
struct Settings {
    int height;
    COLORREF bg, fg;              // wirksame Farben (aus dem Design)
    COLORREF customBg, customFg;  // eigene Farben
    int theme;
    int barText;  // 0 = automatisch, 1 = weiß, 2 = schwarz
    int highlightMode;  // 0 = Windows-Akzentfarbe, 1 = eigene Farbe, 2 = aus
    COLORREF highlightColor;
    int highlightOpacity;  // 0..100 %
    int cardOpacity;       // Deckkraft der Kacheln/Karten in den Menüs, 0..100 %
    int opacity;   // 10..100 %
    int effect;    // Effect
    int blurStrength;  // 0..40 (nur FX_CUSTOM)
    int menuOpacity;   // 0..100 %
    int menuEffect;    // FX_NONE / FX_BLUR / FX_ACRYLIC
    bool trayButton;
    bool customMenus;
    bool search, controlCenter, bluetooth, appMenus;
    int iconGap;          // Abstand zwischen den Symbolen (DIP)
    int scale;            // Skalierung von Leiste und Menüs in %
    int fontWeight;       // 0 = automatisch, 1 = dünn … 5 = fett
    int trayFilter;       // TrayFilter: Skalierungsfilter der Tray-Symbole im Tray-Menü
    std::wstring order;   // Reihenfolge der Module, z. B. "0,1,2,..."
    bool menuOnHover;
    bool hideNativeMenus;    // native Menüleisten der Apps entfernen, Menüs nur in der oberen Leiste
    bool autoHideMaximized;  // Leiste ausblenden, solange das aktive Fenster maximiert ist
    bool blackOnMax;         // Leiste schwarz, solange auf ihrem Monitor ein Fenster maximiert ist
    int edgePush;            // 0 = sofort beim Berühren des Rands, sonst nötiger "Druck" (Maus-Counts), 0..600
    bool showLogo, showAppName, showClock, showWeek;
    std::wstring dateFormat, timeFormat;
    bool wifi, volume, battery, batteryPercent, batteryTime;
    bool mediaButtons, outputIcon;  // Medien-Tasten bei Wiedergabe / Kopfhörer-Symbol
    bool outputHotkey;              // Win+Alt+Leertaste schaltet das Ausgabegerät um
    bool touchpadHotkey;            // Shift+T+P schaltet das Touchpad um
    bool outputOsd;                 // Anzeige (Symbol + Name) beim Umschalten
    bool keyboard, netSpeed, cpu, ram, disk, uptime;
    std::wstring diskDrive;
    std::wstring hideExclude;  // Ausnahmen für hideNativeMenus: exe-Namen, mit ; getrennt
    std::wstring logoPath;
    int style;     // 0 = Windows 11, 1 = macOS-Stil
    int logoMode;  // 0 = Windows-Logo, 1 = Kreis, 2 = eigenes Bild
    std::wstring monitor;  // "all", "primary" oder Gerätename (\\.\DISPLAY2)
} g_s;

void SetDefaults(Settings& s);

// System-DPI × eigene Skalierung (für Leiste und Menüs)
UINT ScaledDpi(HWND h) {
    return (UINT)MulDiv((int)GetDpiForWindow(h), g_s.scale, 100);
}

void SetDefaults(Settings& s) {
    s.height = 32;
    s.bg = s.customBg = RGB(243, 243, 243);
    s.fg = s.customFg = RGB(255, 255, 255);
    s.theme = THEME_DARK;
    s.barText = 1;
    s.highlightMode = 1;
    s.highlightColor = RGB(0, 0, 0);
    s.highlightOpacity = 5;
    s.cardOpacity = 15;
    s.opacity = 0;
    s.effect = FX_NONE;
    s.blurStrength = 12;
    s.menuOpacity = 21;
    s.menuEffect = FX_ACRYLIC;
    s.trayButton = true;
    s.customMenus = true;
    s.search = true;
    s.controlCenter = true;
    s.bluetooth = true;
    s.appMenus = true;
    s.iconGap = 22;
    s.scale = 88;
    s.fontWeight = 4;
    s.trayFilter = TF_LANCZOS3;
    s.order = L"0,1,2,3,4,5,6,7,8,9,10,11,12,13,14";
    s.menuOnHover = false;
    s.hideNativeMenus = false;
    s.hideExclude = L"";
    s.autoHideMaximized = false;
    s.blackOnMax = true;
    s.edgePush = 150;
    s.showLogo = s.showAppName = s.showClock = true;
    s.showWeek = false;
    s.dateFormat = g_de ? L"ddd d. MMM" : L"ddd d MMM";
    s.timeFormat = L"HH:mm";
    s.wifi = s.volume = s.battery = s.batteryPercent = true;
    s.mediaButtons = s.outputIcon = true;
    s.outputHotkey = true;
    s.touchpadHotkey = true;
    s.outputOsd = true;
    s.batteryTime = s.keyboard = s.netSpeed = s.cpu = s.ram = s.disk = s.uptime = false;
    s.diskDrive = L"C:";
    s.monitor = L"all";
    s.style = 1;
    // 1 = circle. A custom logo image (mode 2) can be picked in the bar's settings.
    s.logoMode = 1;
    s.logoPath = L"";
}

struct CheckDef { int id; const wchar_t* key; const wchar_t* label; bool Settings::*field; };
static const CheckDef kChecks[] = {
    {201, L"showLogo",       L"Windows-Logo",              &Settings::showLogo},
    {202, L"showAppName",    L"Name der aktiven App",      &Settings::showAppName},
    {203, L"showClock",      L"Uhr anzeigen",              &Settings::showClock},
    {204, L"showWeek",       L"Kalenderwoche",             &Settings::showWeek},
    {210, L"wifi",           L"WLAN / Netzwerk",           &Settings::wifi},
    {211, L"volume",         L"Lautstärke",                &Settings::volume},
    {212, L"battery",        L"Akku",                      &Settings::battery},
    {213, L"batteryPercent", L"Akku-Prozent",              &Settings::batteryPercent},
    {214, L"batteryTime",    L"Akku-Restzeit",             &Settings::batteryTime},
    {215, L"keyboard",       L"Tastaturlayout",            &Settings::keyboard},
    {216, L"netSpeed",       L"Netzwerk-Geschwindigkeit",  &Settings::netSpeed},
    {217, L"cpu",            L"CPU-Auslastung",            &Settings::cpu},
    {218, L"ram",            L"RAM-Auslastung",            &Settings::ram},
    {219, L"disk",           L"Freier Speicherplatz",      &Settings::disk},
    {220, L"uptime",         L"Uptime",                    &Settings::uptime},
    {221, L"trayButton",     L"Tray-Symbole (Menü)",       &Settings::trayButton},
    {222, L"customMenus",    L"Eigene Menüs beim Klicken", &Settings::customMenus},
    {223, L"menuOnHover",    L"Menüs schon beim Überfahren öffnen", &Settings::menuOnHover},
    {224, L"search",         L"Suche (Lupe)",              &Settings::search},
    {225, L"controlCenter",  L"Kontrollzentrum",           &Settings::controlCenter},
    {226, L"bluetooth",      L"Bluetooth",                 &Settings::bluetooth},
    {227, L"appMenus",       L"App-Menüs (Datei, Bearbeiten …)", &Settings::appMenus},
    {228, L"autoHideMaximized", L"Automatisch ausblenden bei maximierten Fenstern", &Settings::autoHideMaximized},
    {229, L"blackOnMax",     L"Schwarz bei maximierten Fenstern", &Settings::blackOnMax},
    {230, L"mediaButtons",   L"Medien-Tasten (bei Wiedergabe)", &Settings::mediaButtons},
    {231, L"outputIcon",     L"Symbol für Ausgabegerät", &Settings::outputIcon},
    {232, L"outputHotkey",   L"Tastenkürzel Win+Alt+Leertaste", &Settings::outputHotkey},
    {233, L"outputOsd",      L"Anzeige beim Umschalten",   &Settings::outputOsd},
    {234, L"touchpadHotkey", L"Tastenkürzel Shift+T+P (Touchpad)", &Settings::touchpadHotkey},
    {235, L"hideNativeMenus", L"App-Menüs in obere Leiste verschieben", &Settings::hideNativeMenus},
};

struct StrDef { int id; const wchar_t* key; const wchar_t* label; std::wstring Settings::*field; };
static const StrDef kStrs[] = {
    {301, L"dateFormat", L"Datumsformat", &Settings::dateFormat},
    {302, L"timeFormat", L"Zeitformat",   &Settings::timeFormat},
    {303, L"diskDrive",  L"Laufwerk",     &Settings::diskDrive},
    {304, L"logoPath",   L"Bilddatei",    &Settings::logoPath},
    {305, L"hideExclude", L"Ausnahmen (z. B. app.exe; foo.exe)", &Settings::hideExclude},
};

const CheckDef* FindCheck(int id) {
    for (auto& c : kChecks) if (c.id == id) return &c;
    return nullptr;
}
const StrDef* FindStr(int id) {
    for (auto& s : kStrs) if (s.id == id) return &s;
    return nullptr;
}

bool WindowsUsesLightTheme() {
    DWORD v = 0, sz = sizeof(v);
    if (RegGetValueW(HKEY_CURRENT_USER,
                     L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize",
                     L"SystemUsesLightTheme", RRF_RT_REG_DWORD, nullptr, &v, &sz) != ERROR_SUCCESS)
        return false;
    return v != 0;
}

// Wirksame Farben aus dem gewählten Design bestimmen
void ResolveTheme() {
    int t = g_s.theme;
    if (t == THEME_SYSTEM) t = WindowsUsesLightTheme() ? THEME_LIGHT : THEME_DARK;
    if (t == THEME_LIGHT) {
        g_s.bg = RGB(243, 243, 243);
        g_s.fg = RGB(28, 28, 30);
    } else if (t == THEME_DARK) {
        g_s.bg = RGB(30, 30, 30);
        g_s.fg = RGB(255, 255, 255);
    } else {
        g_s.bg = g_s.customBg;
        g_s.fg = g_s.customFg;
    }
    // Schriftfarbe der Leiste fest vorgeben
    if (g_s.barText == 1) g_s.fg = RGB(255, 255, 255);
    else if (g_s.barText == 2) g_s.fg = RGB(0, 0, 0);
}

// Akzentfarbe von Windows (Einstellungen → Personalisierung → Farben)
COLORREF WindowsAccent() {
    DWORD v = 0, sz = sizeof(v);
    if (RegGetValueW(HKEY_CURRENT_USER, L"Software\\Microsoft\\Windows\\DWM", L"AccentColor",
                     RRF_RT_REG_DWORD, nullptr, &v, &sz) == ERROR_SUCCESS)
        return RGB(v & 255, (v >> 8) & 255, (v >> 16) & 255);  // gespeichert als 0xAABBGGRR
    DWORD col = 0;
    BOOL opaque = FALSE;
    if (SUCCEEDED(DwmGetColorizationColor(&col, &opaque)))
        return RGB((col >> 16) & 255, (col >> 8) & 255, col & 255);
    return RGB(0, 103, 192);
}

COLORREF HighlightColor() {
    return g_s.highlightMode == 1 ? g_s.highlightColor : WindowsAccent();
}

bool HighlightOn() { return g_s.highlightMode != 2; }

// gut lesbare Textfarbe auf einer Hintergrundfarbe
COLORREF TextOn(COLORREF bg) {
    int lum = (GetRValue(bg) * 299 + GetGValue(bg) * 587 + GetBValue(bg) * 114) / 1000;
    return lum > 160 ? RGB(0, 0, 0) : RGB(255, 255, 255);
}

void Normalize() {
    if (g_s.height < 16) g_s.height = 16;
    if (g_s.height > 100) g_s.height = 100;
    if (g_s.opacity < 0) g_s.opacity = 0;
    if (g_s.opacity > 100) g_s.opacity = 100;
    if (g_s.effect < 0 || g_s.effect > 3) g_s.effect = FX_NONE;
    if (g_s.blurStrength < 0) g_s.blurStrength = 0;
    if (g_s.blurStrength > 40) g_s.blurStrength = 40;
    if (g_s.menuOpacity < 0) g_s.menuOpacity = 0;
    if (g_s.menuOpacity > 100) g_s.menuOpacity = 100;
    if (g_s.menuEffect < 0 || g_s.menuEffect > 2) g_s.menuEffect = FX_ACRYLIC;
    if (g_s.theme < 0 || g_s.theme > 3) g_s.theme = THEME_SYSTEM;
    if (g_s.style < 0) g_s.style = 0;
    if (g_s.style > 1) g_s.style = 1;  // frühere Nerd-Font-/Phosphor-Stile → macOS-Stil
    if (g_s.iconGap < 4) g_s.iconGap = 4;
    if (g_s.iconGap > 48) g_s.iconGap = 48;
    if (g_s.scale < 50) g_s.scale = 50;
    if (g_s.scale > 250) g_s.scale = 250;
    if (g_s.fontWeight < 0 || g_s.fontWeight > 5) g_s.fontWeight = 0;
    if (g_s.trayFilter < 0 || g_s.trayFilter > TF_OFF) g_s.trayFilter = TF_LANCZOS3;
    {
        // Reihenfolge lesen, Ungültiges entfernen, fehlende Module an ihrer Standardstelle ergänzen
        std::vector<int> o;
        int cur = -1;
        for (wchar_t ch : g_s.order + L",") {
            if (ch >= L'0' && ch <= L'9') cur = (cur < 0 ? 0 : cur * 10) + (ch - L'0');
            else {
                if (cur >= 0 && cur < M_COUNT && std::find(o.begin(), o.end(), cur) == o.end()) o.push_back(cur);
                cur = -1;
            }
        }
        for (int id = 0; id < M_COUNT; id++) {
            if (std::find(o.begin(), o.end(), id) != o.end()) continue;
            auto it = id > 0 ? std::find(o.begin(), o.end(), id - 1) : o.end();
            o.insert(it == o.end() ? (id == 0 ? o.begin() : o.end()) : it + 1, id);
        }
        g_order = o;
        std::wstring str;
        for (size_t i = 0; i < o.size(); i++) str += (i ? L"," : L"") + std::to_wstring(o[i]);
        g_s.order = str;
    }
    if (g_s.logoMode < 0 || g_s.logoMode > 2) g_s.logoMode = 0;
    if (g_s.barText < 0 || g_s.barText > 2) g_s.barText = 0;
    if (g_s.highlightMode < 0 || g_s.highlightMode > 2) g_s.highlightMode = 0;
    if (g_s.highlightOpacity < 5) g_s.highlightOpacity = 5;
    if (g_s.highlightOpacity > 100) g_s.highlightOpacity = 100;
    if (g_s.cardOpacity < 0) g_s.cardOpacity = 0;
    if (g_s.cardOpacity > 100) g_s.cardOpacity = 100;
    if (g_s.edgePush < 0) g_s.edgePush = 0;
    if (g_s.edgePush > 600) g_s.edgePush = 600;
    ResolveTheme();
}

void LoadSettings() {
    SetDefaults(g_s);
    if (!Wh_GetIntValue(L"saved", 0)) {
        ResolveTheme();
        return;
    }
    g_s.height  = Wh_GetIntValue(L"height", g_s.height);
    g_s.customBg = (COLORREF)Wh_GetIntValue(L"bg", (int)g_s.customBg);
    g_s.customFg = (COLORREF)Wh_GetIntValue(L"fg", (int)g_s.customFg);
    g_s.theme = Wh_GetIntValue(L"theme", THEME_CUSTOM);
    g_s.barText = Wh_GetIntValue(L"barText", 0);
    g_s.highlightMode = Wh_GetIntValue(L"highlightMode", 0);
    g_s.highlightColor = (COLORREF)Wh_GetIntValue(L"highlightColor", (int)g_s.highlightColor);
    g_s.highlightOpacity = Wh_GetIntValue(L"highlightOpacity", g_s.highlightOpacity);
    g_s.cardOpacity = Wh_GetIntValue(L"cardOpacity", g_s.cardOpacity);
    g_s.opacity = Wh_GetIntValue(L"opacity", g_s.opacity);
    g_s.effect  = Wh_GetIntValue(L"effect", g_s.effect);
    g_s.blurStrength = Wh_GetIntValue(L"blurStrength", g_s.blurStrength);
    g_s.menuOpacity = Wh_GetIntValue(L"menuOpacity", g_s.menuOpacity);
    g_s.menuEffect = Wh_GetIntValue(L"menuEffect", g_s.menuEffect);
    for (auto& c : kChecks)
        g_s.*(c.field) = Wh_GetIntValue(c.key, g_s.*(c.field) ? 1 : 0) != 0;
    {
        wchar_t mb[64] = L"";
        Wh_GetStringValue(L"monitor", mb, 64);
        if (mb[0]) g_s.monitor = mb;
        wchar_t ob[256] = L"";
        Wh_GetStringValue(L"order", ob, 256);
        g_s.order = ob;
        g_s.iconGap = Wh_GetIntValue(L"iconGap", g_s.iconGap);
        g_s.scale = Wh_GetIntValue(L"scale", g_s.scale);
        g_s.fontWeight = Wh_GetIntValue(L"fontWeight", g_s.fontWeight);
        g_s.trayFilter = Wh_GetIntValue(L"trayFilter", g_s.trayFilter);
        g_s.edgePush = Wh_GetIntValue(L"edgePush", g_s.edgePush);
        g_s.style = Wh_GetIntValue(L"style", 0);
        g_s.logoMode = Wh_GetIntValue(L"logoMode", 0);
    }
    for (auto& s : kStrs) {
        wchar_t buf[256] = L"";
        Wh_GetStringValue(s.key, buf, 256);
        g_s.*(s.field) = buf;
    }
    Normalize();
}

void SaveSettings() {
    Wh_SetIntValue(L"height", g_s.height);
    Wh_SetIntValue(L"bg", (int)g_s.customBg);
    Wh_SetIntValue(L"fg", (int)g_s.customFg);
    Wh_SetIntValue(L"theme", g_s.theme);
    Wh_SetIntValue(L"barText", g_s.barText);
    Wh_SetIntValue(L"highlightMode", g_s.highlightMode);
    Wh_SetIntValue(L"highlightColor", (int)g_s.highlightColor);
    Wh_SetIntValue(L"highlightOpacity", g_s.highlightOpacity);
    Wh_SetIntValue(L"cardOpacity", g_s.cardOpacity);
    Wh_SetIntValue(L"opacity", g_s.opacity);
    Wh_SetIntValue(L"effect", g_s.effect);
    Wh_SetIntValue(L"blurStrength", g_s.blurStrength);
    Wh_SetIntValue(L"menuOpacity", g_s.menuOpacity);
    Wh_SetIntValue(L"menuEffect", g_s.menuEffect);
    for (auto& c : kChecks) Wh_SetIntValue(c.key, g_s.*(c.field) ? 1 : 0);
    for (auto& s : kStrs) Wh_SetStringValue(s.key, (g_s.*(s.field)).c_str());
    Wh_SetStringValue(L"monitor", g_s.monitor.c_str());
    Wh_SetStringValue(L"order", g_s.order.c_str());
    Wh_SetIntValue(L"iconGap", g_s.iconGap);
    Wh_SetIntValue(L"scale", g_s.scale);
    Wh_SetIntValue(L"fontWeight", g_s.fontWeight);
    Wh_SetIntValue(L"trayFilter", g_s.trayFilter);
    Wh_SetIntValue(L"edgePush", g_s.edgePush);
    Wh_SetIntValue(L"style", g_s.style);
    Wh_SetIntValue(L"logoMode", g_s.logoMode);
    Wh_SetIntValue(L"saved", 1);
    UpdateSharedNativeMenuFlag();
}

std::wstring DriveName() {
    std::wstring d = g_s.diskDrive;
    if (d.empty()) d = L"C:";
    if (d.size() == 1) d += L":";
    return d;
}

// ======================================================================
// Globaler Zustand
// ======================================================================
struct Status {
    bool hasBattery = false;
    int battery = 0;
    bool charging = false;
    bool saver = false;  // Energiesparmodus aktiv
    DWORD batteryTime = (DWORD)-1;
    bool wifi = false;
    int signal = 0;
    bool online = false;
    bool hasAudio = false;
    float volume = 0.f;
    bool muted = false;
    int devKind = 0;              // Ausgabegerät: 0 = keins, 1 = Kopfhörer/Headset, 2 = Lautsprecher/Sonstiges, 3 = Monitor/HDMI, 4 = Line-Out, 5 = Digital/S-PDIF, 6 = Netzwerk/Remote, 7 = Hörer
    bool playing = false;         // es wird gerade Audio wiedergegeben
    ULONGLONG lastSound = 0;      // letzter Zeitpunkt mit hörbarem Signal
    ULONGLONG lastPlay = 0;       // letzter Zeitpunkt mit Wiedergabe
    ULONGLONG holdUntil = 0;      // nach einem Klick: Zustand kurz festhalten
    int cpu = 0;
    int ram = 0;
    ULONGLONG ramTotal = 0;
    ULONGLONG ramAvailable = 0;
    double down = 0, up = 0;
    std::wstring kbd;
    bool diskValid = false;
    bool btRadio = false;
    int btConnected = 0;
    ULONGLONG diskFree = 0;
} g_st;

struct Hit { int l, r; Action act; int idx = -1; };

HANDLE g_thread = nullptr;
HANDLE g_stop = nullptr;
HWND g_hwnd = nullptr;
HWND g_settingsWnd = nullptr;
HWINEVENTHOOK g_hook = nullptr;
HFONT g_font = nullptr, g_fontBold = nullptr, g_iconFont = nullptr;
HFONT g_fontBig = nullptr, g_iconSmall = nullptr;
HFONT g_fontSmall = nullptr;  // z. B. Akku-Prozent
HWND g_popup = nullptr;
Action g_popupAct = ACT_NONE;

bool MenuOpen(Action a) { return g_popupAct == a; }
void PopupRefresh();
void ShowSettings();
HANDLE g_wlan = nullptr;
IMMDeviceEnumerator* g_audioEnum = nullptr;
IMMDevice* g_audioDevice = nullptr;                 // gecachter Standard-Ausgang
IAudioEndpointVolume* g_audioEndpoint = nullptr;    // gecachtes Lautstärke-Interface
std::wstring g_audioDeviceId;
static std::wstring g_hpDevId;   // Standardgeraet, fuer das g_hpResult gilt
static int g_hpResult = 0;
ULONGLONG g_nextAudioDeviceCheck = 0;
ULONGLONG g_nextMediaCheck = 0;
static void InvalidateAudioDeviceListCache();

std::wstring g_appName;
// App-Menüs neben dem App-Namen (Datei, Bearbeiten, …)
std::vector<std::wstring> g_appMenuTitles;
bool g_appMenuNative = false;  // true = echte Menüleiste der App
bool g_appMenuExplorer = false;  // Desktop / Explorer-Fenster (wie Finder)
int g_appMenuNativeCount = 0;   // Anzahl echter Menüs (danach folgt "Gehe zu")
HWND g_appMenuHwnd = nullptr;
int g_menuIdx = -1;            // welches App-Menü gerade offen ist
// Zwischenspeicher für den eigenen Blur (pro Leiste)
struct BlurCache {
    std::vector<DWORD> wall;  // oberer Streifen des Hintergrundbilds (unverwischt)
    int wallW = 0, wallH = 0;
    bool wallDirty = true;
    std::vector<DWORD> blur;  // verwischter Hintergrund in Leistengröße
    int blurW = 0, blurH = 0, blurR = -1;
};

// Reusable 32-bit off-screen DIB, retained for the lifetime of a bar window.
struct BarDibBuffer {
    HDC dc = nullptr;
    HBITMAP bitmap = nullptr;
    HGDIOBJ originalBitmap = nullptr;
    DWORD* pixels = nullptr;
    int width = 0;
    int height = 0;

    void Reset() {
        if (dc && bitmap) GdiFlush();
        if (dc && originalBitmap) {
            HGDIOBJ selected = SelectObject(dc, originalBitmap);
            if (!selected || selected == HGDI_ERROR) {
                // Deleting the DC first deselects its bitmap if restoration failed.
                DeleteDC(dc);
                dc = nullptr;
            }
        }
        if (bitmap) DeleteObject(bitmap);
        if (dc) DeleteDC(dc);
        dc = nullptr;
        bitmap = nullptr;
        originalBitmap = nullptr;
        pixels = nullptr;
        width = 0;
        height = 0;
    }

    bool Ensure(HDC reference, int wantedWidth, int wantedHeight) {
        if (dc && bitmap && pixels && width == wantedWidth && height == wantedHeight)
            return true;
        Reset();
        if (!reference || wantedWidth <= 0 || wantedHeight <= 0) return false;

        HDC newDc = CreateCompatibleDC(reference);
        if (!newDc) return false;

        BITMAPINFO bi{};
        bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
        bi.bmiHeader.biWidth = wantedWidth;
        bi.bmiHeader.biHeight = -wantedHeight;
        bi.bmiHeader.biPlanes = 1;
        bi.bmiHeader.biBitCount = 32;
        bi.bmiHeader.biCompression = BI_RGB;
        void* bits = nullptr;
        HBITMAP newBitmap = CreateDIBSection(reference, &bi, DIB_RGB_COLORS,
                                             &bits, nullptr, 0);
        if (!newBitmap || !bits) {
            if (newBitmap) DeleteObject(newBitmap);
            DeleteDC(newDc);
            return false;
        }

        HGDIOBJ oldBitmap = SelectObject(newDc, newBitmap);
        if (!oldBitmap || oldBitmap == HGDI_ERROR) {
            DeleteObject(newBitmap);
            DeleteDC(newDc);
            return false;
        }

        dc = newDc;
        bitmap = newBitmap;
        originalBitmap = oldBitmap;
        pixels = static_cast<DWORD*>(bits);
        width = wantedWidth;
        height = wantedHeight;
        return true;
    }
};

// eine Leiste pro Monitor
struct BarWin {
    HWND hwnd = nullptr;
    std::wstring device;
    std::vector<Hit> hits;
    RECT startRect{};
    int statusLeft = 0;
    BlurCache blur;
    BarDibBuffer renderBlack;
    BarDibBuffer renderWhite;
    // Auto-hide: true = AppBar is detached; during peek the bar is temporarily shown as an overlay
    bool hidden = false;
    bool veil = false;            // abgemeldet, aber noch schwarz sichtbar, bis das Fenster oben angekommen ist
    ULONGLONG veilStart = 0;
    bool maxed = false;           // auf diesem Monitor ist ein Fenster maximiert (Leiste wird schwarz)
    bool peek = false;            // ausgeblendete Leiste ist per Maus am oberen Rand kurz eingeblendet
    HWND trig = nullptr;          // schmaler Auslöse-Streifen am oberen Bildschirmrand (nur solange hidden)
    ULONGLONG peekOutside = 0;    // seit wann der Mauszeiger die eingeblendete Leiste verlassen hat
    HWND curtain = nullptr;       // schwarzer Vorhang direkt hinter dem maximierten Fenster (nur während Übergängen)
    ULONGLONG curtainUntil = 0;
    int slideOff = 0;              // px, <= 0: 0 = sichtbar, -Höhe = vollständig oberhalb des Monitors
    int slideFrom = 0, slideTo = 0;
    int slideDur = 0;
    ULONGLONG slideStart = 0;
    bool sliding = false;
    bool slideHideAtEnd = false;
};
std::vector<BarWin*> g_bars;
BarWin* g_cur = nullptr;    // gerade gezeichnete Leiste
HWND g_popupBar = nullptr;  // Leiste, zu der das offene Menü gehört
UINT g_fontDpi = 0;

BarWin* BarOf(HWND h) {
    for (auto b : g_bars)
        if (b->hwnd == h) return b;
    return nullptr;
}

void MarkWallDirty() {
    for (auto b : g_bars) b->blur.wallDirty = true;
}

struct MonInfo { std::wstring device; RECT rc; bool primary; };

BOOL CALLBACK EnumMonProc(HMONITOR m, HDC, LPRECT, LPARAM lp) {
    MONITORINFOEXW mi;
    mi.cbSize = sizeof(mi);
    if (GetMonitorInfoW(m, &mi))
        ((std::vector<MonInfo>*)lp)->push_back(
            {mi.szDevice, mi.rcMonitor, (mi.dwFlags & MONITORINFOF_PRIMARY) != 0});
    return TRUE;
}

// alle Monitore, von links nach rechts sortiert
std::vector<MonInfo> ListMonitors() {
    std::vector<MonInfo> v;
    EnumDisplayMonitors(nullptr, nullptr, EnumMonProc, (LPARAM)&v);
    std::sort(v.begin(), v.end(), [](const MonInfo& a, const MonInfo& b) {
        return a.rc.left != b.rc.left ? a.rc.left < b.rc.left : a.rc.top < b.rc.top;
    });
    return v;
}

bool MonitorRect(const std::wstring& dev, RECT& rc) {
    for (auto& m : ListMonitors())
        if (m.device == dev) { rc = m.rc; return true; }
    return false;
}

int MonitorHeightOf(HWND h) {
    MONITORINFO mi{sizeof(mi)};
    GetMonitorInfoW(MonitorFromWindow(h, MONITOR_DEFAULTTOPRIMARY), &mi);
    return mi.rcMonitor.bottom - mi.rcMonitor.top;
}

ULONGLONG g_lastIdle = 0, g_lastKernel = 0, g_lastUser = 0;
struct NetIfCounterSnapshot {
    DWORD inOctets = 0;
    DWORD outOctets = 0;
};
struct BtDeviceStatus {
    std::wstring name;
    ULONGLONG address = 0;
    bool connected = false;
    ULONG cod = 0;
    bool operator==(const BtDeviceStatus& o) const {
        return name == o.name && address == o.address && connected == o.connected && cod == o.cod;
    }
};
int g_tickCount = 0;

// ======================================================================
// Helpers
// ======================================================================
static std::wstring GetAppNameSlow(HWND w) {
    PERF();
    DWORD pid = 0;
    GetWindowThreadProcessId(w, &pid);
    HANDLE p = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
    if (!p) return L"";
    wchar_t path[MAX_PATH];
    DWORD n = MAX_PATH;
    BOOL ok = QueryFullProcessImageNameW(p, 0, path, &n);
    CloseHandle(p);
    if (!ok) return L"";

    std::wstring name;
    DWORD dummy = 0, size = GetFileVersionInfoSizeW(path, &dummy);
    if (size) {
        std::vector<BYTE> buf(size);
        if (GetFileVersionInfoW(path, 0, size, buf.data())) {
            struct LANG { WORD lang, cp; }* tr = nullptr;
            UINT len = 0;
            if (VerQueryValueW(buf.data(), L"\\VarFileInfo\\Translation",
                               (void**)&tr, &len) && len >= sizeof(LANG)) {
                wchar_t q[80];
                swprintf(q, 80, L"\\StringFileInfo\\%04x%04x\\FileDescription",
                         tr->lang, tr->cp);
                wchar_t* desc = nullptr;
                UINT dl = 0;
                if (VerQueryValueW(buf.data(), q, (void**)&desc, &dl) && dl > 1)
                    name = desc;
            }
        }
    }
    if (name.empty()) {
        name = path;
        size_t pos = name.find_last_of(L'\\');
        if (pos != std::wstring::npos) name = name.substr(pos + 1);
        if (name.size() > 4 &&
            _wcsicmp(name.c_str() + name.size() - 4, L".exe") == 0)
            name.resize(name.size() - 4);
    }
    return name;
}

std::wstring ProcessPathOf(HWND w);
// Cached per exe path: GetFileVersionInfoW on big executables is slow disk I/O.
std::wstring GetAppName(HWND w) {
    static std::unordered_map<std::wstring, std::wstring> s_cache;
    std::wstring p = ProcessPathOf(w);
    if (p.empty()) return GetAppNameSlow(w);
    auto it = s_cache.find(p);
    if (it != s_cache.end()) return it->second;
    std::wstring n = GetAppNameSlow(w);
    if (!n.empty()) s_cache[p] = n;
    return n;
}

void PressCombo(std::initializer_list<WORD> keys) {
    std::vector<INPUT> in;
    for (WORD k : keys) {
        INPUT i{};
        i.type = INPUT_KEYBOARD;
        i.ki.wVk = k;
        in.push_back(i);
    }
    for (auto it = keys.end(); it != keys.begin();) {
        --it;
        INPUT i{};
        i.type = INPUT_KEYBOARD;
        i.ki.wVk = *it;
        i.ki.dwFlags = KEYEVENTF_KEYUP;
        in.push_back(i);
    }
    SendInput((UINT)in.size(), in.data(), sizeof(INPUT));
}

COLORREF Blend(COLORREF a, COLORREF b, int pctA) {
    return RGB((GetRValue(a) * pctA + GetRValue(b) * (100 - pctA)) / 100,
               (GetGValue(a) * pctA + GetGValue(b) * (100 - pctA)) / 100,
               (GetBValue(a) * pctA + GetBValue(b) * (100 - pctA)) / 100);
}

void FillRound(HDC dc, RECT r, int rad, COLORREF col) {
    HBRUSH b = CreateSolidBrush(col);
    HPEN p = CreatePen(PS_SOLID, 1, col);
    HGDIOBJ ob = SelectObject(dc, b), op = SelectObject(dc, p);
    RoundRect(dc, r.left, r.top, r.right, r.bottom, rad, rad);
    SelectObject(dc, ob);
    SelectObject(dc, op);
    DeleteObject(b);
    DeleteObject(p);
}

// Halbtransparente Hervorhebungen: beim Zeichnen nur die Flächen merken,
// beim Zusammensetzen werden sie mit eigener Deckkraft eingemischt
struct HiRect { RECT r; int rad; };
std::vector<HiRect> g_hiRects;

void HiFill(RECT r, int rad) { g_hiRects.push_back({r, rad}); }

// Karten (halbtransparente Flächen in den Menüs, Kachel-Design)
std::vector<HiRect> g_cardRects;
void CardFill(RECT r, int rad) { g_cardRects.push_back({r, rad}); }

void AddRoundRect(Gdiplus::GraphicsPath& p, float x, float y, float w, float h, float r);

// Maske (0..255) aus abgerundeten Flächen, geglättet
std::vector<BYTE> BuildMask(const std::vector<HiRect>& rects, int w, int h) {
    std::vector<BYTE> mask;
    if (rects.empty()) return mask;
    BITMAPINFO bi{};
    bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bi.bmiHeader.biWidth = w;
    bi.bmiHeader.biHeight = -h;
    bi.bmiHeader.biPlanes = 1;
    bi.bmiHeader.biBitCount = 32;
    bi.bmiHeader.biCompression = BI_RGB;
    void* bits = nullptr;
    HDC screen = GetDC(nullptr);
    HBITMAP bmp = CreateDIBSection(screen, &bi, DIB_RGB_COLORS, &bits, nullptr, 0);
    ReleaseDC(nullptr, screen);
    if (!bmp) return mask;
    HDC dc = CreateCompatibleDC(nullptr);
    HGDIOBJ old = SelectObject(dc, bmp);
    RECT all{0, 0, w, h};
    FillRect(dc, &all, (HBRUSH)GetStockObject(BLACK_BRUSH));
    {
        Gdiplus::Graphics g(dc);
        g.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
        g.SetPixelOffsetMode(Gdiplus::PixelOffsetModeHalf);
        Gdiplus::SolidBrush white(Gdiplus::Color(255, 255, 255, 255));
        for (auto& hr : rects) {
            Gdiplus::GraphicsPath path;
            float rad = (float)hr.rad / 2.0f;  // rad ist wie bei RoundRect ein Durchmesser
            AddRoundRect(path, (float)hr.r.left, (float)hr.r.top, (float)(hr.r.right - hr.r.left),
                         (float)(hr.r.bottom - hr.r.top), rad);
            g.FillPath(&white, &path);
        }
    }
    GdiFlush();
    mask.resize((size_t)w * h);
    DWORD* px = (DWORD*)bits;
    for (size_t i = 0; i < mask.size(); i++) mask[i] = (BYTE)(px[i] & 255);
    SelectObject(dc, old);
    DeleteDC(dc);
    DeleteObject(bmp);
    return mask;
}

std::vector<BYTE> BuildHiMask(int w, int h) { return BuildMask(g_hiRects, w, h); }

std::wstring Comma(std::wstring s) {
    if (!g_de) return s;  // Englisch: Dezimalpunkt
    for (auto& c : s) if (c == L'.') c = L',';
    return s;
}

std::wstring FmtRate(double bps) {
    wchar_t b[32];
    if (bps < 1024.0 * 1024.0) swprintf(b, 32, L"%.0f KB/s", bps / 1024.0);
    else                       swprintf(b, 32, L"%.1f MB/s", bps / (1024.0 * 1024.0));
    return Comma(b);
}

std::wstring FmtSize(ULONGLONG bytes) {
    double gb = bytes / (1024.0 * 1024.0 * 1024.0);
    wchar_t b[32];
    if (gb >= 1000)    swprintf(b, 32, L"%.1f TB", gb / 1024.0);
    else if (gb >= 10) swprintf(b, 32, L"%.0f GB", gb);
    else               swprintf(b, 32, L"%.1f GB", gb);
    return Comma(b);
}

static int P(int y) { return (y + y / 4 - y / 100 + y / 400) % 7; }
static int WeeksInYear(int y) { return 52 + ((P(y) == 4 || P(y - 1) == 3) ? 1 : 0); }
int IsoWeek(const SYSTEMTIME& st) {
    static const int cum[] = {0, 31, 59, 90, 120, 151, 181, 212, 243, 273, 304, 334};
    int y = st.wYear;
    bool leap = (y % 4 == 0 && y % 100 != 0) || y % 400 == 0;
    int yday = cum[st.wMonth - 1] + st.wDay - 1 + ((st.wMonth > 2 && leap) ? 1 : 0);
    int wday = (st.wDayOfWeek + 6) % 7;
    int w = (yday - wday + 10) / 7;
    if (w < 1) return WeeksInYear(y - 1);
    if (w > WeeksInYear(y)) return 1;
    return w;
}

HFONT CreateIconFont(int px) {
    const wchar_t* faces[] = {L"Segoe Fluent Icons", L"Segoe MDL2 Assets"};
    for (auto face : faces) {
        HFONT f = CreateFontW(-px, 0, 0, 0, FW_NORMAL, 0, 0, 0, DEFAULT_CHARSET,
                              0, 0, ANTIALIASED_QUALITY, 0, face);
        HDC dc = GetDC(nullptr);
        HGDIOBJ old = SelectObject(dc, f);
        wchar_t got[LF_FACESIZE] = L"";
        GetTextFaceW(dc, LF_FACESIZE, got);
        SelectObject(dc, old);
        ReleaseDC(nullptr, dc);
        if (_wcsicmp(got, face) == 0) return f;
        DeleteObject(f);
    }
    return CreateFontW(-px, 0, 0, 0, FW_NORMAL, 0, 0, 0, DEFAULT_CHARSET,
                       0, 0, ANTIALIASED_QUALITY, 0, L"Segoe MDL2 Assets");
}

int g_fontStyle = -1;
int g_fontWeightFor = -1;

// Schriftstärke aus der Einstellung (automatisch: macOS-Stil etwas kräftiger)
int BarWeight() {
    static const int w[] = {0, FW_LIGHT, FW_NORMAL, FW_MEDIUM, FW_SEMIBOLD, FW_BOLD};
    if (g_s.fontWeight == 0) return g_s.style == 1 ? FW_MEDIUM : FW_NORMAL;
    return w[g_s.fontWeight];
}

void EnsureFonts(UINT dpi) {
    if (g_font && dpi == g_fontDpi && g_fontStyle == g_s.style && g_fontWeightFor == g_s.fontWeight) return;
    g_fontDpi = dpi;
    g_fontStyle = g_s.style;
    g_fontWeightFor = g_s.fontWeight;
    int wt = BarWeight();
    int wtBold = wt + 200 > FW_HEAVY ? FW_HEAVY : (wt + 200 < FW_SEMIBOLD ? FW_SEMIBOLD : wt + 200);
    if (g_font) DeleteObject(g_font);
    if (g_fontBold) DeleteObject(g_fontBold);
    if (g_iconFont) DeleteObject(g_iconFont);
    int px = -MulDiv(10, dpi, 72);
    // macOS-Stil: etwas kräftigere Schrift
    g_font = CreateFontW(px, 0, 0, 0, wt, 0, 0, 0, DEFAULT_CHARSET,
                         0, 0, ANTIALIASED_QUALITY, 0, L"Segoe UI Variable Text");
    g_fontBold = CreateFontW(px, 0, 0, 0, wtBold, 0, 0, 0, DEFAULT_CHARSET,
                             0, 0, ANTIALIASED_QUALITY, 0, L"Segoe UI Variable Text");
    g_iconFont = CreateIconFont(MulDiv(15, dpi, 96));
    if (g_fontBig) DeleteObject(g_fontBig);
    if (g_iconSmall) DeleteObject(g_iconSmall);
    g_fontBig = CreateFontW(-MulDiv(20, dpi, 72), 0, 0, 0, FW_SEMIBOLD, 0, 0, 0, DEFAULT_CHARSET,
                            0, 0, ANTIALIASED_QUALITY, 0, L"Segoe UI Variable Display");
    g_iconSmall = CreateIconFont(MulDiv(13, dpi, 96));
    if (g_fontSmall) DeleteObject(g_fontSmall);
    g_fontSmall = CreateFontW(-MulDiv(17, dpi, 144), 0, 0, 0, wt, 0, 0, 0,
                              DEFAULT_CHARSET, 0, 0, ANTIALIASED_QUALITY, 0, L"Segoe UI Variable Text");
}

// ======================================================================
// Blur / Acryl
// ======================================================================
struct ACCENTPOLICY { int AccentState; int AccentFlags; DWORD GradientColor; int AnimationId; };
struct WINCOMPATTRDATA { int Attribute; PVOID Data; SIZE_T SizeOfData; };
typedef BOOL(WINAPI* SetWindowCompositionAttribute_t)(HWND, WINCOMPATTRDATA*);

void ApplyAccent(HWND h) {
    static auto pSWCA = (SetWindowCompositionAttribute_t)GetProcAddress(
        GetModuleHandleW(L"user32.dll"), "SetWindowCompositionAttribute");
    if (!pSWCA) return;
    ACCENTPOLICY ap{};
    BarWin* bwin = BarOf(h);
    if (bwin && ((bwin->maxed && g_s.blackOnMax) || bwin->veil)) {
        // schwarz: kein Blur/Acryl
    } else if (g_s.effect == FX_BLUR) {
        ap.AccentState = 3;  // ACCENT_ENABLE_BLURBEHIND
    } else if (g_s.effect == FX_ACRYLIC) {
        ap.AccentState = 4;  // ACCENT_ENABLE_ACRYLICBLURBEHIND
        DWORD a = (DWORD)(g_s.opacity * 255 / 100);
        ap.GradientColor = (a << 24) | (GetBValue(g_s.bg) << 16) |
                           (GetGValue(g_s.bg) << 8) | GetRValue(g_s.bg);
    }
    WINCOMPATTRDATA d{19, &ap, sizeof(ap)};  // WCA_ACCENT_POLICY
    pSWCA(h, &d);
}

// ======================================================================
// Eigener Blur (einstellbare Stärke) – verwischt das Hintergrundbild
// ======================================================================

bool LoadWallpaperStrip(int monW, int monH, int stripH, std::vector<DWORD>& out) {
    wchar_t path[MAX_PATH] = L"";
    SystemParametersInfoW(SPI_GETDESKWALLPAPER, MAX_PATH, path, 0);
    if (!path[0]) return false;

    wchar_t styleBuf[16] = L"10";
    DWORD sz = sizeof(styleBuf);
    RegGetValueW(HKEY_CURRENT_USER, L"Control Panel\\Desktop", L"WallpaperStyle",
                 RRF_RT_REG_SZ, nullptr, styleBuf, &sz);
    int style = _wtoi(styleBuf);

    IWICImagingFactory* f = nullptr;
    if (FAILED(CoCreateInstance(kCLSID_WICImagingFactory, nullptr, CLSCTX_INPROC_SERVER,
                                kIID_IWICImagingFactory, (void**)&f)) || !f)
        return false;

    bool ok = false;
    IWICBitmapDecoder* dec = nullptr;
    IWICBitmapFrameDecode* frame = nullptr;
    IWICBitmapSource* src = nullptr;
    IWICBitmapScaler* scaler = nullptr;
    IWICFormatConverter* conv = nullptr;

    if (SUCCEEDED(f->CreateDecoderFromFilename(path, nullptr, GENERIC_READ,
                                               WICDecodeMetadataCacheOnDemand, &dec)) &&
        SUCCEEDED(dec->GetFrame(0, &frame))) {
        UINT iw = 0, ih = 0;
        frame->GetSize(&iw, &ih);
        src = frame;
        src->AddRef();

        // "Füllen" (Standard): mittig zuschneiden; "Strecken" (2): nicht zuschneiden
        if (style != 2 && iw && ih) {
            double s = (double)monW / iw > (double)monH / ih ? (double)monW / iw : (double)monH / ih;
            int cw = (int)(monW / s), ch = (int)(monH / s);
            if (cw > (int)iw) cw = iw;
            if (ch > (int)ih) ch = ih;
            WICRect cr{((int)iw - cw) / 2, ((int)ih - ch) / 2, cw, ch};
            IWICBitmapClipper* clip = nullptr;
            if (SUCCEEDED(f->CreateBitmapClipper(&clip)) && SUCCEEDED(clip->Initialize(src, &cr))) {
                src->Release();
                src = clip;
            } else if (clip) {
                clip->Release();
            }
        }

        if (SUCCEEDED(f->CreateBitmapScaler(&scaler)) &&
            SUCCEEDED(scaler->Initialize(src, monW, monH, WICBitmapInterpolationModeFant)) &&
            SUCCEEDED(f->CreateFormatConverter(&conv)) &&
            SUCCEEDED(conv->Initialize(scaler, kFmt32bppPBGRA, WICBitmapDitherTypeNone,
                                       nullptr, 0, WICBitmapPaletteTypeCustom))) {
            out.assign((size_t)monW * stripH, 0);
            WICRect r{0, 0, monW, stripH};
            ok = SUCCEEDED(conv->CopyPixels(&r, monW * 4, (UINT)(out.size() * 4), (BYTE*)out.data()));
        }
    }

    if (conv) conv->Release();
    if (scaler) scaler->Release();
    if (src) src->Release();
    if (frame) frame->Release();
    if (dec) dec->Release();
    f->Release();
    return ok;
}

void BoxBlur(std::vector<DWORD>& img, int w, int h, int r) {
    if (r <= 0) return;
    int win = 2 * r + 1;
    std::vector<DWORD> line((w > h ? w : h));
    auto clampI = [](int v, int lo, int hi) { return v < lo ? lo : (v > hi ? hi : v); };
    // horizontal
    for (int y = 0; y < h; y++) {
        DWORD* row = &img[(size_t)y * w];
        int sr = 0, sg = 0, sb = 0;
        for (int i = -r; i <= r; i++) {
            DWORD p = row[clampI(i, 0, w - 1)];
            sr += (p >> 16) & 255; sg += (p >> 8) & 255; sb += p & 255;
        }
        for (int x = 0; x < w; x++) {
            line[x] = 0xFF000000 | ((sr / win) << 16) | ((sg / win) << 8) | (sb / win);
            DWORD po = row[clampI(x - r, 0, w - 1)], pi = row[clampI(x + r + 1, 0, w - 1)];
            sr += ((pi >> 16) & 255) - ((po >> 16) & 255);
            sg += ((pi >> 8) & 255) - ((po >> 8) & 255);
            sb += (pi & 255) - (po & 255);
        }
        for (int x = 0; x < w; x++) row[x] = line[x];
    }
    // vertikal
    for (int x = 0; x < w; x++) {
        int sr = 0, sg = 0, sb = 0;
        for (int i = -r; i <= r; i++) {
            DWORD p = img[(size_t)clampI(i, 0, h - 1) * w + x];
            sr += (p >> 16) & 255; sg += (p >> 8) & 255; sb += p & 255;
        }
        for (int y = 0; y < h; y++) {
            line[y] = 0xFF000000 | ((sr / win) << 16) | ((sg / win) << 8) | (sb / win);
            DWORD po = img[(size_t)clampI(y - r, 0, h - 1) * w + x];
            DWORD pi = img[(size_t)clampI(y + r + 1, 0, h - 1) * w + x];
            sr += ((pi >> 16) & 255) - ((po >> 16) & 255);
            sg += ((pi >> 8) & 255) - ((po >> 8) & 255);
            sb += (pi & 255) - (po & 255);
        }
        for (int y = 0; y < h; y++) img[(size_t)y * w + x] = line[y];
    }
}

// Sorgt dafür, dass c.blur zur aktuellen Leistengröße und Stärke passt
void EnsureBlur(BlurCache& c, int monH, int w, int h, int r) {
    int need = h + 3 * r + 2;
    if (need > monH) need = monH;

    if (c.wallDirty || c.wallW != w || c.wallH < need) {
        if (!LoadWallpaperStrip(w, monH, need, c.wall)) {
            COLORREF dc = GetSysColor(COLOR_DESKTOP);
            c.wall.assign((size_t)w * need,
                          0xFF000000 | (GetRValue(dc) << 16) | (GetGValue(dc) << 8) | GetBValue(dc));
        }
        c.wallW = w;
        c.wallH = need;
        c.wallDirty = false;
        c.blurR = -1;
    }
    if (c.blurR == r && c.blurW == w && c.blurH == h) return;

    std::vector<DWORD> tmp(c.wall);
    for (int pass = 0; pass < 3; pass++) BoxBlur(tmp, c.wallW, c.wallH, r);
    c.blur.assign(tmp.begin(), tmp.begin() + (size_t)w * h);
    c.blurW = w;
    c.blurH = h;
    c.blurR = r;
}

// ======================================================================
// Audio
// ======================================================================
static void ReleaseCachedAudioEndpoint() {
    if (g_audioEndpoint) { g_audioEndpoint->Release(); g_audioEndpoint = nullptr; }
    if (g_audioDevice) { g_audioDevice->Release(); g_audioDevice = nullptr; }
    g_audioDeviceId.clear();
    InvalidateAudioDeviceListCache();
    g_hpDevId.clear();
    g_hpResult = 0;
    g_nextMediaCheck = 0;
}

// Standard-Ausgang nur einmal pro Sekunde kontrollieren. Das Lautstaerke-Interface
// bleibt zwischen den Abfragen erhalten und wird bei einem Geraetewechsel ersetzt.
static bool RefreshAudioEndpointCache(bool force = false, bool needVolume = true) {
    const ULONGLONG now = GetTickCount64();
    if (!force && now < g_nextAudioDeviceCheck)
        return g_audioDevice != nullptr && g_audioEndpoint != nullptr;
    g_nextAudioDeviceCheck = now + 1000;

    if (!g_audioEnum) {
        ReleaseCachedAudioEndpoint();
        return false;
    }

    IMMDevice* current = nullptr;
    if (FAILED(g_audioEnum->GetDefaultAudioEndpoint(eRender, eConsole, &current)) || !current) {
        ReleaseCachedAudioEndpoint();
        g_st.hasAudio = false;
        g_st.playing = false;
        g_st.devKind = 0;
        InvalidateAudioDeviceListCache();
        return false;
    }

    std::wstring currentId;
    LPWSTR id = nullptr;
    if (SUCCEEDED(current->GetId(&id)) && id) {
        currentId = id;
        CoTaskMemFree(id);
    }

    const bool sameDevice = g_audioDevice && !currentId.empty() && currentId == g_audioDeviceId;
    if (sameDevice) {
        current->Release();
        if (!needVolume && g_audioEndpoint) {
            g_audioEndpoint->Release();
            g_audioEndpoint = nullptr;
        } else if (needVolume && !g_audioEndpoint) {
            g_audioDevice->Activate(kIID_IAudioEndpointVolume, CLSCTX_ALL, nullptr, (void**)&g_audioEndpoint);
        }
        return !needVolume || g_audioEndpoint != nullptr;
    }

    if (g_audioEndpoint) { g_audioEndpoint->Release(); g_audioEndpoint = nullptr; }
    if (g_audioDevice) { g_audioDevice->Release(); g_audioDevice = nullptr; }
    g_audioDevice = current;  // uebernimmt die Referenz von GetDefaultAudioEndpoint
    g_audioDeviceId = std::move(currentId);
    InvalidateAudioDeviceListCache();
    g_hpDevId.clear();
    g_hpResult = 0;
    g_nextMediaCheck = 0;
    g_st.lastSound = 0;

    if (needVolume && g_audioDevice)
        g_audioDevice->Activate(kIID_IAudioEndpointVolume, CLSCTX_ALL, nullptr, (void**)&g_audioEndpoint);
    return !needVolume || g_audioEndpoint != nullptr;
}

IAudioEndpointVolume* GetEndpointVolume() {
    if (!RefreshAudioEndpointCache(true, true) || !g_audioEndpoint) return nullptr;
    g_audioEndpoint->AddRef();
    return g_audioEndpoint;
}

void ChangeVolume(float delta) {
    IAudioEndpointVolume* ep = GetEndpointVolume();
    if (!ep) return;
    float v = 0;
    ep->GetMasterVolumeLevelScalar(&v);
    v += delta;
    if (v < 0) v = 0;
    if (v > 1) v = 1;
    ep->SetMasterVolumeLevelScalar(v, nullptr);
    if (delta > 0) ep->SetMute(FALSE, nullptr);
    ep->Release();
}

void ToggleMute() {
    IAudioEndpointVolume* ep = GetEndpointVolume();
    if (!ep) return;
    BOOL m = FALSE;
    ep->GetMute(&m);
    ep->SetMute(!m, nullptr);
    ep->Release();
}

// ---------- Wiedergabe-Erkennung + Kopfhörer-Erkennung ----------
// PKEY_AudioEndpoint_FormFactor {1da5d803-d492-4edd-8c23-e0c0ffee7f0e}, 0
static const PROPERTYKEY kPKEY_FormFactor =
    {{0x1da5d803, 0xd492, 0x4edd, {0x8c, 0x23, 0xe0, 0xc0, 0xff, 0xee, 0x7f, 0x0e}}, 0};
static const PROPERTYKEY kPKEY_DevFriendlyName =
    {{0xa45c254e, 0xdf1c, 0x4efd, {0x80, 0x20, 0x67, 0xd1, 0x46, 0xa8, 0x50, 0xe0}}, 14};

// Windhawks Header deklarieren IAudioMeterInformation nur vorwärts → minimale eigene Definition
// (gleiche vtable-Reihenfolge wie das Original)
struct MeterInfo : public IUnknown {
    virtual HRESULT STDMETHODCALLTYPE GetPeakValue(float* pfPeak) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetMeteringChannelCount(UINT* pnChannelCount) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetChannelsPeakValues(UINT32 u32ChannelCount, float* afPeakValues) = 0;
    virtual HRESULT STDMETHODCALLTYPE QueryHardwareSupport(DWORD* pdwHardwareSupportMask) = 0;
};

// Gerätetyp: 1 = Kopfhörer/Headset (FormFactor 3/5), 2 = Lautsprecher/Sonstiges, 3 = Monitor/HDMI (9),
// 4 = Line-Out (2), 5 = Digital/S-PDIF (7/8), 6 = Netzwerk/Remote (0), 7 = Hörer (6).
// Zusätzlich Namensprüfung (Bluetooth-Kopfhörer melden oft "Speakers", Line/Digital/HDMI oft nur "Speakers").
static int DeviceKind(IMMDevice* dev) {
    int kind = 2;
    bool hp = false;
    std::wstring n;
    IPropertyStore* ps = nullptr;
    if (SUCCEEDED(dev->OpenPropertyStore(STGM_READ, &ps)) && ps) {
        PROPVARIANT pv;
        PropVariantInit(&pv);
        if (SUCCEEDED(ps->GetValue(kPKEY_FormFactor, &pv)) && pv.vt == VT_UI4) {
            switch (pv.ulVal) {
            case 3: case 5: hp = true; break;
            case 9: kind = 3; break;
            case 2: kind = 4; break;
            case 7: case 8: kind = 5; break;
            case 0: kind = 6; break;
            case 6: kind = 7; break;
            default: break;
            }
        }
        PropVariantClear(&pv);
        PropVariantInit(&pv);
        if (SUCCEEDED(ps->GetValue(kPKEY_DevFriendlyName, &pv)) && pv.vt == VT_LPWSTR && pv.pwszVal) {
            n = pv.pwszVal;
            if (!n.empty()) CharLowerBuffW(&n[0], (DWORD)n.size());
        }
        PropVariantClear(&pv);
        ps->Release();
    }
    auto has = [&](std::initializer_list<const wchar_t*> keys) {
        for (const wchar_t* k : keys)
            if (n.find(k) != std::wstring::npos) return true;
        return false;
    };
    if (!hp && has({L"headphone", L"kopfh", L"headset", L"airpods", L"earbuds", L"earphone"})) hp = true;
    if (hp) return 1;
    if (kind == 2) {  // Lautsprecher/unbekannt: Name verrät oft mehr
        if (has({L"hdmi", L"displayport", L"display audio", L"high definition audio device (nvidia", L"nvidia high definition",
                 L"amd high definition", L"intel(r) display"}))
            kind = 3;
        else if (has({L"spdif", L"s/pdif", L"s-pdif", L"optical", L"toslink", L"digital output", L"digitalausgang",
                      L"digital audio"}))
            kind = 5;
        else if (has({L"line out", L"line-out", L"lineout", L"line (", L"leitungsausgang", L"line-ausgang"}))
            kind = 4;
    }
    return kind;
}

// Segoe-Symbol für einen Gerätetyp (Windows-11-Stil)
static wchar_t DevGlyph(int kind) {
    switch (kind) {
    case 1: return 0xE7F6;  // Headphone
    case 3: return 0xE7F4;  // TVMonitor
    case 4: return 0xE8D6;  // Audio (Line)
    case 5: return 0xE8D6;  // Audio (Digital)
    case 6: return 0xEC15;  // Cast
    case 7: return 0xE717;  // Phone
    default: return 0xE7F5; // Speakers
    }
}

// Gibt es eine aktive (nicht systemeigene) Audio-Sitzung auf dem Standard-Ausgabegerät?
static bool HasActiveAudioSession(IMMDevice* dev) {
    bool active = false;
    IAudioSessionManager2* mgr = nullptr;
    if (SUCCEEDED(dev->Activate(kIID_IAudioSessionManager2, CLSCTX_ALL, nullptr, (void**)&mgr)) && mgr) {
        IAudioSessionEnumerator* en = nullptr;
        if (SUCCEEDED(mgr->GetSessionEnumerator(&en)) && en) {
            int n = 0;
            en->GetCount(&n);
            for (int i = 0; i < n && !active; i++) {
                IAudioSessionControl* c = nullptr;
                if (FAILED(en->GetSession(i, &c)) || !c) continue;
                bool sys = false;
                IAudioSessionControl2* c2 = nullptr;
                if (SUCCEEDED(c->QueryInterface(kIID_IAudioSessionControl2, (void**)&c2)) && c2) {
                    sys = c2->IsSystemSoundsSession() == S_OK;
                    c2->Release();
                }
                AudioSessionState stt = AudioSessionStateInactive;
                if (!sys && SUCCEEDED(c->GetState(&stt)) && stt == AudioSessionStateActive) active = true;
                c->Release();
            }
            en->Release();
        }
        mgr->Release();
    }
    return active;
}

void UpdateMediaState(IMMDevice* dev) {
    const ULONGLONG now = GetTickCount64();
    if (!dev) {
        g_st.devKind = 0;
        g_st.playing = false;
        return;
    }

    // Geraetetyp nur dann neu ermitteln, wenn der gecachte Standardausgang wechselte.
    if (g_s.outputIcon) {
        if (g_hpDevId != g_audioDeviceId || g_hpResult == 0) {
            g_hpResult = DeviceKind(dev);
            g_hpDevId = g_audioDeviceId;
        }
        g_st.devKind = g_hpResult;
    } else {
        g_st.devKind = 0;
    }

    if (!g_s.mediaButtons) {
        g_st.playing = false;
        return;
    }

    // Session-Enumeration und Peak-Meter sind deutlich teurer als das Lesen der Lautstaerke.
    // Einmal pro Sekunde reicht fuer die Play/Pause-Anzeige; die 4-s-Stille-Haltezeit bleibt erhalten.
    if (now < g_nextMediaCheck) return;
    g_nextMediaCheck = now + 1000;

    if (now >= g_st.holdUntil) {
        const bool active = HasActiveAudioSession(dev);
        float peak = 0.f;
        MeterInfo* mi = nullptr;
        if (active && SUCCEEDED(dev->Activate(kIID_IAudioMeterInformation, CLSCTX_ALL, nullptr, (void**)&mi)) && mi) {
            mi->GetPeakValue(&peak);
            mi->Release();
        }
        if (active && peak > 0.0005f) g_st.lastSound = now;
        g_st.playing = active && g_st.lastSound != 0 && now - g_st.lastSound < 4000;
    }
    if (g_st.playing) g_st.lastPlay = now;
}

// ======================================================================
// Status
// ======================================================================
static ULONGLONG FtToU(const FILETIME& f) {
    return ((ULONGLONG)f.dwHighDateTime << 32) | f.dwLowDateTime;
}

// Akku-Farbe: laden = grün, unter 20 % = rot, Energiesparmodus = orange, sonst `normal`
// Energiesparmodus-Status per Power-Benachrichtigung (SystemStatusFlag allein ist unter Windows 11
// nicht zuverlässig: "Energiesparmodus" am Netzteil wird dort oft nicht gemeldet).
static bool g_saverNotif[2] = {false, false};  // [0] GUID_POWER_SAVING_STATUS, [1] GUID_ENERGY_SAVER_STATUS
static HPOWERNOTIFY g_psn[2] = {nullptr, nullptr};
static const GUID kGuidPowerSaving =
    {0xE00958C0, 0xC213, 0x4ACE, {0xAC, 0x77, 0xFE, 0xCC, 0xED, 0x2E, 0xEE, 0xA5}};
static const GUID kGuidEnergySaver =
    {0x550E8400, 0xE29B, 0x41D4, {0xA7, 0x16, 0x44, 0x66, 0x55, 0x44, 0x00, 0x00}};

// Energiesparmodus hat Vorrang (orange) – auch am Netzteil und bei niedrigem Akkustand
static COLORREF BatteryColor(COLORREF normal) {
    if (g_st.saver) return RGB(255, 159, 10);
    if (g_st.charging) return RGB(48, 209, 88);
    if (g_st.battery < 20) return RGB(255, 69, 58);
    return normal;
}

// ======================================================================
// Status-Poller: langsame bzw. blockierende Quellen (WLAN, Bluetooth, Laufwerk, Netzwerk)
// laufen in einem eigenen Thread. Der UI-Thread liest nur noch den letzten
// Stand und zeichnet, wenn sich etwas Sichtbares geaendert hat.
// ======================================================================
struct DriveStatus {
    std::wstring root;
    std::wstring name;
    ULONGLONG freeBytes = 0;
    ULONGLONG totalBytes = 0;
    bool operator==(const DriveStatus& o) const {
        return root == o.root && name == o.name && freeBytes == o.freeBytes && totalBytes == o.totalBytes;
    }
};

struct SlowStatus {
    bool wifi = false;
    int signal = 0;
    bool online = false;
    bool btRadio = false;
    int btConnected = 0;
    std::vector<BtDeviceStatus> btDevices;
    bool diskValid = false;
    ULONGLONG diskFree = 0;
    double down = 0.0;
    double up = 0.0;
    std::vector<DriveStatus> drives;
    bool operator==(const SlowStatus& o) const {
        return wifi == o.wifi && signal == o.signal && online == o.online && btRadio == o.btRadio &&
               btConnected == o.btConnected && btDevices == o.btDevices &&
               diskValid == o.diskValid && diskFree == o.diskFree &&
               std::fabs(down - o.down) < 1.0 && std::fabs(up - o.up) < 1.0 && drives == o.drives;
    }
};

// Welche Quellen gerade gebraucht werden (vom UI-Thread veroeffentlicht)
struct PollDemand {
    bool wifi = false, wifiLive = false;
    bool bt = false, btLive = false;
    bool disk = false;
    bool netSpeed = false;
    bool systemDrives = false;
    std::wstring drive;
    bool operator==(const PollDemand& o) const {
        return wifi == o.wifi && wifiLive == o.wifiLive && bt == o.bt && btLive == o.btLive &&
               disk == o.disk && netSpeed == o.netSpeed && systemDrives == o.systemDrives && drive == o.drive;
    }
};

// Wird ausschliesslich im UI-Thread aktualisiert und vom System-Popup gelesen.
static std::vector<DriveStatus> g_systemDrives;
static std::vector<BtDeviceStatus> g_btDevices;

static SRWLOCK g_pollLock = SRWLOCK_INIT;
struct PollLockGuard {
    PollLockGuard() { AcquireSRWLockExclusive(&g_pollLock); }
    ~PollLockGuard() { ReleaseSRWLockExclusive(&g_pollLock); }
};
static PollDemand g_pollDemand;
static SlowStatus g_pollResult;
static HANDLE g_pollWake = nullptr;    // Auto-Reset: Bedarf geaendert / sofort neu abfragen
static HANDLE g_pollStop = nullptr;    // Manual-Reset: Thread beenden
static HANDLE g_pollThread = nullptr;
static HWND g_pollTarget = nullptr;
static volatile LONG g_pollKick = 0;    // 1 = alle Quellen sofort neu abfragen
static volatile LONG g_pollPosted = 0;  // 1 = WM_TMB_STATUS ist schon unterwegs

static void PollWifiOnce(HANDLE& wlan, INetworkListManager*& nlm, SlowStatus& st) {
    st.wifi = false;
    st.signal = 0;
    if (!wlan) {
        DWORD ver = 0;
        if (WlanOpenHandle(2, nullptr, &ver, &wlan) != ERROR_SUCCESS) wlan = nullptr;
    }
    if (wlan) {
        PWLAN_INTERFACE_INFO_LIST list = nullptr;
        if (WlanEnumInterfaces(wlan, nullptr, &list) == ERROR_SUCCESS && list) {
            for (DWORD i = 0; i < list->dwNumberOfItems; i++) {
                auto& itf = list->InterfaceInfo[i];
                if (itf.isState != wlan_interface_state_connected) continue;
                DWORD sz = 0;
                PWLAN_CONNECTION_ATTRIBUTES conn = nullptr;
                if (WlanQueryInterface(wlan, &itf.InterfaceGuid, wlan_intf_opcode_current_connection,
                                       nullptr, &sz, (PVOID*)&conn, nullptr) == ERROR_SUCCESS && conn) {
                    st.wifi = true;
                    st.signal = (int)conn->wlanAssociationAttributes.wlanSignalQuality;
                    WlanFreeMemory(conn);
                    break;
                }
            }
            WlanFreeMemory(list);
        }
    }
    st.online = false;
    if (!nlm)
        CoCreateInstance(kCLSID_NetworkListManager, nullptr, CLSCTX_ALL, kIID_INetworkListManager,
                         (void**)&nlm);
    if (nlm) {
        NLM_CONNECTIVITY c = NLM_CONNECTIVITY_DISCONNECTED;
        if (SUCCEEDED(nlm->GetConnectivity(&c))) {
            st.online = (c & (NLM_CONNECTIVITY_IPV4_INTERNET | NLM_CONNECTIVITY_IPV6_INTERNET |
                              NLM_CONNECTIVITY_IPV4_LOCALNETWORK | NLM_CONNECTIVITY_IPV6_LOCALNETWORK)) != 0;
        }
    }
}

static void PollBluetoothOnce(SlowStatus& st, bool detailed) {
    PERF();
    BLUETOOTH_FIND_RADIO_PARAMS rp{sizeof(rp)};
    HANDLE radio = nullptr;
    HBLUETOOTH_RADIO_FIND rf = BluetoothFindFirstRadio(&rp, &radio);
    st.btRadio = rf != nullptr;
    if (radio) CloseHandle(radio);
    if (rf) BluetoothFindRadioClose(rf);

    st.btConnected = 0;
    if (!st.btRadio) {
        if (detailed) st.btDevices.clear();
        return;
    }

    BLUETOOTH_DEVICE_SEARCH_PARAMS sp{sizeof(sp)};
    sp.fReturnConnected = TRUE;
    sp.fReturnAuthenticated = detailed ? TRUE : FALSE;
    sp.fReturnRemembered = detailed ? TRUE : FALSE;
    sp.fReturnUnknown = FALSE;
    sp.fIssueInquiry = FALSE;

    BLUETOOTH_DEVICE_INFO di{sizeof(di)};
    HBLUETOOTH_DEVICE_FIND df = BluetoothFindFirstDevice(&sp, &di);
    if (!df) {
        if (detailed) st.btDevices.clear();
        return;
    }

    if (detailed) {
        std::vector<BtDeviceStatus> devices;
        do {
            if (di.fConnected || di.fRemembered || di.fAuthenticated) {
                BtDeviceStatus item;
                item.name = di.szName[0] ? di.szName : L"Unbekanntes Gerät";
                item.address = di.Address.ullLong;
                item.connected = di.fConnected != FALSE;
                item.cod = di.ulClassofDevice;
                auto existing = std::find_if(devices.begin(), devices.end(),
                    [&](const BtDeviceStatus& d) {
                        return item.address ? d.address == item.address
                                            : (!d.address && d.name == item.name);
                    });
                if (existing != devices.end()) {
                    existing->connected = existing->connected || item.connected;
                    if (!existing->cod) existing->cod = item.cod;
                } else {
                    devices.push_back(std::move(item));
                }
            }
            di.dwSize = sizeof(di);
        } while (BluetoothFindNextDevice(df, &di));
        BluetoothFindDeviceClose(df);
        std::sort(devices.begin(), devices.end(), [](const BtDeviceStatus& a, const BtDeviceStatus& b) {
            if (a.connected != b.connected) return a.connected;
            if (a.name != b.name) return a.name < b.name;
            return a.address < b.address;
        });
        st.btConnected = static_cast<int>(std::count_if(devices.begin(), devices.end(),
            [](const BtDeviceStatus& d) { return d.connected; }));
        st.btDevices.swap(devices);
    } else {
        do {
            if (di.fConnected) st.btConnected++;
            di.dwSize = sizeof(di);
        } while (BluetoothFindNextDevice(df, &di));
        BluetoothFindDeviceClose(df);
    }
}

static void PollDiskOnce(const std::wstring& drive, SlowStatus& st) {
    ULARGE_INTEGER freeAvail{}, total{};
    std::wstring root = drive + L"\\";
    st.diskValid = GetDiskFreeSpaceExW(root.c_str(), &freeAvail, &total, nullptr) != 0;
    st.diskFree = freeAvail.QuadPart;
}

// Netzwerkzaehler werden im Worker abgefragt. Puffer und Hash-Tabellen bleiben
// zwischen den Messungen erhalten, statt alle 500 ms neu alloziert zu werden.
static bool PollNetworkOnce(std::vector<ULONG>& storage,
                            std::unordered_map<DWORD, NetIfCounterSnapshot>& previous,
                            std::unordered_map<DWORD, NetIfCounterSnapshot>& current,
                            ULONGLONG& lastTick,
                            SlowStatus& st) {
    PERF();
    ULONG requiredBytes = 0;
    DWORD result = GetIfTable(nullptr, &requiredBytes, FALSE);
    if (result != ERROR_INSUFFICIENT_BUFFER || requiredBytes < offsetof(MIB_IFTABLE, table))
        return false;

    size_t requiredWords = (requiredBytes + sizeof(ULONG) - 1) / sizeof(ULONG);
    if (storage.size() < requiredWords) storage.resize(requiredWords);

    PMIB_IFTABLE table = nullptr;
    for (int attempt = 0; attempt < 3; ++attempt) {
        ULONG availableBytes = static_cast<ULONG>(storage.size() * sizeof(ULONG));
        table = reinterpret_cast<PMIB_IFTABLE>(storage.data());
        result = GetIfTable(table, &availableBytes, FALSE);
        if (result == NO_ERROR) break;
        table = nullptr;
        if (result != ERROR_INSUFFICIENT_BUFFER || availableBytes <= storage.size() * sizeof(ULONG))
            return false;
        storage.resize((availableBytes + sizeof(ULONG) - 1) / sizeof(ULONG));
    }
    if (result != NO_ERROR || !table) return false;

    current.clear();
    current.reserve(table->dwNumEntries);
    ULONGLONG inDelta = 0, outDelta = 0;
    for (DWORD i = 0; i < table->dwNumEntries; ++i) {
        const MIB_IFROW& row = table->table[i];
        if (row.dwType == MIB_IF_TYPE_LOOPBACK ||
            row.dwAdminStatus != MIB_IF_ADMIN_STATUS_UP ||
            row.dwOperStatus != MIB_IF_OPER_STATUS_OPERATIONAL)
            continue;

        const NetIfCounterSnapshot snapshot{row.dwInOctets, row.dwOutOctets};
        auto it = previous.find(row.dwIndex);
        if (it != previous.end()) {
            // DWORD-Subtraktion bildet den Zaehler-Wrap modulo 2^32 ab.
            inDelta += static_cast<DWORD>(snapshot.inOctets - it->second.inOctets);
            outDelta += static_cast<DWORD>(snapshot.outOctets - it->second.outOctets);
        }
        current.emplace(row.dwIndex, snapshot);
    }

    const ULONGLONG now = GetTickCount64();
    if (lastTick && now > lastTick) {
        const double seconds = (now - lastTick) / 1000.0;
        st.down = static_cast<double>(inDelta) / seconds;
        st.up = static_cast<double>(outDelta) / seconds;
    } else {
        st.down = 0.0;
        st.up = 0.0;
    }
    previous.swap(current);
    current.clear();  // behaelt die Kapazitaet fuer den naechsten Durchlauf
    lastTick = now;
    return true;
}

static void PollSystemDrivesOnce(SlowStatus& st) {
    PERF();
    DWORD oldMode = 0;
    const BOOL changedErrorMode = SetThreadErrorMode(SEM_FAILCRITICALERRORS, &oldMode);

    std::vector<DriveStatus> result;
    const DWORD required = GetLogicalDriveStringsW(0, nullptr);
    std::vector<wchar_t> drives(required ? required + 1 : 2, L'\0');
    if (required && GetLogicalDriveStringsW(static_cast<DWORD>(drives.size()), drives.data())) {
        for (const wchar_t* d = drives.data(); *d; d += wcslen(d) + 1) {
            const UINT type = GetDriveTypeW(d);
            if (type != DRIVE_FIXED && type != DRIVE_REMOVABLE) continue;

            ULARGE_INTEGER freeAvail{}, total{};
            if (!GetDiskFreeSpaceExW(d, &freeAvail, &total, nullptr) || !total.QuadPart) continue;

            wchar_t label[MAX_PATH] = L"";
            GetVolumeInformationW(d, label, ARRAYSIZE(label), nullptr, nullptr, nullptr, nullptr, 0);
            DriveStatus item;
            item.root = d;
            item.name = item.root.substr(0, 2);
            if (label[0]) item.name += std::wstring(L"  ") + label;
            item.freeBytes = freeAvail.QuadPart;
            item.totalBytes = total.QuadPart;
            result.push_back(std::move(item));
        }
    }
    st.drives.swap(result);  // auch entfernte Datentraeger aus dem Cache entfernen
    if (changedErrorMode) SetThreadErrorMode(oldMode, nullptr);
}

static DWORD WINAPI StatusPollThread(LPVOID) {
    const HRESULT comInit = CoInitializeEx(nullptr, COINIT_MULTITHREADED);
    HANDLE wlan = nullptr;
    INetworkListManager* nlm = nullptr;
    SlowStatus cur;
    ULONGLONG nextWifi = 0, nextBt = 0, nextDisk = 0, nextNet = 0, nextDrives = 0;
    ULONGLONG lastNetTick = 0;
    std::vector<ULONG> netTableStorage;
    std::unordered_map<DWORD, NetIfCounterSnapshot> previousNetCounters, currentNetCounters;
    std::wstring lastDrive;
    HANDLE hs[2] = {g_pollStop, g_pollWake};
    for (;;) {
        PollDemand d;
        {
            PollLockGuard lk;
            d = g_pollDemand;
        }
        bool force = InterlockedExchange(&g_pollKick, 0) != 0;
        if (force) nextWifi = nextBt = nextDisk = nextNet = nextDrives = 0;
        if (d.drive != lastDrive) {
            lastDrive = d.drive;
            nextDisk = 0;
        }
        ULONGLONG now = GetTickCount64();
        ULONGLONG wake = (ULONGLONG)-1;
        auto due = [&](bool want, ULONGLONG& next, ULONGLONG period) -> bool {
            if (!want) { next = 0; return false; }  // nicht gebraucht: beim naechsten Bedarf sofort abfragen
            bool run = now >= next;
            if (run) next = now + period;
            if (next < wake) wake = next;
            return run;
        };
        SlowStatus n = cur;
        if (due(d.wifi, nextWifi, d.wifiLive ? 1000 : 2000)) PollWifiOnce(wlan, nlm, n);
        if (due(d.bt, nextBt, d.btLive ? 1000 : 10000)) PollBluetoothOnce(n, d.btLive);
        if (due(d.disk, nextDisk, 10000)) PollDiskOnce(d.drive, n);
        if (due(d.netSpeed, nextNet, 1000)) {
            if (!PollNetworkOnce(netTableStorage, previousNetCounters, currentNetCounters, lastNetTick, n)) {
                n.down = n.up = 0.0;
                previousNetCounters.clear();
                currentNetCounters.clear();
                lastNetTick = 0;
            }
        } else if (!d.netSpeed) {
            previousNetCounters.clear();
            currentNetCounters.clear();
            lastNetTick = 0;
            n.down = n.up = 0.0;
        }
        if (due(d.systemDrives, nextDrives, 10000)) PollSystemDrivesOnce(n);

        if (force || !(n == cur)) {
            cur = n;
            {
                PollLockGuard lk;
                g_pollResult = n;
            }
            // hoechstens eine Meldung gleichzeitig unterwegs
            if (g_pollTarget && InterlockedExchange(&g_pollPosted, 1) == 0 &&
                !PostMessageW(g_pollTarget, WM_TMB_STATUS, 0, 0))
                InterlockedExchange(&g_pollPosted, 0);
        }

        DWORD timeout = INFINITE;  // nichts gebraucht: schlafen, bis sich der Bedarf aendert
        if (wake != (ULONGLONG)-1) {
            ULONGLONG t = GetTickCount64();
            ULONGLONG ms = wake > t ? wake - t : 0;
            if (ms < 50) ms = 50;
            timeout = (DWORD)ms;
        }
        if (WaitForMultipleObjects(2, hs, FALSE, timeout) == WAIT_OBJECT_0) break;
    }
    if (wlan) WlanCloseHandle(wlan, nullptr);
    if (nlm) nlm->Release();
    if (SUCCEEDED(comInit)) CoUninitialize();
    return 0;
}

// UI-Thread: aktuellen Bedarf veroeffentlichen (idle = nichts abfragen, z. B. bei Vollbild)
void PublishPollDemand(bool idle = false) {
    PollDemand d;
    if (!idle) {
        bool ctl = MenuOpen(ACT_CONTROL);
        d.wifi = g_s.wifi || MenuOpen(ACT_WIFI) || ctl;
        d.wifiLive = MenuOpen(ACT_WIFI) || ctl;
        d.bt = g_s.bluetooth || MenuOpen(ACT_BLUETOOTH) || ctl;
        d.btLive = MenuOpen(ACT_BLUETOOTH);
        d.disk = g_s.disk;
        if (d.disk) d.drive = DriveName();
        d.netSpeed = g_s.netSpeed || MenuOpen(ACT_SYSTEM);
        d.systemDrives = MenuOpen(ACT_SYSTEM);
    }
    bool changed;
    {
        PollLockGuard lk;
        changed = !(d == g_pollDemand);
        if (changed) g_pollDemand = d;
    }
    if (changed && g_pollWake) SetEvent(g_pollWake);
}

void PollKick() {
    InterlockedExchange(&g_pollKick, 1);
    if (g_pollWake) SetEvent(g_pollWake);
}

// UI-Thread: letzten Stand des Pollers uebernehmen
void ApplySlowStatus() {
    SlowStatus r;
    {
        PollLockGuard lk;
        r = g_pollResult;
    }
    g_st.wifi = r.wifi;
    g_st.signal = r.signal;
    g_st.online = r.online;
    g_st.btRadio = r.btRadio;
    g_st.btConnected = r.btConnected;
    g_btDevices = r.btDevices;
    g_st.diskValid = r.diskValid;
    g_st.diskFree = r.diskFree;
    g_st.down = r.down;
    g_st.up = r.up;
    g_systemDrives = r.drives;
}

bool StartStatusPoller(HWND target) {
    g_pollTarget = target;
    g_pollStop = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!g_pollStop) goto fail;
    g_pollWake = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    if (!g_pollWake) goto fail;
    g_pollThread = CreateThread(nullptr, 0, StatusPollThread, nullptr, 0, nullptr);
    if (!g_pollThread) goto fail;
    return true;

fail:
    g_pollTarget = nullptr;
    if (g_pollStop) { CloseHandle(g_pollStop); g_pollStop = nullptr; }
    if (g_pollWake) { CloseHandle(g_pollWake); g_pollWake = nullptr; }
    return false;
}

void StopStatusPoller() {
    if (g_pollStop) SetEvent(g_pollStop);
    if (g_pollThread) {
        // Keine Synchronisations-Handles freigeben, solange der Worker sie noch nutzt.
        // Ein endlicher Timeout mit anschliessendem CloseHandle waere ein Unload-Race.
        DWORD waitResult = WAIT_OBJECT_0;
        while ((waitResult = WaitForSingleObject(g_pollThread, INFINITE)) != WAIT_OBJECT_0) {
            // Fail-closed: niemals den Mod-Code entladen, solange der Worker noch laufen koennte.
            Wh_Log(L"[Top Menu Bar] Status poller wait failed (%lu); retrying shutdown",
                   GetLastError());
            Sleep(100);
        }
        CloseHandle(g_pollThread);
        g_pollThread = nullptr;
    }
    g_pollTarget = nullptr;
    if (g_pollStop) { CloseHandle(g_pollStop); g_pollStop = nullptr; }
    if (g_pollWake) { CloseHandle(g_pollWake); g_pollWake = nullptr; }
}

void UpdateStatus() {
    PERF();
    g_tickCount++;

    if (g_s.battery || MenuOpen(ACT_BATTERY) || MenuOpen(ACT_CONTROL)) {
        SYSTEM_POWER_STATUS sps{};
        if (GetSystemPowerStatus(&sps)) {
            g_st.hasBattery = !(sps.BatteryFlag & 128) && sps.BatteryFlag != 255;
            g_st.battery = sps.BatteryLifePercent <= 100 ? sps.BatteryLifePercent : 0;
            g_st.charging = sps.ACLineStatus == 1;
            g_st.saver = (sps.SystemStatusFlag & 1) != 0 || g_saverNotif[0] || g_saverNotif[1];
            g_st.batteryTime = sps.BatteryLifeTime;
        }
    }

    // WLAN, Bluetooth und Laufwerk werden vom Status-Poller-Thread abgefragt (siehe StatusPollThread).

    const bool needVolume = g_s.volume || MenuOpen(ACT_VOLUME) || MenuOpen(ACT_CONTROL);
    const bool needAudio = needVolume || g_s.mediaButtons || g_s.outputIcon;
    if (needAudio) RefreshAudioEndpointCache(false, needVolume);
    else if (g_audioDevice || g_audioEndpoint) {
        ReleaseCachedAudioEndpoint();
        g_nextAudioDeviceCheck = 0;
    }

    if (g_s.volume || MenuOpen(ACT_VOLUME) || MenuOpen(ACT_CONTROL)) {
        g_st.hasAudio = false;
        if (g_audioEndpoint) {
            BOOL muted = FALSE;
            if (SUCCEEDED(g_audioEndpoint->GetMasterVolumeLevelScalar(&g_st.volume)) &&
                SUCCEEDED(g_audioEndpoint->GetMute(&muted))) {
                g_st.hasAudio = true;
                g_st.muted = muted != FALSE;
            } else {
                // Ungueltiges COM-Interface verwerfen; der Cache aktiviert es beim naechsten Check neu.
                g_audioEndpoint->Release();
                g_audioEndpoint = nullptr;
            }
        }
    }

    if (g_s.mediaButtons || g_s.outputIcon) UpdateMediaState(g_audioDevice);
    else { g_st.playing = false; g_st.devKind = 0; }

    if (g_s.cpu || MenuOpen(ACT_SYSTEM)) {
        FILETIME fi, fk, fu;
        if (GetSystemTimes(&fi, &fk, &fu)) {
            ULONGLONG i = FtToU(fi), k = FtToU(fk), u = FtToU(fu);
            ULONGLONG di = i - g_lastIdle, dt = (k - g_lastKernel) + (u - g_lastUser);
            if (g_lastKernel && dt) g_st.cpu = (int)(100.0 * (1.0 - (double)di / dt) + 0.5);
            if (g_st.cpu < 0) g_st.cpu = 0;
            if (g_st.cpu > 100) g_st.cpu = 100;
            g_lastIdle = i; g_lastKernel = k; g_lastUser = u;
        }
    }

    if (g_s.ram || MenuOpen(ACT_SYSTEM)) {
        MEMORYSTATUSEX ms{sizeof(ms)};
        if (GlobalMemoryStatusEx(&ms)) {
            g_st.ram = (int)ms.dwMemoryLoad;
            g_st.ramTotal = ms.ullTotalPhys;
            g_st.ramAvailable = ms.ullAvailPhys;
        }
    }

    if (g_s.keyboard) {
        static DWORD s_lastKeyboardThread = 0;
        static HKL s_lastKeyboardLayout = nullptr;
        HWND fg = GetForegroundWindow();
        DWORD tid = fg ? GetWindowThreadProcessId(fg, nullptr) : 0;
        HKL hkl = GetKeyboardLayout(tid);
        if (tid != s_lastKeyboardThread || hkl != s_lastKeyboardLayout) {
            s_lastKeyboardThread = tid;
            s_lastKeyboardLayout = hkl;
            LANGID lang = LOWORD((UINT_PTR)hkl);
            wchar_t loc[LOCALE_NAME_MAX_LENGTH] = L"";
            wchar_t iso[16] = L"";
            if (LCIDToLocaleName(MAKELCID(lang, SORT_DEFAULT), loc, LOCALE_NAME_MAX_LENGTH, 0) &&
                GetLocaleInfoEx(loc, LOCALE_SISO639LANGNAME, iso, ARRAYSIZE(iso))) {
                for (wchar_t* c = iso; *c; c++) *c = towupper(*c);
                g_st.kbd = iso;
            }
        }
    }

}

// ======================================================================
// AppBar
// ======================================================================
void PositionAppBar(HWND h) {
    BarWin* b = BarOf(h);
    RECT mr;
    if (!b || !MonitorRect(b->device, mr)) {
        MONITORINFO mi{sizeof(mi)};
        GetMonitorInfoW(MonitorFromPoint({0, 0}, MONITOR_DEFAULTTOPRIMARY), &mi);
        mr = mi.rcMonitor;
    }
    int ht = MulDiv(g_s.height, ScaledDpi(h), 96);

    // Ausgeblendete und per Maus eingeblendete Leisten bleiben abgemeldet:
    // Peek ist ein Overlay und reserviert keinen Platz für sich.
    if (b && b->hidden) {
        MoveWindow(h, mr.left, mr.top + b->slideOff, mr.right - mr.left, ht, FALSE);
        if (b->trig)
            SetWindowPos(b->trig, HWND_TOPMOST, mr.left, mr.top, mr.right - mr.left, 2, SWP_NOACTIVATE);
        return;
    }

    APPBARDATA abd{sizeof(abd)};
    abd.hWnd = h;
    abd.uEdge = ABE_TOP;
    abd.rc = mr;
    abd.rc.bottom = abd.rc.top + ht;
    SHAppBarMessage(ABM_QUERYPOS, &abd);
    abd.rc.bottom = abd.rc.top + ht;
    SHAppBarMessage(ABM_SETPOS, &abd);

    MoveWindow(h, abd.rc.left, abd.rc.top, abd.rc.right - abd.rc.left, ht, FALSE);
}

// ======================================================================
// Zeichnen
// ======================================================================
// ======================================================================
// Vektor-Icons für den macOS-Stil (eigene Zeichnungen, geglättet mit GDI+)
// ======================================================================
Gdiplus::Color GpCol(COLORREF c, int a = 255) {
    return Gdiplus::Color((BYTE)a, GetRValue(c), GetGValue(c), GetBValue(c));
}

void AddRoundRect(Gdiplus::GraphicsPath& p, float x, float y, float w, float h, float r) {
    float d = 2 * r;
    if (d > w) d = w;
    if (d > h) d = h;
    p.AddArc(x, y, d, d, 180, 90);
    p.AddArc(x + w - d, y, d, d, 270, 90);
    p.AddArc(x + w - d, y + h - d, d, d, 0, 90);
    p.AddArc(x, y + h - d, d, d, 90, 90);
    p.CloseFigure();
}

void SetupGraphics(Gdiplus::Graphics& g) {
    g.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
    g.SetPixelOffsetMode(Gdiplus::PixelOffsetModeHalf);
}

// Akku: liegendes, abgerundetes Rechteck mit Füllstand (Breite ≈ 25 * s)
void IconBattery(HDC dc, float x, float cy, float s, int pct, bool charging, COLORREF fg,
                 COLORREF fill, COLORREF bg) {
    Gdiplus::Graphics g(dc);
    SetupGraphics(g);
    float w = 23 * s, h = 11.5f * s, y = cy - h / 2;
    Gdiplus::GraphicsPath body;
    AddRoundRect(body, x, y, w, h, 3.3f * s);
    Gdiplus::Pen outline(GpCol(fg, 115), 1.0f * s);
    g.DrawPath(&outline, &body);
    float in = 1.8f * s;
    float fw = (w - 2 * in) * (pct < 0 ? 0 : (pct > 100 ? 100 : pct)) / 100.f;
    if (fw > 0.5f) {
        Gdiplus::GraphicsPath lvl;
        AddRoundRect(lvl, x + in, y + in, fw, h - 2 * in, 1.9f * s);
        Gdiplus::SolidBrush fb(GpCol(fill));
        g.FillPath(&fb, &lvl);
    }
    Gdiplus::GraphicsPath nub;
    AddRoundRect(nub, x + w + 1.0f * s, cy - 2.1f * s, 1.7f * s, 4.2f * s, 0.8f * s);
    Gdiplus::SolidBrush nb(GpCol(fg, 115));
    g.FillPath(&nb, &nub);
    if (charging) {
        float cx = x + w / 2;
        Gdiplus::PointF bolt[] = {
            {cx + 1.0f * s, cy - 5.0f * s}, {cx - 3.0f * s, cy + 0.8f * s}, {cx - 0.3f * s, cy + 0.8f * s},
            {cx - 1.0f * s, cy + 5.0f * s}, {cx + 3.0f * s, cy - 0.8f * s}, {cx + 0.3f * s, cy - 0.8f * s}};
        Gdiplus::SolidBrush bb(GpCol(fg));
        Gdiplus::Pen bp(GpCol(bg), 1.0f * s);
        g.DrawPolygon(&bp, bolt, 6);
        g.FillPolygon(&bb, bolt, 6);
    }
}

// WLAN: Punkt mit drei Bögen darüber (Breite ≈ 19 * s), bars = 0..3
void IconWifi(HDC dc, float cx, float cy, float s, int bars, COLORREF fg) {
    // eigenes Design: kleiner Sektor unten, darüber zwei Bögen mit runden Enden
    Gdiplus::Graphics g(dc);
    SetupGraphics(g);
    // mehr Abstand zwischen den Bögen und etwas höher → wirkt nicht gestaucht
    float apex = cy + 7.0f * s;
    {
        float r = 3.6f * s;
        Gdiplus::SolidBrush b(GpCol(fg, bars >= 1 ? 255 : 70));
        g.FillPie(&b, cx - r, apex - r, 2 * r, 2 * r, 224.0f, 92.0f);
    }
    const float radii[2] = {7.3f, 11.6f};
    for (int i = 0; i < 2; i++) {
        float r = radii[i] * s;
        Gdiplus::Pen p(GpCol(fg, bars >= i + 2 ? 255 : 70), 2.2f * s);
        p.SetStartCap(Gdiplus::LineCapRound);
        p.SetEndCap(Gdiplus::LineCapRound);
        g.DrawArc(&p, cx - r, apex - r, 2 * r, 2 * r, 228.0f, 84.0f);
    }
    if (bars == 0) {  // getrennt: Schrägstrich
        Gdiplus::Pen p(GpCol(fg), 1.5f * s);
        p.SetStartCap(Gdiplus::LineCapRound);
        p.SetEndCap(Gdiplus::LineCapRound);
        g.DrawLine(&p, cx - 7.5f * s, cy - 5.5f * s, cx + 7.5f * s, cy + 7.0f * s);
    }
}

// LAN: drei verbundene Knoten (Breite ≈ 14 * s)
void IconEthernet(HDC dc, float x, float cy, float s, COLORREF fg) {
    Gdiplus::Graphics g(dc);
    SetupGraphics(g);
    Gdiplus::Pen p(GpCol(fg), 1.3f * s);
    float tx = x + 7 * s, ty = cy - 4.2f * s, lx = x + 2.4f * s, rx = x + 11.6f * s, by = cy + 4.2f * s;
    g.DrawLine(&p, tx, ty, tx, cy);
    g.DrawLine(&p, lx, cy, rx, cy);
    g.DrawLine(&p, lx, cy, lx, by);
    g.DrawLine(&p, rx, cy, rx, by);
    Gdiplus::SolidBrush b(GpCol(fg));
    float sq = 4.2f * s;
    float pts[3][2] = {{tx, ty}, {lx, by}, {rx, by}};
    for (auto& c : pts) {
        Gdiplus::GraphicsPath box;
        AddRoundRect(box, c[0] - sq / 2, c[1] - sq / 2, sq, sq, 1.1f * s);
        g.FillPath(&b, &box);
    }
}

// Lautsprecher mit Schallwellen (Breite ≈ 19 * s), level = 0 (stumm) .. 3
void IconVolume(HDC dc, float x, float cy, float s, int level, COLORREF fg) {
    // eigenes Design: Lautsprecher mit weichen Ecken, Wellen mit runden Enden
    Gdiplus::Graphics g(dc);
    SetupGraphics(g);
    Gdiplus::PointF sp[] = {{x + 0.6f * s, cy - 2.4f * s}, {x + 3.4f * s, cy - 2.4f * s}, {x + 7.0f * s, cy - 5.6f * s},
                            {x + 7.0f * s, cy + 5.6f * s}, {x + 3.4f * s, cy + 2.4f * s}, {x + 0.6f * s, cy + 2.4f * s}};
    Gdiplus::SolidBrush b(GpCol(fg));
    Gdiplus::Pen edge(GpCol(fg), 1.0f * s);
    edge.SetLineJoin(Gdiplus::LineJoinRound);
    g.FillPolygon(&b, sp, 6);
    g.DrawPolygon(&edge, sp, 6);
    if (level == 0) {
        Gdiplus::Pen p(GpCol(fg), 1.4f * s);
        p.SetStartCap(Gdiplus::LineCapRound);
        p.SetEndCap(Gdiplus::LineCapRound);
        float ox = x + 10.6f * s;
        g.DrawLine(&p, ox, cy - 2.8f * s, ox + 5.6f * s, cy + 2.8f * s);
        g.DrawLine(&p, ox, cy + 2.8f * s, ox + 5.6f * s, cy - 2.8f * s);
        return;
    }
    float wx = x + 7.0f * s;
    for (int i = 0; i < 3; i++) {
        float r = (3.6f + 3.1f * i) * s;
        Gdiplus::Pen p(GpCol(fg, i < level ? 255 : 65), 1.45f * s);
        p.SetStartCap(Gdiplus::LineCapRound);
        p.SetEndCap(Gdiplus::LineCapRound);
        g.DrawArc(&p, wx - r, cy - r, 2 * r, 2 * r, -44.0f, 88.0f);
    }
}

// Kopfhörer im macOS-Stil (Breite ≈ 17 * s): Bügel + zwei gefüllte Ohrmuscheln
void IconHeadphones(HDC dc, float x, float cy, float s, COLORREF fg) {
    Gdiplus::Graphics g(dc);
    SetupGraphics(g);
    float cx = x + 8.5f * s, r = 6.4f * s, ay = cy + 0.8f * s;
    Gdiplus::Pen p(GpCol(fg), 1.6f * s);
    p.SetStartCap(Gdiplus::LineCapRound);
    p.SetEndCap(Gdiplus::LineCapRound);
    g.DrawArc(&p, cx - r, ay - r, 2 * r, 2 * r, 180.0f, 180.0f);
    Gdiplus::SolidBrush b(GpCol(fg));
    float cw = 3.6f * s, ch = 6.4f * s;
    Gdiplus::GraphicsPath left, right;
    AddRoundRect(left, cx - r - cw / 2, ay - 0.6f * s, cw, ch, 1.5f * s);
    AddRoundRect(right, cx + r - cw / 2, ay - 0.6f * s, cw, ch, 1.5f * s);
    g.FillPath(&b, &left);
    g.FillPath(&b, &right);
}

// Lautsprecher-Box im macOS-Stil (Breite ≈ 11 * s): Gehäuse mit Hochtöner und Tieftöner
void IconSpeakerBox(HDC dc, float x, float cy, float s, COLORREF fg) {
    Gdiplus::Graphics g(dc);
    SetupGraphics(g);
    float w = 10.0f * s, h = 14.0f * s;
    Gdiplus::GraphicsPath body;
    AddRoundRect(body, x + 0.5f * s, cy - h / 2, w, h, 2.2f * s);
    Gdiplus::Pen p(GpCol(fg), 1.4f * s);
    g.DrawPath(&p, &body);
    Gdiplus::SolidBrush b(GpCol(fg));
    float tw = 2.0f * s;
    g.FillEllipse(&b, x + 0.5f * s + w / 2 - tw / 2, cy - h / 2 + 2.6f * s, tw, tw);
    float wr = 2.3f * s, wy = cy + 2.4f * s;
    Gdiplus::Pen wp(GpCol(fg), 1.3f * s);
    g.DrawEllipse(&wp, x + 0.5f * s + w / 2 - wr, wy - wr, 2 * wr, 2 * wr);
}

// Monitor / HDMI-Gerät im macOS-Stil (Breite ≈ 16 * s)
void IconDisplay(HDC dc, float x, float cy, float s, COLORREF fg) {
    Gdiplus::Graphics g(dc);
    SetupGraphics(g);
    Gdiplus::GraphicsPath scr;
    AddRoundRect(scr, x + 0.7f * s, cy - 6.0f * s, 14.6f * s, 9.6f * s, 1.8f * s);
    Gdiplus::Pen p(GpCol(fg), 1.4f * s);
    g.DrawPath(&p, &scr);
    Gdiplus::Pen st(GpCol(fg), 1.5f * s);
    st.SetStartCap(Gdiplus::LineCapRound);
    st.SetEndCap(Gdiplus::LineCapRound);
    g.DrawLine(&st, x + 8.0f * s, cy + 3.6f * s, x + 8.0f * s, cy + 6.0f * s);
    g.DrawLine(&st, x + 5.0f * s, cy + 6.2f * s, x + 11.0f * s, cy + 6.2f * s);
}

// Line-Out im macOS-Stil (Breite ≈ 13 * s): Klinkenstecker mit Kabel
void IconLineOut(HDC dc, float x, float cy, float s, COLORREF fg) {
    Gdiplus::Graphics g(dc);
    SetupGraphics(g);
    Gdiplus::SolidBrush b(GpCol(fg));
    Gdiplus::Pen p(GpCol(fg), 1.4f * s);
    p.SetStartCap(Gdiplus::LineCapRound);
    p.SetEndCap(Gdiplus::LineCapRound);
    g.DrawLine(&p, x + 0.6f * s, cy, x + 2.4f * s, cy);                      // Kabel
    Gdiplus::GraphicsPath grip;
    AddRoundRect(grip, x + 2.4f * s, cy - 3.4f * s, 4.2f * s, 6.8f * s, 1.3f * s);
    g.FillPath(&b, &grip);                                                  // Griff
    Gdiplus::GraphicsPath barrel;
    AddRoundRect(barrel, x + 6.6f * s, cy - 1.7f * s, 3.0f * s, 3.4f * s, 0.6f * s);
    g.DrawPath(&p, &barrel);                                                // Hülse
    Gdiplus::GraphicsPath tip;
    AddRoundRect(tip, x + 9.6f * s, cy - 1.0f * s, 3.2f * s, 2.0f * s, 1.0f * s);
    g.FillPath(&b, &tip);                                                   // Spitze
}

// Digital / S-PDIF im macOS-Stil (Breite ≈ 12 * s): Toslink-Stecker
void IconDigital(HDC dc, float x, float cy, float s, COLORREF fg) {
    Gdiplus::Graphics g(dc);
    SetupGraphics(g);
    Gdiplus::Pen p(GpCol(fg), 1.4f * s);
    p.SetLineJoin(Gdiplus::LineJoinRound);
    Gdiplus::GraphicsPath body;
    AddRoundRect(body, x + 0.7f * s, cy - 5.2f * s, 10.6f * s, 10.4f * s, 2.0f * s);
    g.DrawPath(&p, &body);
    Gdiplus::SolidBrush b(GpCol(fg));
    Gdiplus::GraphicsPath core;
    AddRoundRect(core, x + 3.7f * s, cy - 2.0f * s, 4.6f * s, 4.0f * s, 0.9f * s);
    g.FillPath(&b, &core);
    g.DrawLine(&p, x + 4.2f * s, cy - 5.2f * s, x + 4.2f * s, cy - 3.4f * s);  // Kerbe
    g.DrawLine(&p, x + 7.8f * s, cy - 5.2f * s, x + 7.8f * s, cy - 3.4f * s);
}

// Netzwerk / Remote-Gerät im macOS-Stil (Breite ≈ 14 * s): Globus
void IconRemote(HDC dc, float x, float cy, float s, COLORREF fg) {
    Gdiplus::Graphics g(dc);
    SetupGraphics(g);
    Gdiplus::Pen p(GpCol(fg), 1.3f * s);
    float cx = x + 7.0f * s, r = 6.2f * s;
    g.DrawEllipse(&p, cx - r, cy - r, 2 * r, 2 * r);
    g.DrawEllipse(&p, cx - 2.9f * s, cy - r, 5.8f * s, 2 * r);
    g.DrawLine(&p, cx - r, cy, cx + r, cy);
}

// Hörer (Telefon) im macOS-Stil (Breite ≈ 15 * s): flacher Bügel mit Hör- und Sprechmuschel
void IconHandset(HDC dc, float x, float cy, float s, COLORREF fg) {
    Gdiplus::Graphics g(dc);
    SetupGraphics(g);
    float cx = x + 7.5f * s, r = 8.0f * s, ay = cy + 5.8f * s;
    Gdiplus::Pen p(GpCol(fg), 2.0f * s);
    p.SetStartCap(Gdiplus::LineCapRound);
    p.SetEndCap(Gdiplus::LineCapRound);
    g.DrawArc(&p, cx - r, ay - r, 2 * r, 2 * r, 228.0f, 84.0f);
    Gdiplus::SolidBrush b(GpCol(fg));
    float pw = 4.2f * s, ph = 3.4f * s;
    float ex = r * 0.669f;  // |cos/sin| der Bogenenden (228° / 312°)
    float ey = r * 0.743f;
    Gdiplus::GraphicsPath l, rr;
    AddRoundRect(l, cx - ex - pw / 2, ay - ey - 0.4f * s, pw, ph, 1.2f * s);
    AddRoundRect(rr, cx + ex - pw / 2, ay - ey - 0.4f * s, pw, ph, 1.2f * s);
    g.FillPath(&b, &l);
    g.FillPath(&b, &rr);
}

// Breite (in DIP) und Zeichenfunktion des Gerätesymbols (macOS-Stil)
static float DevShapeW(int kind) {
    switch (kind) {
    case 1: return 17;
    case 3: return 16;
    case 4: return 13;
    case 5: return 12;
    case 6: return 14;
    case 7: return 15;
    default: return 11;
    }
}

void DrawDevShape(HDC dc, int kind, float x, float cy, float s, COLORREF fg) {
    switch (kind) {
    case 1: IconHeadphones(dc, x, cy, s, fg); break;
    case 3: IconDisplay(dc, x, cy, s, fg); break;
    case 4: IconLineOut(dc, x, cy, s, fg); break;
    case 5: IconDigital(dc, x, cy, s, fg); break;
    case 6: IconRemote(dc, x, cy, s, fg); break;
    case 7: IconHandset(dc, x, cy, s, fg); break;
    default: IconSpeakerBox(dc, x, cy, s, fg); break;
    }
}

// Medien-Symbole (Breite ≈ 12 * s): 0 = zurück, 1 = Wiedergabe, 2 = Pause, 3 = weiter
void IconMedia(HDC dc, float x, float cy, float s, int kind, COLORREF fg) {
    Gdiplus::Graphics g(dc);
    SetupGraphics(g);
    Gdiplus::SolidBrush b(GpCol(fg));
    Gdiplus::Pen edge(GpCol(fg), 1.0f * s);
    edge.SetLineJoin(Gdiplus::LineJoinRound);
    auto tri = [&](float x1, float y1, float x2, float y2, float x3, float y3) {
        Gdiplus::PointF pts[3] = {{x1, y1}, {x2, y2}, {x3, y3}};
        g.FillPolygon(&b, pts, 3);
        g.DrawPolygon(&edge, pts, 3);
    };
    auto bar = [&](float bx, float bw, float h) {
        Gdiplus::GraphicsPath p;
        AddRoundRect(p, bx, cy - h / 2, bw, h, 0.7f * s);
        g.FillPath(&b, &p);
    };
    switch (kind) {
    case 0:  // |◀
        bar(x + 0.8f * s, 1.8f * s, 9.0f * s);
        tri(x + 11.2f * s, cy - 4.6f * s, x + 11.2f * s, cy + 4.6f * s, x + 3.6f * s, cy);
        break;
    case 1:  // ▶
        tri(x + 1.8f * s, cy - 5.0f * s, x + 1.8f * s, cy + 5.0f * s, x + 10.4f * s, cy);
        break;
    case 2:  // ❚❚
        bar(x + 2.0f * s, 2.4f * s, 10.0f * s);
        bar(x + 7.6f * s, 2.4f * s, 10.0f * s);
        break;
    default:  // ▶|
        tri(x + 0.8f * s, cy - 4.6f * s, x + 0.8f * s, cy + 4.6f * s, x + 8.4f * s, cy);
        bar(x + 9.4f * s, 1.8f * s, 9.0f * s);
        break;
    }
}

// Lupe (Breite ≈ 15 * s)
void IconSearch(HDC dc, float x, float cy, float s, COLORREF fg) {
    Gdiplus::Graphics g(dc);
    SetupGraphics(g);
    float r = 4.7f * s, ccx = x + 6.2f * s, ccy = cy - 1.2f * s;
    Gdiplus::Pen p(GpCol(fg), 1.5f * s);
    g.DrawEllipse(&p, ccx - r, ccy - r, 2 * r, 2 * r);
    Gdiplus::Pen h(GpCol(fg), 1.9f * s);
    h.SetStartCap(Gdiplus::LineCapRound);
    h.SetEndCap(Gdiplus::LineCapRound);
    float d = r * 0.7071f + 0.6f * s;
    g.DrawLine(&h, ccx + d, ccy + d, x + 13.0f * s, cy + 5.4f * s);
}

// zwei Schalter übereinander (Breite ≈ 15 * s)
void IconControl(HDC dc, float x, float cy, float s, COLORREF fg) {
    Gdiplus::Graphics g(dc);
    SetupGraphics(g);
    float w = 13.5f * s, h = 5.6f * s, gap = 2.0f * s;
    for (int i = 0; i < 2; i++) {
        float y = cy - h - gap / 2 + i * (h + gap);
        Gdiplus::GraphicsPath pill;
        AddRoundRect(pill, x, y, w, h, h / 2);
        Gdiplus::Pen p(GpCol(fg), 1.2f * s);
        g.DrawPath(&p, &pill);
        float kd = h - 2.0f * s;
        float kx = i == 0 ? x + w - h + 1.0f * s : x + 1.0f * s;
        Gdiplus::SolidBrush b(GpCol(fg));
        g.FillEllipse(&b, kx, y + 1.0f * s, kd, kd);
    }
}

// kleiner Pfeil nach unten (Breite ≈ 10 * s)
void IconChevron(HDC dc, float x, float cy, float s, COLORREF fg) {
    Gdiplus::Graphics g(dc);
    SetupGraphics(g);
    Gdiplus::Pen p(GpCol(fg), 1.3f * s);
    p.SetStartCap(Gdiplus::LineCapRound);
    p.SetEndCap(Gdiplus::LineCapRound);
    p.SetLineJoin(Gdiplus::LineJoinRound);
    Gdiplus::PointF pts[] = {{x + 1 * s, cy - 2 * s}, {x + 5 * s, cy + 2 * s}, {x + 9 * s, cy - 2 * s}};
    g.DrawLines(&p, pts, 3);
}

// ---------- eigenes Logo (Bilddatei) ----------
// Das eigene Logo wird als Maske gespeichert und immer in der Schriftfarbe gezeichnet
std::vector<BYTE> g_logoMask;  // size * size, 0..255
int g_logoSize = 0;
std::wstring g_logoFor;
bool g_logoOk = false;
HDC g_logoDrawDc = nullptr;
HBITMAP g_logoDrawBitmap = nullptr;
HGDIOBJ g_logoDrawOldBitmap = nullptr;
DWORD* g_logoDrawPixels = nullptr;
int g_logoDrawSize = 0;
COLORREF g_logoDrawColor = 0;
bool g_logoDrawColorValid = false;

void ReleaseLogoDrawSurface() {
    if (g_logoDrawDc && g_logoDrawBitmap) GdiFlush();
    if (g_logoDrawDc && g_logoDrawOldBitmap) {
        HGDIOBJ selected = SelectObject(g_logoDrawDc, g_logoDrawOldBitmap);
        if (!selected || selected == HGDI_ERROR) {
            DeleteDC(g_logoDrawDc);
            g_logoDrawDc = nullptr;
        }
    }
    if (g_logoDrawBitmap) DeleteObject(g_logoDrawBitmap);
    if (g_logoDrawDc) DeleteDC(g_logoDrawDc);
    g_logoDrawDc = nullptr;
    g_logoDrawBitmap = nullptr;
    g_logoDrawOldBitmap = nullptr;
    g_logoDrawPixels = nullptr;
    g_logoDrawSize = 0;
    g_logoDrawColorValid = false;
}

bool LoadLogoMask(const std::wstring& path, int size, std::vector<BYTE>& out) {
    if (path.empty() || size <= 0) return false;
    IWICImagingFactory* f = nullptr;
    if (FAILED(CoCreateInstance(kCLSID_WICImagingFactory, nullptr, CLSCTX_INPROC_SERVER,
                                kIID_IWICImagingFactory, (void**)&f)) || !f)
        return false;
    bool ok = false;
    IWICBitmapDecoder* dec = nullptr;
    IWICBitmapFrameDecode* frame = nullptr;
    IWICBitmapScaler* scaler = nullptr;
    IWICFormatConverter* conv = nullptr;
    std::vector<DWORD> px;
    int bw = 0, bh = 0;
    if (SUCCEEDED(f->CreateDecoderFromFilename(path.c_str(), nullptr, GENERIC_READ,
                                               WICDecodeMetadataCacheOnDemand, &dec)) &&
        SUCCEEDED(dec->GetFrame(0, &frame))) {
        UINT iw = 0, ih = 0;
        frame->GetSize(&iw, &ih);
        if (iw && ih) {
            // erst auf max. 160 px bringen, dort Inhalt suchen
            const int big = 160;
            bw = big, bh = big;
            if (iw > ih) bh = (int)((double)big * ih / iw);
            else bw = (int)((double)big * iw / ih);
            if (bw < 1) bw = 1;
            if (bh < 1) bh = 1;
            if (SUCCEEDED(f->CreateBitmapScaler(&scaler)) &&
                SUCCEEDED(scaler->Initialize(frame, bw, bh, WICBitmapInterpolationModeFant)) &&
                SUCCEEDED(f->CreateFormatConverter(&conv)) &&
                SUCCEEDED(conv->Initialize(scaler, kFmt32bppPBGRA, WICBitmapDitherTypeNone, nullptr, 0,
                                           WICBitmapPaletteTypeCustom))) {
                px.resize((size_t)bw * bh);
                ok = SUCCEEDED(conv->CopyPixels(nullptr, bw * 4, (UINT)(px.size() * 4), (BYTE*)px.data()));
            }
        }
    }
    if (conv) conv->Release();
    if (scaler) scaler->Release();
    if (frame) frame->Release();
    if (dec) dec->Release();
    f->Release();
    if (!ok) return false;

    // Maske: Transparenz – oder bei Bildern ohne Transparenz der Kontrast zum Hintergrund (Ecke)
    std::vector<int> m((size_t)bw * bh);
    bool hasAlpha = false;
    for (DWORD p : px)
        if ((p >> 24) < 250) { hasAlpha = true; break; }
    auto lum = [](DWORD p) { return (int)(((p >> 16) & 255) * 299 + ((p >> 8) & 255) * 587 + (p & 255) * 114) / 1000; };
    int l0 = lum(px[0]);
    for (size_t i = 0; i < px.size(); i++) {
        int v = hasAlpha ? (int)(px[i] >> 24) : std::abs(lum(px[i]) - l0) * 2;
        m[i] = v > 255 ? 255 : v;
    }
    // leeren Rand abschneiden
    int x0 = bw, y0 = bh, x1 = -1, y1 = -1;
    for (int y = 0; y < bh; y++)
        for (int x = 0; x < bw; x++)
            if (m[(size_t)y * bw + x] > 12) {
                if (x < x0) x0 = x;
                if (y < y0) y0 = y;
                if (x > x1) x1 = x;
                if (y > y1) y1 = y;
            }
    if (x1 < 0) return false;
    int cwSrc = x1 - x0 + 1, chSrc = y1 - y0 + 1;
    // ins Quadrat einpassen und mit Flächenmittel verkleinern
    int cw = size, ch = size;
    if (cwSrc > chSrc) ch = (int)std::lround((double)size * chSrc / cwSrc);
    else cw = (int)std::lround((double)size * cwSrc / chSrc);
    if (cw < 1) cw = 1;
    if (ch < 1) ch = 1;
    int ox = (size - cw) / 2, oy = (size - ch) / 2;
    out.assign((size_t)size * size, 0);
    for (int ty = 0; ty < ch; ty++) {
        int sy0 = y0 + ty * chSrc / ch, sy1 = y0 + (ty + 1) * chSrc / ch;
        if (sy1 <= sy0) sy1 = sy0 + 1;
        for (int tx = 0; tx < cw; tx++) {
            int sx0 = x0 + tx * cwSrc / cw, sx1 = x0 + (tx + 1) * cwSrc / cw;
            if (sx1 <= sx0) sx1 = sx0 + 1;
            int sum = 0, n = 0;
            for (int yy = sy0; yy < sy1 && yy < bh; yy++)
                for (int xx = sx0; xx < sx1 && xx < bw; xx++) {
                    sum += m[(size_t)yy * bw + xx];
                    n++;
                }
            out[(size_t)(oy + ty) * size + ox + tx] = (BYTE)(n ? sum / n : 0);
        }
    }
    return true;
}

bool EnsureLogo(int size) {
    if (g_logoSize == size && g_logoFor == g_s.logoPath) return g_logoOk;
    ReleaseLogoDrawSurface();
    g_logoOk = LoadLogoMask(g_s.logoPath, size, g_logoMask);
    g_logoSize = size;
    g_logoFor = g_s.logoPath;
    return g_logoOk;
}

// Logo-Maske in einer Farbe zeichnen
void DrawLogoMask(HDC dc, int x, int y, int size, COLORREF col) {
    if (size <= 0 || g_logoMask.size() < (size_t)size * size) return;

    if (!g_logoDrawDc || !g_logoDrawBitmap || !g_logoDrawPixels ||
        g_logoDrawSize != size) {
        ReleaseLogoDrawSurface();
        g_logoDrawDc = CreateCompatibleDC(dc);
        if (!g_logoDrawDc) return;

        BITMAPINFO bi{};
        bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
        bi.bmiHeader.biWidth = size;
        bi.bmiHeader.biHeight = -size;
        bi.bmiHeader.biPlanes = 1;
        bi.bmiHeader.biBitCount = 32;
        bi.bmiHeader.biCompression = BI_RGB;
        void* bits = nullptr;
        g_logoDrawBitmap = CreateDIBSection(dc, &bi, DIB_RGB_COLORS, &bits, nullptr, 0);
        if (!g_logoDrawBitmap || !bits) {
            ReleaseLogoDrawSurface();
            return;
        }
        g_logoDrawOldBitmap = SelectObject(g_logoDrawDc, g_logoDrawBitmap);
        if (!g_logoDrawOldBitmap || g_logoDrawOldBitmap == HGDI_ERROR) {
            ReleaseLogoDrawSurface();
            return;
        }
        g_logoDrawPixels = static_cast<DWORD*>(bits);
        g_logoDrawSize = size;
    }

    if (!g_logoDrawColorValid || g_logoDrawColor != col) {
        // Flush prior blits before overwriting a DIB that may still be used by GDI.
        GdiFlush();
        const DWORD red = GetRValue(col);
        const DWORD green = GetGValue(col);
        const DWORD blue = GetBValue(col);
        for (size_t i = 0, count = (size_t)size * size; i < count; i++) {
            const DWORD a = g_logoMask[i];
            g_logoDrawPixels[i] = (a << 24) | ((red * a / 255) << 16) |
                                  ((green * a / 255) << 8) | (blue * a / 255);
        }
        g_logoDrawColor = col;
        g_logoDrawColorValid = true;
    }

    BLENDFUNCTION bf{AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
    GdiAlphaBlend(dc, x, y, size, size, g_logoDrawDc, 0, 0, size, size, bf);
}

// Zeichnet den Inhalt der Leiste (ohne Hintergrund) auf eine Fläche in "clear"
void DrawContent(HDC mem, RECT rc, COLORREF clear) {
    UINT dpi = ScaledDpi(g_cur->hwnd);
    int pad = MulDiv(12, dpi, 96);
    int iconGap = MulDiv(g_s.iconGap, dpi, 96);
    COLORREF dim = Blend(g_s.fg, g_s.bg, 55);

    HBRUSH cb = (HBRUSH)GetStockObject(DC_BRUSH);
    SetDCBrushColor(mem, clear);
    FillRect(mem, &rc, cb);
    SetBkMode(mem, TRANSPARENT);

    // Abstand von Zeilenoberkante zur optischen Mitte der Großbuchstaben/Ziffern
    auto capOffset = [&](HFONT f) -> float {
        SelectObject(mem, f);
        OUTLINETEXTMETRICW otm{};
        otm.otmSize = sizeof(otm);
        if (GetOutlineTextMetricsW(mem, sizeof(otm), &otm) && otm.otmsCapEmHeight)
            return otm.otmTextMetrics.tmAscent - otm.otmsCapEmHeight / 2.0f;
        TEXTMETRICW tm{};
        GetTextMetricsW(mem, &tm);
        return tm.tmAscent * 0.62f;
    };

    // Bereich des offenen Menüs hervorheben (Positionen vom letzten Zeichnen)
    if (g_popup && HighlightOn() && g_popupBar == g_cur->hwnd) {
        for (auto& hh : g_cur->hits) {
            if (hh.act != g_popupAct || (hh.act == ACT_APPMENU && hh.idx != g_menuIdx)) continue;
            int m = MulDiv(3, dpi, 96);
            RECT hr{hh.l, m, hh.r, rc.bottom - m};
            HiFill(hr, MulDiv(8, dpi, 96));
            break;
        }
    }

    // ---- Links: Logo ----
    int leftX = pad;
    g_cur->startRect = {};
    if (g_s.showLogo) {
        int logo = MulDiv(12, dpi, 96);
        bool img = false;
        if (g_s.logoMode == 2) {
            logo = MulDiv(15, dpi, 96);
            img = EnsureLogo(logo);
        }
        // Logo auf die optische Mitte des Textes ausrichten
        // Logo genau in der Leistenmitte (vorher etwas zu tief)
        float lc = rc.bottom / 2.0f - MulDiv(1, dpi, 96) * 0.5f;
        int ly = (int)std::lround(lc - logo / 2.0f);
        if (img) {
            // eigenes Bild – immer in der Schriftfarbe
            DrawLogoMask(mem, leftX, ly, logo, g_s.fg);
        } else if (g_s.logoMode == 1 || g_s.logoMode == 2) {
            // schlichter Kreis (auch Ersatz, wenn das Bild nicht geladen werden kann)
            logo = MulDiv(13, dpi, 96);
            ly = (int)std::lround(lc - logo / 2.0f);
            Gdiplus::Graphics g(mem);
            SetupGraphics(g);
            Gdiplus::SolidBrush b(GpCol(g_s.fg));
            g.FillEllipse(&b, (float)leftX, (float)ly, (float)logo, (float)logo);
        } else {
            int gap = MulDiv(1, dpi, 96);
            if (gap < 1) gap = 1;
            int sq = (logo - gap) / 2;
            HBRUSH fgBr = CreateSolidBrush(g_s.fg);
            for (int i = 0; i < 4; i++) {
                int x = leftX + (i % 2) * (sq + gap);
                int y = ly + (i / 2) * (sq + gap);
                RECT r{x, y, x + sq, y + sq};
                FillRect(mem, &r, fgBr);
            }
            DeleteObject(fgBr);
        }
        // gleicher Abstand links und rechts → Hervorhebung zentriert
        g_cur->startRect = {leftX - pad / 2, 0, leftX + logo + pad / 2, rc.bottom};
        leftX = g_cur->startRect.right + pad / 2;
    }

    // ---- Rechts: Module von rechts nach links ----
    g_cur->hits.clear();
    int x = rc.right - pad;

    auto textW = [&](const std::wstring& s, HFONT f) {
        SelectObject(mem, f);
        SIZE sz{};
        GetTextExtentPoint32W(mem, s.c_str(), (int)s.size(), &sz);
        return (int)sz.cx;
    };
    auto drawText = [&](const std::wstring& s, HFONT f, COLORREF col, const wchar_t* sample = nullptr) {
        int w = textW(s, f);
        if (sample) { int sw = textW(sample, f); if (sw > w) w = sw; }
        x -= w;
        RECT r{x, 0, x + w, rc.bottom};
        SelectObject(mem, f);
        SetTextColor(mem, col);
        DrawTextW(mem, s.c_str(), -1, &r, DT_RIGHT | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);
    };
    auto drawGlyph = [&](wchar_t g, COLORREF col) {
        wchar_t s[2] = {g, 0};
        drawText(s, g_iconFont, col);
    };
    auto space = [&](int v) { x -= MulDiv(v, dpi, 96); };
    bool mac = g_s.style == 1;
    float sc = dpi / 96.f;
    float cy = rc.bottom / 2.f;
    // Platz für ein Vektor-Icon reservieren, fn(linkeKante) zeichnet es
    auto drawShape = [&](float wDip, auto fn) {
        int w = (int)(wDip * sc + 0.5f);
        x -= w;
        fn((float)x);
    };
    auto module = [&](Action act, auto fn) {
        int right = x;
        fn();
        g_cur->hits.push_back({x - iconGap / 2, right + iconGap / 2, act});
        x -= iconGap;
    };
    auto labeled = [&](Action act, const wchar_t* label, const std::wstring& value,
                       const wchar_t* sample) {
        module(act, [&] {
            drawText(value, g_font, g_s.fg, sample);
            space(4);
            drawText(T(std::wstring(label)), g_font, dim);
        });
    };

    SYSTEMTIME st;
    GetLocalTime(&st);

    // Module zeichnen – von rechts nach links, Reihenfolge aus den Einstellungen
    auto drawMod = [&](int id) {
        switch (id) {
        case M_CLOCK: {
            if (g_s.showClock) {
                module(ACT_CLOCK, [&] {
                    wchar_t date[128] = L"", time[64] = L"";
                    if (!g_s.dateFormat.empty())
                        GetDateFormatEx(LOCALE_NAME_USER_DEFAULT, 0, &st, g_s.dateFormat.c_str(),
                                        date, 128, nullptr);
                    std::wstring tf = g_s.timeFormat.empty() ? L"HH:mm" : g_s.timeFormat;
                    GetTimeFormatEx(LOCALE_NAME_USER_DEFAULT, 0, &st, tf.c_str(), time, 64);
                    std::wstring clock = date[0] ? std::wstring(date) + (mac ? L"  " : L"   ") + time : std::wstring(time);
                    drawText(clock, g_font, g_s.fg);
                });
            }
            break;
        }
        case M_WEEK: {
            if (g_s.showWeek)
                labeled(ACT_CLOCK, L"KW", std::to_wstring(IsoWeek(st)), nullptr);
            break;
        }
        case M_CONTROL: {
            if (g_s.controlCenter) {
                module(ACT_CONTROL, [&] {
                    if (mac) drawShape(15, [&](float lx) { IconControl(mem, lx, cy, sc, g_s.fg); });
                    else drawGlyph(0xE713, g_s.fg);
                });
            }
            break;
        }
        case M_SEARCH: {
            if (g_s.search) {
                module(ACT_SEARCH, [&] {
                    if (mac) drawShape(15, [&](float lx) { IconSearch(mem, lx, cy, sc, g_s.fg); });
                    else drawGlyph(0xE721, g_s.fg);
                });
            }
            break;
        }
        case M_BATTERY: {
            if (g_s.battery && g_st.hasBattery) {
                module(ACT_BATTERY, [&] {
                    COLORREF col = BatteryColor(g_s.fg);
                    if (mac) {
                        drawShape(27, [&](float lx) {
                            IconBattery(mem, lx, cy, sc, g_st.battery, g_st.charging, g_s.fg, col, g_s.bg);
                        });
                    } else {
                        int idx = (g_st.battery + 5) / 10;
                        if (idx > 10) idx = 10;
                        wchar_t glyph = (wchar_t)((g_st.charging ? 0xEBAB : 0xEBA0) + idx);
                        drawGlyph(glyph, col);
                    }
                    if (g_s.batteryPercent) {
                        space(5);
                        // Ziffern optisch mittig zum Akku-Symbol
                        std::wstring pt = std::to_wstring(g_st.battery) + L" %";
                        int w = textW(pt, g_fontSmall);
                        x -= w;
                        TEXTMETRICW stm{};
                        SelectObject(mem, g_fontSmall);
                        GetTextMetricsW(mem, &stm);
                        float topCentered = (rc.bottom - stm.tmHeight) / 2.0f;          // ganze Zeile mittig
                        float topDigits = rc.bottom / 2.0f - capOffset(g_fontSmall);    // Ziffern mittig
                        int top = (int)std::lround((topCentered + topDigits) / 2.0f);
                        RECT pr{x, top, x + w, rc.bottom};
                        SelectObject(mem, g_fontSmall);
                        SetTextColor(mem, g_s.fg);
                        DrawTextW(mem, pt.c_str(), -1, &pr, DT_RIGHT | DT_TOP | DT_SINGLELINE | DT_NOPREFIX);
                    }
                    if (g_s.batteryTime && !g_st.charging && g_st.batteryTime != (DWORD)-1) {
                        wchar_t t[16];
                        swprintf(t, 16, L"%d:%02d", (int)(g_st.batteryTime / 3600),
                                 (int)((g_st.batteryTime % 3600) / 60));
                        space(6);
                        drawText(t, g_font, dim);
                    }
                });
            }
            break;
        }
        case M_VOLUME: {
            if (g_s.volume && g_st.hasAudio) {
                module(ACT_VOLUME, [&] {
                    int level = (g_st.muted || g_st.volume < 0.005f) ? 0
                                : g_st.volume < 0.34f ? 1 : g_st.volume < 0.67f ? 2 : 3;
                    if (mac) {
                        drawShape(19, [&](float lx) { IconVolume(mem, lx, cy, sc, level, g_s.fg); });
                    } else {
                        static const wchar_t glyphs[] = {0xE74F, 0xE993, 0xE994, 0xE995};
                        drawGlyph(glyphs[level], g_s.fg);
                    }
                });
            }
            // Ausgabegerät-Symbol (Kopfhörer / Lautsprecher / Monitor); Klick öffnet das Ton-Menü
            if (g_s.outputIcon && g_st.devKind) {
                module(ACT_OUTPUT, [&] {
                    int k = g_st.devKind;
                    if (mac) {
                        drawShape(DevShapeW(k), [&](float lx) { DrawDevShape(mem, k, lx, cy, sc, g_s.fg); });
                    } else {
                        drawGlyph(DevGlyph(k), g_s.fg);
                    }
                });
            }
            // Medien-Tasten: zurück · Pause/Wiedergabe · weiter (immer sichtbar, Symbol wechselt je nach Wiedergabe)
            if (g_s.mediaButtons) {
                int bgap = MulDiv(10, dpi, 96);
                auto btn = [&](Action act, int kind) {
                    int right = x;
                    if (mac) {
                        drawShape(12, [&](float lx) { IconMedia(mem, lx, cy, sc, kind, g_s.fg); });
                    } else {
                        static const wchar_t gl[] = {0xE892, 0xE768, 0xE769, 0xE893};  // prev, play, pause, next
                        drawGlyph(gl[kind], g_s.fg);
                    }
                    g_cur->hits.push_back({x - bgap / 2, right + bgap / 2, act});
                    x -= bgap;
                };
                btn(ACT_MEDIA_NEXT, 3);
                btn(ACT_MEDIA_PLAY, g_st.playing ? 2 : 1);
                btn(ACT_MEDIA_PREV, 0);
                if (iconGap > bgap) x -= iconGap - bgap;
            }
            break;
        }
        case M_WIFI: {
            if (g_s.wifi) {
                module(ACT_WIFI, [&] {
                    if (mac && !g_st.wifi && g_st.online) {
                        drawShape(14, [&](float lx) { IconEthernet(mem, lx, cy, sc, g_s.fg); });
                    } else if (mac) {
                        int bars = !g_st.wifi ? 0 : g_st.signal >= 67 ? 3 : g_st.signal >= 34 ? 2 : 1;
                        drawShape(20, [&](float lx) { IconWifi(mem, lx + 10.0f * sc, cy, sc, bars, g_s.fg); });
                    } else if (g_st.wifi) {
                        wchar_t glyph = g_st.signal >= 75 ? 0xE701 :
                                        g_st.signal >= 50 ? 0xE874 :
                                        g_st.signal >= 25 ? 0xE873 : 0xE872;
                        drawGlyph(glyph, g_s.fg);
                    } else if (g_st.online) {
                        drawGlyph(0xE839, g_s.fg);
                    } else {
                        drawGlyph(0xE701, dim);
                    }
                });
            }
            break;
        }
        case M_TRAY: {
            if (g_s.trayButton)
                module(ACT_TRAY, [&] {
                    if (mac) drawShape(10, [&](float lx) { IconChevron(mem, lx, cy, sc, g_s.fg); });
                    else drawGlyph(0xE70D, g_s.fg);  // ChevronDown
                });
            break;
        }
        case M_KBD: {
            if (g_s.keyboard && !g_st.kbd.empty())
                module(ACT_KBD, [&] { drawText(g_st.kbd, g_fontBold, g_s.fg); });
            break;
        }
        case M_NET: {
            if (g_s.netSpeed) {
                module(ACT_SYSTEM, [&] {
                    drawText(L"\u2191 " + FmtRate(g_st.up), g_font, g_s.fg, L"\u2191 999,9 MB/s");
                    space(6);
                    drawText(L"\u2193 " + FmtRate(g_st.down), g_font, g_s.fg, L"\u2193 999,9 MB/s");
                });
            }
            break;
        }
        case M_RAM: {
            if (g_s.ram) labeled(ACT_SYSTEM, L"RAM", std::to_wstring(g_st.ram) + L" %", L"100 %");
            break;
        }
        case M_CPU: {
            if (g_s.cpu) labeled(ACT_SYSTEM, L"CPU", std::to_wstring(g_st.cpu) + L" %", L"100 %");
            break;
        }
        case M_DISK: {
            if (g_s.disk && g_st.diskValid) {
                std::wstring dn = DriveName();
                labeled(ACT_SYSTEM, dn.c_str(), FmtSize(g_st.diskFree), nullptr);
            }
            break;
        }
        case M_UPTIME: {
            if (g_s.uptime) {
                ULONGLONG secs = GetTickCount64() / 1000;
                int d = (int)(secs / 86400), hh = (int)((secs % 86400) / 3600), mm = (int)((secs % 3600) / 60);
                wchar_t t[32];
                if (d > 0) swprintf(t, 32, L"%dd %dh", d, hh);
                else       swprintf(t, 32, L"%dh %02dm", hh, mm);
                labeled(ACT_SYSTEM, L"Up", t, nullptr);
            }
            break;
        }
        case M_BT: {
            if (g_s.bluetooth && g_st.btRadio) {
                module(ACT_BLUETOOTH, [&] {
                    bool con = g_st.btConnected > 0;
                    (void)con;
                    drawGlyph(0xE702, g_s.fg);  // Segoe Bluetooth
                });
            }
            break;
        }
        }
    };
    for (int k = (int)g_order.size() - 1; k >= 0; k--) drawMod(g_order[k]);

    g_cur->statusLeft = x + iconGap;

    // Klickbereiche links
    if (g_s.showLogo) g_cur->hits.push_back({g_cur->startRect.left, g_cur->startRect.right, ACT_LOGO});
    int menuX = leftX;
    if (g_s.showAppName) {
        int avail = g_cur->statusLeft - pad - leftX;
        int tw = g_appName.empty() ? MulDiv(60, dpi, 96) : textW(g_appName, g_fontBold);
        if (tw > avail) tw = avail;
        if (tw > 0) {
            SetTextColor(mem, g_s.fg);
            SelectObject(mem, g_fontBold);
            RECT ar{leftX, 0, leftX + tw, rc.bottom};
            DrawTextW(mem, g_appName.c_str(), -1, &ar,
                      DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS | DT_NOPREFIX);
            g_cur->hits.push_back({leftX - pad / 2, leftX + tw + pad / 2, ACT_APP});
            menuX = leftX + tw + MulDiv(18, dpi, 96);
        }
    }

    // App-Menüs (Datei, Bearbeiten, …) neben dem App-Namen
    if (g_s.appMenus && (g_s.customMenus || g_s.hideNativeMenus)) {
        int gap = MulDiv(18, dpi, 96);
        for (size_t i = 0; i < g_appMenuTitles.size(); i++) {
            std::wstring t = T(g_appMenuTitles[i]);
            int tw = textW(t, g_font);
            if (menuX + tw > g_cur->statusLeft - pad) break;
            RECT tr{menuX, 0, menuX + tw, rc.bottom};
            SelectObject(mem, g_font);
            SetTextColor(mem, g_s.fg);
            DrawTextW(mem, t.c_str(), -1, &tr, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);
            Hit hm{menuX - gap / 2, menuX + tw + gap / 2, ACT_APPMENU};
            hm.idx = (int)i;
            g_cur->hits.push_back(hm);
            menuX += tw + gap;
        }
    }
}

// Rendert die Leiste mit echter Transparenz (Inhalt einmal auf Schwarz und einmal
// auf Weiß zeichnen → daraus Alpha pro Pixel berechnen)
void Render(HWND h) {
    if (!h) return;
    g_cur = BarOf(h);
    if (!g_cur) return;
    if (g_cur->hidden && !g_cur->peek && !g_cur->veil) return;  // ausgeblendet: nicht zeichnen (Einblenden rendert selbst)
    EnsureFonts(ScaledDpi(h));
    RECT wr;
    GetWindowRect(h, &wr);
    int w = wr.right - wr.left, ht = wr.bottom - wr.top;
    if (w <= 0 || ht <= 0) return;

    // Fenster maximiert: Leiste schwarz mit weißem Text (Einstellungen nur für diesen Aufruf überschreiben)
    bool blk = (g_cur->maxed && g_s.blackOnMax) || g_cur->veil;
    COLORREF savedFg = g_s.fg, savedBg = g_s.bg;
    if (blk) { g_s.fg = RGB(255, 255, 255); g_s.bg = RGB(0, 0, 0); }
    struct Restore { COLORREF f, b; bool on; ~Restore() { if (on) { g_s.fg = f; g_s.bg = b; } } } restoreColors{savedFg, savedBg, blk};

    HDC screen = GetDC(nullptr);
    if (!screen) return;
    if (!g_cur->renderBlack.Ensure(screen, w, ht) ||
        !g_cur->renderWhite.Ensure(screen, w, ht)) {
        ReleaseDC(nullptr, screen);
        return;
    }
    HDC dk = g_cur->renderBlack.dc;
    HDC dw = g_cur->renderWhite.dc;
    DWORD* pk = g_cur->renderBlack.pixels;
    DWORD* pw = g_cur->renderWhite.pixels;

    RECT rc{0, 0, w, ht};
    g_hiRects.clear();
    DrawContent(dk, rc, RGB(0, 0, 0));
    DrawContent(dw, rc, RGB(255, 255, 255));
    GdiFlush();
    std::vector<BYTE> hiMask = BuildHiMask(w, ht);
    COLORREF hiCol = HighlightColor();
    int hiA = g_s.highlightOpacity * 255 / 100;

    bool custom = g_s.effect == FX_CUSTOM && !blk;
    BlurCache& bc = g_cur->blur;
    if (custom) EnsureBlur(bc, MonitorHeightOf(h), w, ht, MulDiv(g_s.blurStrength, ScaledDpi(h), 96));
    custom = custom && bc.blurW == w && bc.blurH == ht;

    int op = g_s.opacity * 255 / 100;  // Tönung über dem eigenen Blur
    int bgA = (g_s.effect == FX_ACRYLIC) ? 1 : op;
    if (custom || blk) bgA = 255;
    if (bgA < 1) bgA = 1;  // nie 0, sonst klickt man durch die Leiste
    int tR = GetRValue(g_s.bg), tG = GetGValue(g_s.bg), tB = GetBValue(g_s.bg);
    int bR = tR * bgA / 255;
    int bG = tG * bgA / 255;
    int bB = tB * bgA / 255;

    DWORD* K = pk;
    DWORD* W = pw;
    int n = w * ht;
    for (int i = 0; i < n; i++) {
        if (custom) {
            DWORD p = bc.blur[i];
            bR = (((p >> 16) & 255) * (255 - op) + tR * op) / 255;
            bG = (((p >> 8) & 255) * (255 - op) + tG * op) / 255;
            bB = ((p & 255) * (255 - op) + tB * op) / 255;
        }
        DWORD k = K[i], v = W[i];
        int kr = (k >> 16) & 255, kg = (k >> 8) & 255, kb = k & 255;
        int wr_ = (v >> 16) & 255, wg = (v >> 8) & 255, wb = v & 255;
        int diff = ((wr_ - kr) + (wg - kg) + (wb - kb)) / 3;
        if (diff < 0) diff = 0;
        if (diff > 255) diff = 255;
        int a = 255 - diff;
        if (kr > a) kr = a;
        if (kg > a) kg = a;
        if (kb > a) kb = a;
        int inv = 255 - a;
        // Untergrund = Hintergrund + halbtransparente Hervorhebung
        int uA = bgA, uR = bR, uG = bG, uB = bB;
        if (!hiMask.empty() && hiMask[i]) {
            int hA = hiMask[i] * hiA / 255, ih = 255 - hA;
            uA = hA + uA * ih / 255;
            uR = GetRValue(hiCol) * hA / 255 + uR * ih / 255;
            uG = GetGValue(hiCol) * hA / 255 + uG * ih / 255;
            uB = GetBValue(hiCol) * hA / 255 + uB * ih / 255;
        }
        int oa = a + uA * inv / 255;
        int orr = kr + uR * inv / 255;
        int og = kg + uG * inv / 255;
        int ob = kb + uB * inv / 255;
        K[i] = ((DWORD)oa << 24) | ((DWORD)orr << 16) | ((DWORD)og << 8) | (DWORD)ob;
    }

    POINT dst{wr.left, wr.top}, src{0, 0};
    SIZE sz{w, ht};
    BLENDFUNCTION bf{AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
    UpdateLayeredWindow(h, screen, &dst, &sz, dk, &src, 0, &bf, ULW_ALPHA);

    ReleaseDC(nullptr, screen);
}

// ---------- Aenderungserkennung: nur neu zeichnen, wenn sich etwas Sichtbares geaendert hat ----------
struct SigHash {
    ULONGLONG h = 1469598103934665603ULL;
    void add(ULONGLONG v) { h ^= v; h *= 1099511628211ULL; }
    void add(const std::wstring& str) {
        for (wchar_t c : str) add((ULONGLONG)c);
        add(0x10FFFFULL);
    }
};

static int WifiBarsSig(int sig) { return (sig >= 25) + (sig >= 34) + (sig >= 50) + (sig >= 67) + (sig >= 75); }

// Fingerabdruck von allem, was die Leiste aus dem Systemzustand zeichnet – auf die sichtbare
// Genauigkeit gerundet (Akku-Prozent ja, WLAN-Rohwert nein).
ULONGLONG BarSignature() {
    SYSTEMTIME st;
    GetLocalTime(&st);
    SigHash s;
    if (g_s.showClock || g_s.showWeek) {
        s.add((ULONGLONG)st.wYear * 512 + (ULONGLONG)st.wMonth * 32 + st.wDay);
        s.add((ULONGLONG)st.wHour * 60 + st.wMinute);
        if (g_s.timeFormat.find(L's') != std::wstring::npos) s.add(st.wSecond);  // Sekunden nur, wenn angezeigt
    }
    if (g_s.battery && g_st.hasBattery) {
        s.add((ULONGLONG)g_st.battery);
        s.add((ULONGLONG)g_st.charging | ((ULONGLONG)g_st.saver << 1));
        if (g_s.batteryTime && !g_st.charging) s.add(g_st.batteryTime == (DWORD)-1 ? 0xFFFFFFFFULL : g_st.batteryTime / 60);
    }
    if (g_s.volume && g_st.hasAudio) {
        int level = (g_st.muted || g_st.volume < 0.005f) ? 0 : g_st.volume < 0.34f ? 1 : g_st.volume < 0.67f ? 2 : 3;
        s.add((ULONGLONG)level);
    }
    s.add(g_s.outputIcon ? (ULONGLONG)g_st.devKind : 0ULL);
    s.add(g_s.mediaButtons && g_st.playing ? 1ULL : 0ULL);
    if (g_s.wifi) {
        s.add((ULONGLONG)g_st.wifi | ((ULONGLONG)g_st.online << 1));
        s.add((ULONGLONG)WifiBarsSig(g_st.signal));
    }
    if (g_s.bluetooth) s.add(g_st.btRadio ? 1ULL : 0ULL);
    if (g_s.keyboard) s.add(g_st.kbd);
    if (g_s.netSpeed) {
        s.add(FmtRate(g_st.up));
        s.add(FmtRate(g_st.down));
    }
    if (g_s.ram) s.add((ULONGLONG)g_st.ram);
    if (g_s.cpu) s.add((ULONGLONG)g_st.cpu);
    if (g_s.disk && g_st.diskValid) {
        s.add(DriveName());
        s.add(FmtSize(g_st.diskFree));
    }
    if (g_s.uptime) s.add(GetTickCount64() / 60000);
    return s.h;
}

static ULONGLONG g_lastBarSig = 0;

void RenderAll() {
    ULONGLONG sig = BarSignature();
    for (auto b : g_bars) Render(b->hwnd);
    g_lastBarSig = sig;
}

// Mehrere Ausloeser (Fokuswechsel, Energie-Ereignisse, Poller …) kollabieren zu einem Neuzeichnen
static bool g_renderPending = false;
void RequestRender() {
    if (g_renderPending || !g_hwnd) return;
    g_renderPending = true;
    if (!PostMessageW(g_hwnd, WM_TMB_RENDER, 0, 0)) g_renderPending = false;
}

const Hit* HitAt(HWND h, int px) {
    BarWin* b = BarOf(h);
    if (!b) return nullptr;
    for (auto& hit : b->hits)
        // Logo bleibt bis zum linken Bildschirmrand klickbar
        if ((px >= hit.l || hit.act == ACT_LOGO) && px < hit.r) return &hit;
    return nullptr;
}

Action HitTest(HWND h, int px) {
    const Hit* hit = HitAt(h, px);
    return hit ? hit->act : ACT_NONE;
}

HWND BarZOrder();
ULONGLONG PopupExtraSignature();
// Diese WinRT-/Radio-Zustaende werden weiter unten definiert, aber bereits vom
// aktionsspezifischen Popup-Fingerabdruck verwendet.
extern volatile LONG g_btState;
extern volatile LONG g_wifiWrState;
extern ULONGLONG g_radioOvUntil[2];
extern bool g_radioOv[2];

// Fingerabdruck nur der Daten, die das jeweils offene Menue tatsaechlich darstellt.
static ULONGLONG PopupSignature() {
    SYSTEMTIME st{};
    GetLocalTime(&st);
    SigHash s;
    s.add(static_cast<ULONGLONG>(g_popupAct));

    switch (g_popupAct) {
    case ACT_CLOCK:
        s.add((ULONGLONG)st.wYear * 512 + (ULONGLONG)st.wMonth * 32 + st.wDay);
        s.add((ULONGLONG)st.wHour * 3600 + (ULONGLONG)st.wMinute * 60 + st.wSecond);
        break;
    case ACT_BATTERY:
        s.add((ULONGLONG)g_st.hasBattery | ((ULONGLONG)g_st.battery << 1));
        s.add((ULONGLONG)g_st.charging | ((ULONGLONG)g_st.saver << 1));
        s.add(g_st.batteryTime == (DWORD)-1 ? 0xFFFFFFFFULL : g_st.batteryTime / 60);
        break;
    case ACT_VOLUME:
        s.add((ULONGLONG)(g_st.volume * 1000.f));
        s.add((ULONGLONG)g_st.muted | ((ULONGLONG)g_st.hasAudio << 1));
        s.add(g_audioDeviceId);
        break;
    case ACT_OUTPUT:
        s.add((ULONGLONG)g_st.devKind);
        s.add(g_audioDeviceId);
        break;
    case ACT_WIFI:
        s.add((ULONGLONG)g_st.wifi | ((ULONGLONG)g_st.online << 1));
        s.add((ULONGLONG)g_st.signal);
        s.add((ULONGLONG)(LONG)g_wifiWrState);
        s.add(GetTickCount64() < g_radioOvUntil[0] ? 1ULL : 0ULL);
        s.add(g_radioOv[0] ? 1ULL : 0ULL);
        break;
    case ACT_BLUETOOTH:
        s.add((ULONGLONG)g_st.btRadio | ((ULONGLONG)g_st.btConnected << 1));
        s.add((ULONGLONG)(LONG)g_btState);
        s.add(GetTickCount64() < g_radioOvUntil[1] ? 1ULL : 0ULL);
        s.add(g_radioOv[1] ? 1ULL : 0ULL);
        for (const auto& d : g_btDevices) {
            s.add(d.name);
            s.add(d.address);
            s.add((ULONGLONG)d.connected);
            s.add((ULONGLONG)d.cod);
        }
        break;
    case ACT_SYSTEM:
        s.add((ULONGLONG)g_st.cpu | ((ULONGLONG)g_st.ram << 8));
        s.add(g_st.ramTotal >> 20);
        s.add(g_st.ramAvailable >> 20);
        s.add((ULONGLONG)(g_st.down / 128.0));
        s.add((ULONGLONG)(g_st.up / 128.0));
        s.add(GetTickCount64() / 60000);
        for (const auto& d : g_systemDrives) {
            s.add(d.root);
            s.add(d.freeBytes >> 20);
            s.add(d.totalBytes >> 20);
        }
        break;
    case ACT_CONTROL:
        s.add((ULONGLONG)g_st.battery | ((ULONGLONG)g_st.charging << 8) |
              ((ULONGLONG)g_st.saver << 9) | ((ULONGLONG)g_st.hasBattery << 10));
        s.add((ULONGLONG)(g_st.volume * 1000.f) | ((ULONGLONG)g_st.muted << 16));
        s.add((ULONGLONG)g_st.playing);
        s.add((ULONGLONG)g_st.hasAudio | ((ULONGLONG)g_st.devKind << 1));
        s.add(g_audioDeviceId);
        s.add((ULONGLONG)g_st.wifi | ((ULONGLONG)g_st.online << 1));
        s.add((ULONGLONG)g_st.signal);
        s.add((ULONGLONG)g_st.btRadio | ((ULONGLONG)g_st.btConnected << 1));
        s.add(PopupExtraSignature());
        break;
    case ACT_KBD:
        s.add(g_st.kbd);
        break;
    default:
        // Andere Menues werden nur ueber ihr eigenes Intervall aktualisiert.
        break;
    }
    return s.h;
}

static ULONGLONG g_lastPopupSig = 0;
static ULONGLONG g_lastPopupRefreshTick = 0;

static ULONGLONG PopupFallbackInterval(Action a) {
    switch (a) {
    case ACT_WIFI:
    case ACT_BLUETOOTH:
    case ACT_VOLUME:
    case ACT_OUTPUT:
    case ACT_TRAY:
    case ACT_APP:
        return 5000;   // Listen koennen sich ohne Statuswert-Aenderung veraendern
    case ACT_SYSTEM:
        return 10000;  // Laufwerkslabels/-groessen werden im selben Intervall ermittelt
    default:
        return 30000;  // statische Menues benoetigen nur selten einen Sicherheits-Refresh
    }
}

// Zyklischer Tick (500 ms). Fragt nur den schnellen Zustand ab und zeichnet nur bei sichtbarer Aenderung.
void Refresh(bool force = false) {
    PERF();
    if (g_bars.empty()) return;
    static bool s_wasBusy = false;
    bool busy = !g_popup && BarZOrder() == HWND_BOTTOM;  // fullscreen app/game active
    if (busy) {                                          // bar isn't visible anyway
        s_wasBusy = true;
        PublishPollDemand(true);                         // Poller schlafen legen
        return;
    }
    PublishPollDemand();
    if (s_wasBusy) {                                      // fullscreen just ended
        s_wasBusy = false;
        force = true;                                     // waehrend des Vollbilds wurde nicht gezeichnet
        for (auto b : g_bars)
            if (!b->hidden)
                SetWindowPos(b->hwnd, HWND_TOPMOST, 0, 0, 0, 0,
                             SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
    }
    UpdateStatus();
    // Hintergrundbild jede Minute neu laden (z. B. bei Diashow)
    if (g_s.effect == FX_CUSTOM && g_tickCount % 120 == 0) {
        MarkWallDirty();
        force = true;
    }
    if (force || BarSignature() != g_lastBarSig) RenderAll();
    // Menues werden bei relevanten Zustandsaenderungen aktualisiert; ein
    // aktionsspezifischer Sicherheits-Timer faengt nicht gemeldete Listen-Aenderungen ab.
    // App-Menues werden nicht staendig neu eingelesen.
    if (g_popup && g_popupAct != ACT_APPMENU) {
        const ULONGLONG now = GetTickCount64();
        const ULONGLONG ps = PopupSignature();
        const bool fallbackDue = !g_lastPopupRefreshTick ||
            now - g_lastPopupRefreshTick >= PopupFallbackInterval(g_popupAct);
        if (force || ps != g_lastPopupSig || fallbackDue) {
            g_lastPopupSig = ps;
            g_lastPopupRefreshTick = now;
            PopupRefresh();
        }
    }
}

// Einstellungen übernehmen + speichern
void ApplyPopupAccent(HWND h);
void SyncHotkey();
void SyncBars();
void UpdateAutoHideState();
void UpdateTriggers();
void ApplyNativeMenus();

void Commit() {
    Normalize();
    if (g_popup) ApplyPopupAccent(g_popup);
    SaveSettings();
    if (g_hwnd) {
        SyncBars();
        ApplyNativeMenus();     // native Menüleisten ausblenden / wiederherstellen
        for (auto b : g_bars) {
            ApplyAccent(b->hwnd);
            PositionAppBar(b->hwnd);
        }
        UpdateAutoHideState();  // Auto-Ausblenden sofort übernehmen (an/aus, Monitor-Wechsel)
        UpdateTriggers();       // Rand-Streifen / Raw-Input an die neue Stärke anpassen
        SyncHotkey();           // Win+Alt+Leertaste an/aus
        PublishPollDemand();  // Poller bekommt neuen Bedarf (z. B. anderes Laufwerk, Modul an/aus)
        Refresh(true);
    }
}

// ======================================================================
// Einstellungsfenster
// ======================================================================
enum { ID_HEIGHT = 101, ID_OPACITY, ID_BG, ID_FG, ID_EFFECT, ID_RESET, ID_CLOSE, ID_BLUR,
       ID_MENUOPACITY, ID_MENUEFFECT, ID_THEME, ID_BARTEXT, ID_HLMODE, ID_HLCOLOR, ID_HLOPACITY,
       ID_CARDOPACITY, ID_MONITOR, ID_STYLE, ID_LOGOMODE, ID_LOGOBROWSE, ID_GAP, ID_ORDERLIST,
       ID_ORDERUP, ID_ORDERDOWN, ID_ORDERRESET, ID_SCALE, ID_FONTWEIGHT, ID_EDGEPUSH, ID_TRAYFILTER };

#define WM_SETTINGS_REBUILD (WM_APP + 10)

// ---------- Aufbau der Seiten ----------
enum UiType { UI_SECTION, UI_TOGGLE, UI_TOGGLE2, UI_SLIDER, UI_COMBO, UI_COLOR, UI_EDIT, UI_EDITBROWSE,
              UI_BUTTON, UI_ORDER, UI_NOTE };
struct UiRow { int page; UiType type; std::wstring label; int id; int h; RECT rc; };
struct UiCtl { HWND hwnd; int page; };

std::vector<UiRow> g_ui;
std::vector<UiCtl> g_uiCtls;
std::vector<std::wstring> g_monChoices;
int g_page = 0, g_hoverNav = -1;
bool g_navTracking = false;
bool g_syncing = false;
int g_settingsClientW = 0, g_settingsClientH = 0;
HFONT g_uiFont = nullptr, g_uiFontBold = nullptr, g_uiFontTitle = nullptr, g_uiFontSmall = nullptr,
      g_uiIcon = nullptr;

struct NavPage { wchar_t glyph; const wchar_t* name; };
static const NavPage kPages[] = {
    {0xE713, L"Allgemein"}, {0xE771, L"Darstellung"}, {0xE8FD, L"Leiste"}, {0xE9D9, L"Statusanzeigen"},
    {0xE787, L"Uhr"},       {0xE700, L"Menüs"},       {0xE946, L"Info"}};
static const int kPageCount = 7;

// Farben des Einstellungsfensters (wie Windows 11, hell/dunkel)
struct UiColors { COLORREF bg, side, card, text, sub, border, input, accent; bool dark; };
UiColors g_uc;
HBRUSH g_brCard = nullptr, g_brInput = nullptr;

bool SettingsDark() {
    if (g_s.theme == THEME_LIGHT) return false;
    if (g_s.theme == THEME_DARK) return true;
    return !WindowsUsesLightTheme();
}

void UpdateUiColors() {
    bool d = SettingsDark();
    g_uc.dark = d;
    g_uc.bg = d ? RGB(32, 32, 32) : RGB(243, 243, 243);
    g_uc.side = d ? RGB(26, 26, 26) : RGB(235, 235, 235);
    g_uc.card = d ? RGB(43, 43, 43) : RGB(251, 251, 251);
    g_uc.text = d ? RGB(255, 255, 255) : RGB(26, 26, 26);
    g_uc.sub = d ? RGB(190, 190, 190) : RGB(96, 96, 96);
    g_uc.border = d ? RGB(56, 56, 56) : RGB(226, 226, 226);
    g_uc.input = d ? RGB(55, 55, 55) : RGB(255, 255, 255);
    g_uc.accent = WindowsAccent();
    if (g_brCard) DeleteObject(g_brCard);
    if (g_brInput) DeleteObject(g_brInput);
    g_brCard = CreateSolidBrush(g_uc.card);
    g_brInput = CreateSolidBrush(g_uc.input);
}

void AddUi(int page, UiType t, const std::wstring& label, int id = 0, int h = 0) {
    if (!h) h = t == UI_SECTION ? 36 : t == UI_ORDER ? 300 : t == UI_NOTE ? 60 : 50;
    g_ui.push_back({page, t, label, id, h, {}});
}

void DefineUi() {
    g_ui.clear();
    // Allgemein
    AddUi(0, UI_SECTION, L"Verhalten");
    AddUi(0, UI_TOGGLE, L"Eigene Menüs beim Klicken", 222);
    AddUi(0, UI_TOGGLE, L"Menüs schon beim Überfahren öffnen", 223);
    AddUi(0, UI_TOGGLE, L"Schwarz bei maximierten Fenstern", 229);
    AddUi(0, UI_TOGGLE, L"Automatisch ausblenden bei maximierten Fenstern", 228);
    AddUi(0, UI_SLIDER, L"Anstoßstärke am Rand (0 = sofort)", ID_EDGEPUSH);
    AddUi(0, UI_COMBO, L"Leiste anzeigen auf", ID_MONITOR);
    AddUi(0, UI_SECTION, L"Zurücksetzen");
    AddUi(0, UI_BUTTON, L"Alle Einstellungen auf Standard zurücksetzen", ID_RESET);
    // Darstellung
    AddUi(1, UI_SECTION, L"Farben");
    AddUi(1, UI_COMBO, L"Design", ID_THEME);
    AddUi(1, UI_COMBO, L"Schriftfarbe der Leiste", ID_BARTEXT);
    AddUi(1, UI_COLOR, L"Hintergrundfarbe", ID_BG);
    AddUi(1, UI_COLOR, L"Textfarbe", ID_FG);
    AddUi(1, UI_SECTION, L"Leiste");
    AddUi(1, UI_SLIDER, L"Skalierung (Leiste und Menüs)", ID_SCALE);
    AddUi(1, UI_COMBO, L"Schriftstärke", ID_FONTWEIGHT);
    AddUi(1, UI_SLIDER, L"Höhe", ID_HEIGHT);
    AddUi(1, UI_SLIDER, L"Deckkraft", ID_OPACITY);
    AddUi(1, UI_COMBO, L"Effekt", ID_EFFECT);
    AddUi(1, UI_SLIDER, L"Blur-Stärke (nur Blur einstellbar)", ID_BLUR);
    // Leiste
    AddUi(2, UI_SECTION, L"Links");
    AddUi(2, UI_TOGGLE, L"Logo anzeigen", 201);
    AddUi(2, UI_COMBO, L"Logo", ID_LOGOMODE);
    AddUi(2, UI_EDITBROWSE, L"Eigenes Logo (Bilddatei)", 304);
    AddUi(2, UI_TOGGLE, L"Name der aktiven App", 202);
    AddUi(2, UI_TOGGLE, L"App-Menüs (Datei, Bearbeiten …)", 227);
    AddUi(2, UI_TOGGLE, L"Native Menüleisten der Apps ausblenden", 235);
    AddUi(2, UI_EDIT, L"Ausnahmen (z. B. app.exe; foo.exe)", 305);
    AddUi(2, UI_SECTION, L"Rechts");
    AddUi(2, UI_COMBO, L"Symbol-Stil", ID_STYLE);
    AddUi(2, UI_SLIDER, L"Abstand zwischen den Symbolen", ID_GAP);
    AddUi(2, UI_ORDER, L"Reihenfolge der Symbole (links → rechts)", ID_ORDERLIST);
    // Statusanzeigen
    AddUi(3, UI_SECTION, L"Anzeigen");
    static const int statusIds[] = {210, 211, 230, 231, 232, 233, 234, 226, 212, 213, 214, 224, 225, 221, 215, 216, 217, 218, 219, 220};
    for (int id : statusIds) AddUi(3, UI_TOGGLE2, FindCheck(id)->label, id);
    AddUi(3, UI_SECTION, L"Speicherplatz");
    AddUi(3, UI_EDIT, L"Laufwerk", 303);
    AddUi(3, UI_SECTION, L"Tray-Symbole");
    AddUi(3, UI_COMBO, L"Symbolqualität (Tray-Menü)", ID_TRAYFILTER);
    // Uhr
    AddUi(4, UI_SECTION, L"Uhr");
    AddUi(4, UI_TOGGLE, L"Uhr anzeigen", 203);
    AddUi(4, UI_TOGGLE, L"Kalenderwoche anzeigen", 204);
    AddUi(4, UI_EDIT, L"Datumsformat", 301);
    AddUi(4, UI_EDIT, L"Zeitformat", 302);
    AddUi(4, UI_NOTE, L"Beispiele:  dd.MM.yyyy  ·  ddd d. MMM  ·  dddd, d. MMMM\n"
                      L"HH:mm  ·  HH:mm:ss  ·  h:mm tt   (Datum leer = nur Uhrzeit)");
    // Menüs
    AddUi(5, UI_SECTION, L"Aussehen");
    AddUi(5, UI_SLIDER, L"Deckkraft", ID_MENUOPACITY);
    AddUi(5, UI_COMBO, L"Effekt", ID_MENUEFFECT);
    AddUi(5, UI_SLIDER, L"Kacheln", ID_CARDOPACITY);
    AddUi(5, UI_SECTION, L"Hervorhebung");
    AddUi(5, UI_COMBO, L"Farbe", ID_HLMODE);
    AddUi(5, UI_COLOR, L"Eigene Farbe", ID_HLCOLOR);
    AddUi(5, UI_SLIDER, L"Intensität", ID_HLOPACITY);
    // Info
    AddUi(6, UI_SECTION, L"Top Menu Bar");
    AddUi(6, UI_NOTE, L"macOS-artige Menüleiste für Windows 11\n"
                      L"Alle Änderungen werden sofort übernommen und gespeichert.");
    AddUi(6, UI_NOTE, L"Rechtsklick auf die Leiste öffnet dieses Fenster.\n"
                      L"Mausrad über dem Lautsprecher ändert die Lautstärke, Mittelklick schaltet stumm.");
}

// Positionen berechnen (Pixel), liefert die benötigte Höhe
int LayoutUi(UINT dpi) {
    auto S = [&](int v) { return MulDiv(v, dpi, 96); };
    int cx0 = S(248), cx1 = S(852), mid = (cx0 + cx1) / 2;
    int maxY = 0;
    for (int p = 0; p < kPageCount; p++) {
        int y = S(84), col = 0;
        bool first = true;
        for (auto& r : g_ui) {
            if (r.page != p) continue;
            int h = S(r.h);
            if (r.type != UI_TOGGLE2 && col == 1) {  // halbe Zeile abschließen
                y += S(52);
                col = 0;
            }
            if (r.type == UI_SECTION) {
                if (!first) y += S(14);
                r.rc = {cx0, y, cx1, y + h};
                y += h;
            } else if (r.type == UI_TOGGLE2) {
                r.rc = col == 0 ? RECT{cx0, y, mid - S(3), y + h} : RECT{mid + S(3), y, cx1, y + h};
                if (col == 1) y += h + S(2);
                col ^= 1;
            } else {
                r.rc = {cx0, y, cx1, y + h};
                y += h + S(2);
            }
            first = false;
        }
        if (col == 1) y += S(52);
        if (y > maxY) maxY = y;
    }
    return maxY + S(24);
}

void SetPage(HWND w, int page) {
    g_page = page;
    for (auto& c : g_uiCtls) ShowWindow(c.hwnd, c.page == page ? SW_SHOW : SW_HIDE);
    InvalidateRect(w, nullptr, FALSE);
}

void FillOrderList(HWND w, int sel) {
    HWND lb = GetDlgItem(w, ID_ORDERLIST);
    if (!lb) return;
    SendMessageW(lb, LB_RESETCONTENT, 0, 0);
    for (int id : g_order) SendMessageW(lb, LB_ADDSTRING, 0, (LPARAM)T(kModNames[id]));
    if (sel >= 0) SendMessageW(lb, LB_SETCURSEL, sel, 0);
}

void FillCombo(HWND cb, int id) {
    auto add = [&](const wchar_t* t) { SendMessageW(cb, CB_ADDSTRING, 0, (LPARAM)T(t)); };
    switch (id) {
    case ID_MONITOR: {
        g_monChoices = {L"all", L"primary"};
        add(L"Allen Monitoren");
        add(L"Hauptmonitor");
        auto mons = ListMonitors();
        for (size_t i = 0; i < mons.size(); i++) {
            wchar_t t[128];
            swprintf(t, 128, T(L"Monitor %d  (%d × %d)%s"), (int)i + 1, (int)(mons[i].rc.right - mons[i].rc.left),
                     (int)(mons[i].rc.bottom - mons[i].rc.top), mons[i].primary ? T(L" – Haupt") : L"");
            add(t);
            g_monChoices.push_back(mons[i].device);
        }
        break;
    }
    case ID_THEME: add(L"Eigene Farben"); add(L"Hell"); add(L"Dunkel"); add(L"Wie Windows"); break;
    case ID_BARTEXT: add(L"Automatisch"); add(L"Weiß"); add(L"Schwarz"); break;
    case ID_EFFECT: add(L"Kein Effekt"); add(L"Unschärfe (Blur)"); add(L"Acryl"); add(L"Blur einstellbar"); break;
    case ID_LOGOMODE: add(L"Windows-Logo"); add(L"Kreis"); add(L"Eigenes Bild"); break;
    case ID_STYLE: add(L"Windows 11"); add(L"macOS-Stil"); break;
    case ID_MENUEFFECT: add(L"Kein Effekt"); add(L"Unschärfe (Blur)"); add(L"Acryl"); break;
    case ID_HLMODE: add(L"Windows-Akzentfarbe"); add(L"Eigene Farbe"); add(L"Aus"); break;
    case ID_TRAYFILTER:
        add(L"Lanczos 3 (am schärfsten)");
        add(L"Lanczos 2 (scharf, weniger Überschwingen)");
        add(L"Mitchell (weich)");
        add(L"Fläche (Box)");
        add(L"Aus (Windows-Standard)");
        break;
    case ID_FONTWEIGHT: add(L"Automatisch"); add(L"Dünn"); add(L"Normal"); add(L"Mittel"); add(L"Halbfett"); add(L"Fett"); break;
    }
}

void SliderRange(int id, int& mn, int& mx) {
    switch (id) {
    case ID_HEIGHT: mn = 20; mx = 48; break;
    case ID_SCALE: mn = 75; mx = 200; break;
    case ID_BLUR: mn = 0; mx = 40; break;
    case ID_GAP: mn = 4; mx = 48; break;
    case ID_HLOPACITY: mn = 5; mx = 100; break;
    case ID_EDGEPUSH: mn = 0; mx = 600; break;
    default: mn = 0; mx = 100; break;
    }
}

int* SliderField(int id) {
    switch (id) {
    case ID_HEIGHT: return &g_s.height;
    case ID_SCALE: return &g_s.scale;
    case ID_OPACITY: return &g_s.opacity;
    case ID_BLUR: return &g_s.blurStrength;
    case ID_GAP: return &g_s.iconGap;
    case ID_MENUOPACITY: return &g_s.menuOpacity;
    case ID_HLOPACITY: return &g_s.highlightOpacity;
    case ID_EDGEPUSH: return &g_s.edgePush;
    case ID_CARDOPACITY: return &g_s.cardOpacity;
    }
    return nullptr;
}

std::wstring SliderText(int id) {
    int* f = SliderField(id);
    if (!f) return L"";
    wchar_t b[32];
    if (id == ID_EDGEPUSH && *f <= 0) return T(L"Sofort");
    if (id == ID_HEIGHT || id == ID_GAP) swprintf(b, 32, L"%d px", *f);
    else if (id == ID_BLUR || id == ID_EDGEPUSH) swprintf(b, 32, L"%d", *f);
    else swprintf(b, 32, L"%d %%", *f);
    return b;
}

int* ComboField(int id) {
    switch (id) {
    case ID_THEME: return &g_s.theme;
    case ID_BARTEXT: return &g_s.barText;
    case ID_EFFECT: return &g_s.effect;
    case ID_LOGOMODE: return &g_s.logoMode;
    case ID_STYLE: return &g_s.style;
    case ID_MENUEFFECT: return &g_s.menuEffect;
    case ID_HLMODE: return &g_s.highlightMode;
    case ID_FONTWEIGHT: return &g_s.fontWeight;
    case ID_TRAYFILTER: return &g_s.trayFilter;
    }
    return nullptr;
}

void SyncControls(HWND w) {
    g_syncing = true;
    for (auto& r : g_ui) {
        HWND c = GetDlgItem(w, r.id);
        if (!c) continue;
        if (r.type == UI_SLIDER) {
            if (int* f = SliderField(r.id)) SendMessageW(c, TBM_SETPOS, TRUE, *f);
        } else if (r.type == UI_COMBO) {
            int sel = 0;
            if (r.id == ID_MONITOR) {
                sel = 1;
                for (size_t i = 0; i < g_monChoices.size(); i++)
                    if (g_monChoices[i] == g_s.monitor) sel = (int)i;
            } else if (int* f = ComboField(r.id)) {
                sel = *f;
            }
            SendMessageW(c, CB_SETCURSEL, sel, 0);
        } else if (r.type == UI_EDIT || r.type == UI_EDITBROWSE) {
            if (const StrDef* sd = FindStr(r.id)) SetWindowTextW(c, (g_s.*(sd->field)).c_str());
        } else {
            InvalidateRect(c, nullptr, FALSE);
        }
    }
    EnableWindow(GetDlgItem(w, ID_BLUR), g_s.effect == FX_CUSTOM);
    EnableWindow(GetDlgItem(w, ID_EDGEPUSH), g_s.autoHideMaximized);
    FillOrderList(w, -1);
    InvalidateRect(w, nullptr, FALSE);
    g_syncing = false;
}

void ApplyDarkTheme(HWND c, const wchar_t* cls) {
    if (!g_uc.dark) return;
    if (!_wcsicmp(cls, L"COMBOBOX") || !_wcsicmp(cls, L"EDIT")) SetWindowTheme(c, L"DarkMode_CFD", nullptr);
    else SetWindowTheme(c, L"DarkMode_Explorer", nullptr);
}

void BuildSettingsControls(HWND w) {
    HINSTANCE inst = (HINSTANCE)&__ImageBase;
    UINT dpi = GetDpiForWindow(w);
    auto S = [&](int v) { return MulDiv(v, dpi, 96); };

    g_uiFont = CreateFontW(-S(14), 0, 0, 0, FW_NORMAL, 0, 0, 0, DEFAULT_CHARSET, 0, 0, CLEARTYPE_QUALITY, 0,
                           L"Segoe UI Variable Text");
    g_uiFontBold = CreateFontW(-S(14), 0, 0, 0, FW_SEMIBOLD, 0, 0, 0, DEFAULT_CHARSET, 0, 0, CLEARTYPE_QUALITY, 0,
                               L"Segoe UI Variable Text");
    g_uiFontSmall = CreateFontW(-S(12), 0, 0, 0, FW_NORMAL, 0, 0, 0, DEFAULT_CHARSET, 0, 0, CLEARTYPE_QUALITY, 0,
                                L"Segoe UI Variable Text");
    g_uiFontTitle = CreateFontW(-S(28), 0, 0, 0, FW_SEMIBOLD, 0, 0, 0, DEFAULT_CHARSET, 0, 0, CLEARTYPE_QUALITY,
                                0, L"Segoe UI Variable Display");
    g_uiIcon = CreateIconFont(S(16));

    DefineUi();
    g_settingsClientW = S(880);
    g_settingsClientH = LayoutUi(dpi);
    if (g_settingsClientH < S(600)) g_settingsClientH = S(600);

    auto mk = [&](int page, const wchar_t* cls, const wchar_t* text, DWORD style, RECT r, int id, DWORD ex = 0) {
        HWND c = CreateWindowExW(ex, cls, text, WS_CHILD | style, r.left, r.top, r.right - r.left, r.bottom - r.top,
                                 w, (HMENU)(INT_PTR)id, inst, nullptr);
        SendMessageW(c, WM_SETFONT, (WPARAM)g_uiFont, TRUE);
        ApplyDarkTheme(c, cls);
        g_uiCtls.push_back({c, page});
        return c;
    };

    for (auto& r : g_ui) {
        RECT rc = r.rc;
        int right = rc.right - S(16), cy = (rc.top + rc.bottom) / 2;
        switch (r.type) {
        case UI_TOGGLE:
        case UI_TOGGLE2:
            mk(r.page, L"BUTTON", T(r.label).c_str(), BS_OWNERDRAW | WS_TABSTOP, rc, r.id);
            break;
        case UI_SLIDER: {
            HWND t = mk(r.page, TRACKBAR_CLASSW, L"", TBS_HORZ | TBS_NOTICKS | WS_TABSTOP,
                        {right - S(264), cy - S(14), right - S(60), cy + S(14)}, r.id);
            int mn, mx;
            SliderRange(r.id, mn, mx);
            SendMessageW(t, TBM_SETRANGE, TRUE, MAKELPARAM(mn, mx));
            break;
        }
        case UI_COMBO: {
            HWND cb = mk(r.page, L"COMBOBOX", L"", CBS_DROPDOWNLIST | WS_VSCROLL | WS_TABSTOP,
                         {right - S(240), cy - S(15), right, cy + S(260)}, r.id);
            FillCombo(cb, r.id);
            SendMessageW(cb, CB_SETDROPPEDWIDTH, S(260), 0);
            break;
        }
        case UI_COLOR:
            mk(r.page, L"BUTTON", L"", BS_OWNERDRAW | WS_TABSTOP, {right - S(56), cy - S(14), right, cy + S(14)}, r.id);
            break;
        case UI_EDIT:
            mk(r.page, L"EDIT", L"", ES_AUTOHSCROLL | WS_TABSTOP | WS_BORDER,
               {right - S(240), cy - S(14), right, cy + S(14)}, r.id);
            break;
        case UI_EDITBROWSE:
            mk(r.page, L"EDIT", L"", ES_AUTOHSCROLL | WS_TABSTOP | WS_BORDER,
               {right - S(240), cy - S(14), right - S(44), cy + S(14)}, r.id);
            mk(r.page, L"BUTTON", L"…", BS_PUSHBUTTON | WS_TABSTOP, {right - S(38), cy - S(15), right, cy + S(15)},
               ID_LOGOBROWSE);
            break;
        case UI_BUTTON:
            mk(r.page, L"BUTTON", T(L"Zurücksetzen"), BS_PUSHBUTTON | WS_TABSTOP,
               {right - S(160), cy - S(16), right, cy + S(16)}, r.id);
            break;
        case UI_ORDER: {
            int x0 = rc.left + S(16), top = rc.top + S(44);
            mk(r.page, L"LISTBOX", L"", LBS_NOTIFY | LBS_NOINTEGRALHEIGHT | WS_VSCROLL | WS_TABSTOP | WS_BORDER,
               {x0, top, x0 + S(320), rc.bottom - S(16)}, ID_ORDERLIST);
            int bx = x0 + S(336);
            mk(r.page, L"BUTTON", T(L"▲  Nach oben"), BS_PUSHBUTTON | WS_TABSTOP, {bx, top, bx + S(150), top + S(32)},
               ID_ORDERUP);
            mk(r.page, L"BUTTON", T(L"▼  Nach unten"), BS_PUSHBUTTON | WS_TABSTOP,
               {bx, top + S(40), bx + S(150), top + S(72)}, ID_ORDERDOWN);
            mk(r.page, L"BUTTON", T(L"Standard"), BS_PUSHBUTTON | WS_TABSTOP,
               {bx, rc.bottom - S(48), bx + S(150), rc.bottom - S(16)}, ID_ORDERRESET);
            break;
        }
        default:
            break;
        }
    }
    SetPage(w, g_page);
}

// ---------- Zeichnen ----------
void FillRoundAA(HDC dc, RECT r, float rad, COLORREF fill, COLORREF border = CLR_INVALID) {
    Gdiplus::Graphics g(dc);
    g.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
    g.SetPixelOffsetMode(Gdiplus::PixelOffsetModeHalf);
    Gdiplus::GraphicsPath p;
    AddRoundRect(p, (float)r.left, (float)r.top, (float)(r.right - r.left - 1), (float)(r.bottom - r.top - 1), rad);
    Gdiplus::SolidBrush b(GpCol(fill));
    g.FillPath(&b, &p);
    if (border != CLR_INVALID) {
        Gdiplus::Pen pen(GpCol(border), 1.0f);
        g.DrawPath(&pen, &p);
    }
}

RECT NavRect(int i, UINT dpi) {
    auto S = [&](int v) { return MulDiv(v, dpi, 96); };
    return {S(12), S(76) + i * S(42), S(208), S(76) + i * S(42) + S(38)};
}

void PaintSettings(HWND w, HDC hdc) {
    RECT rc;
    GetClientRect(w, &rc);
    UINT dpi = GetDpiForWindow(w);
    auto S = [&](int v) { return MulDiv(v, dpi, 96); };
    HDC mem = CreateCompatibleDC(hdc);
    HBITMAP bmp = CreateCompatibleBitmap(hdc, rc.right, rc.bottom);
    HGDIOBJ oldBmp = SelectObject(mem, bmp);
    SetBkMode(mem, TRANSPARENT);

    HBRUSH bg = CreateSolidBrush(g_uc.bg);
    FillRect(mem, &rc, bg);
    DeleteObject(bg);
    RECT side{0, 0, S(220), rc.bottom};
    HBRUSH sb = CreateSolidBrush(g_uc.side);
    FillRect(mem, &side, sb);
    DeleteObject(sb);

    auto text = [&](const std::wstring& s, RECT r, HFONT f, COLORREF c, UINT fmt) {
        SelectObject(mem, f);
        SetTextColor(mem, c);
        DrawTextW(mem, s.c_str(), -1, &r, fmt | DT_NOPREFIX);
    };

    // Seitenleiste
    text(T(L"Menüleiste"), {S(24), S(22), S(208), S(56)}, g_uiFontBold, g_uc.text, DT_LEFT | DT_VCENTER | DT_SINGLELINE);
    for (int i = 0; i < kPageCount; i++) {
        RECT nr = NavRect(i, dpi);
        if (i == g_page || i == g_hoverNav)
            FillRoundAA(mem, nr, (float)S(6), i == g_page ? g_uc.card : Blend(g_uc.card, g_uc.side, 55));
        if (i == g_page) {
            RECT bar{nr.left, nr.top + S(10), nr.left + S(3), nr.bottom - S(10)};
            FillRoundAA(mem, bar, S(3) / 2.0f, g_uc.accent);
        }
        wchar_t gs[2] = {kPages[i].glyph, 0};
        text(gs, {nr.left + S(12), nr.top, nr.left + S(40), nr.bottom}, g_uiIcon, g_uc.text,
             DT_CENTER | DT_VCENTER | DT_SINGLELINE);
        text(T(kPages[i].name), {nr.left + S(46), nr.top, nr.right, nr.bottom}, i == g_page ? g_uiFontBold : g_uiFont,
             g_uc.text, DT_LEFT | DT_VCENTER | DT_SINGLELINE);
    }

    // Inhalt
    text(T(kPages[g_page].name), {S(248), S(20), S(852), S(64)}, g_uiFontTitle, g_uc.text,
         DT_LEFT | DT_VCENTER | DT_SINGLELINE);
    for (auto& r : g_ui) {
        if (r.page != g_page) continue;
        RECT c = r.rc;
        if (r.type == UI_SECTION) {
            text(T(r.label), {c.left + S(2), c.top, c.right, c.bottom - S(6)}, g_uiFontBold, g_uc.text,
                 DT_LEFT | DT_BOTTOM | DT_SINGLELINE);
            continue;
        }
        if (r.type == UI_TOGGLE || r.type == UI_TOGGLE2) continue;  // zeichnen sich selbst
        FillRoundAA(mem, c, (float)S(6), g_uc.card, g_uc.border);
        if (r.type == UI_NOTE) {
            text(T(r.label), {c.left + S(16), c.top + S(10), c.right - S(16), c.bottom - S(8)}, g_uiFont, g_uc.sub,
                 DT_LEFT | DT_WORDBREAK);
            continue;
        }
        if (r.type == UI_ORDER) {
            text(T(r.label), {c.left + S(16), c.top, c.right - S(16), c.top + S(40)}, g_uiFont, g_uc.text,
                 DT_LEFT | DT_VCENTER | DT_SINGLELINE);
            continue;
        }
        text(T(r.label), {c.left + S(16), c.top, c.right - S(280), c.bottom}, g_uiFont, g_uc.text,
             DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
        if (r.type == UI_SLIDER)
            text(SliderText(r.id), {c.right - S(70), c.top, c.right - S(16), c.bottom}, g_uiFont, g_uc.sub,
                 DT_RIGHT | DT_VCENTER | DT_SINGLELINE);
    }

    BitBlt(hdc, 0, 0, rc.right, rc.bottom, mem, 0, 0, SRCCOPY);
    SelectObject(mem, oldBmp);
    DeleteObject(bmp);
    DeleteDC(mem);
}

// Schalter (wie in den Windows-11-Einstellungen) und Farbfelder
void DrawSettingsItem(const DRAWITEMSTRUCT* d) {
    RECT r = d->rcItem;
    int w = r.right - r.left, h = r.bottom - r.top;
    HDC mem = CreateCompatibleDC(d->hDC);
    HBITMAP bmp = CreateCompatibleBitmap(d->hDC, w, h);
    HGDIOBJ oldBmp = SelectObject(mem, bmp);
    SetBkMode(mem, TRANSPARENT);
    UINT dpi = GetDpiForWindow(d->hwndItem);
    auto S = [&](int v) { return MulDiv(v, dpi, 96); };
    RECT lr{0, 0, w, h};

    if (const CheckDef* cd = FindCheck((int)d->CtlID)) {
        HBRUSH bg = CreateSolidBrush(g_uc.bg);
        FillRect(mem, &lr, bg);
        DeleteObject(bg);
        FillRoundAA(mem, lr, (float)S(6), g_uc.card, g_uc.border);
        bool on = g_s.*(cd->field);
        wchar_t label[128] = L"";
        GetWindowTextW(d->hwndItem, label, 128);
        SelectObject(mem, g_uiFont);
        SetTextColor(mem, g_uc.text);
        RECT tr{S(16), 0, w - S(110), h};
        DrawTextW(mem, label, -1, &tr, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS | DT_NOPREFIX);
        SetTextColor(mem, g_uc.sub);
        RECT st{w - S(110), 0, w - S(66), h};
        DrawTextW(mem, on ? T(L"Ein") : T(L"Aus"), -1, &st, DT_RIGHT | DT_VCENTER | DT_SINGLELINE);
        // Schalter
        float sw = (float)S(40), sh = (float)S(20);
        float sx = (float)(w - S(16)) - sw, sy = (h - sh) / 2;
        Gdiplus::Graphics g(mem);
        g.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
        g.SetPixelOffsetMode(Gdiplus::PixelOffsetModeHalf);
        Gdiplus::GraphicsPath pill;
        AddRoundRect(pill, sx, sy, sw, sh, sh / 2);
        float kd = sh - (float)S(8);
        if (on) {
            Gdiplus::SolidBrush ab(GpCol(g_uc.accent));
            g.FillPath(&ab, &pill);
            Gdiplus::SolidBrush kb(GpCol(TextOn(g_uc.accent)));
            g.FillEllipse(&kb, sx + sw - kd - S(4), sy + S(4), kd, kd);
        } else {
            Gdiplus::Pen pp(GpCol(g_uc.sub), 1.0f);
            g.DrawPath(&pp, &pill);
            Gdiplus::SolidBrush kb(GpCol(g_uc.sub));
            g.FillEllipse(&kb, sx + S(4), sy + S(4), kd, kd);
        }
        if (d->itemState & ODS_FOCUS) {
            Gdiplus::GraphicsPath fp;
            AddRoundRect(fp, sx - 3, sy - 3, sw + 6, sh + 6, sh / 2 + 3);
            Gdiplus::Pen fpen(GpCol(g_uc.text, 120), 1.0f);
            g.DrawPath(&fpen, &fp);
        }
    } else {
        // Farbfeld
        COLORREF col = d->CtlID == ID_BG ? g_s.bg : d->CtlID == ID_FG ? g_s.fg : HighlightColor();
        HBRUSH bg = CreateSolidBrush(g_uc.card);
        FillRect(mem, &lr, bg);
        DeleteObject(bg);
        FillRoundAA(mem, lr, (float)S(5), col, g_uc.sub);
    }
    BitBlt(d->hDC, r.left, r.top, w, h, mem, 0, 0, SRCCOPY);
    SelectObject(mem, oldBmp);
    DeleteObject(bmp);
    DeleteDC(mem);
}

int NavHit(HWND w, POINT p) {
    UINT dpi = GetDpiForWindow(w);
    for (int i = 0; i < kPageCount; i++) {
        RECT nr = NavRect(i, dpi);
        if (PtInRect(&nr, p)) return i;
    }
    return -1;
}

void SaveOrder() {
    std::wstring str;
    for (size_t i = 0; i < g_order.size(); i++) str += (i ? L"," : L"") + std::to_wstring(g_order[i]);
    g_s.order = str;
}

LRESULT CALLBACK SettingsProc(HWND w, UINT msg, WPARAM wp, LPARAM lp) {
    switch (msg) {
    case WM_CREATE: {
        UpdateUiColors();
        BOOL dark = g_uc.dark;
        DwmSetWindowAttribute(w, 20, &dark, sizeof(dark));  // dunkle Titelleiste
        COLORREF cap = g_uc.side, capText = g_uc.text;
        DwmSetWindowAttribute(w, 35, &cap, sizeof(cap));      // Farbe der Titelleiste
        DwmSetWindowAttribute(w, 36, &capText, sizeof(capText));
        BuildSettingsControls(w);
        return 0;
    }
    case WM_ERASEBKGND:
        return 1;
    case WM_PAINT: {
        PAINTSTRUCT ps;
        HDC dc = BeginPaint(w, &ps);
        PaintSettings(w, dc);
        EndPaint(w, &ps);
        return 0;
    }
    case WM_CTLCOLORSTATIC:
    case WM_CTLCOLORBTN:
        SetBkColor((HDC)wp, g_uc.card);
        SetTextColor((HDC)wp, g_uc.text);
        return (LRESULT)g_brCard;
    case WM_CTLCOLOREDIT:
    case WM_CTLCOLORLISTBOX:
        SetBkColor((HDC)wp, g_uc.input);
        SetTextColor((HDC)wp, g_uc.text);
        return (LRESULT)g_brInput;
    case WM_DRAWITEM:
        DrawSettingsItem((const DRAWITEMSTRUCT*)lp);
        return TRUE;
    case WM_MOUSEMOVE: {
        if (!g_navTracking) {
            TRACKMOUSEEVENT t{sizeof(t), TME_LEAVE, w, 0};
            TrackMouseEvent(&t);
            g_navTracking = true;
        }
        int hv = NavHit(w, {(short)LOWORD(lp), (short)HIWORD(lp)});
        if (hv != g_hoverNav) {
            g_hoverNav = hv;
            InvalidateRect(w, nullptr, FALSE);
        }
        return 0;
    }
    case WM_MOUSELEAVE:
        g_navTracking = false;
        if (g_hoverNav != -1) {
            g_hoverNav = -1;
            InvalidateRect(w, nullptr, FALSE);
        }
        return 0;
    case WM_LBUTTONDOWN: {
        int nv = NavHit(w, {(short)LOWORD(lp), (short)HIWORD(lp)});
        if (nv >= 0 && nv != g_page) SetPage(w, nv);
        return 0;
    }
    case WM_HSCROLL: {
        HWND t = (HWND)lp;
        int id = GetDlgCtrlID(t);
        int* f = SliderField(id);
        if (!f) return 0;
        *f = (int)SendMessageW(t, TBM_GETPOS, 0, 0);
        InvalidateRect(w, nullptr, FALSE);
        // Höhe/Skalierung erst beim Loslassen anwenden (sonst springen alle Fenster)
        if (!g_syncing && ((id != ID_HEIGHT && id != ID_SCALE) || LOWORD(wp) == TB_ENDTRACK)) Commit();
        return 0;
    }
    case WM_COMMAND: {
        int id = LOWORD(wp), code = HIWORD(wp);
        if (g_syncing) return 0;
        if (const CheckDef* c = FindCheck(id)) {
            if (code == BN_CLICKED) {
                g_s.*(c->field) = !(g_s.*(c->field));
                Commit();
                if (id == 228) EnableWindow(GetDlgItem(w, ID_EDGEPUSH), g_s.autoHideMaximized);
                InvalidateRect((HWND)lp, nullptr, FALSE);
            }
            return 0;
        }
        if (const StrDef* s = FindStr(id)) {
            if (code == EN_CHANGE) {
                wchar_t buf[256] = L"";
                GetDlgItemTextW(w, id, buf, 256);
                g_s.*(s->field) = buf;
                Commit();
            }
            return 0;
        }
        if (code == CBN_SELCHANGE) {
            int sel = (int)SendMessageW((HWND)lp, CB_GETCURSEL, 0, 0);
            if (id == ID_MONITOR) {
                if (sel >= 0 && sel < (int)g_monChoices.size()) g_s.monitor = g_monChoices[sel];
                Commit();
            } else if (int* f = ComboField(id)) {
                bool darkBefore = g_uc.dark;
                *f = sel;
                Commit();
                if (id == ID_EFFECT) EnableWindow(GetDlgItem(w, ID_BLUR), g_s.effect == FX_CUSTOM);
                InvalidateRect(GetDlgItem(w, ID_BG), nullptr, FALSE);
                InvalidateRect(GetDlgItem(w, ID_FG), nullptr, FALSE);
                InvalidateRect(GetDlgItem(w, ID_HLCOLOR), nullptr, FALSE);
                if (id == ID_THEME && SettingsDark() != darkBefore) PostMessageW(w, WM_SETTINGS_REBUILD, 0, 0);
            }
            return 0;
        }
        switch (id) {
        case ID_BG:
        case ID_FG:
        case ID_HLCOLOR:
            if (code == BN_CLICKED) {
                static COLORREF cust[16];
                CHOOSECOLORW cc{sizeof(cc)};
                cc.hwndOwner = w;
                cc.rgbResult = id == ID_BG ? g_s.bg : id == ID_FG ? g_s.fg : HighlightColor();
                cc.lpCustColors = cust;
                cc.Flags = CC_FULLOPEN | CC_RGBINIT;
                if (ChooseColorW(&cc)) {
                    if (id == ID_HLCOLOR) {
                        g_s.highlightColor = cc.rgbResult;
                        g_s.highlightMode = 1;  // eigene Farbe
                    } else {
                        g_s.customBg = g_s.bg;
                        g_s.customFg = g_s.fg;
                        (id == ID_BG ? g_s.customBg : g_s.customFg) = cc.rgbResult;
                        g_s.theme = THEME_CUSTOM;  // eigene Farbe → Design "Eigene Farben"
                    }
                    Commit();
                    SyncControls(w);
                }
            }
            break;
        case ID_LOGOBROWSE:
            if (code == BN_CLICKED) {
                wchar_t file[MAX_PATH] = L"";
                OPENFILENAMEW ofn{sizeof(ofn)};
                ofn.hwndOwner = w;
                ofn.lpstrFilter = g_de ? L"Bilder (*.png;*.ico;*.jpg;*.bmp)\0*.png;*.ico;*.jpg;*.jpeg;*.bmp\0Alle Dateien\0*.*\0"
                                       : L"Images (*.png;*.ico;*.jpg;*.bmp)\0*.png;*.ico;*.jpg;*.jpeg;*.bmp\0All files\0*.*\0";
                ofn.lpstrFile = file;
                ofn.nMaxFile = MAX_PATH;
                ofn.Flags = OFN_FILEMUSTEXIST | OFN_PATHMUSTEXIST | OFN_NOCHANGEDIR;
                if (GetOpenFileNameW(&ofn)) {
                    g_s.logoMode = 2;
                    g_s.logoPath = file;
                    Commit();
                    SyncControls(w);
                }
            }
            break;
        case ID_ORDERUP:
        case ID_ORDERDOWN:
            if (code == BN_CLICKED) {
                int sel = (int)SendDlgItemMessageW(w, ID_ORDERLIST, LB_GETCURSEL, 0, 0);
                int to = id == ID_ORDERUP ? sel - 1 : sel + 1;
                if (sel >= 0 && to >= 0 && to < (int)g_order.size()) {
                    std::swap(g_order[sel], g_order[to]);
                    SaveOrder();
                    Commit();
                    FillOrderList(w, to);
                }
                SetFocus(GetDlgItem(w, ID_ORDERLIST));
            }
            break;
        case ID_ORDERRESET:
            if (code == BN_CLICKED) {
                g_s.order = L"";
                Commit();
                FillOrderList(w, -1);
            }
            break;
        case ID_RESET:
            if (code == BN_CLICKED &&
                MessageBoxW(w, T(L"Alle Einstellungen auf Standard zurücksetzen?"), T(L"Zurücksetzen"),
                            MB_YESNO | MB_ICONQUESTION) == IDYES) {
                bool darkBefore = g_uc.dark;
                SetDefaults(g_s);
                Commit();
                SyncControls(w);
                if (SettingsDark() != darkBefore) PostMessageW(w, WM_SETTINGS_REBUILD, 0, 0);
            }
            break;
        case IDCANCEL:
            DestroyWindow(w);
            break;
        }
        return 0;
    }
    case WM_SETTINGS_REBUILD:
        // Hell/Dunkel gewechselt → Fenster mit neuen Farben neu aufbauen
        DestroyWindow(w);
        ShowSettings();
        return 0;
    case WM_DESTROY:
        g_settingsWnd = nullptr;
        g_uiCtls.clear();
        for (HFONT* f : {&g_uiFont, &g_uiFontBold, &g_uiFontTitle, &g_uiFontSmall, &g_uiIcon})
            if (*f) { DeleteObject(*f); *f = nullptr; }
        return 0;
    }
    return DefWindowProcW(w, msg, wp, lp);
}

void ShowSettings() {
    if (g_settingsWnd) {
        ShowWindow(g_settingsWnd, SW_RESTORE);
        SetForegroundWindow(g_settingsWnd);
        return;
    }
    HINSTANCE inst = (HINSTANCE)&__ImageBase;
    DWORD style = WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX | WS_CLIPCHILDREN;
    g_settingsWnd = CreateWindowExW(0, kSettingsClass, T(L"Menüleiste – Einstellungen"), style,
                                    CW_USEDEFAULT, CW_USEDEFAULT, 100, 100,
                                    nullptr, nullptr, inst, nullptr);
    if (!g_settingsWnd) return;

    UINT dpi = GetDpiForWindow(g_settingsWnd);
    RECT r{0, 0, g_settingsClientW, g_settingsClientH};
    AdjustWindowRectExForDpi(&r, style, FALSE, 0, dpi);
    int ww = r.right - r.left, wh = r.bottom - r.top;

    MONITORINFO mi{sizeof(mi)};
    GetMonitorInfoW(MonitorFromPoint({0, 0}, MONITOR_DEFAULTTOPRIMARY), &mi);
    int x = mi.rcWork.left + (mi.rcWork.right - mi.rcWork.left - ww) / 2;
    int y = mi.rcWork.top + (mi.rcWork.bottom - mi.rcWork.top - wh) / 2;
    if (y < mi.rcWork.top) y = mi.rcWork.top;
    SetWindowPos(g_settingsWnd, nullptr, x, y, ww, wh, SWP_NOZORDER);

    SyncControls(g_settingsWnd);
    ShowWindow(g_settingsWnd, SW_SHOW);
    SetForegroundWindow(g_settingsWnd);
}

// ======================================================================
// Kleine Helfer für Menüs
// ======================================================================
void OpenUri(const wchar_t* uri) {
    ShellExecuteW(nullptr, L"open", uri, nullptr, nullptr, SW_SHOWNORMAL);
}

void Run(const wchar_t* file, const wchar_t* args = nullptr, int show = SW_SHOWNORMAL) {
    ShellExecuteW(nullptr, L"open", file, args, nullptr, show);
}

bool Confirm(const std::wstring& text, const wchar_t* title) {
    return MessageBoxW(nullptr, T(text).c_str(), T(title),
                       MB_YESNO | MB_ICONQUESTION | MB_TOPMOST | MB_SETFOREGROUND) == IDYES;
}

std::wstring ProcessPathOf(HWND w) {
    DWORD pid = 0;
    GetWindowThreadProcessId(w, &pid);
    HANDLE p = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
    if (!p) return L"";
    wchar_t path[MAX_PATH];
    DWORD n = MAX_PATH;
    BOOL ok = QueryFullProcessImageNameW(p, 0, path, &n);
    CloseHandle(p);
    return ok ? std::wstring(path) : std::wstring();
}

bool IsShellWindow(HWND w) {
    wchar_t cls[64] = L"";
    GetClassNameW(w, cls, 64);
    return !wcscmp(cls, L"Progman") || !wcscmp(cls, L"WorkerW") ||
           !wcscmp(cls, L"Shell_TrayWnd") || !wcscmp(cls, L"Shell_SecondaryTrayWnd");
}

std::wstring FmtUptime() {
    ULONGLONG secs = GetTickCount64() / 1000;
    int d = (int)(secs / 86400), hh = (int)((secs % 86400) / 3600), mm = (int)((secs % 3600) / 60);
    wchar_t t[48];
    if (d > 0) swprintf(t, 48, T(L"%d Tage, %d Std."), d, hh);
    else       swprintf(t, 48, T(L"%d Std., %d Min."), hh, mm);
    return t;
}

void SystemSleep() {
    typedef BOOLEAN(WINAPI * SetSuspendState_t)(BOOLEAN, BOOLEAN, BOOLEAN);
    HMODULE m = LoadLibraryW(L"powrprof.dll");
    if (!m) return;
    auto f = (SetSuspendState_t)GetProcAddress(m, "SetSuspendState");
    if (f) f(FALSE, FALSE, FALSE);
    FreeLibrary(m);
}

void SetVolume(float v) {
    IAudioEndpointVolume* ep = GetEndpointVolume();
    if (!ep) return;
    ep->SetMasterVolumeLevelScalar(v, nullptr);
    if (v > 0.005f) ep->SetMute(FALSE, nullptr);
    ep->Release();
    g_st.volume = v;
}

// ---------- Audiogeräte ----------
static const PROPERTYKEY kPKEY_FriendlyName =
    {{0xa45c254e, 0xdf1c, 0x4efd, {0x80, 0x20, 0x67, 0xd1, 0x46, 0xa8, 0x50, 0xe0}}, 14};
static const GUID kCLSID_PolicyConfig =
    {0x870af99c, 0x171d, 0x4f9e, {0xaf, 0x0d, 0xe6, 0x3d, 0xf4, 0x0c, 0x2b, 0xc9}};
static const GUID kIID_IPolicyConfig =
    {0xf8679f50, 0x850a, 0x41cf, {0x9c, 0x72, 0x43, 0x0f, 0x29, 0x02, 0x90, 0xc8}};

// Undokumentiertes Interface zum Umschalten des Standard-Ausgabegeräts
struct IPolicyConfig : public IUnknown {
    virtual HRESULT STDMETHODCALLTYPE GetMixFormat(PCWSTR, void**) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetDeviceFormat(PCWSTR, INT, void**) = 0;
    virtual HRESULT STDMETHODCALLTYPE ResetDeviceFormat(PCWSTR) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetDeviceFormat(PCWSTR, void*, void*) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetProcessingPeriod(PCWSTR, INT, void*, void*) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetProcessingPeriod(PCWSTR, void*) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetShareMode(PCWSTR, void*) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetShareMode(PCWSTR, void*) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetPropertyValue(PCWSTR, void*, void*) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetPropertyValue(PCWSTR, void*, void*) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetDefaultEndpoint(PCWSTR, ERole) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetEndpointVisibility(PCWSTR, INT) = 0;
};

struct AudioDev { std::wstring id, name; bool def = false; int kind = 2; };
static std::vector<AudioDev> g_audioDeviceListCache;
static ULONGLONG g_audioDeviceListCacheTick = 0;

static void InvalidateAudioDeviceListCache() {
    g_audioDeviceListCacheTick = 0;
}

// Audio-Geraete werden in Menues haeufig erneut benoetigt. Die COM-Aufzaehlung
// wird fuer 5 s wiederverwendet; explizite Umschaltaktionen koennen sie erzwingen.
std::vector<AudioDev> ListAudioDevices(bool forceRefresh = false) {
    const ULONGLONG now = GetTickCount64();
    if (!forceRefresh && g_audioDeviceListCacheTick &&
        now - g_audioDeviceListCacheTick < 5000)
        return g_audioDeviceListCache;

    std::vector<AudioDev> out;
    if (!g_audioEnum) return out;
    std::wstring defId;
    IMMDevice* def = nullptr;
    if (SUCCEEDED(g_audioEnum->GetDefaultAudioEndpoint(eRender, eConsole, &def)) && def) {
        LPWSTR id = nullptr;
        if (SUCCEEDED(def->GetId(&id)) && id) { defId = id; CoTaskMemFree(id); }
        def->Release();
    }
    IMMDeviceCollection* col = nullptr;
    if (FAILED(g_audioEnum->EnumAudioEndpoints(eRender, DEVICE_STATE_ACTIVE, &col)) || !col) {
        g_audioDeviceListCacheTick = now;
        return g_audioDeviceListCache;
    }
    UINT n = 0;
    col->GetCount(&n);
    for (UINT i = 0; i < n; i++) {
        IMMDevice* d = nullptr;
        if (FAILED(col->Item(i, &d)) || !d) continue;
        AudioDev ad;
        LPWSTR id = nullptr;
        if (SUCCEEDED(d->GetId(&id)) && id) { ad.id = id; CoTaskMemFree(id); }
        IPropertyStore* ps = nullptr;
        if (SUCCEEDED(d->OpenPropertyStore(STGM_READ, &ps)) && ps) {
            PROPVARIANT pv;
            PropVariantInit(&pv);
            if (SUCCEEDED(ps->GetValue(kPKEY_FriendlyName, &pv)) && pv.vt == VT_LPWSTR && pv.pwszVal)
                ad.name = pv.pwszVal;
            PropVariantClear(&pv);
            ps->Release();
        }
        if (ad.name.empty()) ad.name = L"Audiogerät";
        ad.def = !defId.empty() && ad.id == defId;
        ad.kind = DeviceKind(d);
        out.push_back(ad);
        d->Release();
    }
    col->Release();
    g_audioDeviceListCache = out;
    g_audioDeviceListCacheTick = now;
    return out;
}

void SetDefaultAudio(const std::wstring& id) {
    IPolicyConfig* pc = nullptr;
    if (SUCCEEDED(CoCreateInstance(kCLSID_PolicyConfig, nullptr, CLSCTX_ALL, kIID_IPolicyConfig,
                                   (void**)&pc)) && pc) {
        pc->SetDefaultEndpoint(id.c_str(), eConsole);
        pc->SetDefaultEndpoint(id.c_str(), eMultimedia);
        pc->SetDefaultEndpoint(id.c_str(), eCommunications);
        pc->Release();
    }
    InvalidateAudioDeviceListCache();
}

// ---------- Ausgabegerät umschalten (Win+Alt+Leertaste) ----------
// Auswahl der Geräte, zwischen denen umgeschaltet wird (leer = alle). Wird dauerhaft gespeichert.
std::vector<std::wstring> g_cycleIds;
bool g_hotkeyReg = false;
#define HOTKEY_OUTPUT 1

void LoadCycleIds() {
    g_cycleIds.clear();
    wchar_t buf[4096] = L"";
    Wh_GetStringValue(L"cycleDevices", buf, 4096);
    std::wstring s = buf, cur;
    for (wchar_t ch : s + L"|") {
        if (ch == L'|') {
            if (!cur.empty()) g_cycleIds.push_back(cur);
            cur.clear();
        } else {
            cur += ch;
        }
    }
}

void SaveCycleIds() {
    std::wstring s;
    for (size_t i = 0; i < g_cycleIds.size(); i++) s += (i ? L"|" : L"") + g_cycleIds[i];
    Wh_SetStringValue(L"cycleDevices", s.c_str());
}

// Einmalig: bei der ersten Nutzung die aktuell vorhandenen Geräte als Auswahl speichern.
// Danach gilt nur noch die gespeicherte Liste – neu hinzukommende Geräte sind NICHT automatisch ausgewählt.
static void EnsureCycleInit() {
    if (Wh_GetIntValue(L"cycleInit", 0)) return;
    if (!g_audioEnum) return;  // später erneut versuchen
    if (g_cycleIds.empty())
        for (auto& d : ListAudioDevices(true)) g_cycleIds.push_back(d.id);
    SaveCycleIds();
    Wh_SetIntValue(L"cycleInit", 1);
}

bool CycleIncludes(const std::wstring& id) {
    EnsureCycleInit();
    return std::find(g_cycleIds.begin(), g_cycleIds.end(), id) != g_cycleIds.end();
}

void ToggleCycleDevice(const std::wstring& id) {
    EnsureCycleInit();
    auto it = std::find(g_cycleIds.begin(), g_cycleIds.end(), id);
    if (it != g_cycleIds.end()) {
        if (g_cycleIds.size() > 1) g_cycleIds.erase(it);  // mindestens ein Gerät bleibt ausgewählt
    } else {
        g_cycleIds.push_back(id);
    }
    SaveCycleIds();
}



// ---------- Umschalt-Anzeige (Symbol + Name des neuen Geräts) ----------
static HWND g_osd = nullptr;
static int g_osdKind = 2, g_osdIdx = 0, g_osdCount = 0, g_osdAlpha = 255;
static UINT g_osdDpi = 96;
static std::wstring g_osdName;

void DrawTouchpadIcon(HDC dc, RECT r, COLORREF col, UINT dpi);
static void OsdPaint(HWND h, HDC dc) {
    RECT rc;
    GetClientRect(h, &rc);
    UINT dpi = g_osdDpi;
    COLORREF bg = g_s.bg, fg = g_s.fg;
    HDC mem = CreateCompatibleDC(dc);
    HBITMAP bmp = CreateCompatibleBitmap(dc, rc.right, rc.bottom);
    HGDIOBJ ob = SelectObject(mem, bmp);
    HBRUSH br = CreateSolidBrush(bg);
    FillRect(mem, &rc, br);
    DeleteObject(br);
    HBRUSH bb = CreateSolidBrush(Blend(fg, bg, 22));
    FrameRect(mem, &rc, bb);
    DeleteObject(bb);
    SetBkMode(mem, TRANSPARENT);

    int cy = MulDiv(46, dpi, 96);
    if (g_osdKind == 8) {  // touchpad
        RECT ir{0, cy - MulDiv(30, dpi, 96), rc.right, cy + MulDiv(30, dpi, 96)};
        DrawTouchpadIcon(mem, ir, fg, (UINT)(dpi * 22 / 10));
    } else if (g_s.style == 1) {
        float sc = dpi / 96.f * 2.2f;
        float w = DevShapeW(g_osdKind) * sc;
        DrawDevShape(mem, g_osdKind, (rc.right - w) / 2.f, (float)cy, sc, fg);
    } else {
        HFONT f = CreateIconFont(MulDiv(40, dpi, 96));
        HGDIOBJ of = SelectObject(mem, f);
        SetTextColor(mem, fg);
        wchar_t gl[2] = {DevGlyph(g_osdKind), 0};
        RECT ir{0, cy - MulDiv(30, dpi, 96), rc.right, cy + MulDiv(30, dpi, 96)};
        DrawTextW(mem, gl, -1, &ir, DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);
        SelectObject(mem, of);
        DeleteObject(f);
    }

    HFONT tf = CreateFontW(-MulDiv(11, dpi, 72), 0, 0, 0, FW_SEMIBOLD, 0, 0, 0, DEFAULT_CHARSET, 0, 0,
                           ANTIALIASED_QUALITY, 0, L"Segoe UI Variable Text");
    HGDIOBJ ot = SelectObject(mem, tf);
    SetTextColor(mem, fg);
    int pad = MulDiv(16, dpi, 96);
    RECT tr{pad, MulDiv(80, dpi, 96), rc.right - pad, MulDiv(104, dpi, 96)};
    DrawTextW(mem, g_osdName.c_str(), -1, &tr, DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX | DT_END_ELLIPSIS);
    SelectObject(mem, ot);
    DeleteObject(tf);

    // ein Punkt pro Gerät der Umschalt-Liste, der aktuelle hervorgehoben
    if (g_osdCount > 1) {
        Gdiplus::Graphics g(mem);
        SetupGraphics(g);
        float d = 6.f * dpi / 96.f, gap = 8.f * dpi / 96.f;
        float total = g_osdCount * d + (g_osdCount - 1) * gap;
        float x0 = (rc.right - total) / 2.f, y0 = MulDiv(113, dpi, 96) - d / 2.f;
        for (int i = 0; i < g_osdCount; i++) {
            Gdiplus::SolidBrush b(GpCol(fg, i == g_osdIdx ? 255 : 80));
            g.FillEllipse(&b, x0 + i * (d + gap), y0, d, d);
        }
    }
    BitBlt(dc, 0, 0, rc.right, rc.bottom, mem, 0, 0, SRCCOPY);
    SelectObject(mem, ob);
    DeleteObject(bmp);
    DeleteDC(mem);
}

LRESULT CALLBACK OsdProc(HWND h, UINT msg, WPARAM wp, LPARAM lp) {
    switch (msg) {
    case WM_MOUSEACTIVATE:
        return MA_NOACTIVATE;
    case WM_NCHITTEST:
        return HTTRANSPARENT;
    case WM_ERASEBKGND:
        return 1;
    case WM_PAINT: {
        PAINTSTRUCT ps;
        HDC dc = BeginPaint(h, &ps);
        OsdPaint(h, dc);
        EndPaint(h, &ps);
        return 0;
    }
    case WM_TIMER:
        if (wp == TIMER_OSD) {
            KillTimer(h, TIMER_OSD);
            SetTimer(h, TIMER_OSDFADE, 16, nullptr);
        } else if (wp == TIMER_OSDFADE) {
            g_osdAlpha -= 36;
            if (g_osdAlpha <= 0) {
                KillTimer(h, TIMER_OSDFADE);
                ShowWindow(h, SW_HIDE);
            } else {
                SetLayeredWindowAttributes(h, 0, (BYTE)g_osdAlpha, LWA_ALPHA);
            }
        }
        return 0;
    }
    return DefWindowProcW(h, msg, wp, lp);
}

static void ShowOutputOsd(int kind, const std::wstring& name, int idx, int count) {
    if (!g_hwnd || (!g_s.outputOsd && kind != 8)) return;
    POINT pt;
    GetCursorPos(&pt);
    HMONITOR mon = MonitorFromPoint(pt, MONITOR_DEFAULTTOPRIMARY);
    MONITORINFO mi{sizeof(mi)};
    if (!GetMonitorInfoW(mon, &mi)) return;
    HWND ref = g_hwnd;  // DPI des Monitors: Leiste auf diesem Monitor, sonst Steuerfenster
    for (auto b : g_bars)
        if (b->hwnd && MonitorFromWindow(b->hwnd, MONITOR_DEFAULTTONEAREST) == mon) { ref = b->hwnd; break; }
    g_osdDpi = ScaledDpi(ref);
    g_osdKind = kind;
    g_osdName = name;
    g_osdIdx = idx;
    g_osdCount = count;
    g_osdAlpha = 255;
    if (!g_osd) {
        g_osd = CreateWindowExW(WS_EX_TOOLWINDOW | WS_EX_TOPMOST | WS_EX_NOACTIVATE | WS_EX_LAYERED | WS_EX_TRANSPARENT,
                                kOsdClass, L"", WS_POPUP, 0, 0, 10, 10, nullptr, nullptr,
                                (HINSTANCE)&__ImageBase, nullptr);
        if (!g_osd) return;
        DWORD corner = 2;  // DWMWCP_ROUND
        DwmSetWindowAttribute(g_osd, 33, &corner, sizeof(corner));
    }
    KillTimer(g_osd, TIMER_OSD);
    KillTimer(g_osd, TIMER_OSDFADE);
    SetLayeredWindowAttributes(g_osd, 0, 255, LWA_ALPHA);
    int w = MulDiv(260, g_osdDpi, 96), h = MulDiv(128, g_osdDpi, 96);
    int x = (mi.rcWork.left + mi.rcWork.right - w) / 2;
    int y = mi.rcWork.top + MulDiv(24, g_osdDpi, 96);
    SetWindowPos(g_osd, HWND_TOPMOST, x, y, w, h, SWP_NOACTIVATE | SWP_SHOWWINDOW);
    InvalidateRect(g_osd, nullptr, FALSE);
    UpdateWindow(g_osd);
    SetTimer(g_osd, TIMER_OSD, 1400, nullptr);
}

// Nächstes (ausgewähltes) Ausgabegerät aktivieren
void CycleOutputDevice() {
    auto all = ListAudioDevices(true);
    std::vector<AudioDev> list;
    for (auto& d : all)
        if (CycleIncludes(d.id)) list.push_back(d);
    if (list.empty()) return;  // nichts ausgewählt/angeschlossen → nichts umschalten
    int cur = -1;
    for (size_t i = 0; i < list.size(); i++)
        if (list[i].def) cur = (int)i;
    if (list.size() == 1 && cur == 0) return;
    int next = cur < 0 ? 0 : (cur + 1) % (int)list.size();

    SetDefaultAudio(list[next].id);
    UpdateStatus();
    RenderAll();
    if (g_popup) PopupRefresh();
    // Anzeige nur, wenn wirklich zwischen mehreren Geräten umgeschaltet wird
    if (list.size() > 1) ShowOutputOsd(list[next].kind, list[next].name, next, (int)list.size());
}

// Win+Alt+Leertaste: RegisterHotKey scheitert stillschweigend, wenn das Kürzel schon belegt ist.
// Deshalb zusätzlich ein Low-Level-Tastaturhook, der die Kombination sicher erkennt.
#define WM_CYCLE_OUTPUT (WM_APP + 40)
#define WM_TOUCHPAD_TOGGLE (WM_APP + 41)
HHOOK g_kbHook = nullptr;

static LRESULT CALLBACK OutputKeyHook(int code, WPARAM wp, LPARAM lp) {
    // Space is swallowed from key-down through key-up. Letting the key-up through made players
    // that toggle play/pause on Space key-up (browsers, many video players) resume playback.
    static bool s_swallowSpace = false;
    // Shift+T+P: hold Shift, press T and P together (either order). The second key is swallowed.
    // Note: the first letter has already reached the active app by then.
    static DWORD s_swallowTp = 0;
    if (code == HC_ACTION && g_s.touchpadHotkey) {
        const KBDLLHOOKSTRUCT* k = (const KBDLLHOOKSTRUCT*)lp;
        if (!(k->flags & LLKHF_INJECTED) && (k->vkCode == 'T' || k->vkCode == 'P')) {
            bool down = (wp == WM_KEYDOWN || wp == WM_SYSKEYDOWN);
            bool up = (wp == WM_KEYUP || wp == WM_SYSKEYUP);
            if (up && s_swallowTp == k->vkCode) {
                s_swallowTp = 0;
                return 1;
            }
            if (down && s_swallowTp == k->vkCode) return 1;  // auto-repeat
            DWORD other = k->vkCode == 'T' ? 'P' : 'T';
            if (down && !(k->flags & LLKHF_ALTDOWN) && (GetAsyncKeyState(VK_SHIFT) & 0x8000) &&
                !(GetAsyncKeyState(VK_CONTROL) & 0x8000) && !(GetAsyncKeyState(VK_LWIN) & 0x8000) &&
                !(GetAsyncKeyState(VK_RWIN) & 0x8000) && (GetAsyncKeyState(other) & 0x8000)) {
                s_swallowTp = k->vkCode;
                if (g_hwnd) PostMessageW(g_hwnd, WM_TOUCHPAD_TOGGLE, 0, 0);
                return 1;
            }
        }
    }
    if (code == HC_ACTION && g_s.outputHotkey) {
        const KBDLLHOOKSTRUCT* k = (const KBDLLHOOKSTRUCT*)lp;
        if (!(k->flags & LLKHF_INJECTED) && k->vkCode == VK_SPACE) {
            bool down = (wp == WM_KEYDOWN || wp == WM_SYSKEYDOWN);
            bool up = (wp == WM_KEYUP || wp == WM_SYSKEYUP);
            if (up && s_swallowSpace) {
                s_swallowSpace = false;
                return 1;  // matching key-up of the swallowed Space
            }
            if (down && s_swallowSpace) return 1;  // auto-repeat: swallow, don't cycle again
            if (down &&
                (GetAsyncKeyState(VK_LWIN) & 0x8000 || GetAsyncKeyState(VK_RWIN) & 0x8000) &&
                (k->flags & LLKHF_ALTDOWN)) {
                s_swallowSpace = true;
                if (g_hwnd) PostMessageW(g_hwnd, WM_CYCLE_OUTPUT, 0, 0);
                // Dummy-Taste, damit weder Startmenü noch Fenster-Systemmenü/Alt-Menü ausgelöst werden
                INPUT in[2] = {};
                in[0].type = in[1].type = INPUT_KEYBOARD;
                in[0].ki.wVk = in[1].ki.wVk = 0xFF;
                in[1].ki.dwFlags = KEYEVENTF_KEYUP;
                SendInput(2, in, sizeof(INPUT));
                return 1;  // Leertaste verschlucken
            }
        }
    }
    return CallNextHookEx(nullptr, code, wp, lp);
}

void SyncHotkey() {
    if (!g_hwnd) return;
    if (g_s.outputHotkey || g_s.touchpadHotkey) {
        if (!g_kbHook)
            g_kbHook = SetWindowsHookExW(WH_KEYBOARD_LL, OutputKeyHook, (HINSTANCE)&__ImageBase, 0);
        // Fallback, falls der Hook nicht installiert werden konnte
        if (g_s.outputHotkey && !g_kbHook && !g_hotkeyReg)
            g_hotkeyReg = RegisterHotKey(g_hwnd, HOTKEY_OUTPUT, MOD_WIN | MOD_ALT | MOD_NOREPEAT, VK_SPACE) != 0;
    } else if (g_kbHook) {
        UnhookWindowsHookEx(g_kbHook);
        g_kbHook = nullptr;
    }
    if (!g_s.outputHotkey && g_hotkeyReg) { UnregisterHotKey(g_hwnd, HOTKEY_OUTPUT); g_hotkeyReg = false; }
}

// ---------- WLAN ----------
bool EnsureWlan() {
    if (!g_wlan) {
        DWORD ver = 0;
        if (WlanOpenHandle(2, nullptr, &ver, &g_wlan) != ERROR_SUCCESS) g_wlan = nullptr;
    }
    return g_wlan != nullptr;
}

void WifiScan() {
    if (!EnsureWlan()) return;
    PWLAN_INTERFACE_INFO_LIST list = nullptr;
    if (WlanEnumInterfaces(g_wlan, nullptr, &list) == ERROR_SUCCESS && list) {
        for (DWORD i = 0; i < list->dwNumberOfItems; i++)
            WlanScan(g_wlan, &list->InterfaceInfo[i].InterfaceGuid, nullptr, nullptr, nullptr);
        WlanFreeMemory(list);
    }
}

std::wstring SsidStr(const DOT11_SSID& s) {
    if (!s.uSSIDLength) return L"";
    int n = MultiByteToWideChar(CP_UTF8, 0, (LPCCH)s.ucSSID, (int)s.uSSIDLength, nullptr, 0);
    if (n <= 0) return L"";
    std::wstring w(n, L'\0');
    MultiByteToWideChar(CP_UTF8, 0, (LPCCH)s.ucSSID, (int)s.uSSIDLength, &w[0], n);
    return w;
}

wchar_t WifiGlyph(int q) {
    return q >= 75 ? 0xE701 : q >= 50 ? 0xE874 : q >= 25 ? 0xE873 : 0xE872;
}

// ======================================================================
// Systemtray mitlesen
// ======================================================================
#ifndef NIF_GUID
#define NIF_GUID 0x00000020
#endif
#ifndef NIS_HIDDEN
#define NIS_HIDDEN 0x00000001
#endif
#ifndef NIM_SETVERSION
#define NIM_SETVERSION 0x00000004
#endif
#ifndef NIN_SELECT
#define NIN_SELECT (WM_USER + 0)
#endif

// Format, in dem Shell_NotifyIcon die Daten per WM_COPYDATA an die Taskleiste schickt
struct NID32 {
    DWORD cbSize;
    DWORD hWnd;
    UINT uID;
    UINT uFlags;
    UINT uCallbackMessage;
    DWORD hIcon;
    WCHAR szTip[128];
    DWORD dwState;
    DWORD dwStateMask;
    WCHAR szInfo[256];
    UINT uVersion;
    WCHAR szInfoTitle[64];
    DWORD dwInfoFlags;
    GUID guidItem;
    DWORD hBalloonIcon;
};
struct TRAYDATA32 { DWORD dwSignature; DWORD dwMessage; NID32 nid; };

// ----------------------------------------------------------------------
// Smooth tray icon scaling (adapted from the "Smooth Tray Icons" mod by
// frankinyu_SKETCH).
//
// Apps hand the tray an icon that rarely matches the size drawn in the tray
// menu (e.g. 32x32 for a 14x14 slot). DrawIconEx shrinks it with a coarse
// filter and the result looks jagged. So the pixels of every tray icon are
// kept, and the tray menu draws a copy scaled with a high-quality filter in
// premultiplied alpha (no dark halos on transparent edges).
// ----------------------------------------------------------------------
struct TsPixels {
    std::vector<BYTE> px;  // B, G, R, A (straight alpha), top-down
    int w = 0, h = 0;
    ULONGLONG hash = 0;
};

static float TsSinc(float x) {
    if (std::fabs(x) < 1e-6f) return 1.0f;
    float px = 3.14159265358979323846f * x;
    return std::sin(px) / px;
}

static float TsKernel(float x, int filter) {
    x = std::fabs(x);
    switch (filter) {
    case TF_LANCZOS3:
        return x >= 3.0f ? 0.0f : TsSinc(x) * TsSinc(x / 3.0f);
    case TF_LANCZOS2:
        return x >= 2.0f ? 0.0f : TsSinc(x) * TsSinc(x / 2.0f);
    case TF_MITCHELL: {  // Mitchell-Netravali, B = C = 1/3
        const float B = 1.0f / 3.0f, C = 1.0f / 3.0f;
        if (x < 1.0f)
            return ((12.0f - 9.0f * B - 6.0f * C) * x * x * x +
                    (-18.0f + 12.0f * B + 6.0f * C) * x * x + (6.0f - 2.0f * B)) / 6.0f;
        if (x < 2.0f)
            return ((-B - 6.0f * C) * x * x * x + (6.0f * B + 30.0f * C) * x * x +
                    (-12.0f * B - 48.0f * C) * x + (8.0f * B + 24.0f * C)) / 6.0f;
        return 0.0f;
    }
    case TF_AREA:
        return x < 0.5f ? 1.0f : 0.0f;
    }
    return 0.0f;
}

static float TsRadius(int filter) {
    switch (filter) {
    case TF_LANCZOS3: return 3.0f;
    case TF_LANCZOS2: return 2.0f;
    case TF_MITCHELL: return 2.0f;
    case TF_AREA:     return 0.5f;
    }
    return 3.0f;
}

struct TsTap { int idx; float weight; };

static std::vector<std::vector<TsTap>> TsBuildTaps(int srcLen, int dstLen, int filter) {
    std::vector<std::vector<TsTap>> all(dstLen);
    const float scale = (float)srcLen / (float)dstLen;
    const float fscale = scale > 1.0f ? scale : 1.0f;
    const float radius = TsRadius(filter) * fscale;
    auto clampI = [](int v, int lo, int hi) { return v < lo ? lo : (v > hi ? hi : v); };
    for (int dst = 0; dst < dstLen; ++dst) {
        const float center = ((float)dst + 0.5f) * scale - 0.5f;
        const int left = (int)std::floor(center - radius);
        const int right = (int)std::ceil(center + radius);
        std::vector<TsTap> taps;
        float sum = 0.0f;
        for (int s = left; s <= right; ++s) {
            float w = TsKernel(((float)s - center) / fscale, filter);
            if (w != 0.0f) {
                taps.push_back(TsTap{clampI(s, 0, srcLen - 1), w});
                sum += w;
            }
        }
        if (std::fabs(sum) > 1e-6f) {
            for (auto& t : taps) t.weight /= sum;
        } else {
            taps.clear();
            taps.push_back(TsTap{clampI((int)std::lround(center), 0, srcLen - 1), 1.0f});
        }
        all[dst] = std::move(taps);
    }
    return all;
}

// Scales straight-alpha BGRA to dstW x dstH. Returns PREMULTIPLIED BGRA, which is
// what GdiAlphaBlend (AC_SRC_ALPHA) expects.
static std::vector<BYTE> TsResamplePremul(const TsPixels& src, int dstW, int dstH, int filter) {
    const int srcW = src.w, srcH = src.h;
    std::vector<float> pm((size_t)srcW * srcH * 4);
    for (size_t i = 0; i < src.px.size(); i += 4) {
        float a = src.px[i + 3] / 255.0f;
        pm[i + 0] = (src.px[i + 0] / 255.0f) * a;
        pm[i + 1] = (src.px[i + 1] / 255.0f) * a;
        pm[i + 2] = (src.px[i + 2] / 255.0f) * a;
        pm[i + 3] = a;
    }
    auto store = [](BYTE* o, float b, float g, float r, float a) {
        a = a < 0.0f ? 0.0f : (a > 1.0f ? 1.0f : a);
        b = b < 0.0f ? 0.0f : (b > a ? a : b);  // premultiplied: colour <= alpha (tames ringing)
        g = g < 0.0f ? 0.0f : (g > a ? a : g);
        r = r < 0.0f ? 0.0f : (r > a ? a : r);
        o[0] = (BYTE)std::lround(b * 255.0f);
        o[1] = (BYTE)std::lround(g * 255.0f);
        o[2] = (BYTE)std::lround(r * 255.0f);
        o[3] = (BYTE)std::lround(a * 255.0f);
    };

    std::vector<BYTE> out((size_t)dstW * dstH * 4);
    if (srcW == dstW && srcH == dstH) {  // same size: only premultiply
        for (size_t i = 0; i < pm.size(); i += 4) store(&out[i], pm[i], pm[i + 1], pm[i + 2], pm[i + 3]);
        return out;
    }

    // horizontal pass (srcW -> dstW)
    auto hTaps = TsBuildTaps(srcW, dstW, filter);
    std::vector<float> tmp((size_t)dstW * srcH * 4, 0.0f);
    for (int y = 0; y < srcH; ++y) {
        const float* sr = &pm[(size_t)y * srcW * 4];
        float* dr = &tmp[(size_t)y * dstW * 4];
        for (int x = 0; x < dstW; ++x) {
            float b = 0, g = 0, r = 0, a = 0;
            for (const auto& t : hTaps[x]) {
                const float* p = &sr[(size_t)t.idx * 4];
                b += p[0] * t.weight; g += p[1] * t.weight; r += p[2] * t.weight; a += p[3] * t.weight;
            }
            dr[x * 4 + 0] = b; dr[x * 4 + 1] = g; dr[x * 4 + 2] = r; dr[x * 4 + 3] = a;
        }
    }
    // vertical pass (srcH -> dstH)
    auto vTaps = TsBuildTaps(srcH, dstH, filter);
    for (int y = 0; y < dstH; ++y) {
        for (int x = 0; x < dstW; ++x) {
            float b = 0, g = 0, r = 0, a = 0;
            for (const auto& t : vTaps[y]) {
                const float* p = &tmp[((size_t)t.idx * dstW + x) * 4];
                b += p[0] * t.weight; g += p[1] * t.weight; r += p[2] * t.weight; a += p[3] * t.weight;
            }
            store(&out[((size_t)y * dstW + x) * 4], b, g, r, a);
        }
    }
    return out;
}

static ULONGLONG TsHash(const std::vector<BYTE>& px) {
    ULONGLONG h = 14695981039346656037ULL;
    for (BYTE b : px) { h ^= b; h *= 1099511628211ULL; }
    return h;
}

// Reads the pixels of an icon as straight-alpha BGRA. Classic icons without an alpha
// channel get their alpha from the AND mask.
static bool TsExtract(HICON hIcon, TsPixels& out) {
    out = TsPixels{};
    if (!hIcon) return false;
    ICONINFO ii{};
    if (!GetIconInfo(hIcon, &ii)) return false;

    bool ok = false;
    BITMAP bm{};
    if (ii.hbmColor && GetObjectW(ii.hbmColor, sizeof(bm), &bm) > 0 &&
        bm.bmWidth > 0 && bm.bmHeight > 0 && bm.bmWidth <= 1024 && bm.bmHeight <= 1024) {
        HDC hdc = GetDC(nullptr);
        if (hdc) {
            BITMAPINFO bmi{};
            bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
            bmi.bmiHeader.biWidth = bm.bmWidth;
            bmi.bmiHeader.biHeight = -bm.bmHeight;  // top-down
            bmi.bmiHeader.biPlanes = 1;
            bmi.bmiHeader.biBitCount = 32;
            bmi.bmiHeader.biCompression = BI_RGB;
            std::vector<BYTE> px((size_t)bm.bmWidth * bm.bmHeight * 4);
            if (GetDIBits(hdc, ii.hbmColor, 0, bm.bmHeight, px.data(), &bmi, DIB_RGB_COLORS)) {
                bool hasAlpha = false;
                for (size_t i = 3; i < px.size(); i += 4)
                    if (px[i]) { hasAlpha = true; break; }
                if (!hasAlpha) {
                    bool maskOk = false;
                    if (ii.hbmMask) {
                        std::vector<BYTE> mk(px.size());
                        BITMAPINFO mbi = bmi;
                        if (GetDIBits(hdc, ii.hbmMask, 0, bm.bmHeight, mk.data(), &mbi, DIB_RGB_COLORS)) {
                            for (size_t i = 0; i < px.size(); i += 4)
                                px[i + 3] = (mk[i] == 0) ? 255 : 0;  // AND mask: 0 = opaque
                            maskOk = true;
                        }
                    }
                    if (!maskOk)
                        for (size_t i = 3; i < px.size(); i += 4) px[i] = 255;
                }
                out.w = bm.bmWidth;
                out.h = bm.bmHeight;
                out.hash = TsHash(px);
                out.px = std::move(px);
                ok = true;
            }
            ReleaseDC(nullptr, hdc);
        }
    }
    if (ii.hbmColor) DeleteObject(ii.hbmColor);
    if (ii.hbmMask) DeleteObject(ii.hbmMask);
    return ok;
}

// Small LRU cache of scaled icons (premultiplied DIB sections), so hovering over the
// tray menu doesn't rescale every icon again for every repaint.
struct TsCacheEntry { ULONGLONG hash; int w, h, filter; HBITMAP bmp; };
static std::vector<TsCacheEntry> g_tsCache;  // front = most recently used
static SRWLOCK g_tsLock = SRWLOCK_INIT;

static void TsClearCache() {
    AcquireSRWLockExclusive(&g_tsLock);
    for (auto& e : g_tsCache)
        if (e.bmp) DeleteObject(e.bmp);
    g_tsCache.clear();
    ReleaseSRWLockExclusive(&g_tsLock);
}

static HBITMAP TsGetBitmap(const TsPixels& src, int dstW, int dstH, int filter) {
    HBITMAP result = nullptr;
    AcquireSRWLockExclusive(&g_tsLock);
    for (size_t i = 0; i < g_tsCache.size(); i++) {
        const TsCacheEntry& e = g_tsCache[i];
        if (e.hash == src.hash && e.w == dstW && e.h == dstH && e.filter == filter) {
            TsCacheEntry hit = e;
            g_tsCache.erase(g_tsCache.begin() + i);
            g_tsCache.insert(g_tsCache.begin(), hit);
            result = hit.bmp;
            break;
        }
    }
    if (!result) {
        std::vector<BYTE> pm = TsResamplePremul(src, dstW, dstH, filter);
        BITMAPINFO bi{};
        bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
        bi.bmiHeader.biWidth = dstW;
        bi.bmiHeader.biHeight = -dstH;  // top-down
        bi.bmiHeader.biPlanes = 1;
        bi.bmiHeader.biBitCount = 32;
        bi.bmiHeader.biCompression = BI_RGB;
        void* bits = nullptr;
        HBITMAP bmp = CreateDIBSection(nullptr, &bi, DIB_RGB_COLORS, &bits, nullptr, 0);
        if (bmp && bits) {
            memcpy(bits, pm.data(), pm.size());
            g_tsCache.insert(g_tsCache.begin(), TsCacheEntry{src.hash, dstW, dstH, filter, bmp});
            if (g_tsCache.size() > 64) {
                if (g_tsCache.back().bmp) DeleteObject(g_tsCache.back().bmp);
                g_tsCache.pop_back();
            }
            result = bmp;
        } else if (bmp) {
            DeleteObject(bmp);
        }
    }
    ReleaseSRWLockExclusive(&g_tsLock);
    return result;
}

struct TrayIcon {
    HWND hwnd = nullptr;
    UINT uID = 0;
    bool hasGuid = false;
    GUID guid{};
    UINT cbMsg = 0;
    UINT version = 0;
    HICON icon = nullptr;
    TsPixels pix;  // pixels of `icon`, for smooth scaling in the tray menu
    std::wstring tip;
    bool hidden = false;
    bool xiaomi = false;  // Xiaomi tray icon is excluded from the custom tray menu
};

struct TrayRef { HWND hwnd; UINT uID; UINT cbMsg; UINT version; };

SRWLOCK g_trayLock = SRWLOCK_INIT;
std::vector<TrayIcon> g_tray;
HHOOK g_trayHook = nullptr;
HWND g_trayWnd = nullptr;

static int FindTrayIdx(HWND hw, UINT id, bool hasGuid, const GUID& g) {
    for (size_t i = 0; i < g_tray.size(); i++) {
        const TrayIcon& t = g_tray[i];
        if (hasGuid && t.hasGuid) {
            if (IsEqualGUID(t.guid, g)) return (int)i;
        } else if (t.hwnd == hw && t.uID == id) {
            return (int)i;
        }
    }
    return -1;
}

// Match Xiaomi branding in tooltip text or the tray owner's executable path.
static bool ContainsXiaomiIdentifier(std::wstring value) {
    for (auto& c : value) c = (wchar_t)towlower(c);
    static const wchar_t* kXiaomiTerms[] = {
        L"xiaomi", L"xiaomilink", L"mishare", L"mi share",
        L"miassistant", L"mi assistant", L"miconnect", L"mi connect"
    };
    for (const wchar_t* term : kXiaomiTerms)
        if (value.find(term) != std::wstring::npos) return true;
    return false;
}

static bool IsXiaomiTrayOwner(HWND hwnd) {
    DWORD pid = 0;
    GetWindowThreadProcessId(hwnd, &pid);
    if (!pid) return false;

    HANDLE process = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
    if (!process) return false;

    wchar_t path[32768] = {};
    DWORD length = (DWORD)(sizeof(path) / sizeof(path[0]));
    BOOL ok = QueryFullProcessImageNameW(process, 0, path, &length);
    CloseHandle(process);
    return ok && ContainsXiaomiIdentifier(std::wstring(path, length));
}

void HandleTrayData(const BYTE* data, DWORD cb) {
    const DWORD hdr = (DWORD)offsetof(TRAYDATA32, nid);
    if (cb < hdr + offsetof(NID32, szTip)) return;
    const TRAYDATA32* d = (const TRAYDATA32*)data;
    const NID32& n = d->nid;
    DWORD avail = cb - hdr;
    auto has = [&](size_t off, size_t sz) { return avail >= off + sz; };
    HWND hw = (HWND)(UINT_PTR)n.hWnd;
    bool hasGuid = (n.uFlags & NIF_GUID) && has(offsetof(NID32, guidItem), sizeof(GUID));
    GUID g = hasGuid ? n.guidItem : GUID{};
    // Check the owner only on NIM_ADD, then cache the result to avoid process
    // lookups every time the tray menu is redrawn or the icon is refreshed.
    const bool xiaomiOwner = d->dwMessage == NIM_ADD && IsXiaomiTrayOwner(hw);

    // Copy the icon and read its pixels before taking the lock. The sender is blocked
    // in SendMessage while this hook runs, so its handle is still valid here.
    HICON newIcon = nullptr;
    TsPixels newPix;
    if ((d->dwMessage == NIM_ADD || d->dwMessage == NIM_MODIFY) && (n.uFlags & NIF_ICON) && n.hIcon) {
        newIcon = CopyIcon((HICON)(UINT_PTR)n.hIcon);
        if (newIcon) TsExtract(newIcon, newPix);
    }

    AcquireSRWLockExclusive(&g_trayLock);
    int idx = FindTrayIdx(hw, n.uID, hasGuid, g);
    switch (d->dwMessage) {
    case NIM_ADD:
    case NIM_MODIFY: {
        if (idx < 0) {
            g_tray.push_back(TrayIcon{});
            idx = (int)g_tray.size() - 1;
        }
        TrayIcon& t = g_tray[idx];
        if (xiaomiOwner) t.xiaomi = true;
        if (hw) t.hwnd = hw;
        t.uID = n.uID;
        if (hasGuid) { t.hasGuid = true; t.guid = g; }
        if (n.uFlags & NIF_MESSAGE) t.cbMsg = n.uCallbackMessage;
        if (n.uFlags & NIF_ICON) {
            // Keep the last good icon if this refresh cannot copy the new handle.
            // Destroying t.icon unconditionally here made tray icons (e.g. SoundID)
            // disappear whenever CopyIcon failed during an update.
            if (newIcon) {
                if (t.icon) DestroyIcon(t.icon);
                t.icon = newIcon;
                t.pix = std::move(newPix);  // empty if the pixels could not be read -> plain DrawIconEx
                newIcon = nullptr;
            }
        }
        if ((n.uFlags & NIF_TIP) && has(offsetof(NID32, szTip), sizeof(n.szTip))) {
            t.tip.assign(n.szTip, wcsnlen(n.szTip, 128));
            if (ContainsXiaomiIdentifier(t.tip)) t.xiaomi = true;
        }
        if ((n.uFlags & NIF_STATE) && has(offsetof(NID32, dwStateMask), sizeof(DWORD)) &&
            (n.dwStateMask & NIS_HIDDEN))
            t.hidden = (n.dwState & NIS_HIDDEN) != 0;
        break;
    }
    case NIM_DELETE:
        if (idx >= 0) {
            if (g_tray[idx].icon) DestroyIcon(g_tray[idx].icon);
            g_tray.erase(g_tray.begin() + idx);
        }
        break;
    case NIM_SETVERSION:
        if (idx >= 0 && has(offsetof(NID32, uVersion), sizeof(UINT)))
            g_tray[idx].version = n.uVersion;
        break;
    }
    ReleaseSRWLockExclusive(&g_trayLock);
    if (newIcon) DestroyIcon(newIcon);  // not consumed (should not happen)
}

LRESULT CALLBACK TrayCallWndProc(int code, WPARAM wp, LPARAM lp) {
    if (code == HC_ACTION) {
        const CWPSTRUCT* cwp = (const CWPSTRUCT*)lp;
        if (cwp && cwp->message == WM_COPYDATA && cwp->hwnd == g_trayWnd) {
            const COPYDATASTRUCT* cds = (const COPYDATASTRUCT*)cwp->lParam;
            if (cds && cds->dwData == 1 && cds->lpData)
                HandleTrayData((const BYTE*)cds->lpData, cds->cbData);
        }
    }
    return CallNextHookEx(nullptr, code, wp, lp);
}

void InstallTrayHook() {
    if (g_trayHook || !g_trayWnd) return;
    DWORD tid = GetWindowThreadProcessId(g_trayWnd, nullptr);
    g_trayHook = SetWindowsHookExW(WH_CALLWNDPROC, TrayCallWndProc, nullptr, tid);
    // Apps bitten, ihre Tray-Symbole neu zu melden, damit die Leiste sie kennt
    if (g_trayHook)
        PostMessageW(HWND_BROADCAST, RegisterWindowMessageW(L"TaskbarCreated"), 0, 0);
}

void RemoveTrayHook() {
    if (g_trayHook) {
        UnhookWindowsHookEx(g_trayHook);
        g_trayHook = nullptr;
        Sleep(50);
    }
    AcquireSRWLockExclusive(&g_trayLock);
    for (auto& t : g_tray)
        if (t.icon) DestroyIcon(t.icon);
    g_tray.clear();
    ReleaseSRWLockExclusive(&g_trayLock);
    TsClearCache();
}

// nur unter (Shared-)Lock aufrufen
// Windows-eigene Akku-/Lautsprecher-Symbole (Tooltip "Akku: 85 %", "Lautsprecher (…): 40 %") –
// die Leiste hat dafür schon eigene Module
static bool IsBatteryTrayIcon(const TrayIcon& t) {
    std::wstring tip = t.tip;
    for (auto& c : tip) c = (wchar_t)towlower(c);
    static const wchar_t* kHide[] = {L"akku", L"battery", L"lautsprecher", L"speaker", L"lautstärke",
                                     L"volume", L"kopfhörer", L"headphone"};
    for (const wchar_t* k : kHide)
        if (tip.find(k) != std::wstring::npos) return true;
    return false;
}

static bool IsXiaomiTrayIcon(const TrayIcon& t) {
    return t.xiaomi || ContainsXiaomiIdentifier(t.tip);
}

// Hide the device/status icon whose tooltip looks like "Music (USB): 18%".
// Match the stable device label rather than the changing battery percentage.
static bool IsMusicUsbTrayIcon(const TrayIcon& t) {
    std::wstring tip = t.tip;
    for (auto& c : tip) c = (wchar_t)towlower(c);
    return tip.find(L"music (usb)") != std::wstring::npos;
}

void VisibleTray(std::vector<const TrayIcon*>& out) {
    for (auto& t : g_tray)
        if (t.icon && !t.hidden && t.hwnd && IsWindow(t.hwnd) &&
            !IsBatteryTrayIcon(t) && !IsXiaomiTrayIcon(t) && !IsMusicUsbTrayIcon(t))
            out.push_back(&t);
}

int VisibleTrayCount() {
    std::vector<const TrayIcon*> v;
    AcquireSRWLockShared(&g_trayLock);
    VisibleTray(v);
    ReleaseSRWLockShared(&g_trayLock);
    return (int)v.size();
}

// Klick an die App weiterleiten (button: 0 = links, 1 = rechts, 2 = Doppelklick)
void TrayForward(const TrayRef& t, int button, POINT anchor) {
    if (!t.cbMsg || !IsWindow(t.hwnd)) return;
    DWORD pid = 0;
    GetWindowThreadProcessId(t.hwnd, &pid);
    AllowSetForegroundWindow(pid);
    auto send = [&](UINT m) {
        if (t.version >= 4)
            PostMessageW(t.hwnd, t.cbMsg, MAKEWPARAM((WORD)anchor.x, (WORD)anchor.y),
                         MAKELPARAM(m, t.uID));
        else
            PostMessageW(t.hwnd, t.cbMsg, t.uID, m);
    };
    if (button == 0) {
        send(WM_LBUTTONDOWN);
        send(WM_LBUTTONUP);
        if (t.version >= 4) send(NIN_SELECT);
    } else if (button == 1) {
        send(WM_RBUTTONDOWN);
        send(WM_RBUTTONUP);
        if (t.version >= 4) send(WM_CONTEXTMENU);
    } else {
        send(WM_LBUTTONDBLCLK);
        send(WM_LBUTTONUP);
    }
}

// ======================================================================
// Dropdown-Menüs
// ======================================================================
enum RowType { ROW_HEADER, ROW_ITEM, ROW_SEP, ROW_SLIDER, ROW_BAR, ROW_INFO, ROW_BIG, ROW_CUSTOM };

struct Row {
    RowType type = ROW_ITEM;
    std::wstring text, right;
    wchar_t glyph = 0, rightGlyph = 0;
    bool checked = false, enabled = true, keepOpen = false;
    float value = 0;
    COLORREF color = CLR_INVALID;
    int height = 0;  // nur ROW_CUSTOM (DIP)
    bool noCard = false;  // Gruppe nicht als Karte zeichnen (z. B. Kacheln)
    std::function<void()> onClick;
    std::function<void(float)> onChange;
    std::function<void(HDC, RECT, POINT, bool)> paint;
    std::function<int(RECT, POINT, int)> click;  // 0 = offen lassen, 1 = schließen, 2 = neu aufbauen
};

static const wchar_t* kPopupClass = L"WhTopMenuBarPopup";
std::vector<Row> g_rows;
std::vector<RECT> g_rowRects;
int g_popupW = 260;
int g_anchorL = 0, g_anchorR = 0;
POINT g_mouse{-1, -1};
bool g_mouseIn = false;
int g_dragRow = -1;
int g_calOffset = 0;
Action g_hoverAct = ACT_NONE;
bool g_barTracking = false;
ULONGLONG g_outsideSince = 0;
HWND g_lastFg = nullptr;

struct PopColors { COLORREF bg, fg, dim, faint, sep, accent, hover, onHover; bool dark, hoverOn, solid; };

bool PopCards();  // weiter unten definiert

// Hover-Farbe der flachen macOS-Menüs: Windows-Akzent, eigene Farbe oder macOS-Blau
COLORREF MacHoverColor() {
    if (g_s.highlightMode == 0) return HighlightColor();
    if (g_s.highlightMode == 1 && g_s.highlightColor != RGB(0, 0, 0)) return g_s.highlightColor;
    return RGB(10, 96, 255);
}

PopColors GetPopColors() {
    PopColors c;
    int lum = (GetRValue(g_s.bg) * 299 + GetGValue(g_s.bg) * 587 + GetBValue(g_s.bg) * 114) / 1000;
    c.dark = lum < 128;
    c.bg = c.dark ? Blend(g_s.bg, RGB(255, 255, 255), 90) : Blend(g_s.bg, RGB(0, 0, 0), 96);
    // Menüs: Schrift und Symbole immer reinweiß bzw. reinschwarz
    c.fg = c.dark ? RGB(255, 255, 255) : RGB(0, 0, 0);
    c.dim = c.fg;
    c.faint = Blend(c.fg, c.bg, 45);  // nur für Deaktiviertes / andere Monate
    c.sep = Blend(c.fg, c.bg, 18);
    c.accent = HighlightColor();  // Regler, Balken, heutiger Tag
    c.hoverOn = HighlightOn();
    c.hover = c.accent;
    c.onHover = TextOn(Blend(c.hover, c.bg, g_s.highlightOpacity));
    // macOS-Stil, flaches Menü: deckende, abgerundete Hervorhebung mit weißer Schrift
    c.solid = g_s.style == 1 && !PopCards();
    if (c.solid && c.hoverOn) {
        c.hover = MacHoverColor();
        c.onHover = RGB(255, 255, 255);
    }
    return c;
}

void Txt(HDC dc, const std::wstring& s, RECT r, HFONT f, COLORREF col, UINT fmt) {
    SelectObject(dc, f);
    SetTextColor(dc, col);
    DrawTextW(dc, s.c_str(), -1, &r, fmt | DT_SINGLELINE | DT_VCENTER | DT_NOPREFIX | DT_END_ELLIPSIS);
}

void Glyph(HDC dc, wchar_t g, RECT r, HFONT f, COLORREF col) {
    wchar_t s[2] = {g, 0};
    SelectObject(dc, f);
    SetTextColor(dc, col);
    DrawTextW(dc, s, 1, &r, DT_CENTER | DT_SINGLELINE | DT_VCENTER | DT_NOPREFIX);
}

void FillEllipse(HDC dc, RECT r, COLORREF col, COLORREF border) {
    HBRUSH b = CreateSolidBrush(col);
    HPEN p = CreatePen(PS_SOLID, 1, border);
    HGDIOBJ ob = SelectObject(dc, b), op = SelectObject(dc, p);
    Ellipse(dc, r.left, r.top, r.right, r.bottom);
    SelectObject(dc, ob);
    SelectObject(dc, op);
    DeleteObject(b);
    DeleteObject(p);
}

// ---------- Zeilen-Bausteine ----------
Row Header(const std::wstring& t) { Row r; r.type = ROW_HEADER; r.text = t; return r; }
Row Sep() { Row r; r.type = ROW_SEP; return r; }
Row Info(const std::wstring& t, const std::wstring& v) { Row r; r.type = ROW_INFO; r.text = t; r.right = v; return r; }
Row Big(const std::wstring& t, const std::wstring& v = L"") { Row r; r.type = ROW_BIG; r.text = t; r.right = v; return r; }
Row Item(const std::wstring& t, std::function<void()> fn, wchar_t glyph = 0, const std::wstring& right = L"") {
    Row r;
    r.type = ROW_ITEM;
    r.text = t;
    r.onClick = fn;
    r.glyph = glyph;
    r.right = right;
    return r;
}
Row Bar(const std::wstring& t, const std::wstring& v, float value, COLORREF col = CLR_INVALID) {
    Row r;
    r.type = ROW_BAR;
    r.text = t;
    r.right = v;
    r.value = value < 0 ? 0 : (value > 1 ? 1 : value);
    r.color = col;
    return r;
}

// Kachel-/Karten-Design für alle Stile außer Windows 11
// macOS-Stil: die meisten Menüs sind flach (ohne Karten); Kontrollzentrum und Uhr behalten die Karten
bool PopFlatAct(Action a) { return a != ACT_NONE && a != ACT_CONTROL && a != ACT_CLOCK; }
bool PopCards() { return g_s.style != 0 && !(g_s.style == 1 && PopFlatAct(g_popupAct)); }
bool PopFlatMac() { return g_s.style == 1 && !PopCards(); }
int PopRadDip() { return PopCards() ? 16 : (g_s.style == 1 ? 10 : 8); }

int RowH(const Row& r) {
    switch (r.type) {
    case ROW_HEADER: return PopFlatMac() ? 24 : 26;
    case ROW_ITEM:   return PopFlatMac() ? 24 : 28;
    case ROW_SEP:    return PopCards() ? 6 : (PopFlatMac() ? 11 : 9);
    case ROW_SLIDER: return 34;
    case ROW_BAR:    return r.text.empty() ? 18 : 38;
    case ROW_INFO:   return 24;
    case ROW_BIG:    return 46;
    case ROW_CUSTOM: return r.height;
    }
    return 28;
}

bool RowClickable(const Row& r) {
    return r.enabled && r.onClick && (r.type == ROW_ITEM || r.type == ROW_BAR);
}

int RowAt(POINT p) {
    for (size_t i = 0; i < g_rowRects.size(); i++)
        if (PtInRect(&g_rowRects[i], p)) return (int)i;
    return -1;
}

void LayoutPopup(UINT dpi, int& outW, int& outH) {
    int w = MulDiv(g_popupW, dpi, 96);
    bool cards = PopCards();
    int edge = MulDiv(cards ? 8 : 6, dpi, 96);
    int pad = cards ? MulDiv(5, dpi, 96) : 0;  // Innenabstand der Karten
    int y = edge;
    bool inGroup = false;
    g_rowRects.clear();
    for (auto& r : g_rows) {
        if (r.type == ROW_SEP) {
            if (inGroup) y += pad;
            inGroup = false;
        } else if (!inGroup) {
            y += pad;
            inGroup = true;
        }
        int h = MulDiv(RowH(r), dpi, 96);
        g_rowRects.push_back({0, y, w, y + h});
        y += h;
    }
    if (inGroup) y += pad;
    outW = w;
    outH = y + edge;
}

void SliderTrack(RECT rr, UINT dpi, int& l, int& r) {
    int extra = PopCards() ? 8 : 0;
    l = rr.left + MulDiv(42 + extra, dpi, 96);
    r = rr.right - MulDiv(58 + extra, dpi, 96);
}

// ---------- Kalender ----------
static ULONGLONG StToU(const SYSTEMTIME& st) {
    FILETIME ft;
    SystemTimeToFileTime(&st, &ft);
    return FtToU(ft);
}
static SYSTEMTIME UToSt(ULONGLONG u) {
    FILETIME ft{(DWORD)u, (DWORD)(u >> 32)};
    SYSTEMTIME st;
    FileTimeToSystemTime(&ft, &st);
    return st;
}
static const ULONGLONG kDay = 864000000000ULL;

void CalendarMonth(int& y, int& m) {
    SYSTEMTIME now;
    GetLocalTime(&now);
    int idx = now.wYear * 12 + (now.wMonth - 1) + g_calOffset;
    y = idx / 12;
    m = idx % 12 + 1;
}

void PaintCalendar(HDC dc, RECT rc, POINT ms, bool in) {
    UINT dpi = ScaledDpi(g_popup);
    auto S = [&](int v) { return MulDiv(v, dpi, 96); };
    PopColors c = GetPopColors();
    int left = rc.left + S(14), right = rc.right - S(14);
    int colW = (right - left) / 8;
    int y, m;
    CalendarMonth(y, m);

    // Kopfzeile: ‹ Monat Jahr ›
    SYSTEMTIME first{};
    first.wYear = (WORD)y;
    first.wMonth = (WORD)m;
    first.wDay = 1;
    first = UToSt(StToU(first));  // füllt wDayOfWeek
    wchar_t title[64] = L"";
    GetDateFormatEx(LOCALE_NAME_USER_DEFAULT, 0, &first, L"MMMM yyyy", title, 64, nullptr);
    RECT hr{left, rc.top, right, rc.top + S(30)};
    RECT la{left, hr.top + S(3), left + S(28), hr.bottom - S(3)};
    RECT ra{right - S(28), hr.top + S(3), right, hr.bottom - S(3)};
    bool hotL = c.hoverOn && in && PtInRect(&la, ms);
    bool hotR = c.hoverOn && in && PtInRect(&ra, ms);
    if (hotL) HiFill(la, S(6));
    if (hotR) HiFill(ra, S(6));
    Glyph(dc, 0xE76B, la, g_iconSmall, hotL ? c.onHover : c.fg);
    Glyph(dc, 0xE76C, ra, g_iconSmall, hotR ? c.onHover : c.fg);
    Txt(dc, title, hr, g_fontBold, c.fg, DT_CENTER);

    // Wochentage
    int wy = hr.bottom;
    RECT kw{left, wy, left + colW, wy + S(22)};
    Txt(dc, L"KW", kw, g_fontBold, c.fg, DT_CENTER);
    for (int i = 0; i < 7; i++) {
        wchar_t dn[16] = L"";
        GetLocaleInfoEx(LOCALE_NAME_USER_DEFAULT, LOCALE_SSHORTESTDAYNAME1 + i, dn, 16);
        RECT r{left + (i + 1) * colW, wy, left + (i + 2) * colW, wy + S(22)};
        Txt(dc, dn, r, g_font, c.dim, DT_CENTER);
    }

    // Tage
    SYSTEMTIME today;
    GetLocalTime(&today);
    int offset = (first.wDayOfWeek + 6) % 7;
    ULONGLONG start = StToU(first) - (ULONGLONG)offset * kDay;
    int rowH = S(28);
    int gy = wy + S(22);
    for (int row = 0; row < 6; row++) {
        SYSTEMTIME mon = UToSt(start + (ULONGLONG)(row * 7) * kDay);
        RECT kr{left, gy + row * rowH, left + colW, gy + (row + 1) * rowH};
        Txt(dc, std::to_wstring(IsoWeek(mon)), kr, g_font, c.fg, DT_CENTER);
        for (int col = 0; col < 7; col++) {
            SYSTEMTIME d = UToSt(start + (ULONGLONG)(row * 7 + col) * kDay);
            RECT cr{left + (col + 1) * colW, gy + row * rowH, left + (col + 2) * colW, gy + (row + 1) * rowH};
            bool isToday = d.wYear == today.wYear && d.wMonth == today.wMonth && d.wDay == today.wDay;
            COLORREF tc = d.wMonth == m ? c.fg : c.faint;
            if (isToday) {
                int sz = (rowH < colW ? rowH : colW) - S(4);
                int cx = (cr.left + cr.right) / 2, cy = (cr.top + cr.bottom) / 2;
                RECT er{cx - sz / 2, cy - sz / 2, cx + sz / 2, cy + sz / 2};
                FillEllipse(dc, er, c.accent, c.accent);
                tc = TextOn(c.accent);
            }
            Txt(dc, std::to_wstring(d.wDay), cr, isToday ? g_fontBold : g_font, tc, DT_CENTER);
        }
    }
}

Row CalendarRow() {
    Row r;
    r.type = ROW_CUSTOM;
    r.height = 30 + 22 + 6 * 28 + 4;
    r.paint = [](HDC dc, RECT rc, POINT m, bool in) { PaintCalendar(dc, rc, m, in); };
    r.click = [](RECT rc, POINT p, int) -> int {
        UINT dpi = ScaledDpi(g_popup);
        if (p.y > rc.top + MulDiv(30, dpi, 96)) return 0;
        if (p.x < rc.left + MulDiv(50, dpi, 96)) g_calOffset--;
        else if (p.x > rc.right - MulDiv(50, dpi, 96)) g_calOffset++;
        else g_calOffset = 0;
        return 2;
    };
    return r;
}

// Draws a tray icon smoothly scaled to `ico` px, centred in a cell at (cx, cy). Returns false if
// the plain DrawIconEx fallback should be used (filter off, or the pixels could not be read).
static bool TsDrawIcon(HDC dc, int cx, int cy, int cell, int ico, const TrayIcon& t) {
    const int filter = g_s.trayFilter;
    if (filter < 0 || filter >= TF_OFF || t.pix.px.empty() || t.pix.w <= 0 || t.pix.h <= 0 || ico <= 0)
        return false;
    int dw = ico, dh = ico;
    if (t.pix.w != t.pix.h) {  // keep the aspect ratio of non-square icons
        const float sc = (float)ico / (float)(t.pix.w > t.pix.h ? t.pix.w : t.pix.h);
        dw = (int)std::lround(t.pix.w * sc);
        dh = (int)std::lround(t.pix.h * sc);
        if (dw < 1) dw = 1;
        if (dh < 1) dh = 1;
    }
    HBITMAP bmp = TsGetBitmap(t.pix, dw, dh, filter);
    if (!bmp) return false;
    HDC src = CreateCompatibleDC(dc);
    if (!src) return false;
    HGDIOBJ old = SelectObject(src, bmp);
    BLENDFUNCTION bf{AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
    BOOL ok = GdiAlphaBlend(dc, cx + (cell - dw) / 2, cy + (cell - dh) / 2, dw, dh, src, 0, 0, dw, dh, bf);
    SelectObject(src, old);
    DeleteDC(src);
    return ok != FALSE;
}

// ---------- Tray-Raster ----------
void PaintTray(HDC dc, RECT rc, POINT ms, bool in, int cols) {
    UINT dpi = ScaledDpi(g_popup);
    auto S = [&](int v) { return MulDiv(v, dpi, 96); };
    PopColors c = GetPopColors();
    int cell = S(40), left = rc.left + S(14), top = rc.top + S(2);
    int ico = GetSystemMetricsForDpi(SM_CXSMICON, dpi);
    std::wstring tip = T(L"Klick: öffnen  ·  Rechtsklick: Menü");

    AcquireSRWLockShared(&g_trayLock);
    std::vector<const TrayIcon*> vis;
    VisibleTray(vis);
    for (size_t i = 0; i < vis.size(); i++) {
        int cx = left + (int)(i % cols) * cell, cy = top + (int)(i / cols) * cell;
        RECT cr{cx + S(2), cy + S(2), cx + cell - S(2), cy + cell - S(2)};
        if (in && PtInRect(&cr, ms)) {
            if (c.hoverOn) HiFill(cr, S(8));
            if (!vis[i]->tip.empty()) tip = vis[i]->tip;
        }
        if (!TsDrawIcon(dc, cx, cy, cell, ico, *vis[i]))
            DrawIconEx(dc, cx + (cell - ico) / 2, cy + (cell - ico) / 2, vis[i]->icon, ico, ico, 0,
                       nullptr, DI_NORMAL);
    }
    ReleaseSRWLockShared(&g_trayLock);

    for (auto& ch : tip)
        if (ch == L'\n' || ch == L'\r') ch = L' ';
    RECT tr{left, rc.bottom - S(26), rc.right - S(14), rc.bottom};
    Txt(dc, tip, tr, g_font, c.dim, DT_LEFT);
}

int ClickTray(RECT rc, POINT p, int btn, int cols) {
    UINT dpi = ScaledDpi(g_popup);
    auto S = [&](int v) { return MulDiv(v, dpi, 96); };
    int cell = S(40), left = rc.left + S(14), top = rc.top + S(2);
    if (p.x < left || p.y < top) return 0;
    int col = (p.x - left) / cell, row = (p.y - top) / cell;
    if (col >= cols) return 0;
    size_t idx = (size_t)(row * cols + col);

    TrayRef ref{};
    bool found = false;
    AcquireSRWLockShared(&g_trayLock);
    std::vector<const TrayIcon*> vis;
    VisibleTray(vis);
    if (idx < vis.size()) {
        ref = {vis[idx]->hwnd, vis[idx]->uID, vis[idx]->cbMsg, vis[idx]->version};
        found = true;
    }
    ReleaseSRWLockShared(&g_trayLock);
    if (!found) return 0;

    RECT wr;
    GetWindowRect(g_popup, &wr);
    POINT anchor{wr.left + left + col * cell + cell / 2, wr.top + top + row * cell + cell / 2};
    TrayForward(ref, btn, anchor);
    if (btn == 0) {
        // kurz offen lassen, damit ein Doppelklick noch ankommt
        SetTimer(g_popup, 1, 350, nullptr);
        return 0;
    }
    return 1;
}

// ---------- Menüinhalte ----------
void BuildLogoMenu(std::vector<Row>& rows) {
    g_popupW = 270;
    rows.push_back(Item(L"Über diesen PC", [] { OpenUri(L"ms-settings:about"); }, 0xE946));
    rows.push_back(Sep());
    rows.push_back(Item(L"Systemeinstellungen…", [] { OpenUri(L"ms-settings:"); }, 0xE713));
    rows.push_back(Item(L"Menüleiste einstellen…", [] { ShowSettings(); }, 0xE771));
    rows.push_back(Item(L"Task-Manager", [] { Run(L"taskmgr.exe"); }, 0xE9D9, L"Strg+Umschalt+Esc"));
    rows.push_back(Sep());
    rows.push_back(Item(L"Energie sparen", [] { SystemSleep(); }, 0xE708));
    rows.push_back(Item(L"Neu starten…", [] {
        if (Confirm(L"Möchtest du den Computer jetzt neu starten?", L"Neu starten"))
            Run(L"shutdown.exe", L"/r /t 0", SW_HIDE);
    }, 0xE72C));
    rows.push_back(Item(L"Herunterfahren…", [] {
        if (Confirm(L"Möchtest du den Computer jetzt herunterfahren?", L"Herunterfahren"))
            Run(L"shutdown.exe", L"/s /hybrid /t 0", SW_HIDE);
    }, 0xE7E8));
    rows.push_back(Sep());
    rows.push_back(Item(L"Bildschirm sperren", [] { LockWorkStation(); }, 0xE72E, L"Win+L"));
    rows.push_back(Item(L"Abmelden…", [] {
        if (Confirm(L"Möchtest du dich jetzt abmelden?", L"Abmelden")) ExitWindowsEx(EWX_LOGOFF, 0);
    }, 0xE77B));
}

void BuildAppMenu(std::vector<Row>& rows) {
    g_popupW = 270;
    HWND w = g_lastFg;
    bool ok = w && IsWindow(w) && !IsShellWindow(w);
    rows.push_back(Header(ok && !g_appName.empty() ? g_appName : L"Desktop"));
    if (!ok) {
        rows.push_back(Item(L"Datei-Explorer öffnen", [] { Run(L"explorer.exe"); }, 0xE838));
        rows.push_back(Item(L"Alle Fenster anzeigen", [] { PressCombo({VK_LWIN, VK_TAB}); }, 0, L"Win+Tab"));
        return;
    }
    rows.push_back(Item(L"Minimieren", [w] { ShowWindow(w, SW_MINIMIZE); }, 0xE921));
    bool zoomed = IsZoomed(w) != FALSE;
    rows.push_back(Item(zoomed ? L"Wiederherstellen" : L"Maximieren", [w, zoomed] {
        ShowWindow(w, zoomed ? SW_RESTORE : SW_MAXIMIZE);
        SetForegroundWindow(w);
    }, zoomed ? 0xE923 : 0xE922));
    bool top = (GetWindowLongPtrW(w, GWL_EXSTYLE) & WS_EX_TOPMOST) != 0;
    Row t = Item(L"Immer im Vordergrund", [w, top] {
        SetWindowPos(w, top ? HWND_NOTOPMOST : HWND_TOPMOST, 0, 0, 0, 0,
                     SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
    }, 0xE718);
    t.checked = top;
    t.keepOpen = true;
    rows.push_back(t);
    rows.push_back(Item(L"Alle Fenster anzeigen", [] { PressCombo({VK_LWIN, VK_TAB}); }, 0, L"Win+Tab"));

    std::wstring path = ProcessPathOf(w);
    if (!path.empty()) {
        rows.push_back(Sep());
        rows.push_back(Item(L"Dateispeicherort öffnen", [path] {
            std::wstring a = L"/select,\"" + path + L"\"";
            Run(L"explorer.exe", a.c_str());
        }, 0xE838));
    }
    rows.push_back(Sep());
    rows.push_back(Item(L"Fenster schließen", [w] { PostMessageW(w, WM_SYSCOMMAND, SC_CLOSE, 0); }, 0xE8BB, L"Alt+F4"));
    DWORD pid = 0;
    GetWindowThreadProcessId(w, &pid);
    std::wstring name = g_appName;
    Row k = Item(L"Sofort beenden…", [pid, name] {
        wchar_t q[512];
        swprintf(q, 512, T(L"%s sofort beenden?\nNicht gespeicherte Daten gehen verloren."), name.c_str());
        if (!Confirm(q,
                     L"Sofort beenden"))
            return;
        HANDLE p = OpenProcess(PROCESS_TERMINATE, FALSE, pid);
        if (p) { TerminateProcess(p, 1); CloseHandle(p); }
    });
    k.enabled = pid != GetCurrentProcessId();
    rows.push_back(k);
}

void BuildClockMenu(std::vector<Row>& rows) {
    g_popupW = 300;
    SYSTEMTIME st;
    GetLocalTime(&st);
    wchar_t t[64] = L"", d[128] = L"";
    GetTimeFormatEx(LOCALE_NAME_USER_DEFAULT, 0, &st, L"HH:mm:ss", t, 64);
    GetDateFormatEx(LOCALE_NAME_USER_DEFAULT, 0, &st, L"dddd, d. MMMM yyyy", d, 128, nullptr);
    rows.push_back(Big(t, T(std::wstring(L"KW")) + L" " + std::to_wstring(IsoWeek(st))));
    rows.push_back(Info(d, L""));
    rows.push_back(Sep());
    rows.push_back(CalendarRow());
    rows.push_back(Sep());
    rows.push_back(Item(L"Benachrichtigungen", [] { PressCombo({VK_LWIN, 'N'}); }, 0xEA8F, L"Win+N"));
    rows.push_back(Item(L"Datum und Uhrzeit…", [] { OpenUri(L"ms-settings:dateandtime"); }, 0xE787));
}

void BuildBatteryMenu(std::vector<Row>& rows) {
    g_popupW = 280;
    rows.push_back(Header(L"Akku"));
    if (!g_st.hasBattery) {
        rows.push_back(Info(L"Kein Akku gefunden", L""));
    } else {
        std::wstring state = g_st.charging ? (g_st.battery >= 100 ? L"Voll geladen" : L"Wird geladen")
                                           : L"Akkubetrieb";
        rows.push_back(Big(std::to_wstring(g_st.battery) + L" %", state));
        COLORREF col = BatteryColor(RGB(48, 209, 88));
        rows.push_back(Bar(L"", L"", g_st.battery / 100.f, col));
        if (!g_st.charging && g_st.batteryTime != (DWORD)-1) {
            wchar_t b[32];
            swprintf(b, 32, T(L"%d:%02d Std."), (int)(g_st.batteryTime / 3600),
                     (int)((g_st.batteryTime % 3600) / 60));
            rows.push_back(Info(L"Restlaufzeit", b));
        }
        rows.push_back(Info(L"Energiequelle", g_st.charging ? L"Netzteil" : L"Akku"));
        rows.push_back(Info(L"Energiesparmodus", g_st.saver ? L"Ein" : L"Aus"));
    }
    rows.push_back(Sep());
    rows.push_back(Item(L"Energiesparmodus…", [] { OpenUri(L"ms-settings:batterysaver"); }, 0xE713));
    rows.push_back(Item(L"Netzbetrieb und Energiesparen…", [] { OpenUri(L"ms-settings:powersleep"); }, 0xE7E8));
}

void BuildVolumeMenu(std::vector<Row>& rows) {
    g_popupW = 300;
    rows.push_back(Header(L"Ton"));
    if (!g_st.hasAudio) {
        rows.push_back(Info(L"Kein Ausgabegerät", L""));
    } else {
        Row s;
        s.type = ROW_SLIDER;
        s.value = g_st.volume;
        s.glyph = (g_st.muted || g_st.volume < 0.005f) ? 0xE74F
                  : g_st.volume < 0.34f ? 0xE993 : g_st.volume < 0.67f ? 0xE994 : 0xE995;
        s.right = std::to_wstring((int)(g_st.volume * 100 + 0.5f)) + L" %";
        s.onChange = [](float v) { SetVolume(v); };
        rows.push_back(s);
        Row m = Item(L"Stumm", [] { ToggleMute(); UpdateStatus(); }, 0xE74F);
        m.checked = g_st.muted;
        m.keepOpen = true;
        rows.push_back(m);
    }
    auto devs = ListAudioDevices();
    if (!devs.empty()) {
        rows.push_back(Sep());
        rows.push_back(Header(L"Ausgabegerät"));
        for (const auto& d : devs) {
            std::wstring id = d.id;
            Row r = Item(d.name, [id] { SetDefaultAudio(id); UpdateStatus(); }, DevGlyph(d.kind));
            r.checked = d.def;
            r.keepOpen = true;
            rows.push_back(r);
        }
    }
    rows.push_back(Sep());
    rows.push_back(Item(L"Lautstärkemixer…", [] { OpenUri(L"ms-settings:apps-volume"); }, 0xE767));
    rows.push_back(Item(L"Soundeinstellungen…", [] { OpenUri(L"ms-settings:sound"); }, 0xE713));
}

// Menü des Ausgabegerät-Symbols: Gerät direkt wechseln + Auswahl für Win+Alt+Leertaste
void BuildOutputMenu(std::vector<Row>& rows) {
    g_popupW = 320;
    rows.push_back(Header(L"Ausgabegerät"));
    auto devs = ListAudioDevices();
    if (devs.empty()) {
        rows.push_back(Info(L"Kein Ausgabegerät", L""));
    } else {
        for (auto& d : devs) {
            std::wstring id = d.id;
            Row r = Item(d.name, [id] { SetDefaultAudio(id); UpdateStatus(); }, DevGlyph(d.kind));
            r.checked = d.def;
            r.keepOpen = true;
            rows.push_back(r);
        }
        rows.push_back(Sep());
        rows.push_back(Header(L"Umschalten mit Win+Alt+Leertaste"));
        for (auto& d : devs) {
            std::wstring id = d.id;
            Row r = Item(d.name, [id] { ToggleCycleDevice(id); }, 0xE739);  // leeres Kästchen = nicht ausgewählt
            r.checked = CycleIncludes(d.id);
            r.keepOpen = true;
            rows.push_back(r);
        }
    }
    rows.push_back(Sep());
    rows.push_back(Item(L"Soundeinstellungen…", [] { OpenUri(L"ms-settings:sound"); }, 0xE713));
}

void BuildWifiMenu(std::vector<Row>& rows) {
    g_popupW = 300;
    bool anyItf = false;
    PWLAN_INTERFACE_INFO_LIST list = nullptr;
    if (EnsureWlan() && WlanEnumInterfaces(g_wlan, nullptr, &list) == ERROR_SUCCESS && list &&
        list->dwNumberOfItems > 0) {
        anyItf = true;
        auto& itf = list->InterfaceInfo[0];
        GUID guid = itf.InterfaceGuid;
        rows.push_back(Header(L"WLAN"));
        std::wstring connected;
        if (itf.isState == wlan_interface_state_connected) {
            DWORD sz = 0;
            PWLAN_CONNECTION_ATTRIBUTES conn = nullptr;
            if (WlanQueryInterface(g_wlan, &guid, wlan_intf_opcode_current_connection, nullptr, &sz,
                                   (PVOID*)&conn, nullptr) == ERROR_SUCCESS && conn) {
                connected = SsidStr(conn->wlanAssociationAttributes.dot11Ssid);
                int q = (int)conn->wlanAssociationAttributes.wlanSignalQuality;
                WlanFreeMemory(conn);
                Row r = Item(connected, nullptr, WifiGlyph(q), L"Verbunden");
                rows.push_back(r);
                rows.push_back(Item(L"Trennen", [guid] { WlanDisconnect(g_wlan, &guid, nullptr); }));
            }
        } else {
            rows.push_back(Info(L"Nicht verbunden", L""));
        }

        PWLAN_AVAILABLE_NETWORK_LIST nets = nullptr;
        if (WlanGetAvailableNetworkList(g_wlan, &guid, 0, nullptr, &nets) == ERROR_SUCCESS && nets) {
            struct Net { std::wstring ssid, profile; int q; bool secure; DOT11_BSS_TYPE bss; };
            std::vector<Net> v;
            for (DWORD k = 0; k < nets->dwNumberOfItems; k++) {
                auto& n = nets->Network[k];
                std::wstring s = SsidStr(n.dot11Ssid);
                if (s.empty() || s == connected) continue;
                std::wstring prof = n.strProfileName;
                bool merged = false;
                for (auto& e : v) {
                    if (e.ssid != s) continue;
                    if ((int)n.wlanSignalQuality > e.q) e.q = (int)n.wlanSignalQuality;
                    if (e.profile.empty()) e.profile = prof;
                    merged = true;
                    break;
                }
                if (!merged)
                    v.push_back({s, prof, (int)n.wlanSignalQuality, n.bSecurityEnabled != FALSE,
                                 n.dot11BssType});
            }
            WlanFreeMemory(nets);
            std::sort(v.begin(), v.end(), [](const Net& a, const Net& b) { return a.q > b.q; });
            if (v.size() > 10) v.resize(10);
            if (!v.empty()) {
                rows.push_back(Sep());
                rows.push_back(Header(L"Andere Netzwerke"));
            }
            for (auto& n : v) {
                std::wstring prof = n.profile;
                DOT11_BSS_TYPE bss = n.bss;
                Row r = Item(n.ssid, [guid, prof, bss] {
                    if (prof.empty()) {
                        OpenUri(L"ms-availablenetworks:");  // Passwort-Eingabe von Windows
                        return;
                    }
                    WLAN_CONNECTION_PARAMETERS p{};
                    p.wlanConnectionMode = wlan_connection_mode_profile;
                    p.strProfile = prof.c_str();
                    p.dot11BssType = bss;
                    WlanConnect(g_wlan, &guid, &p, nullptr);
                }, WifiGlyph(n.q));
                if (n.secure) r.rightGlyph = 0xE72E;
                rows.push_back(r);
            }
        }
    }
    if (list) WlanFreeMemory(list);

    if (!anyItf) {
        rows.push_back(Header(L"Netzwerk"));
        rows.push_back(Info(L"Status", g_st.online ? L"Verbunden (LAN)" : L"Nicht verbunden"));
    }
    rows.push_back(Sep());
    if (anyItf) rows.push_back(Item(L"Weitere Netzwerke…", [] { OpenUri(L"ms-availablenetworks:"); }));
    rows.push_back(Item(L"Netzwerkeinstellungen…", [] { OpenUri(L"ms-settings:network"); }, 0xE713));
}

void BuildKbdMenu(std::vector<Row>& rows) {
    g_popupW = 290;
    rows.push_back(Header(L"Eingabequelle"));
    HKL list[32];
    int n = GetKeyboardLayoutList(32, list);
    HWND target = g_lastFg;
    DWORD tid = target ? GetWindowThreadProcessId(target, nullptr) : 0;
    HKL cur = GetKeyboardLayout(tid);
    for (int i = 0; i < n; i++) {
        LANGID lang = LOWORD((UINT_PTR)list[i]);
        wchar_t loc[LOCALE_NAME_MAX_LENGTH] = L"", name[128] = L"", iso[16] = L"";
        LCIDToLocaleName(MAKELCID(lang, SORT_DEFAULT), loc, LOCALE_NAME_MAX_LENGTH, 0);
        GetLocaleInfoEx(loc, LOCALE_SLOCALIZEDDISPLAYNAME, name, 128);
        GetLocaleInfoEx(loc, LOCALE_SISO639LANGNAME, iso, 16);
        for (wchar_t* c = iso; *c; c++) *c = towupper(*c);
        HKL h = list[i];
        Row r = Item(name[0] ? name : loc, [h, target] {
            if (target && IsWindow(target))
                PostMessageW(target, WM_INPUTLANGCHANGEREQUEST, 0, (LPARAM)h);
        }, 0xE765, iso);
        r.checked = h == cur;
        rows.push_back(r);
    }
    rows.push_back(Sep());
    rows.push_back(Item(L"Nächste Eingabequelle", [] { PressCombo({VK_LWIN, VK_SPACE}); }, 0, L"Win+Leertaste"));
    rows.push_back(Item(L"Spracheinstellungen…", [] { OpenUri(L"ms-settings:regionlanguage"); }, 0xE774));
}

void BuildSystemMenu(std::vector<Row>& rows) {
    g_popupW = 320;
    rows.push_back(Header(L"System"));
    rows.push_back(Bar(L"CPU", std::to_wstring(g_st.cpu) + L" %", g_st.cpu / 100.f,
                       g_st.cpu >= 90 ? RGB(255, 69, 58) : CLR_INVALID));
    const ULONGLONG ramUsed = g_st.ramTotal >= g_st.ramAvailable
                                  ? g_st.ramTotal - g_st.ramAvailable : 0;
    rows.push_back(Bar(L"Arbeitsspeicher",
                       FmtSize(ramUsed) + T(L" von ") + FmtSize(g_st.ramTotal),
                       g_st.ram / 100.f, g_st.ram >= 90 ? RGB(255, 69, 58) : CLR_INVALID));
    rows.push_back(Info(L"Netzwerk", L"↓ " + FmtRate(g_st.down) + L"    ↑ " + FmtRate(g_st.up)));
    rows.push_back(Info(L"Laufzeit", FmtUptime()));
    rows.push_back(Sep());
    rows.push_back(Header(L"Laufwerke"));

    // Laufwerksinformationen kommen aus dem 10-s-Status-Poller; beim Oeffnen
    // oder Aktualisieren des Menues werden keine Datentraeger synchron abgefragt.
    for (const auto& drive : g_systemDrives) {
        if (!drive.totalBytes) continue;
        const float used = 1.f - static_cast<float>(
            static_cast<double>(drive.freeBytes) / static_cast<double>(drive.totalBytes));
        Row r = Bar(drive.name,
                    FmtSize(drive.freeBytes) + T(L" frei von ") + FmtSize(drive.totalBytes), used,
                    used > 0.9f ? RGB(255, 69, 58) : CLR_INVALID);
        const std::wstring root = drive.root;
        r.onClick = [root] { ShellExecuteW(nullptr, L"open", root.c_str(), nullptr, nullptr, SW_SHOWNORMAL); };
        rows.push_back(r);
    }

    rows.push_back(Sep());
    rows.push_back(Item(L"Task-Manager", [] { Run(L"taskmgr.exe"); }, 0xE9D9, L"Strg+Umschalt+Esc"));
    rows.push_back(Item(L"Ressourcenmonitor", [] { Run(L"resmon.exe"); }));
}

void BuildTrayMenu(std::vector<Row>& rows) {
    int n = VisibleTrayCount();
    int cols = n < 4 ? 4 : (n > 6 ? 6 : n);
    g_popupW = cols * 40 + 28;
    if (g_popupW < 250) g_popupW = 250;
    cols = (g_popupW - 28) / 40;
    rows.push_back(Header(L"Tray-Symbole"));
    if (!g_trayHook) {
        rows.push_back(Info(L"Tray konnte nicht gelesen werden", L""));
    } else if (n == 0) {
        rows.push_back(Info(L"Keine Symbole vorhanden", L""));
    } else {
        int gridRows = (n + cols - 1) / cols;
        Row g;
        g.type = ROW_CUSTOM;
        g.height = gridRows * 40 + 30;
        g.paint = [cols](HDC dc, RECT rc, POINT m, bool in) { PaintTray(dc, rc, m, in, cols); };
        g.click = [cols](RECT rc, POINT p, int btn) -> int { return ClickTray(rc, p, btn, cols); };
        rows.push_back(g);
    }
    rows.push_back(Sep());
    rows.push_back(Item(L"Taskleisten-Einstellungen…", [] { OpenUri(L"ms-settings:taskbar"); }, 0xE713));
}

// ---------- Medien-Sitzung + Funkgeräte (WinRT-Arbeitsthread) ----------
struct MediaNow {
    bool has = false, playing = false;
    std::wstring title, artist;
    std::vector<BYTE> art;  // Rohdaten des Covers (PNG/JPG …)
    int serial = 0;         // wird bei jedem neuen Cover erhöht
};
MediaNow g_media;
SRWLOCK g_mediaLock = SRWLOCK_INIT;
struct SrwLock {
    SRWLOCK* l;
    explicit SrwLock(SRWLOCK& x) : l(&x) { AcquireSRWLockExclusive(l); }
    ~SrwLock() { ReleaseSRWLockExclusive(l); }
};
struct SrwSharedLock {
    SRWLOCK* l;
    explicit SrwSharedLock(SRWLOCK& x) : l(&x) { AcquireSRWLockShared(l); }
    ~SrwSharedLock() { ReleaseSRWLockShared(l); }
};
HANDLE g_wrEvent = nullptr;
HANDLE g_wrThread = nullptr;
volatile LONG g_radioReq = 0;    // 1 = WLAN aus, 2 = WLAN an, 3 = BT aus, 4 = BT an
volatile LONG g_btState = -1;    // per WinRT: 1 = an, 0 = aus, -1 = unbekannt
volatile LONG g_wifiWrState = -1;

#ifdef TMB_WINRT
namespace wmc = winrt::Windows::Media::Control;
namespace wrd = winrt::Windows::Devices::Radios;
namespace wss = winrt::Windows::Storage::Streams;

static void RadioSetState(wrd::RadioKind kind, bool on) {
    auto access = wrd::Radio::RequestAccessAsync().get();
    if (access != wrd::RadioAccessStatus::Allowed) return;
    auto radios = wrd::Radio::GetRadiosAsync().get();
    for (auto const& r : radios)
        if (r.Kind() == kind) r.SetStateAsync(on ? wrd::RadioState::On : wrd::RadioState::Off).get();
}

static void RadioPoll() {
    auto radios = wrd::Radio::GetRadiosAsync().get();
    LONG bt = -1, wf = -1;
    for (auto const& r : radios) {
        LONG on = r.State() == wrd::RadioState::On ? 1 : 0;
        if (r.Kind() == wrd::RadioKind::Bluetooth) bt = (bt == 1 || on == 1) ? 1 : 0;
        if (r.Kind() == wrd::RadioKind::WiFi) wf = (wf == 1 || on == 1) ? 1 : 0;
    }
    InterlockedExchange(&g_btState, bt);
    InterlockedExchange(&g_wifiWrState, wf);
}

DWORD WINAPI WinrtThread(LPVOID) {
    try { winrt::init_apartment(winrt::apartment_type::multi_threaded); } catch (...) { return 0; }
    wmc::GlobalSystemMediaTransportControlsSessionManager mgr{nullptr};
    std::wstring curKey;
    bool haveArt = false;
    int attempts = 0;
    HANDLE hs[2] = {g_stop, g_wrEvent};
    for (;;) {
        DWORD w = WaitForMultipleObjects(2, hs, FALSE, 1500);
        if (w == WAIT_OBJECT_0) break;
        if (w == WAIT_OBJECT_0 + 1) {
            LONG req = InterlockedExchange(&g_radioReq, 0);
            if (req >= 1 && req <= 4) {
                try { RadioSetState(req <= 2 ? wrd::RadioKind::WiFi : wrd::RadioKind::Bluetooth, (req % 2) == 0); }
                catch (...) {}
            }
        }
        try { RadioPoll(); } catch (...) {}
        try {
            if (!mgr) mgr = wmc::GlobalSystemMediaTransportControlsSessionManager::RequestAsync().get();
            auto ses = mgr.GetCurrentSession();
            if (!ses) {
                SrwLock lk(g_mediaLock);
                if (g_media.has || !g_media.art.empty()) g_media.serial++;
                g_media.has = false;
                g_media.playing = false;
                g_media.title.clear();
                g_media.artist.clear();
                g_media.art.clear();
                curKey.clear();
                haveArt = false;
                continue;
            }
            auto props = ses.TryGetMediaPropertiesAsync().get();
            std::wstring title = props.Title().c_str(), artist = props.Artist().c_str();
            bool playing = ses.GetPlaybackInfo().PlaybackStatus() ==
                           wmc::GlobalSystemMediaTransportControlsSessionPlaybackStatus::Playing;
            std::wstring key = title + L"\x1f" + artist;
            bool keyChanged = key != curKey;
            if (keyChanged) { curKey = key; haveArt = false; attempts = 0; }
            std::vector<BYTE> art;
            bool gotArt = false;
            if (!haveArt && attempts < 4) {  // Cover ist direkt nach dem Titelwechsel oft noch nicht da → mehrmals versuchen
                attempts++;
                auto ref = props.Thumbnail();
                if (ref) {
                    auto stream = ref.OpenReadAsync().get();
                    uint64_t size = stream.Size();
                    if (size > 0 && size < 8ull * 1024 * 1024) {
                        wss::DataReader rd(stream);
                        rd.LoadAsync((uint32_t)size).get();
                        art.resize((size_t)size);
                        rd.ReadBytes(winrt::array_view<uint8_t>(art));
                        rd.DetachStream();
                        gotArt = true;
                    }
                }
                if (gotArt) haveArt = true;
            }
            SrwLock lk(g_mediaLock);
            g_media.has = !(title.empty() && artist.empty());
            g_media.playing = playing;
            g_media.title = title;
            g_media.artist = artist;
            if (keyChanged) { g_media.art.clear(); g_media.serial++; }
            if (gotArt) { g_media.art = std::move(art); g_media.serial++; }
        } catch (...) {
            mgr = nullptr;
            curKey.clear();
            haveArt = false;
        }
    }
    try { winrt::uninit_apartment(); } catch (...) {}
    return 0;
}
#endif  // TMB_WINRT

// Funkgerät per Arbeitsthread ein-/ausschalten (which: 0 = WLAN, 1 = Bluetooth)
void RequestRadio(int which, bool on) {
#ifdef TMB_WINRT
    InterlockedExchange(&g_radioReq, which * 2 + (on ? 2 : 1));
    SetEvent(g_wrEvent);
#else
    (void)on;
    OpenUri(which ? L"ms-settings:bluetooth" : L"ms-availablenetworks:");
#endif
}

// Optimistischer Zustand direkt nach dem Umschalten (der echte Zustand folgt nach kurzer Zeit)
ULONGLONG g_radioOvUntil[2] = {0, 0};
bool g_radioOv[2] = {false, false};

// Teil des Menue-Fingerabdrucks, der aus anderen Threads kommt (Medien-Sitzung, Funkstatus per WinRT)
ULONGLONG PopupExtraSignature() {
    ULONGLONG h;
    {
        SrwSharedLock lk(g_mediaLock);
        h = ((ULONGLONG)(unsigned)g_media.serial << 2) | (g_media.playing ? 1ULL : 0ULL) | (g_media.has ? 2ULL : 0ULL);
    }
    ULONGLONG now = GetTickCount64();
    h = h * 1099511628211ULL + (ULONGLONG)(LONG)g_btState + 2;
    h = h * 1099511628211ULL + (ULONGLONG)(LONG)g_wifiWrState + 2;
    h = h * 1099511628211ULL + (now < g_radioOvUntil[0] ? 1ULL : 0ULL) + (now < g_radioOvUntil[1] ? 2ULL : 0ULL) +
        (g_radioOv[0] ? 4ULL : 0ULL) + (g_radioOv[1] ? 8ULL : 0ULL);
    return h;
}

// Software-Funkstatus der WLAN-Adapter: 1 = an, 0 = aus, -1 = unbekannt
int WifiRadioState() {
    int res = -1;
    PWLAN_INTERFACE_INFO_LIST list = nullptr;
    if (!EnsureWlan() || WlanEnumInterfaces(g_wlan, nullptr, &list) != ERROR_SUCCESS || !list) return res;
    for (DWORD i = 0; i < list->dwNumberOfItems; i++) {
        DWORD sz = 0;
        PWLAN_RADIO_STATE rs = nullptr;
        if (WlanQueryInterface(g_wlan, &list->InterfaceInfo[i].InterfaceGuid, wlan_intf_opcode_radio_state,
                               nullptr, &sz, (PVOID*)&rs, nullptr) == ERROR_SUCCESS && rs) {
            bool on = false;
            for (DWORD k = 0; k < rs->dwNumberOfPhys && k < 64; k++)
                if (rs->PhyRadioState[k].dot11SoftwareRadioState == dot11_radio_state_on &&
                    rs->PhyRadioState[k].dot11HardwareRadioState == dot11_radio_state_on)
                    on = true;
            res = on ? 1 : 0;
            WlanFreeMemory(rs);
            break;
        }
    }
    WlanFreeMemory(list);
    return res;
}

bool WifiRadioSet(bool on) {
    bool ok = false;
    PWLAN_INTERFACE_INFO_LIST list = nullptr;
    if (!EnsureWlan() || WlanEnumInterfaces(g_wlan, nullptr, &list) != ERROR_SUCCESS || !list) return false;
    for (DWORD i = 0; i < list->dwNumberOfItems; i++) {
        WLAN_PHY_RADIO_STATE prs{};
        prs.dwPhyIndex = 0;
        prs.dot11SoftwareRadioState = on ? dot11_radio_state_on : dot11_radio_state_off;
        prs.dot11HardwareRadioState = prs.dot11SoftwareRadioState;
        if (WlanSetInterface(g_wlan, &list->InterfaceInfo[i].InterfaceGuid, wlan_intf_opcode_radio_state,
                             sizeof(prs), &prs, nullptr) == ERROR_SUCCESS)
            ok = true;
    }
    WlanFreeMemory(list);
    return ok;
}

bool WifiIsOn() {
    if (GetTickCount64() < g_radioOvUntil[0]) return g_radioOv[0];
    int st = WifiRadioState();
    if (st < 0) st = (int)g_wifiWrState;
    return st != 0;  // unbekannt → als an behandeln
}

bool BluetoothIsOn() {
    if (GetTickCount64() < g_radioOvUntil[1]) return g_radioOv[1];
    if (g_btState >= 0) return g_btState == 1;
    return g_st.btRadio;
}

void ToggleWifi() {
    bool turnOn = !WifiIsOn();
    g_radioOv[0] = turnOn;
    g_radioOvUntil[0] = GetTickCount64() + 3000;
    if (!WifiRadioSet(turnOn)) RequestRadio(0, turnOn);  // ohne Berechtigung: über die Windows-Funk-API
}

void ToggleBluetooth() {
    bool turnOn = !BluetoothIsOn();
    g_radioOv[1] = turnOn;
    g_radioOvUntil[1] = GetTickCount64() + 3000;
    RequestRadio(1, turnOn);
}

// ---------- Touchpad (Precision Touchpad) ----------
// Same switch as Settings > Bluetooth & devices > Touchpad. Missing value = enabled.
static const wchar_t* kTouchpadKey = L"Software\\Microsoft\\Windows\\CurrentVersion\\PrecisionTouchPad\\Status";

// SystemParametersInfo(SPI_GET/SETTOUCHPADPARAMETERS) layout of TOUCHPAD_PARAMETERS
// (flags: bit0 touchpadPresent, bit3 touchpadEnabled)
struct TpParams { UINT version, maxContacts, legacy, flags, sensitivity, cursorSpeed, feedback, clickForce, rzW, rzH; };
static ULONGLONG g_tpOvUntil = 0;
static bool g_tpOv = true;

static bool TpGet(TpParams& p) {
    p = {};
    p.version = 1;
    return SystemParametersInfoW(0x00AE, sizeof(p), &p, 0) != 0;  // SPI_GETTOUCHPADPARAMETERS
}

// Fallback for touchpads that ignore the Windows setting (legacy drivers, some OEM drivers):
// disable / enable the touchpad device itself. Needs admin rights -> one UAC prompt per switch.
static void TouchpadPnpSet(bool enable) {
    // Find the touchpad devices in-process (fast, no admin needed) ...
    static const GUID kClasses[2] = {
        {0x4d36e96f, 0xe325, 0x11ce, {0xbf, 0xc1, 0x08, 0x00, 0x2b, 0xe1, 0x03, 0x18}},   // Mouse
        {0x745a17a0, 0x74d3, 0x11d0, {0xb6, 0xfe, 0x00, 0xa0, 0xc9, 0x0f, 0x57, 0xda}}};  // HIDClass
    static const wchar_t* kTerms[] = {L"touch pad", L"touchpad", L"track pad", L"trackpad", L"synaptics", L"elan"};
    std::vector<std::wstring> ids;
    for (const GUID& cls : kClasses) {
        HDEVINFO di = SetupDiGetClassDevsW(&cls, nullptr, nullptr, DIGCF_PRESENT);
        if (di == INVALID_HANDLE_VALUE) continue;
        SP_DEVINFO_DATA d{sizeof(d)};
        for (DWORD i = 0; SetupDiEnumDeviceInfo(di, i, &d); i++) {
            wchar_t name[256] = L"";
            if (!SetupDiGetDeviceRegistryPropertyW(di, &d, SPDRP_FRIENDLYNAME, nullptr, (PBYTE)name, sizeof(name), nullptr))
                SetupDiGetDeviceRegistryPropertyW(di, &d, SPDRP_DEVICEDESC, nullptr, (PBYTE)name, sizeof(name), nullptr);
            CharLowerBuffW(name, (DWORD)wcslen(name));
            bool match = false;
            for (const wchar_t* t : kTerms)
                if (wcsstr(name, t)) { match = true; break; }
            wchar_t id[512] = L"";
            if (match && SetupDiGetDeviceInstanceIdW(di, &d, id, 512, nullptr)) ids.push_back(id);
        }
        SetupDiDestroyDeviceInfoList(di);
    }
    if (ids.empty()) {
        Wh_Log(L"[touchpad] PnP fallback: no touchpad device found");
        return;
    }
    // ... then one quick elevated pnputil call (no PowerShell startup / WMI query)
    std::wstring cmd = L"/d /s /c \"";
    for (size_t i = 0; i < ids.size(); i++) {
        if (i) cmd += L" & ";
        cmd += enable ? L"pnputil /enable-device \"" : L"pnputil /disable-device \"";
        cmd += ids[i] + L"\"";
    }
    cmd += L"\"";
    SHELLEXECUTEINFOW sei{sizeof(sei)};
    sei.lpVerb = L"runas";
    sei.lpFile = L"cmd.exe";
    sei.lpParameters = cmd.c_str();
    sei.nShow = SW_HIDE;
    bool ok = ShellExecuteExW(&sei) != 0;
    Wh_Log(L"[touchpad] PnP (%s) devices=%d launched=%d", enable ? L"enable" : L"disable", (int)ids.size(), (int)ok);
}

bool TouchpadIsOn() {
    if (GetTickCount64() < g_tpOvUntil) return g_tpOv;
    if (Wh_GetIntValue(L"tpPnpOff", 0)) return false;  // we disabled the device ourselves
    TpParams p;
    if (TpGet(p) && (p.flags & 1)) return (p.flags & 8) != 0;
    DWORD v = 1, sz = sizeof(v);
    if (RegGetValueW(HKEY_CURRENT_USER, kTouchpadKey, L"Enabled", RRF_RT_REG_DWORD, nullptr, &v, &sz) != ERROR_SUCCESS)
        return true;
    return v != 0;
}

void ToggleTouchpad() {
    bool turnOn = !TouchpadIsOn();
    bool pnpOff = Wh_GetIntValue(L"tpPnpOff", 0) != 0;

    // 1) Windows touchpad setting (Precision Touchpad)
    TpParams p;
    bool got = TpGet(p);
    bool present = got && (p.flags & 1);
    bool ok = false;
    DWORD err = 0;
    if (got) {
        if (turnOn) p.flags |= 8; else p.flags &= ~8u;
        p.version = 1;
        ok = SystemParametersInfoW(0x00AF, sizeof(p), &p, SPIF_UPDATEINIFILE | SPIF_SENDCHANGE) != 0;  // SPI_SETTOUCHPADPARAMETERS
        if (!ok) err = GetLastError();
    }
    DWORD rv = turnOn ? 1 : 0;  // keep the Settings page in sync
    RegSetKeyValueW(HKEY_CURRENT_USER, kTouchpadKey, L"Enabled", REG_DWORD, &rv, sizeof(rv));

    // 2) verify: did Windows really apply it?
    Sleep(30);
    TpParams q;
    bool applied = TpGet(q) && (q.flags & 1) && (((q.flags & 8) != 0) == turnOn);
    Wh_Log(L"[touchpad] -> %s | present=%d setOk=%d err=%lu applied=%d flags=0x%08X", turnOn ? L"on" : L"off",
           (int)present, (int)ok, err, (int)applied, q.flags);

    // 3) not applied (no Precision Touchpad, or Windows ignored it): switch the device itself
    if (turnOn) {
        if (pnpOff) {
            TouchpadPnpSet(true);
            Wh_SetIntValue(L"tpPnpOff", 0);
        } else if (!applied) {
            // setting claims "on" but nothing to verify against: try device enable once, harmless if already enabled
            if (!present) TouchpadPnpSet(true);
        }
    } else if (!applied) {
        TouchpadPnpSet(false);
        Wh_SetIntValue(L"tpPnpOff", 1);
    }
    g_tpOv = turnOn;
    g_tpOvUntil = GetTickCount64() + 1500;
}
// ---------- Battery saver ----------
static ULONGLONG g_saverOvUntil = 0;
static bool g_saverOv = false;

static bool BatterySaverIsOn() {
    if (GetTickCount64() < g_saverOvUntil) return g_saverOv;
    return g_st.saver;
}

static void ToggleBatterySaver() {
    bool turnOn = !BatterySaverIsOn();
    wchar_t args[256];
    swprintf(args, 256,
             L"/d /c powercfg /setdcvalueindex SCHEME_CURRENT SUB_ENERGYSAVER ESBATTTHRESHOLD %d"
             L" & powercfg /setactive SCHEME_CURRENT",
             turnOn ? 100 : 0);
    ShellExecuteW(nullptr, L"open", L"cmd.exe", args, nullptr, SW_HIDE);
    g_saverOv = turnOn;
    g_saverOvUntil = GetTickCount64() + 4000;
}


// Sentinel glyph: the tile draws a vector touchpad icon instead of a font glyph
static const wchar_t kTouchpadGlyph = 0x0001;

// Touchpad icon (rounded pad + button split), centered in r
void DrawTouchpadIcon(HDC dc, RECT r, COLORREF col, UINT dpi) {
    float s = dpi / 96.f;
    float cx = (r.left + r.right) / 2.f, cy = (r.top + r.bottom) / 2.f;
    float w = 18.f * s, h = 13.f * s;
    float x = cx - w / 2, y = cy - h / 2;
    Gdiplus::Graphics g(dc);
    SetupGraphics(g);
    Gdiplus::GraphicsPath body;
    AddRoundRect(body, x, y, w, h, 2.6f * s);
    Gdiplus::Pen p(GpCol(col), 1.3f * s);
    p.SetStartCap(Gdiplus::LineCapRound);
    p.SetEndCap(Gdiplus::LineCapRound);
    g.DrawPath(&p, &body);
    float by = y + h - 4.2f * s;
    g.DrawLine(&p, x, by, x + w, by);                       // button row
    g.DrawLine(&p, cx, by, cx, y + h);                      // left/right button split
}

// Cover: Rohdaten (WinRT-Thread) → quadratisches 128×128-Bild (WIC), nur bei neuem Cover
static const int kArtPx = 128;
std::vector<DWORD> g_artPx;
int g_artSerialDecoded = -1;

void UpdateArt() {
    int serial;
    std::vector<BYTE> bytes;
    {
        SrwLock lk(g_mediaLock);
        serial = g_media.serial;
        if (serial == g_artSerialDecoded) return;
        bytes = g_media.art;
    }
    g_artSerialDecoded = serial;
    g_artPx.clear();
    if (bytes.empty()) return;
    IWICImagingFactory* f = nullptr;
    if (FAILED(CoCreateInstance(kCLSID_WICImagingFactory, nullptr, CLSCTX_INPROC_SERVER,
                                kIID_IWICImagingFactory, (void**)&f)) || !f)
        return;
    IWICStream* st = nullptr;
    IWICBitmapDecoder* dec = nullptr;
    IWICBitmapFrameDecode* frame = nullptr;
    IWICBitmapScaler* scaler = nullptr;
    IWICFormatConverter* conv = nullptr;
    if (SUCCEEDED(f->CreateStream(&st)) && st &&
        SUCCEEDED(st->InitializeFromMemory(bytes.data(), (DWORD)bytes.size())) &&
        SUCCEEDED(f->CreateDecoderFromStream(st, nullptr, WICDecodeMetadataCacheOnDemand, &dec)) && dec &&
        SUCCEEDED(dec->GetFrame(0, &frame)) && frame) {
        UINT iw = 0, ih = 0;
        frame->GetSize(&iw, &ih);
        if (iw && ih) {
            // kurze Seite auf 128 px skalieren, dann mittig quadratisch ausschneiden
            UINT sw = kArtPx, sh = kArtPx;
            if (iw > ih) sw = (UINT)((double)kArtPx * iw / ih + 0.5);
            else if (ih > iw) sh = (UINT)((double)kArtPx * ih / iw + 0.5);
            if (SUCCEEDED(f->CreateBitmapScaler(&scaler)) && scaler &&
                SUCCEEDED(scaler->Initialize(frame, sw, sh, WICBitmapInterpolationModeFant)) &&
                SUCCEEDED(f->CreateFormatConverter(&conv)) && conv &&
                SUCCEEDED(conv->Initialize(scaler, kFmt32bppPBGRA, WICBitmapDitherTypeNone, nullptr, 0.0,
                                           WICBitmapPaletteTypeCustom))) {
                WICRect rc{(INT)((sw - kArtPx) / 2), (INT)((sh - kArtPx) / 2), kArtPx, kArtPx};
                std::vector<DWORD> px((size_t)kArtPx * kArtPx);
                if (SUCCEEDED(conv->CopyPixels(&rc, kArtPx * 4, (UINT)(px.size() * 4), (BYTE*)px.data())))
                    g_artPx = std::move(px);
            }
        }
    }
    if (conv) conv->Release();
    if (scaler) scaler->Release();
    if (frame) frame->Release();
    if (dec) dec->Release();
    if (st) st->Release();
    f->Release();
}

// ---------- Kacheln (Kontrollzentrum im Karten-Design) ----------
struct TileDef {
    int x, y, w, h;   // DIP, relativ zur Zeile
    int kind;         // 0 = breit mit Icon-Kreis, 1 = rund, 2 = Medien
    wchar_t glyph;
    std::wstring title, sub;
    bool active;
    std::function<void()> act;
    int result;       // 0 = offen lassen, 1 = schließen, 2 = neu aufbauen
    std::function<void()> toggle;  // optional: Klick auf den Icon-Kreis schaltet um (WLAN/Bluetooth), Rest öffnet das Menü
};

RECT TileRect(const TileDef& t, RECT rc, UINT dpi) {
    return {rc.left + MulDiv(t.x, dpi, 96), rc.top + MulDiv(t.y, dpi, 96),
            rc.left + MulDiv(t.x + t.w, dpi, 96), rc.top + MulDiv(t.y + t.h, dpi, 96)};
}

void PaintTiles(HDC dc, RECT rc, POINT ms, bool in, const std::vector<TileDef>& tiles) {
    UINT dpi = ScaledDpi(g_popup);
    auto S = [&](int v) { return MulDiv(v, dpi, 96); };
    PopColors c = GetPopColors();
    for (auto& t : tiles) {
        RECT r = TileRect(t, rc, dpi);
        int h = r.bottom - r.top;
        int rad = t.kind == 1 ? h : S(36);  // Durchmesser der Rundung
        CardFill(r, rad);
        bool hot = c.hoverOn && in && PtInRect(&r, ms) && t.kind != 2;
        if (hot) HiFill(r, rad);
        COLORREF fg = hot ? c.onHover : c.fg;
        if (t.kind == 1) {
            COLORREF gc = fg;
            if (t.active) {  // like the Wi-Fi / Bluetooth tiles: white disc, accent-colored icon
                Gdiplus::Graphics g(dc);
                SetupGraphics(g);
                Gdiplus::SolidBrush wb(Gdiplus::Color(255, 255, 255, 255));
                g.FillEllipse(&wb, (float)r.left, (float)r.top, (float)(r.right - r.left), (float)(r.bottom - r.top));
                gc = HighlightColor();
            }
            if (t.glyph == kTouchpadGlyph) DrawTouchpadIcon(dc, r, gc, dpi);
            else Glyph(dc, t.glyph, r, g_iconFont, gc);
            continue;
        }
        if (t.kind == 0) {
            int d = S(32);
            RECT cr{r.left + S(12), (r.top + r.bottom - d) / 2, r.left + S(12) + d, (r.top + r.bottom + d) / 2};
            if (t.active) {
                Gdiplus::Graphics g(dc);
                SetupGraphics(g);
                Gdiplus::SolidBrush wb(Gdiplus::Color(255, 255, 255, 255));
                g.FillEllipse(&wb, (float)cr.left, (float)cr.top, (float)d, (float)d);
                Glyph(dc, t.glyph, cr, g_iconSmall, HighlightColor());
            } else {
                CardFill(cr, d);
                Glyph(dc, t.glyph, cr, g_iconSmall, fg);
            }
            int mid = (r.top + r.bottom) / 2;
            Txt(dc, T(t.title), {cr.right + S(10), r.top + S(6), r.right - S(8), mid + S(2)}, g_fontBold, fg, DT_LEFT);
            Txt(dc, T(t.sub), {cr.right + S(10), mid, r.right - S(8), r.bottom - S(8)}, g_fontSmall, fg, DT_LEFT);
            continue;
        }
        // Medien: Cover + Titel/Interpret oben (wie macOS), drei Knöpfe unten
        bool mHas = false, mPlaying = false;
        std::wstring mTitle, mArtist;
        {
            SrwLock lk(g_mediaLock);
            mHas = g_media.has;
            mPlaying = g_media.playing;
            mTitle = g_media.title;
            mArtist = g_media.artist;
        }
        if (mHas) {
            int asz = S(42);
            RECT ar{r.left + S(12), r.top + S(12), r.left + S(12) + asz, r.top + S(12) + asz};
            {
                Gdiplus::Graphics g(dc);
                SetupGraphics(g);
                g.SetInterpolationMode(Gdiplus::InterpolationModeHighQualityBicubic);
                Gdiplus::GraphicsPath ap;
                AddRoundRect(ap, (float)ar.left, (float)ar.top, (float)asz, (float)asz, (float)S(8));
                if (!g_artPx.empty()) {
                    Gdiplus::Bitmap bmp(kArtPx, kArtPx, kArtPx * 4, PixelFormat32bppPARGB, (BYTE*)g_artPx.data());
                    Gdiplus::TextureBrush tb(&bmp, Gdiplus::WrapModeClamp);
                    tb.TranslateTransform((float)ar.left, (float)ar.top);
                    tb.ScaleTransform((float)asz / kArtPx, (float)asz / kArtPx);
                    g.FillPath(&tb, &ap);
                } else {
                    Gdiplus::SolidBrush pb(GpCol(c.fg, 40));
                    g.FillPath(&pb, &ap);
                }
            }
            if (g_artPx.empty()) Glyph(dc, 0xE8D6, ar, g_iconSmall, c.fg);  // Notensymbol, falls kein Cover
            int tx = ar.right + S(10);
            Txt(dc, mTitle, {tx, r.top + S(12), r.right - S(10), r.top + S(12) + asz / 2}, g_fontBold, c.fg, DT_LEFT);
            Txt(dc, mArtist, {tx, r.top + S(12) + asz / 2, r.right - S(10), r.top + S(12) + asz}, g_fontSmall,
                Blend(c.fg, c.bg, 70), DT_LEFT);
        } else {
            Txt(dc, T(t.title), {r.left + S(14), r.top + S(10), r.right - S(10), r.top + S(32)}, g_fontBold, c.fg, DT_LEFT);
            Txt(dc, T(t.sub), {r.left + S(14), r.top + S(32), r.right - S(10), r.top + S(50)}, g_fontSmall, c.fg, DT_LEFT);
        }
        const wchar_t mg[3] = {0xE892, (wchar_t)(mHas && mPlaying ? 0xE769 : 0xE768), 0xE893};  // Zurück, Play/Pause, Weiter
        int bw = (r.right - r.left - S(12)) / 3;
        for (int k = 0; k < 3; k++) {
            RECT br{r.left + S(6) + k * bw, r.bottom - S(46), r.left + S(6) + (k + 1) * bw, r.bottom - S(8)};
            bool bh = c.hoverOn && in && PtInRect(&br, ms);
            if (bh) HiFill(br, S(24));
            Glyph(dc, mg[k], br, k == 1 ? g_iconFont : g_iconSmall, bh ? c.onHover : c.fg);
        }
    }
}

Row TileRow(int height, std::vector<TileDef> tiles) {
    auto tl = std::make_shared<std::vector<TileDef>>(std::move(tiles));
    Row r;
    r.type = ROW_CUSTOM;
    r.height = height;
    r.noCard = true;
    r.paint = [tl](HDC dc, RECT rc, POINT m, bool in) { PaintTiles(dc, rc, m, in, *tl); };
    r.click = [tl](RECT rc, POINT p, int) -> int {
        UINT dpi = ScaledDpi(g_popup);
        for (auto& t : *tl) {
            RECT tr = TileRect(t, rc, dpi);
            if (!PtInRect(&tr, p)) continue;
            if (t.kind == 2) {
                if (p.y < tr.bottom - MulDiv(46, dpi, 96)) return 0;
                int third = (p.x - tr.left) * 3 / (tr.right - tr.left);
                WORD keys[3] = {VK_MEDIA_PREV_TRACK, VK_MEDIA_PLAY_PAUSE, VK_MEDIA_NEXT_TRACK};
                PressCombo({keys[third < 0 ? 0 : (third > 2 ? 2 : third)]});
                return 0;
            }
            if (t.kind == 1 && t.toggle) {  // round toggle tile (touchpad)
                t.toggle();
                return 2;
            }
            if (t.kind == 0 && t.toggle) {  // Klick auf den Icon-Kreis schaltet um, der Rest öffnet das Menü
                int d = MulDiv(32, dpi, 96);
                RECT cr{tr.left + MulDiv(12, dpi, 96), (tr.top + tr.bottom - d) / 2,
                        tr.left + MulDiv(12, dpi, 96) + d, (tr.top + tr.bottom + d) / 2};
                if (PtInRect(&cr, p)) {
                    t.toggle();
                    return 2;
                }
            }
            if (t.act) t.act();
            return t.result;
        }
        return 0;
    };
    return r;
}

Row Spacer(int h) {
    Row r;
    r.type = ROW_CUSTOM;
    r.height = h;
    r.noCard = true;
    return r;
}

std::wstring CurrentSsid() {
    std::wstring ssid;
    PWLAN_INTERFACE_INFO_LIST list = nullptr;
    if (!EnsureWlan() || WlanEnumInterfaces(g_wlan, nullptr, &list) != ERROR_SUCCESS || !list) return ssid;
    for (DWORD i = 0; i < list->dwNumberOfItems && ssid.empty(); i++) {
        auto& itf = list->InterfaceInfo[i];
        if (itf.isState != wlan_interface_state_connected) continue;
        DWORD sz = 0;
        PWLAN_CONNECTION_ATTRIBUTES conn = nullptr;
        if (WlanQueryInterface(g_wlan, &itf.InterfaceGuid, wlan_intf_opcode_current_connection, nullptr, &sz,
                               (PVOID*)&conn, nullptr) == ERROR_SUCCESS && conn) {
            ssid = SsidStr(conn->wlanAssociationAttributes.dot11Ssid);
            WlanFreeMemory(conn);
        }
    }
    WlanFreeMemory(list);
    return ssid;
}

void BuildControlMenuCards(std::vector<Row>& rows) {
    g_popupW = 330;
    UpdateArt();
    bool wifiOn = WifiIsOn(), btOn = BluetoothIsOn();
    std::wstring ssid = wifiOn ? CurrentSsid() : std::wstring();
    std::wstring wsub = !wifiOn ? L"Aus"
                      : g_st.wifi ? (ssid.empty() ? L"Verbunden" : ssid)
                      : (g_st.online ? L"LAN" : L"Ein");
    rows.push_back(TileRow(130, {
        {10, 0, 150, 60, 0, 0xE701, L"WLAN", wsub, wifiOn,
         [] { g_popupAct = ACT_WIFI; WifiScan(); }, 2, [] { ToggleWifi(); }},
        {10, 70, 150, 60, 0, 0xE702, L"Bluetooth",
         !btOn ? L"Aus" : g_st.btConnected ? std::to_wstring(g_st.btConnected) + T(L" verbunden") : L"Ein",
         btOn, [] { g_popupAct = ACT_BLUETOOTH; }, 2, [] { ToggleBluetooth(); }},
        {170, 0, 150, 130, 2, 0, L"Medien", L"Wiedergabe steuern", false, nullptr, 0},
    }));
    rows.push_back(Spacer(10));
    rows.push_back(TileRow(60, {
        {10, 0, 150, 60, 0, 0xE72E, L"Sperren", L"Win+L", false, [] { LockWorkStation(); }, 1},
        {170, 0, 60, 60, 1, 0xE722, L"", L"", false, [] { PressCombo({VK_LWIN, VK_SHIFT, 'S'}); }, 1},
        {260, 0, 60, 60, 1, 0xE7F4, L"", L"", false, [] { PressCombo({VK_LWIN, 'P'}); }, 1},
    }));
    rows.push_back(Spacer(10));
    rows.push_back(TileRow(60, {
        {10, 0, 60, 60, 1, kTouchpadGlyph, L"", L"", TouchpadIsOn(), nullptr, 2, [] { ToggleTouchpad(); }},
        {100, 0, 60, 60, 1, 0xEBBF, L"", L"", BatterySaverIsOn(), nullptr, 2, [] { ToggleBatterySaver(); }},
        {170, 0, 150, 60, 0, 0xEA8F, L"Mitteilungen", L"Win+N", false, [] { PressCombo({VK_LWIN, 'N'}); }, 1},
    }));
    if (g_st.hasAudio) {
        rows.push_back(Sep());
        rows.push_back(Header(L"Ton"));
        Row sl;
        sl.type = ROW_SLIDER;
        sl.value = g_st.volume;
        sl.glyph = (g_st.muted || g_st.volume < 0.005f) ? 0xE74F
                   : g_st.volume < 0.34f ? 0xE993 : g_st.volume < 0.67f ? 0xE994 : 0xE995;
        sl.right = std::to_wstring((int)(g_st.volume * 100 + 0.5f)) + L" %";
        sl.onChange = [](float v) { SetVolume(v); };
        rows.push_back(sl);
        std::wstring dev;
        int devK = 2;
        for (auto& d : ListAudioDevices())
            if (d.def) { dev = d.name; devK = d.kind; }
        Row o = Item(L"Ausgabegerät", [] { g_popupAct = ACT_OUTPUT; }, DevGlyph(devK), dev);
        o.keepOpen = true;
        rows.push_back(o);
    }
    if (g_st.hasBattery) {
        rows.push_back(Sep());
        COLORREF col = BatteryColor(RGB(48, 209, 88));
        rows.push_back(Bar(g_st.charging ? L"Akku (lädt)" : L"Akku", std::to_wstring(g_st.battery) + L" %",
                           g_st.battery / 100.f, col));
    }
}

void BuildControlMenu(std::vector<Row>& rows) {
    if (PopCards()) {
        BuildControlMenuCards(rows);
        return;
    }
    g_popupW = 300;
    rows.push_back(Header(L"Kontrollzentrum"));
    std::wstring wl = g_st.wifi ? L"Verbunden" : (g_st.online ? L"LAN" : L"Getrennt");
    rows.push_back(Item(L"WLAN", [] { OpenUri(L"ms-availablenetworks:"); }, 0xE701, wl));
    rows.push_back(Item(L"Bluetooth", [] { OpenUri(L"ms-settings:bluetooth"); }, 0xE702));
    rows.push_back(Item(L"Benachrichtigungen", [] { PressCombo({VK_LWIN, 'N'}); }, 0xEA8F, L"Win+N"));
    if (g_st.hasAudio) {
        rows.push_back(Sep());
        rows.push_back(Header(L"Ton"));
        Row sl;
        sl.type = ROW_SLIDER;
        sl.value = g_st.volume;
        sl.glyph = (g_st.muted || g_st.volume < 0.005f) ? 0xE74F
                   : g_st.volume < 0.34f ? 0xE993 : g_st.volume < 0.67f ? 0xE994 : 0xE995;
        sl.right = std::to_wstring((int)(g_st.volume * 100 + 0.5f)) + L" %";
        sl.onChange = [](float v) { SetVolume(v); };
        rows.push_back(sl);
        Row m = Item(L"Stumm", [] { ToggleMute(); UpdateStatus(); }, 0xE74F);
        m.checked = g_st.muted;
        m.keepOpen = true;
        rows.push_back(m);
    }
    if (g_st.hasBattery) {
        rows.push_back(Sep());
        COLORREF col = BatteryColor(RGB(48, 209, 88));
        rows.push_back(Bar(g_st.charging ? L"Akku (lädt)" : L"Akku", std::to_wstring(g_st.battery) + L" %",
                           g_st.battery / 100.f, col));
    }
    rows.push_back(Sep());
    rows.push_back(Item(L"Bildschirm sperren", [] { LockWorkStation(); }, 0xE72E, L"Win+L"));
    rows.push_back(Item(L"Windows-Schnelleinstellungen", [] { PressCombo({VK_LWIN, 'A'}); }, 0xE713, L"Win+A"));
}

// ---------- Bluetooth ----------
// passendes Symbol zur Geräteklasse
wchar_t BtGlyph(ULONG cod) {
    int major = (cod >> 8) & 0x1F, minor = (cod >> 2) & 0x3F;
    if (major == 0x04) return (minor == 0x01 || minor == 0x02 || minor == 0x06) ? 0xE7F6 : 0xE7F5;  // Kopfhörer/Lautsprecher
    if (major == 0x05) return (minor & 0x10) ? 0xE765 : (minor & 0x20) ? 0xE962 : 0xE7FC;          // Tastatur/Maus/Controller
    if (major == 0x02) return 0xE8EA;                                                              // Telefon
    if (major == 0x01) return 0xE7F8;                                                              // Computer
    return 0xE702;
}

void BuildBluetoothMenu(std::vector<Row>& rows) {
    g_popupW = 300;
    rows.push_back(Header(L"Bluetooth"));
    if (!g_st.btRadio) {
        rows.push_back(Info(L"Bluetooth ist aus oder nicht vorhanden", L""));
    } else {
        if (g_btDevices.empty()) rows.push_back(Info(L"Keine gekoppelten Geräte", L""));
        for (const auto& d : g_btDevices) {
            Row r = Item(d.name, [] { OpenUri(L"ms-settings:bluetooth"); }, BtGlyph(d.cod),
                         d.connected ? L"Verbunden" : L"Gekoppelt");
            r.checked = d.connected;
            rows.push_back(r);
        }
    }
    rows.push_back(Sep());
    rows.push_back(Item(L"Gerät hinzufügen…", [] { OpenUri(L"ms-settings-connectabledevices:devicediscovery"); }, 0xE710));
    rows.push_back(Item(L"Bluetooth-Einstellungen…", [] { OpenUri(L"ms-settings:bluetooth"); }, 0xE713));
}

// ---------- App-Menüs ----------
std::vector<WORD> g_pendingKeys;
HWND g_pendingTarget = nullptr;

void PressKeys(const std::vector<WORD>& keys) {
    std::vector<INPUT> in;
    for (WORD k : keys) {
        INPUT i{};
        i.type = INPUT_KEYBOARD;
        i.ki.wVk = k;
        in.push_back(i);
    }
    for (size_t n = keys.size(); n-- > 0;) {
        INPUT i{};
        i.type = INPUT_KEYBOARD;
        i.ki.wVk = keys[n];
        i.ki.dwFlags = KEYEVENTF_KEYUP;
        in.push_back(i);
    }
    SendInput((UINT)in.size(), in.data(), sizeof(INPUT));
}

// App nach vorne holen und kurz danach ein Tastenkürzel senden
void SendKeysTo(HWND w, std::vector<WORD> keys) {
    if (w && IsWindow(w)) SetForegroundWindow(w);
    g_pendingKeys = std::move(keys);
    g_pendingTarget = w;
    SetTimer(g_hwnd, TIMER_KEYS, 90, nullptr);
}

std::wstring CleanMenuText(const std::wstring& s, std::wstring* accel) {
    std::wstring t, a;
    size_t tab = s.find(L'\t');
    std::wstring main = tab == std::wstring::npos ? s : s.substr(0, tab);
    if (tab != std::wstring::npos) a = s.substr(tab + 1);
    for (size_t i = 0; i < main.size(); i++) {
        if (main[i] == L'&') {
            if (i + 1 < main.size() && main[i + 1] == L'&') { t += L'&'; i++; }
            continue;
        }
        t += main[i];
    }
    if (accel) *accel = a;
    return t;
}

// Titel der App-Menüs für das aktive Fenster bestimmen
bool IsTaskbarWindow(HWND w) {
    wchar_t cls[64] = L"";
    GetClassNameW(w, cls, 64);
    return !wcscmp(cls, L"Shell_TrayWnd") || !wcscmp(cls, L"Shell_SecondaryTrayWnd");
}

bool IsExplorerWindow(HWND w) {
    wchar_t cls[64] = L"";
    GetClassNameW(w, cls, 64);
    return !wcscmp(cls, L"CabinetWClass") || !wcscmp(cls, L"Progman") || !wcscmp(cls, L"WorkerW");
}

bool IsDesktopWindow(HWND w) {
    wchar_t cls[64] = L"";
    GetClassNameW(w, cls, 64);
    return !wcscmp(cls, L"Progman") || !wcscmp(cls, L"WorkerW");
}

// ======================================================================
// Native Menüleisten der Apps ausblenden (Menüs wandern in die obere Leiste, wie am Mac)
// ======================================================================
// SetMenu(hwnd, nullptr) löst das Menü vom Fenster, ohne es zu zerstören. Das HMENU merken wir
// uns hier: die obere Leiste liest die Einträge weiter daraus und schickt WM_COMMAND an das
// Fenster – genau wie bei Apps, deren Menüleiste sichtbar bleibt. HMENU-Handles sind
// prozessübergreifend gültig (das nutzt die Leiste schon für TrackPopupMenu/GetMenu).
std::unordered_map<HWND, HMENU> g_hiddenMenus;   // Fenster -> abgelöstes Menü
struct MenuStripInfo { int count; ULONGLONG last; };
std::unordered_map<HWND, MenuStripInfo> g_menuStrip;  // Schutz vor Apps, die ihr Menü ständig neu setzen
std::unordered_set<HWND> g_menuSkip;  // Fenster, die in Ruhe gelassen werden (SetMenu schlug fehl / Dauerkonflikt)

// Menü einer App: das abgelöste Menü, falls vorhanden, sonst das echte Fensternetz
HMENU GetAppMenu(HWND w) {
    auto it = g_hiddenMenus.find(w);
    if (it != g_hiddenMenus.end() && IsMenu(it->second)) return it->second;
    return GetMenu(w);
}

// Ist die exe des Fensters in der Ausnahmeliste? (Namen mit/ohne ".exe", getrennt durch ; oder ,)
bool MenuHideExcluded(HWND w) {
    const std::wstring& list = g_s.hideExclude;
    if (list.empty()) return false;
    std::wstring path = ProcessPathOf(w);
    size_t sl = path.find_last_of(L'\\');
    std::wstring exe = sl == std::wstring::npos ? path : path.substr(sl + 1);
    if (exe.empty()) return false;
    std::wstring noExt = exe;
    if (noExt.size() > 4 && _wcsicmp(noExt.c_str() + noExt.size() - 4, L".exe") == 0)
        noExt.resize(noExt.size() - 4);
    size_t pos = 0;
    while (pos <= list.size()) {
        size_t end = list.find_first_of(L";,", pos);
        if (end == std::wstring::npos) end = list.size();
        std::wstring item = list.substr(pos, end - pos);
        size_t a = item.find_first_not_of(L" \t"), b = item.find_last_not_of(L" \t");
        if (a == std::wstring::npos) item.clear();
        else item = item.substr(a, b - a + 1);
        if (!item.empty() && (_wcsicmp(item.c_str(), exe.c_str()) == 0 ||
                              _wcsicmp(item.c_str(), noExt.c_str()) == 0))
            return true;
        pos = end + 1;
    }
    return false;
}

// Nicht-Client-Bereich neu berechnen lassen (Fenster behält seine Größe, die Client-Fläche ändert sich);
// asynchron, damit die Leiste nie auf eine blockierte App wartet
void RefreshWindowFrame(HWND w) {
    if (!w || !IsWindow(w)) return;
    SetWindowPos(w, nullptr, 0, 0, 0, 0,
                 SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE | SWP_NOOWNERZORDER |
                 SWP_FRAMECHANGED | SWP_ASYNCWINDOWPOS);
    // SetMenu changes the non-client area. DrawMenuBar forces the old bar to disappear
    // immediately instead of waiting for the app's next repaint.
    DrawMenuBar(w);
    RedrawWindow(w, nullptr, nullptr, RDW_INVALIDATE | RDW_FRAME | RDW_ALLCHILDREN);
}

void ShowNativeMenu(HWND w) {
    auto it = g_hiddenMenus.find(w);
    if (it == g_hiddenMenus.end()) return;
    HMENU m = it->second;
    if (!IsWindow(w) || !IsMenu(m)) {
        g_hiddenMenus.erase(it);
        return;
    }
    // If the app installed a replacement menu while ours was detached, keep the app's
    // current menu and forget the old handle. If the app is merely hung, retry later.
    if (GetMenu(w)) {
        g_hiddenMenus.erase(it);
        return;
    }
    if (IsHungAppWindow(w)) return;
    if (SetMenu(w, m)) {
        g_hiddenMenus.erase(it);
        RefreshWindowFrame(w);
    }
}

void ShowAllNativeMenus() {
    std::vector<HWND> v;
    for (auto& kv : g_hiddenMenus) v.push_back(kv.first);
    for (HWND w : v) ShowNativeMenu(w);
    // Remove dead windows, but retain live entries whose app was temporarily hung or
    // rejected the restore. A later sync/unload attempt can still restore those menus.
    for (auto it = g_hiddenMenus.begin(); it != g_hiddenMenus.end();) {
        if (!IsWindow(it->first)) it = g_hiddenMenus.erase(it);
        else ++it;
    }
    g_menuStrip.clear();
    g_menuSkip.clear();
}

// The per-process companion owns native-menu discovery and detachment. The
// Explorer process only maintains HWND/HMENU entries received through
// WM_TMB_NATIVE_MENU; enumerating every desktop window here was redundant.
void SyncNativeMenus(bool /*all*/) {
    PERF();
    if (!g_s.hideNativeMenus || !g_s.appMenus) {
        if (!g_hiddenMenus.empty() || !g_menuSkip.empty() || !g_menuStrip.empty()) ShowAllNativeMenus();
        return;
    }

    // Forget destroyed windows and restore windows which have become exceptions.
    std::vector<HWND> restore;
    for (auto it = g_hiddenMenus.begin(); it != g_hiddenMenus.end();) {
        if (!IsWindow(it->first)) {
            it = g_hiddenMenus.erase(it);
            continue;
        }
        if (MenuHideExcluded(it->first)) restore.push_back(it->first);
        ++it;
    }
    for (HWND w : restore) {
        ShowNativeMenu(w);
        g_menuStrip.erase(w);
        g_menuSkip.erase(w);
    }
    for (auto it = g_menuSkip.begin(); it != g_menuSkip.end();)
        it = IsWindow(*it) ? std::next(it) : g_menuSkip.erase(it);
    for (auto it = g_menuStrip.begin(); it != g_menuStrip.end();)
        it = IsWindow(it->first) ? std::next(it) : g_menuStrip.erase(it);
}

void UpdateAppMenuTitles(HWND w);

// Nach Änderung der Einstellung (aus Commit): Fenster abgleichen und Menütitel der Leiste neu lesen
void ApplyNativeMenus() {
    SyncNativeMenus(true);
    if (g_lastFg) UpdateAppMenuTitles(g_lastFg);
}

// Alle 2 s (aus dem 500-ms-Timer): aktive Menütitel aktuell halten.
// Neue native Menüs werden von den Prozess-Hooks per WM_TMB_NATIVE_MENU gemeldet.
void TickNativeMenus() {
    static int s_n = 0;
    // Если пользователь выключил перенос меню, повторяем восстановление, если приложение
    // временно зависло в момент первого SetMenu(). Таймер уже работает раз в 500 мс.
    if (!g_s.hideNativeMenus || !g_s.appMenus) {
        if (!g_hiddenMenus.empty() && (++s_n % 4) == 0) ShowAllNativeMenus();
        return;
    }
    if (++s_n % 4) return;
    if (s_n % 20 == 0) SyncNativeMenus(false);  // cleanup/exception check every 10 s
    if (g_lastFg && g_hiddenMenus.count(g_lastFg)) {
        std::vector<std::wstring> before = g_appMenuTitles;
        UpdateAppMenuTitles(g_lastFg);
        if (before != g_appMenuTitles) RequestRender();
    }
}

void UpdateAppMenuTitles(HWND w) {
    g_appMenuTitles.clear();
    g_appMenuNative = false;
    g_appMenuExplorer = false;
    g_appMenuHwnd = w;
    if (!w || !IsWindow(w)) return;
    if (IsExplorerWindow(w)) {
        // Desktop und Explorer: Menüs wie beim Finder
        g_appMenuExplorer = true;
        g_appMenuTitles = {L"Datei", L"Bearbeiten", L"Ansicht", L"Gehe zu", L"Fenster", L"Hilfe"};
        return;
    }
    if (IsShellWindow(w)) return;
    HMENU m = GetAppMenu(w);  // abgelöstes Menü, falls die native Leiste ausgeblendet wurde
    int n = m && IsMenu(m) ? GetMenuItemCount(m) : 0;
    if (n > 0) {
        for (int i = 0; i < n && i < 12; i++) {
            wchar_t buf[128] = L"";
            GetMenuStringW(m, i, buf, 128, MF_BYPOSITION);
            std::wstring t = CleanMenuText(buf, nullptr);
            if (!t.empty()) g_appMenuTitles.push_back(t);
        }
        if (!g_appMenuTitles.empty()) {
            g_appMenuNative = true;
            g_appMenuNativeCount = (int)g_appMenuTitles.size();
            g_appMenuTitles.push_back(L"Gehe zu");  // immer vorhanden
            return;
        }
    }
    g_appMenuTitles = {L"Datei", L"Bearbeiten", L"Ansicht", L"Gehe zu", L"Fenster", L"Hilfe"};
}

void AddNativeMenuItemsImpl(std::vector<Row>& rows, HWND w, HMENU sub, int depth,
                            std::unordered_set<HMENU>& visited) {
    // Guard against malformed menu graphs and exceptionally large extension menus.
    if (!sub || !IsMenu(sub) || depth > 8 || rows.size() >= 512) return;
    if (!visited.insert(sub).second) return;

    int n = GetMenuItemCount(sub);
    for (int i = 0; i < n && rows.size() < 512; i++) {
        MENUITEMINFOW mii{sizeof(mii)};
        mii.fMask = MIIM_FTYPE | MIIM_STATE | MIIM_ID | MIIM_SUBMENU;
        if (!GetMenuItemInfoW(sub, i, TRUE, &mii)) continue;
        if (mii.fType & MFT_SEPARATOR) {
            if (!rows.empty() && rows.back().type != ROW_SEP) rows.push_back(Sep());
            continue;
        }
        wchar_t buf[256] = L"";
        GetMenuStringW(sub, i, buf, 256, MF_BYPOSITION);
        std::wstring accel;
        std::wstring text = CleanMenuText(buf, &accel);
        if (text.empty()) continue;
        if (mii.hSubMenu) {
            if (!rows.empty() && rows.back().type != ROW_SEP) rows.push_back(Sep());
            rows.push_back(Header(text));
            AddNativeMenuItemsImpl(rows, w, mii.hSubMenu, depth + 1, visited);
            if (!rows.empty() && rows.back().type != ROW_SEP) rows.push_back(Sep());
            continue;
        }
        UINT id = mii.wID;
        Row r = Item(text, [w, id] {
            if (IsWindow(w)) {
                SetForegroundWindow(w);
                PostMessageW(w, WM_COMMAND, MAKEWPARAM(id, 0), 0);
            }
        }, 0, accel);
        r.enabled = !(mii.fState & (MFS_DISABLED | MFS_GRAYED));
        r.checked = (mii.fState & MFS_CHECKED) != 0;
        rows.push_back(r);
    }
    visited.erase(sub);
}

void AddNativeMenuItems(std::vector<Row>& rows, HWND w, HMENU sub, int depth) {
    std::unordered_set<HMENU> visited;
    AddNativeMenuItemsImpl(rows, w, sub, depth, visited);
}


// Fenster einer App (gleicher Prozess bzw. alle Explorer-Fenster) für das Fenster-Menü
struct WinEntry { HWND hwnd; std::wstring title; };
struct WinEnumCtx { DWORD pid; bool explorer; std::vector<WinEntry>* out; };

BOOL CALLBACK EnumAppWinProc(HWND h, LPARAM lp) {
    auto ctx = (WinEnumCtx*)lp;
    if (!IsWindowVisible(h) || GetWindow(h, GW_OWNER)) return TRUE;
    if (GetWindowLongPtrW(h, GWL_EXSTYLE) & WS_EX_TOOLWINDOW) return TRUE;
    wchar_t title[256] = L"";
    GetWindowTextW(h, title, 256);
    if (!title[0]) return TRUE;
    if (ctx->explorer) {
        wchar_t cls[64] = L"";
        GetClassNameW(h, cls, 64);
        if (wcscmp(cls, L"CabinetWClass")) return TRUE;
    } else {
        DWORD pid = 0;
        GetWindowThreadProcessId(h, &pid);
        if (pid != ctx->pid) return TRUE;
    }
    ctx->out->push_back({h, title});
    return TRUE;
}

std::vector<WinEntry> ListAppWindows(HWND w, bool explorer) {
    std::vector<WinEntry> v;
    WinEnumCtx ctx{0, explorer, &v};
    GetWindowThreadProcessId(w, &ctx.pid);
    EnumWindows(EnumAppWinProc, (LPARAM)&ctx);
    if (v.size() > 12) v.resize(12);
    return v;
}

void BringToFront(HWND h) {
    if (!IsWindow(h)) return;
    if (IsIconic(h)) ShowWindow(h, SW_RESTORE);
    SetForegroundWindow(h);
}

void OpenShellFolder(const wchar_t* target) {
    ShellExecuteW(nullptr, L"open", L"explorer.exe", target, nullptr, SW_SHOWNORMAL);
}

// "Gehe zu": Navigation und schnelle Ordner – für alle Apps
void BuildGoMenu(std::vector<Row>& rows, HWND w) {
    bool desk = IsDesktopWindow(w);
    bool exp = !desk && IsExplorerWindow(w);
    auto key = [w](const wchar_t* t, std::vector<WORD> k, const wchar_t* acc) {
        return Item(t, [w, k] { SendKeysTo(w, k); }, 0, acc);
    };
    if (!desk) {
        rows.push_back(key(L"Zurück", {VK_MENU, VK_LEFT}, L"Alt+\u2190"));
        rows.push_back(key(L"Vorwärts", {VK_MENU, VK_RIGHT}, L"Alt+\u2192"));
        if (exp) rows.push_back(key(L"Übergeordneter Ordner", {VK_MENU, VK_UP}, L"Alt+\u2191"));
        rows.push_back(Sep());
    }
    struct Place { const wchar_t* name; const wchar_t* target; wchar_t glyph; };
    static const Place places[] = {
        {L"Startseite", L"shell:::{679f85cb-0220-4080-b29b-5540cc05aab6}", 0xE80F},
        {L"Desktop", L"shell:Desktop", 0xE7F4},
        {L"Dokumente", L"shell:Personal", 0xE8A5},
        {L"Downloads", L"shell:Downloads", 0xE896},
        {L"Bilder", L"shell:My Pictures", 0xEB9F},
        {L"Musik", L"shell:My Music", 0xE8D6},
        {L"Videos", L"shell:My Video", 0xE714},
        {L"Dieser PC", L"shell:MyComputerFolder", 0xE7F8},
        {L"Netzwerk", L"shell:NetworkPlacesFolder", 0xE968},
        {L"Papierkorb", L"shell:RecycleBinFolder", 0xE74D},
    };
    for (auto& pl : places) {
        const wchar_t* t = pl.target;
        rows.push_back(Item(pl.name, [t] { OpenShellFolder(t); }, pl.glyph));
    }
    rows.push_back(Sep());
    if (exp) rows.push_back(key(L"Gehe zu Ordner…", {VK_CONTROL, 'L'}, L"Strg+L"));
    else rows.push_back(Item(L"Gehe zu Ordner…", [] { PressCombo({VK_LWIN, 'R'}); }, 0, L"Win+R"));
}

// Menüs für Desktop und Explorer-Fenster (wie beim Finder)
void BuildExplorerMenu(std::vector<Row>& rows, HWND w, int idx) {
    bool desk = IsDesktopWindow(w);
    auto key = [w](const wchar_t* t, std::vector<WORD> k, const wchar_t* acc, wchar_t g = 0) {
        return Item(t, [w, k] { SendKeysTo(w, k); }, g, acc);
    };
    switch (idx) {
    case 0: {  // Datei
        rows.push_back(Item(L"Neues Fenster", [] { OpenShellFolder(L"shell:MyComputerFolder"); }, 0xE8A7, L"Win+E"));
        rows.push_back(key(L"Neuer Ordner", {VK_CONTROL, VK_SHIFT, 'N'}, L"Strg+Umschalt+N", 0xE8F4));
        rows.push_back(Sep());
        rows.push_back(key(L"Öffnen", {VK_RETURN}, L"Eingabe"));
        rows.push_back(key(L"Eigenschaften", {VK_MENU, VK_RETURN}, L"Alt+Eingabe"));
        rows.push_back(Sep());
        Row c = key(L"Fenster schließen", {VK_CONTROL, 'W'}, L"Strg+W");
        c.enabled = !desk;
        rows.push_back(c);
        rows.push_back(Item(L"Papierkorb leeren…", [] { SHEmptyRecycleBinW(nullptr, nullptr, 0); }, 0xE74D));
        break;
    }
    case 1:  // Bearbeiten
        rows.push_back(key(L"Rückgängig", {VK_CONTROL, 'Z'}, L"Strg+Z"));
        rows.push_back(key(L"Wiederholen", {VK_CONTROL, 'Y'}, L"Strg+Y"));
        rows.push_back(Sep());
        rows.push_back(key(L"Ausschneiden", {VK_CONTROL, 'X'}, L"Strg+X"));
        rows.push_back(key(L"Kopieren", {VK_CONTROL, 'C'}, L"Strg+C"));
        rows.push_back(key(L"Einfügen", {VK_CONTROL, 'V'}, L"Strg+V"));
        rows.push_back(key(L"Alles auswählen", {VK_CONTROL, 'A'}, L"Strg+A"));
        rows.push_back(Sep());
        rows.push_back(key(L"Umbenennen", {VK_F2}, L"F2"));
        rows.push_back(key(L"Löschen", {VK_DELETE}, L"Entf"));
        rows.push_back(Sep());
        if (desk) rows.push_back(Item(L"Suchen…", [] { PressCombo({VK_LWIN, 'S'}); }, 0, L"Win+S"));
        else rows.push_back(key(L"Suchen…", {VK_CONTROL, 'F'}, L"Strg+F"));
        break;
    case 2:  // Ansicht
        rows.push_back(key(L"Große Symbole", {VK_CONTROL, VK_SHIFT, '2'}, L"Strg+Umschalt+2"));
        rows.push_back(key(L"Mittelgroße Symbole", {VK_CONTROL, VK_SHIFT, '3'}, L"Strg+Umschalt+3"));
        rows.push_back(key(L"Kleine Symbole", {VK_CONTROL, VK_SHIFT, '4'}, L"Strg+Umschalt+4"));
        if (!desk) {
            rows.push_back(key(L"Liste", {VK_CONTROL, VK_SHIFT, '5'}, L"Strg+Umschalt+5"));
            rows.push_back(key(L"Details", {VK_CONTROL, VK_SHIFT, '6'}, L"Strg+Umschalt+6"));
            rows.push_back(Sep());
            rows.push_back(key(L"Vorschaufenster", {VK_MENU, 'P'}, L"Alt+P"));
            rows.push_back(key(L"Detailbereich", {VK_MENU, VK_SHIFT, 'P'}, L"Alt+Umschalt+P"));
        }
        rows.push_back(Sep());
        rows.push_back(key(L"Aktualisieren", {VK_F5}, L"F5"));
        break;
    case 3:  // Gehe zu
        BuildGoMenu(rows, w);
        break;
    case 4: {  // Fenster
        if (!desk) {
            rows.push_back(Item(L"Minimieren", [w] { ShowWindow(w, SW_MINIMIZE); }, 0));
            bool zoomed = IsZoomed(w) != FALSE;
            rows.push_back(Item(zoomed ? L"Wiederherstellen" : L"Maximieren", [w, zoomed] {
                ShowWindow(w, zoomed ? SW_RESTORE : SW_MAXIMIZE);
                SetForegroundWindow(w);
            }, 0));
            rows.push_back(Sep());
        }
        auto wins = ListAppWindows(w, true);
        if (!wins.empty()) {
            rows.push_back(Header(L"Explorer-Fenster"));
            for (auto& e : wins) {
                HWND hw = e.hwnd;
                Row r = Item(e.title, [hw] { BringToFront(hw); }, 0xE8A7);
                r.checked = hw == w;
                rows.push_back(r);
            }
            rows.push_back(Sep());
        }
        rows.push_back(Item(L"Desktop anzeigen", [] { PressCombo({VK_LWIN, 'D'}); }, 0, L"Win+D"));
        rows.push_back(Item(L"Alle Fenster anzeigen", [] { PressCombo({VK_LWIN, VK_TAB}); }, 0, L"Win+Tab"));
        break;
    }
    default:  // Hilfe
        rows.push_back(Item(L"Windows-Hilfe", [] { OpenUri(L"https://support.microsoft.com/windows"); }, 0xE897));
        rows.push_back(Item(L"Tastenkombinationen", [] {
            OpenUri(L"https://www.bing.com/search?q=Windows+11+Tastenkombinationen+Explorer");
        }, 0xE765));
        rows.push_back(Sep());
        rows.push_back(Item(L"Über Windows", [] { Run(L"winver.exe"); }));
        break;
    }
}

void BuildAppMenuIdx(std::vector<Row>& rows) {
    g_popupW = 280;
    HWND w = g_appMenuHwnd;
    int idx = g_menuIdx;
    if (!w || !IsWindow(w)) return;
    if (g_appMenuExplorer) {
        BuildExplorerMenu(rows, w, idx);
        return;
    }
    if (g_appMenuNative && idx >= g_appMenuNativeCount) {
        BuildGoMenu(rows, w);
        return;
    }
    if (g_appMenuNative) {
        HMENU m = GetAppMenu(w);
        HMENU sub = m ? GetSubMenu(m, idx) : nullptr;
        if (sub) {
            // App ihr Menü aktualisieren lassen (aktiv/grau, Häkchen)
            DWORD_PTR res = 0;
            if (g_hiddenMenus.count(w))  // Menüleiste ist abgelöst: Apps aktualisieren ihr Menü oft schon bei WM_INITMENU
                SendMessageTimeoutW(w, WM_INITMENU, (WPARAM)m, 0, SMTO_ABORTIFHUNG, 200, &res);
            SendMessageTimeoutW(w, WM_INITMENUPOPUP, (WPARAM)sub, idx, SMTO_ABORTIFHUNG, 200, &res);
            AddNativeMenuItems(rows, w, sub, 0);
            while (!rows.empty() && rows.back().type == ROW_SEP) rows.pop_back();
            if (rows.empty()) rows.push_back(Info(L"(leer)", L""));
            return;
        }
    }
    auto key = [w](const wchar_t* t, std::vector<WORD> k, const wchar_t* acc) {
        return Item(t, [w, k] { SendKeysTo(w, k); }, 0, acc);
    };
    switch (idx) {
    case 0:  // Datei
        rows.push_back(key(L"Neu", {VK_CONTROL, 'N'}, L"Strg+N"));
        rows.push_back(key(L"Öffnen…", {VK_CONTROL, 'O'}, L"Strg+O"));
        rows.push_back(key(L"Schließen", {VK_CONTROL, 'W'}, L"Strg+W"));
        rows.push_back(Sep());
        rows.push_back(key(L"Speichern", {VK_CONTROL, 'S'}, L"Strg+S"));
        rows.push_back(key(L"Speichern unter…", {VK_CONTROL, VK_SHIFT, 'S'}, L"Strg+Umschalt+S"));
        rows.push_back(Sep());
        rows.push_back(key(L"Drucken…", {VK_CONTROL, 'P'}, L"Strg+P"));
        rows.push_back(Sep());
        rows.push_back(Item(L"Beenden", [w] { PostMessageW(w, WM_SYSCOMMAND, SC_CLOSE, 0); }, 0, L"Alt+F4"));
        break;
    case 1:  // Bearbeiten
        rows.push_back(key(L"Rückgängig", {VK_CONTROL, 'Z'}, L"Strg+Z"));
        rows.push_back(key(L"Wiederholen", {VK_CONTROL, 'Y'}, L"Strg+Y"));
        rows.push_back(Sep());
        rows.push_back(key(L"Ausschneiden", {VK_CONTROL, 'X'}, L"Strg+X"));
        rows.push_back(key(L"Kopieren", {VK_CONTROL, 'C'}, L"Strg+C"));
        rows.push_back(key(L"Einfügen", {VK_CONTROL, 'V'}, L"Strg+V"));
        rows.push_back(key(L"Alles auswählen", {VK_CONTROL, 'A'}, L"Strg+A"));
        rows.push_back(Sep());
        rows.push_back(key(L"Suchen…", {VK_CONTROL, 'F'}, L"Strg+F"));
        rows.push_back(key(L"Ersetzen…", {VK_CONTROL, 'H'}, L"Strg+H"));
        break;
    case 2:  // Ansicht
        rows.push_back(key(L"Vergrößern", {VK_CONTROL, VK_OEM_PLUS}, L"Strg++"));
        rows.push_back(key(L"Verkleinern", {VK_CONTROL, VK_OEM_MINUS}, L"Strg+-"));
        rows.push_back(key(L"Originalgröße", {VK_CONTROL, '0'}, L"Strg+0"));
        rows.push_back(Sep());
        rows.push_back(key(L"Vollbild", {VK_F11}, L"F11"));
        rows.push_back(key(L"Aktualisieren", {VK_F5}, L"F5"));
        break;
    case 3:  // Gehe zu
        BuildGoMenu(rows, w);
        break;
    case 4: {  // Fenster
        rows.push_back(Item(L"Minimieren", [w] { ShowWindow(w, SW_MINIMIZE); }, 0));
        bool zoomed = IsZoomed(w) != FALSE;
        rows.push_back(Item(zoomed ? L"Wiederherstellen" : L"Maximieren", [w, zoomed] {
            ShowWindow(w, zoomed ? SW_RESTORE : SW_MAXIMIZE);
            SetForegroundWindow(w);
        }, 0));
        rows.push_back(Sep());
        rows.push_back(key(L"Vollbild", {VK_F11}, L"F11"));
        rows.push_back(Sep());
        rows.push_back(key(L"Links andocken", {VK_LWIN, VK_LEFT}, L"Win+←"));
        rows.push_back(key(L"Rechts andocken", {VK_LWIN, VK_RIGHT}, L"Win+→"));
        rows.push_back(Sep());
        bool top = (GetWindowLongPtrW(w, GWL_EXSTYLE) & WS_EX_TOPMOST) != 0;
        Row t = Item(L"Immer im Vordergrund", [w, top] {
            SetWindowPos(w, top ? HWND_NOTOPMOST : HWND_TOPMOST, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
        });
        t.checked = top;
        t.keepOpen = true;
        rows.push_back(t);
        auto wins = ListAppWindows(w, false);
        if (wins.size() > 1) {
            rows.push_back(Sep());
            for (auto& e : wins) {
                HWND hw = e.hwnd;
                Row r = Item(e.title, [hw] { BringToFront(hw); });
                r.checked = hw == w;
                rows.push_back(r);
            }
        }
        rows.push_back(Sep());
        rows.push_back(Item(L"Alle Fenster anzeigen", [] { PressCombo({VK_LWIN, VK_TAB}); }, 0, L"Win+Tab"));
        break;
    }
    default: {  // Hilfe
        std::wstring app = g_appName.empty() ? std::wstring(L"App") : g_appName;
        rows.push_back(key((g_de ? app + L"-Hilfe" : app + L" Help").c_str(), {VK_F1}, L"F1"));
        std::wstring q = L"https://www.bing.com/search?q=";
        for (wchar_t ch : app + T(L" Hilfe")) q += ch == L' ' ? L'+' : ch;
        rows.push_back(Item(L"Online-Hilfe suchen", [q] { OpenUri(q.c_str()); }, 0xE721));
        std::wstring q2 = L"https://www.bing.com/search?q=";
        for (wchar_t ch : app + T(L" Tastenkombinationen")) q2 += ch == L' ' ? L'+' : ch;
        rows.push_back(Item(L"Tastenkombinationen", [q2] { OpenUri(q2.c_str()); }, 0xE765));
        rows.push_back(Sep());
        rows.push_back(Item(L"Über Windows", [] { Run(L"winver.exe"); }));
        break;
    }
    }
}

void BuildMenu(Action a, std::vector<Row>& rows) {
    switch (a) {
    case ACT_LOGO:    BuildLogoMenu(rows); break;
    case ACT_APP:     BuildAppMenu(rows); break;
    case ACT_CLOCK:   BuildClockMenu(rows); break;
    case ACT_BATTERY: BuildBatteryMenu(rows); break;
    case ACT_VOLUME:  BuildVolumeMenu(rows); break;
    case ACT_OUTPUT:  BuildOutputMenu(rows); break;
    case ACT_WIFI:    BuildWifiMenu(rows); break;
    case ACT_TRAY:    BuildTrayMenu(rows); break;
    case ACT_KBD:     BuildKbdMenu(rows); break;
    case ACT_SYSTEM:  BuildSystemMenu(rows); break;
    case ACT_CONTROL: BuildControlMenu(rows); break;
    case ACT_BLUETOOTH: BuildBluetoothMenu(rows); break;
    case ACT_APPMENU: BuildAppMenuIdx(rows); break;
    default: break;
    }
}

// ---------- Popup-Fenster ----------
// Zeichnet den Menüinhalt (ohne Hintergrund) auf eine Fläche in "clear"
void DrawPopupContent(HWND w, HDC mem, RECT rc, COLORREF clear) {
    UINT dpi = ScaledDpi(w);
    auto S = [&](int v) { return MulDiv(v, dpi, 96); };
    PopColors c = GetPopColors();

    HBRUSH bg = CreateSolidBrush(clear);
    FillRect(mem, &rc, bg);
    DeleteObject(bg);
    SetBkMode(mem, TRANSPARENT);

    bool cards = PopCards();
    if (cards) {
        // jede Gruppe (zwischen Trennern) wird eine abgerundete Karte
        size_t i = 0;
        while (i < g_rows.size() && i < g_rowRects.size()) {
            if (g_rows[i].type == ROW_SEP) { i++; continue; }
            size_t j = i;
            bool skip = false;
            while (j < g_rows.size() && j < g_rowRects.size() && g_rows[j].type != ROW_SEP) {
                if (g_rows[j].noCard) skip = true;
                j++;
            }
            if (!skip) {
                RECT cr{S(8), g_rowRects[i].top - S(5), rc.right - S(8), g_rowRects[j - 1].bottom + S(5)};
                CardFill(cr, S(28));
            }
            i = j;
        }
    }
    int inset = cards ? S(22) : S(14), hin = cards ? S(12) : (c.solid ? S(5) : S(6));

    int hovered = g_mouseIn ? RowAt(g_mouse) : -1;
    for (size_t i = 0; i < g_rows.size() && i < g_rowRects.size(); i++) {
        Row r = g_rows[i];
        r.text = T(r.text);    // Übersetzung beim Zeichnen
        r.right = T(r.right);
        RECT rr = g_rowRects[i];
        int x0 = rr.left + inset, x1 = rr.right - inset;
        bool hot = (int)i == hovered && RowClickable(r);
        RECT hl{rr.left + hin, rr.top + S(1), rr.right - hin, rr.bottom - S(1)};

        switch (r.type) {
        case ROW_HEADER:
            // macOS: Abschnittsüberschriften in gedämpftem Grau
            Txt(mem, r.text, {x0, rr.top, x1, rr.bottom}, g_fontBold,
                c.solid ? Blend(c.fg, c.bg, 55) : c.dim, DT_LEFT);
            break;
        case ROW_SEP:
            if (c.solid) {  // flaches macOS-Menü: dünne Trennlinie
                int mid = (rr.top + rr.bottom) / 2;
                RECT ln{rr.left + S(12), mid, rr.right - S(12), mid + (S(1) < 1 ? 1 : S(1))};
                HBRUSH lb = CreateSolidBrush(c.sep);
                FillRect(mem, &ln, lb);
                DeleteObject(lb);
            }
            // sonst keine Linie – nur Abstand zwischen den Gruppen
            break;
        case ROW_ITEM: {
            hot = hot && c.hoverOn;
            if (hot) { if (c.solid) FillRoundAA(mem, hl, (float)S(5), c.hover); else HiFill(hl, S(6)); }
            COLORREF tc = hot ? c.onHover : (r.enabled ? c.fg : c.faint);
            COLORREF dc = hot ? c.onHover : c.dim;
            RECT gr{x0, rr.top, x0 + S(20), rr.bottom};
            if (r.checked) Glyph(mem, 0xE73E, gr, g_iconSmall, tc);
            else if (r.glyph) Glyph(mem, r.glyph, gr, g_iconSmall, r.enabled ? (hot ? tc : c.dim) : c.faint);
            int rightEdge = x1;
            if (!r.right.empty()) {
                SelectObject(mem, g_font);
                SIZE sz{};
                GetTextExtentPoint32W(mem, r.right.c_str(), (int)r.right.size(), &sz);
                Txt(mem, r.right, {x1 - sz.cx, rr.top, x1, rr.bottom}, g_font, dc, DT_RIGHT);
                rightEdge = x1 - sz.cx - S(10);
            }
            if (r.rightGlyph) {
                Glyph(mem, r.rightGlyph, {rightEdge - S(18), rr.top, rightEdge, rr.bottom}, g_iconSmall, dc);
                rightEdge -= S(24);
            }
            Txt(mem, r.text, {x0 + S(28), rr.top, rightEdge, rr.bottom}, g_font, tc, DT_LEFT);
            break;
        }
        case ROW_INFO:
            Txt(mem, r.text, {x0, rr.top, x1, rr.bottom}, g_font, c.dim, DT_LEFT);
            if (!r.right.empty())
                Txt(mem, r.right, {x0, rr.top, x1, rr.bottom}, g_font, c.fg, DT_RIGHT);
            break;
        case ROW_BIG:
            Txt(mem, r.text, {x0, rr.top, x1, rr.bottom}, g_fontBig, c.fg, DT_LEFT);
            if (!r.right.empty())
                Txt(mem, r.right, {x0, rr.top, x1, rr.bottom}, g_font, c.dim, DT_RIGHT);
            break;
        case ROW_BAR: {
            hot = hot && c.hoverOn;
            if (hot) { if (c.solid) FillRoundAA(mem, hl, (float)S(5), c.hover); else HiFill(hl, S(6)); }
            RECT bar;
            if (!r.text.empty()) {
                RECT tl{x0, rr.top + S(3), x1, rr.top + S(22)};
                Txt(mem, r.text, tl, g_font, hot ? c.onHover : c.fg, DT_LEFT);
                Txt(mem, r.right, tl, g_font, hot ? c.onHover : c.dim, DT_RIGHT);
                bar = {x0, rr.bottom - S(12), x1, rr.bottom - S(6)};
            } else {
                int mid = (rr.top + rr.bottom) / 2;
                bar = {x0, mid - S(3), x1, mid + S(3)};
            }
            FillRound(mem, bar, S(6), c.sep);
            RECT fill = bar;
            fill.right = bar.left + (int)((bar.right - bar.left) * r.value);
            if (fill.right - fill.left > S(4))
                FillRound(mem, fill, S(6), r.color != CLR_INVALID ? r.color : c.accent);
            break;
        }
        case ROW_SLIDER: {
            Glyph(mem, r.glyph, {x0, rr.top, x0 + S(22), rr.bottom}, g_iconFont, c.fg);
            int l, rt;
            SliderTrack(rr, dpi, l, rt);
            int mid = (rr.top + rr.bottom) / 2;
            RECT track{l, mid - S(2), rt, mid + S(2)};
            FillRound(mem, track, S(4), c.sep);
            int kx = l + (int)((rt - l) * r.value);
            RECT fill{l, mid - S(2), kx, mid + S(2)};
            if (kx - l > S(2)) FillRound(mem, fill, S(4), c.accent);
            RECT knob{kx - S(8), mid - S(8), kx + S(8), mid + S(8)};
            FillEllipse(mem, knob, RGB(255, 255, 255), c.sep);
            Txt(mem, r.right, {rt + S(10), rr.top, x1, rr.bottom}, g_font, c.fg, DT_RIGHT);
            break;
        }
        case ROW_CUSTOM:
            if (r.paint) r.paint(mem, rr, g_mouse, g_mouseIn);
            break;
        }
    }

    // dezenter Rahmen
    HPEN pen = CreatePen(PS_SOLID, 1, c.sep);
    HGDIOBJ op = SelectObject(mem, pen), ob = SelectObject(mem, GetStockObject(NULL_BRUSH));
    RoundRect(mem, 0, 0, rc.right, rc.bottom, S(PopRadDip() * 2), S(PopRadDip() * 2));
    SelectObject(mem, op);
    SelectObject(mem, ob);
    DeleteObject(pen);
}

void ApplyPopupAccent(HWND h) {
    static auto pSWCA = (SetWindowCompositionAttribute_t)GetProcAddress(
        GetModuleHandleW(L"user32.dll"), "SetWindowCompositionAttribute");
    if (!pSWCA || !h) return;
    PopColors c = GetPopColors();
    ACCENTPOLICY ap{};
    if (g_s.menuEffect == FX_BLUR) {
        ap.AccentState = 3;
    } else if (g_s.menuEffect == FX_ACRYLIC) {
        ap.AccentState = 4;
        DWORD a = (DWORD)(g_s.menuOpacity * 255 / 100);
        ap.GradientColor = (a << 24) | (GetBValue(c.bg) << 16) | (GetGValue(c.bg) << 8) | GetRValue(c.bg);
    }
    WINCOMPATTRDATA d{19, &ap, sizeof(ap)};
    pSWCA(h, &d);
}

int g_rgnW = 0, g_rgnH = 0;

static int g_popAlpha = 255;
static int g_popFinalY = 0;
static ULONGLONG g_popAnimStart = 0;
static bool g_popAnimating = false;
#define POP_ANIM_MS 160

// Кэшируем последний слой меню: UpdateLayeredWindow требует ненулевой hdcSrc при ULW_ALPHA.
static HDC g_popupSurfaceDC = nullptr;
static HBITMAP g_popupSurfaceBitmap = nullptr;
static HGDIOBJ g_popupSurfaceOldBitmap = nullptr;

static void ReleasePopupSurface() {
    if (g_popupSurfaceDC && g_popupSurfaceOldBitmap)
        SelectObject(g_popupSurfaceDC, g_popupSurfaceOldBitmap);
    if (g_popupSurfaceDC) DeleteDC(g_popupSurfaceDC);
    if (g_popupSurfaceBitmap) DeleteObject(g_popupSurfaceBitmap);
    g_popupSurfaceDC = nullptr;
    g_popupSurfaceBitmap = nullptr;
    g_popupSurfaceOldBitmap = nullptr;
}

// Menü mit echter Transparenz rendern (wie die Leiste: schwarz/weiß → Alpha)
void RenderPopup() {
    HWND h = g_popup;
    if (!h) return;
    RECT wr;
    GetWindowRect(h, &wr);
    int w = wr.right - wr.left, ht = wr.bottom - wr.top;
    if (w <= 0 || ht <= 0) return;
    UINT dpi = ScaledDpi(h);
    EnsureFonts(dpi);
    int rad = MulDiv(PopRadDip(), dpi, 96);

    if (w != g_rgnW || ht != g_rgnH) {
        SetWindowRgn(h, CreateRoundRectRgn(0, 0, w + 1, ht + 1, rad * 2, rad * 2), FALSE);
        g_rgnW = w;
        g_rgnH = ht;
    }

    BITMAPINFO bi{};
    bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bi.bmiHeader.biWidth = w;
    bi.bmiHeader.biHeight = -ht;
    bi.bmiHeader.biPlanes = 1;
    bi.bmiHeader.biBitCount = 32;
    bi.bmiHeader.biCompression = BI_RGB;

    HDC screen = GetDC(nullptr);
    void* pk = nullptr;
    void* pw = nullptr;
    HBITMAP bk = CreateDIBSection(screen, &bi, DIB_RGB_COLORS, &pk, nullptr, 0);
    HBITMAP bw = CreateDIBSection(screen, &bi, DIB_RGB_COLORS, &pw, nullptr, 0);
    if (!bk || !bw) {
        if (bk) DeleteObject(bk);
        if (bw) DeleteObject(bw);
        ReleaseDC(nullptr, screen);
        return;
    }
    HDC dk = CreateCompatibleDC(screen);
    HDC dw = CreateCompatibleDC(screen);
    HGDIOBJ ok_ = SelectObject(dk, bk);
    HGDIOBJ ow_ = SelectObject(dw, bw);

    RECT rc{0, 0, w, ht};
    g_hiRects.clear();
    g_cardRects.clear();
    DrawPopupContent(h, dk, rc, RGB(0, 0, 0));
    DrawPopupContent(h, dw, rc, RGB(255, 255, 255));
    GdiFlush();
    std::vector<BYTE> hiMask = BuildHiMask(w, ht);
    std::vector<BYTE> cardMask = BuildMask(g_cardRects, w, ht);
    COLORREF hiCol = HighlightColor();
    int hiA = g_s.highlightOpacity * 255 / 100;

    PopColors c = GetPopColors();
    // im Dunkeln wirken helle Flächen stärker → dort schwächer dosieren
    int cardA = g_s.cardOpacity * (c.dark ? 64 : 255) / 100;
    int bgA = g_s.menuEffect == FX_ACRYLIC ? 1 : g_s.menuOpacity * 255 / 100;
    if (bgA < 1) bgA = 1;  // nie 0, sonst klickt man durchs Menü
    int bR = GetRValue(c.bg) * bgA / 255;
    int bG = GetGValue(c.bg) * bgA / 255;
    int bB = GetBValue(c.bg) * bgA / 255;

    DWORD* K = (DWORD*)pk;
    DWORD* W = (DWORD*)pw;
    for (int y = 0; y < ht; y++) {
        for (int x = 0; x < w; x++) {
            int i = y * w + x;
            DWORD k = K[i], v = W[i];
            int kr = (k >> 16) & 255, kg = (k >> 8) & 255, kb = k & 255;
            int wr_ = (v >> 16) & 255, wg = (v >> 8) & 255, wb = v & 255;
            int diff = ((wr_ - kr) + (wg - kg) + (wb - kb)) / 3;
            if (diff < 0) diff = 0;
            if (diff > 255) diff = 255;
            int a = 255 - diff;
            if (kr > a) kr = a;
            if (kg > a) kg = a;
            if (kb > a) kb = a;
            int inv = 255 - a;
            int uA = bgA, uR = bR, uG = bG, uB = bB;
            if (!cardMask.empty() && cardMask[i]) {  // Karten: helle, halbtransparente Fläche
                int kA = cardMask[i] * cardA / 255, ik = 255 - kA;
                uA = kA + uA * ik / 255;
                uR = kA + uR * ik / 255;
                uG = kA + uG * ik / 255;
                uB = kA + uB * ik / 255;
            }
            if (!hiMask.empty() && hiMask[i]) {
                int hA = hiMask[i] * hiA / 255, ih = 255 - hA;
                uA = hA + uA * ih / 255;
                uR = GetRValue(hiCol) * hA / 255 + uR * ih / 255;
                uG = GetGValue(hiCol) * hA / 255 + uG * ih / 255;
                uB = GetBValue(hiCol) * hA / 255 + uB * ih / 255;
            }
            int oa = a + uA * inv / 255;
            int orr = kr + uR * inv / 255;
            int og = kg + uG * inv / 255;
            int ob = kb + uB * inv / 255;

            // abgerundete Ecken weich ausblenden
            float dx = 0, dy = 0;
            if (x < rad) dx = rad - (x + 0.5f);
            else if (x >= w - rad) dx = (x + 0.5f) - (w - rad);
            if (y < rad) dy = rad - (y + 0.5f);
            else if (y >= ht - rad) dy = (y + 0.5f) - (ht - rad);
            if (dx > 0 && dy > 0) {
                float cov = rad - std::sqrt(dx * dx + dy * dy) + 0.5f;
                if (cov <= 0) {
                    oa = orr = og = ob = 0;
                } else if (cov < 1) {
                    oa = (int)(oa * cov);
                    orr = (int)(orr * cov);
                    og = (int)(og * cov);
                    ob = (int)(ob * cov);
                }
            }
            K[i] = ((DWORD)oa << 24) | ((DWORD)orr << 16) | ((DWORD)og << 8) | (DWORD)ob;
        }
    }

    POINT dst{wr.left, wr.top}, src{0, 0};
    SIZE sz{w, ht};
    BLENDFUNCTION bf{AC_SRC_OVER, 0, (BYTE)g_popAlpha, AC_SRC_ALPHA};
    UpdateLayeredWindow(h, screen, &dst, &sz, dk, &src, 0, &bf, ULW_ALPHA);

    // Сохраняем основной DC/bitmap до следующего RenderPopup или закрытия меню,
    // чтобы анимация меняла только global alpha без повторного рендеринга.
    ReleasePopupSurface();
    g_popupSurfaceDC = dk;
    g_popupSurfaceBitmap = bk;
    g_popupSurfaceOldBitmap = ok_;
    dk = nullptr;
    bk = nullptr;

    SelectObject(dw, ow_);
    DeleteDC(dw);
    DeleteObject(bw);
    ReleaseDC(nullptr, screen);
}


// Во время анимации не перерисовываем содержимое: только смещаем окно и меняем общий alpha.
static void PopupAnimTick(HWND w) {
    if (!g_popAnimating || g_popup != w) {
        KillTimer(w, 2);
        return;
    }
    double t = (double)(GetTickCount64() - g_popAnimStart) / (double)POP_ANIM_MS;
    if (t > 1.0) t = 1.0;
    double e = 1.0 - std::pow(1.0 - t, 3.0);
    int dy = (int)std::lround((1.0 - e) * MulDiv(8, ScaledDpi(w), 96));
    g_popAlpha = (int)std::lround(e * 255.0);
    RECT wr{};
    if (!GetWindowRect(w, &wr)) return;
    SetWindowPos(w, nullptr, wr.left, g_popFinalY - dy, 0, 0,
                 SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE);
    BLENDFUNCTION bf{AC_SRC_OVER, 0, (BYTE)g_popAlpha, AC_SRC_ALPHA};
    POINT src{0, 0};
    if (g_popupSurfaceDC)
        UpdateLayeredWindow(w, nullptr, nullptr, nullptr, g_popupSurfaceDC, &src, 0, &bf, ULW_ALPHA);
    if (t >= 1.0) {
        KillTimer(w, 2);
        g_popAnimating = false;
    }
}

int PopupX(int w) {
    MONITORINFO mi{sizeof(mi)};
    GetMonitorInfoW(MonitorFromWindow(g_popupBar, MONITOR_DEFAULTTOPRIMARY), &mi);
    int margin = MulDiv(6, ScaledDpi(g_popupBar), 96);
    int x = g_anchorL;
    if (x + w > mi.rcWork.right - margin) x = g_anchorR - w;
    if (x + w > mi.rcWork.right - margin) x = mi.rcWork.right - margin - w;
    if (x < mi.rcWork.left + margin) x = mi.rcWork.left + margin;
    return x;
}

void ClosePopup() {
    if (g_popup) DestroyWindow(g_popup);
}

void PopupRefresh() {
    if (!g_popup || g_dragRow >= 0) return;
    g_rows.clear();
    BuildMenu(g_popupAct, g_rows);
    UINT dpi = ScaledDpi(g_popup);
    int w, h;
    LayoutPopup(dpi, w, h);
    RECT wr;
    GetWindowRect(g_popup, &wr);
    if (wr.right - wr.left != w || wr.bottom - wr.top != h)
        SetWindowPos(g_popup, nullptr, PopupX(w), wr.top, w, h, SWP_NOZORDER | SWP_NOACTIVATE);
    RenderPopup();
}

void OpenPopup(HWND bar, Action a, int hitL, int hitR) {
    const bool hadPopup = g_popup != nullptr;  // Wechsel zwischen Menüs bleibt instant
    if (g_popup) DestroyWindow(g_popup);
    g_popupBar = bar;
    g_popupAct = a;
    g_calOffset = 0;
    g_dragRow = -1;
    g_mouseIn = false;
    if (a == ACT_WIFI) WifiScan();
    UpdateStatus();
    PublishPollDemand();
    if (a == ACT_WIFI || a == ACT_BLUETOOTH || a == ACT_CONTROL) PollKick();  // frische Werte fuer das Menue
    g_rows.clear();
    BuildMenu(a, g_rows);
    g_lastPopupSig = PopupSignature();
    g_lastPopupRefreshTick = GetTickCount64();
    if (g_rows.empty()) {
        g_popupAct = ACT_NONE;
        return;
    }

    RECT br;
    GetWindowRect(bar, &br);
    UINT dpi = ScaledDpi(bar);
    int w, h;
    LayoutPopup(dpi, w, h);
    g_anchorL = br.left + hitL;
    g_anchorR = br.left + hitR;
    int x = PopupX(w);
    int y = br.bottom + MulDiv(g_s.style == 1 ? 1 : 4, dpi, 96);

    g_rgnW = g_rgnH = 0;
    g_popup = CreateWindowExW(WS_EX_TOOLWINDOW | WS_EX_TOPMOST | WS_EX_LAYERED, kPopupClass, L"", WS_POPUP,
                              x, y, w, h, bar, nullptr, (HINSTANCE)&__ImageBase, nullptr);
    if (!g_popup) {
        g_popupAct = ACT_NONE;
        g_popupBar = nullptr;
        return;
    }
    DWORD corner = 2;  // DWMWCP_ROUND
    DwmSetWindowAttribute(g_popup, 33, &corner, sizeof(corner));
    BOOL dark = GetPopColors().dark;
    DwmSetWindowAttribute(g_popup, 20, &dark, sizeof(dark));
    ApplyPopupAccent(g_popup);
    g_popFinalY = y;
    g_popAlpha = hadPopup ? 255 : 0;
    g_popAnimating = !hadPopup;
    RenderPopup();
    if (!hadPopup) {
        g_popAnimStart = GetTickCount64();
        SetWindowPos(g_popup, nullptr, x, y - MulDiv(8, dpi, 96), 0, 0,
                     SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE);
        SetTimer(g_popup, 2, 8, nullptr);
    }
    ShowWindow(g_popup, SW_SHOW);
    SetForegroundWindow(g_popup);
    RenderAll();
    g_outsideSince = 0;
    if (g_s.menuOnHover) SetTimer(g_hwnd, TIMER_HOVERCLOSE, 100, nullptr);
}

void SliderSet(HWND w, int i, int x) {
    UINT dpi = ScaledDpi(w);
    int l, r;
    SliderTrack(g_rowRects[i], dpi, l, r);
    float v = r > l ? (float)(x - l) / (float)(r - l) : 0.f;
    if (v < 0) v = 0;
    if (v > 1) v = 1;
    g_rows[i].value = v;
    g_rows[i].right = std::to_wstring((int)(v * 100 + 0.5f)) + L" %";
    if (g_rows[i].onChange) g_rows[i].onChange(v);
    RenderPopup();
}

void PopupClick(POINT p, int btn) {
    int i = RowAt(p);
    if (i < 0 || i >= (int)g_rows.size()) return;
    Row& r = g_rows[i];
    if (r.type == ROW_CUSTOM) {
        if (!r.click) return;
        int res = r.click(g_rowRects[i], p, btn);
        if (res == 1) ClosePopup();
        else if (res == 2) PopupRefresh();
        return;
    }
    if (btn == 2 || !RowClickable(r)) return;
    std::function<void()> fn = r.onClick;
    if (r.keepOpen) {
        fn();
        PopupRefresh();
    } else {
        ClosePopup();
        fn();
    }
}

LRESULT CALLBACK PopupProc(HWND w, UINT msg, WPARAM wp, LPARAM lp) {
    switch (msg) {
    case WM_PAINT: {
        PAINTSTRUCT ps;
        BeginPaint(w, &ps);
        EndPaint(w, &ps);
        return 0;
    }
    case WM_ERASEBKGND:
        return 1;
    case WM_MOUSEMOVE: {
        POINT p{(short)LOWORD(lp), (short)HIWORD(lp)};
        if (!g_mouseIn) {
            TRACKMOUSEEVENT t{sizeof(t), TME_LEAVE, w, 0};
            TrackMouseEvent(&t);
        }
        g_mouse = p;
        g_mouseIn = true;
        if (g_dragRow >= 0) SliderSet(w, g_dragRow, p.x);
        RenderPopup();
        return 0;
    }
    case WM_MOUSELEAVE:
        g_mouseIn = false;
        RenderPopup();
        return 0;
    case WM_LBUTTONDOWN: {
        POINT p{(short)LOWORD(lp), (short)HIWORD(lp)};
        int i = RowAt(p);
        if (i >= 0 && i < (int)g_rows.size() && g_rows[i].type == ROW_SLIDER) {
            g_dragRow = i;
            SetCapture(w);
            SliderSet(w, i, p.x);
        }
        return 0;
    }
    case WM_LBUTTONUP:
    case WM_RBUTTONUP:
    case WM_LBUTTONDBLCLK: {
        POINT p{(short)LOWORD(lp), (short)HIWORD(lp)};
        if (msg == WM_LBUTTONUP && g_dragRow >= 0) {
            g_dragRow = -1;
            ReleaseCapture();
            return 0;
        }
        PopupClick(p, msg == WM_RBUTTONUP ? 1 : (msg == WM_LBUTTONDBLCLK ? 2 : 0));
        return 0;
    }
    case WM_MOUSEWHEEL:
        if (g_popupAct == ACT_VOLUME) {
            ChangeVolume(GET_WHEEL_DELTA_WPARAM(wp) > 0 ? 0.02f : -0.02f);
            UpdateStatus();
            PopupRefresh();
        }
        return 0;
    case WM_KEYDOWN:
        if (wp == VK_ESCAPE) ClosePopup();
        return 0;
    case WM_ACTIVATE:
        if (LOWORD(wp) == WA_INACTIVE) PostMessageW(w, WM_CLOSE, 0, 0);
        return 0;
    case WM_TIMER:
        if (wp == 1) {
            KillTimer(w, 1);
            ClosePopup();
        } else if (wp == 2) {
            PopupAnimTick(w);
        }
        return 0;
    case WM_CLOSE:
        DestroyWindow(w);
        return 0;
    case WM_DESTROY:
        if (g_popup == w) {
            g_popup = nullptr;
            g_popupAct = ACT_NONE;
            g_rows.clear();
            g_rowRects.clear();
            g_dragRow = -1;
            g_mouseIn = false;
            g_popupBar = nullptr;
            KillTimer(w, 2);
            ReleasePopupSurface();
            g_popAlpha = 255;
            g_popAnimating = false;
            RenderAll();
        }
        return 0;
    }
    return DefWindowProcW(w, msg, wp, lp);
}

// ======================================================================
// Leiste
// ======================================================================
// ======================================================================
// Auto-Ausblenden bei maximiertem Fenster
// ======================================================================
// Eine Leiste wird per ABM_REMOVE abgemeldet, damit maximierte Fenster die volle Höhe nutzen.
// Invariante: BarWin::hidden == true <=> die Leiste ist nicht registriert und reserviert keinen Platz.
// Berührt der Mauszeiger den Auslöse-Streifen am oberen Rand, erscheint die Leiste als Overlay;
// das maximierte Fenster bleibt dabei unverändert. Verlässt der Zeiger die Leiste, fährt sie hoch.
// Der Zustand gilt pro Leiste: ausgeblendet wird nur die Leiste des Monitors, auf dem
// das maximierte Fenster liegt (passend zur Monitor-Auswahl, es gibt ja nur die
// vorhandenen Leisten).

HWND g_agFg = nullptr;              // letztes relevantes Vordergrundfenster (ohne Taskleiste/Shell-Overlays)
HWND g_agMaxWnd = nullptr;          // Fenster, das gerade als "maximiert" zählt (sonst nullptr)
HWINEVENTHOOK g_locHook = nullptr;  // Größen-/Positionsänderungen des Vordergrund-Threads
DWORD g_locThread = 0;              // Thread, auf den g_locHook gerade gefiltert ist

void AppBarRegister(HWND h) {
    APPBARDATA abd{sizeof(abd)};
    abd.hWnd = h;
    abd.uCallbackMessage = WM_APPBAR_CB;
    SHAppBarMessage(ABM_NEW, &abd);
}

void AppBarUnregister(HWND h) {
    APPBARDATA abd{sizeof(abd)};
    abd.hWnd = h;
    SHAppBarMessage(ABM_REMOVE, &abd);
}

// Kurzlebige Shell-Oberflächen (Startmenü, Suche, Alt+Tab …) schalten den Zustand nicht um,
// sonst würde die Leiste z. B. beim Öffnen des Startmenüs kurz auftauchen.
bool IsTransientShellUi(HWND w) {
    wchar_t cls[96] = L"";
    GetClassNameW(w, cls, 96);
    static const wchar_t* kTransient[] = {
        L"Windows.UI.Core.CoreWindow", L"XamlExplorerHostIslandWindow", L"MultitaskingViewFrame",
        L"TaskSwitcherWnd", L"TaskSwitcherOverlayWnd", L"ForegroundStaging",
        L"Shell_InputSwitchTopLevelWindow", L"NotifyIconOverflowWindow",
        L"TopLevelWindowForOverflowXamlIsland", L"#32768"};
    for (const wchar_t* c : kTransient)
        if (!wcscmp(cls, c)) return true;
    return false;
}

bool IsStartMenuWindow(HWND w) {
    if (!w) return false;
    std::wstring p = ProcessPathOf(w);
    size_t pos = p.find_last_of(L'\\');
    std::wstring name = pos == std::wstring::npos ? p : p.substr(pos + 1);
    return !_wcsicmp(name.c_str(), L"StartMenuExperienceHost.exe") ||
           !_wcsicmp(name.c_str(), L"SearchHost.exe");
}

// Prüft, ob ein Top-Level-Fenster ein ECHTES maximiertes Fenster ist (keine Geister-Fenster).
// Zustandslos: Es zählt nur, was jetzt gerade sichtbar maximiert ist. Dadurch kann die Leiste
// weder ausgeblendet bleiben, obwohl nichts mehr maximiert ist (geschlossen, in den Tray
// geschickt, minimiert, anderer virtueller Desktop …), noch zu Unrecht ausgeblendet werden.
bool IsValidAutoHideMaxWindow(HWND w) {
    if (!w || !IsWindow(w) || IsDesktopWindow(w) || IsTaskbarWindow(w)) return false;
    if (GetWindowThreadProcessId(w, nullptr) == GetCurrentThreadId()) return false;
    if (!IsWindowVisible(w) || IsIconic(w) || !IsZoomed(w)) return false;

    LONG_PTR ex = GetWindowLongPtrW(w, GWL_EXSTYLE);
    if (ex & (WS_EX_NOACTIVATE | WS_EX_TRANSPARENT)) return false;  // Overlays, keine echten Fenster

    BOOL cloaked = FALSE;
    DwmGetWindowAttribute(w, DWMWA_CLOAKED, &cloaked, sizeof(cloaked));
    if (cloaked) return false;  // anderer virtueller Desktop / suspendierte UWP-App

    // WS_MAXIMIZE allein reicht nicht: das Fenster muss den Monitor auch wirklich (größtenteils)
    // ausfüllen, sonst ist es nur ein Geister-Fenster mit gesetztem Stil.
    RECT r{};
    if (FAILED(DwmGetWindowAttribute(w, DWMWA_EXTENDED_FRAME_BOUNDS, &r, sizeof(r))) &&
        !GetWindowRect(w, &r))
        return false;
    MONITORINFO mi{sizeof(mi)};
    if (!GetMonitorInfoW(MonitorFromWindow(w, MONITOR_DEFAULTTONEAREST), &mi)) return false;
    RECT ix;
    if (!IntersectRect(&ix, &r, &mi.rcMonitor)) return false;
    long long monW = mi.rcMonitor.right - mi.rcMonitor.left;
    long long monH = mi.rcMonitor.bottom - mi.rcMonitor.top;
    if (monW <= 0 || monH <= 0) return false;
    long long cover = (long long)(ix.right - ix.left) * (ix.bottom - ix.top);
    return cover * 100 >= monW * monH * 60;
}

struct MaxScan {
    std::vector<std::wstring> devices;
    HWND first = nullptr;
};

BOOL CALLBACK MaxScanProc(HWND w, LPARAM lp) {
    MaxScan* sc = (MaxScan*)lp;
    if (!IsValidAutoHideMaxWindow(w)) return TRUE;
    MONITORINFOEXW mi;
    mi.cbSize = sizeof(mi);
    if (!GetMonitorInfoW(MonitorFromWindow(w, MONITOR_DEFAULTTONEAREST), &mi)) return TRUE;
    if (!sc->first) sc->first = w;
    if (std::find(sc->devices.begin(), sc->devices.end(), std::wstring(mi.szDevice)) == sc->devices.end())
        sc->devices.push_back(mi.szDevice);
    return TRUE;
}

// Alle Monitore, auf denen gerade ein maximiertes Fenster liegt (pro Monitor unabhängig,
// auch bei mehreren maximierten Fenstern auf mehreren Monitoren).
std::vector<std::wstring> MaximizedMonitorDevices() {
    MaxScan sc;
    if (!g_s.autoHideMaximized && !g_s.blackOnMax) {
        g_agMaxWnd = nullptr;
        return sc.devices;
    }
    EnumWindows(MaxScanProc, (LPARAM)&sc);
    g_agMaxWnd = sc.first;  // nur noch Beobachtungsziel für den Positions-Hook
    return sc.devices;
}

bool ShouldHideOnDevice(const std::vector<std::wstring>& devs, const std::wstring& dev) {
    return std::find(devs.begin(), devs.end(), dev) != devs.end();
}

// Z-Order beim Wiedereinblenden. ABN_FULLSCREENAPP erreicht nur angemeldete Leisten – eine
// gerade erst wieder angemeldete Leiste prüft den Vollbild-Zustand daher selbst.
HWND BarZOrder() {
    QUERY_USER_NOTIFICATION_STATE st = QUNS_ACCEPTS_NOTIFICATIONS;
    if (SUCCEEDED(SHQueryUserNotificationState(&st)) &&
        (st == QUNS_BUSY || st == QUNS_RUNNING_D3D_FULL_SCREEN))
        return HWND_BOTTOM;
    return HWND_TOPMOST;
}

// Menü und Hover-Zustand einer Leiste aufräumen, bevor sie unsichtbar wird
void QuiesceBar(HWND h) {
    if (g_popup && g_popupBar == h) ClosePopup();  // setzt auch den Popup-Zustand zurück
    KillTimer(h, TIMER_HOVER);
    if (g_barTracking) {
        TRACKMOUSEEVENT t{sizeof(t), TME_LEAVE | TME_CANCEL, h, 0};
        TrackMouseEvent(&t);
        g_barTracking = false;
    }
    g_hoverAct = ACT_NONE;
}

BarWin* BarOfTrigger(HWND t) {
    for (auto b : g_bars)
        if (b->trig == t) return b;
    return nullptr;
}

// ----------------------------------------------------------------------
// GNOME-artiger "Druck" am oberen Bildschirmrand: Der Zeiger muss gegen den Rand
// drücken, bevor die ausgeblendete Leiste erscheint. Da der Zeiger am Rand klemmt,
// wird die Bewegung per Raw Input (relative Maus-Counts) gemessen. Der Druck läuft wie
// bei GNOME aus, wenn man nicht weiterdrückt (Eimer leert sich in ~1 s).
// Stärke 0 = kein Raw Input, stattdessen reagiert der 2-px-Streifen sofort.
// ----------------------------------------------------------------------
double g_edgePressure = 0;    // aufgelaufener Druck (Maus-Counts)
double g_edgeT = 0;           // Zeitpunkt der letzten Auswertung (ms)
BarWin* g_edgeBar = nullptr;  // Leiste, gegen deren Rand gerade gedrückt wird
bool g_rawOn = false;         // Raw-Input-Registrierung aktiv (und Polling-Fallback bereit)
double g_lastRawMs = 0;       // Zeitpunkt der letzten WM_INPUT-Meldung
bool g_rawBlind = false;      // true: Raw Input kommt nicht an (UIPI: Vordergrundfenster läuft als Admin)
POINT g_pollPt{-32768, -32768};  // Zeigerposition beim letzten Poll

double NowMs() {
    static const LARGE_INTEGER freq = [] { LARGE_INTEGER f; QueryPerformanceFrequency(&f); return f; }();
    LARGE_INTEGER c;
    QueryPerformanceCounter(&c);
    return (double)c.QuadPart * 1000.0 / (double)freq.QuadPart;
}

// ---------------------------------------------------------------------------
// Shared raw mouse input
// ---------------------------------------------------------------------------
// "Push to show" needs the mouse's raw movement, because the pointer stops at
// the edge of the screen. Windows allows only ONE raw-input registration for
// the mouse per process, and this mod shares explorer.exe with the other half
// of the pair ("MacOS Style Dock" and "Top Menu Bar"): registering again
// silently replaces the other mod's registration, and removing it removes both.
// That made the two mods break each other's push to show.
//
// So they share it. Whoever registers first receives WM_INPUT and passes the
// movement on to the other mod's window, which asks for it through a "want"
// flag in a small block of shared memory. A mod never takes over a
// registration the other one is using, and never removes it while the other
// still needs it. Each mod still works on its own when the other isn't loaded.
namespace SharedRaw {

constexpr int kDock = 0, kBar = 1;
constexpr int kMe = kBar, kPeer = kDock;
constexpr WCHAR kShareName[] = L"Local\\WindhawkSharedRawMouse_v1";
constexpr WPARAM kTakeOver = (WPARAM)-1;  // "the registration is free: take it"

struct Block {
    volatile LONG64 hwnd[2];  // each mod's listener window (0 = not running)
    volatile LONG want[2];    // 1 = that mod needs the mouse's movement now
};

HANDLE g_map = nullptr;
Block* g_block = nullptr;

// Opens (or creates) the shared block; zero-filled when first created.
Block* Open() {
    if (!g_block) {
        g_map = CreateFileMappingW(INVALID_HANDLE_VALUE, nullptr, PAGE_READWRITE, 0,
                                   sizeof(Block), kShareName);
        if (g_map) {
            g_block = (Block*)MapViewOfFile(g_map, FILE_MAP_ALL_ACCESS, 0, 0, sizeof(Block));
        }
    }
    return g_block;
}

// The message the movement is passed on in: wParam = RAWMOUSE::usFlags,
// lParam = dx (low word) and dy (high word), or wParam = kTakeOver.
UINT Msg() {
    static UINT msg = RegisterWindowMessageW(L"WindhawkSharedRawMouse_Move_v1");
    return msg;
}

// The window currently registered for the mouse's raw input, if any.
HWND Owner() {
    UINT count = 0;
    GetRegisteredRawInputDevices(nullptr, &count, sizeof(RAWINPUTDEVICE));
    if (!count) return nullptr;
    std::vector<RAWINPUTDEVICE> devices(count);
    UINT got = GetRegisteredRawInputDevices(devices.data(), &count, sizeof(RAWINPUTDEVICE));
    if (got == (UINT)-1) return nullptr;
    for (UINT i = 0; i < got; i++) {
        if (devices[i].usUsagePage == 0x01 && devices[i].usUsage == 0x02) {
            return devices[i].hwndTarget;
        }
    }
    return nullptr;
}

// The other mod's listener window, if it's running.
HWND PeerWindow() {
    if (!g_block) return nullptr;
    HWND w = (HWND)(LONG_PTR)InterlockedCompareExchange64(&g_block->hwnd[kPeer], 0, 0);
    return w && IsWindow(w) ? w : nullptr;
}

bool PeerWants() { return g_block && g_block->want[kPeer] && PeerWindow(); }

void RemoveRegistration() {
    RAWINPUTDEVICE rid{0x01, 0x02, RIDEV_REMOVE, nullptr};
    RegisterRawInputDevices(&rid, 1, sizeof(rid));
}

// This mod needs the mouse's movement, delivered to `self`. Registers for it,
// unless `self` (or the other mod) already holds the registration: the other
// mod then passes the movement on. Safe to call again and again.
void Acquire(HWND self) {
    Block* s = Open();
    if (!s || !self) return;
    InterlockedExchange64(&s->hwnd[kMe], (LONG64)(LONG_PTR)self);
    InterlockedExchange(&s->want[kMe], 1);
    HWND owner = Owner();
    if (owner && IsWindow(owner) && (owner == self || owner == PeerWindow())) return;
    RAWINPUTDEVICE rid{0x01, 0x02, RIDEV_INPUTSINK, self};  // also while another window has focus
    if (!RegisterRawInputDevices(&rid, 1, sizeof(rid))) {
        Wh_Log(L"Raw mouse input failed (%u); push to show falls back to resting", GetLastError());
    }
}

// While nobody needs the movement, a registration held by `self` is removed.
void IdleCheck(HWND self) {
    if (!g_block || !self || g_block->want[kMe] || PeerWants()) return;
    if (Owner() == self) RemoveRegistration();
}

// This mod no longer needs the movement. The registration stays while the
// other mod still does.
void Release(HWND self) {
    if (!g_block) return;
    InterlockedExchange(&g_block->want[kMe], 0);
    IdleCheck(self);
}

// Called regularly while this mod needs the movement: takes the registration
// again if whoever held it went away (the other mod was unloaded).
void Ensure(HWND self) {
    static ULONGLONG last = 0;
    ULONGLONG now = GetTickCount64();
    if (now - last < 200) return;
    last = now;
    Acquire(self);
}

// Reads a mouse report out of a WM_INPUT message.
bool ReadMouse(LPARAM lParam, RAWMOUSE& mouse) {
    RAWINPUT input;
    UINT size = sizeof(input);
    if (GetRawInputData((HRAWINPUT)lParam, RID_INPUT, &input, &size, sizeof(RAWINPUTHEADER)) ==
            (UINT)-1 ||
        input.header.dwType != RIM_TYPEMOUSE) {
        return false;
    }
    mouse = input.data.mouse;
    return true;
}

// Passes a movement on to the other mod, if it needs it.
void Forward(RAWMOUSE const& mouse) {
    if (!g_block || !g_block->want[kPeer]) return;
    LONG dx = 0, dy = 0;
    if (!(mouse.usFlags & MOUSE_MOVE_ABSOLUTE)) {
        dx = std::clamp<LONG>(mouse.lLastX, -32768, 32767);
        dy = std::clamp<LONG>(mouse.lLastY, -32768, 32767);
        if (!dx && !dy) return;  // button or wheel report
    }
    if (HWND peer = PeerWindow()) {
        PostMessageW(peer, Msg(), mouse.usFlags, MAKELPARAM((WORD)(short)dx, (WORD)(short)dy));
    }
}

// The mod is going away: leaves the block, and hands the registration to the
// other mod if it needs it.
void Shutdown(HWND self) {
    if (g_block) {
        InterlockedExchange(&g_block->want[kMe], 0);
        InterlockedExchange64(&g_block->hwnd[kMe], 0);
        if (self && Owner() == self) {
            RemoveRegistration();
            if (g_block->want[kPeer]) {
                if (HWND peer = PeerWindow()) PostMessageW(peer, Msg(), kTakeOver, 0);
            }
        }
        UnmapViewOfFile(g_block);
        g_block = nullptr;
    }
    if (g_map) {
        CloseHandle(g_map);
        g_map = nullptr;
    }
}

}  // namespace SharedRaw

void StopEdgePush() {
    if (g_hwnd) KillTimer(g_hwnd, TIMER_EDGE);
    g_rawBlind = false;
    if (!g_rawOn) return;
    g_rawOn = false;
    // Gibt die Registrierung nur frei, wenn die Dock-Mod sie nicht mehr braucht (siehe SharedRaw)
    SharedRaw::Release(g_hwnd);
}

// Raw Input läuft nur, solange es eine ausgeblendete (nicht eingeblendete) Leiste gibt
void SyncEdgePush() {
    bool need = false;
    if (g_hwnd && g_s.edgePush > 0)
        for (auto b : g_bars)
            if (b->hidden && !b->peek) { need = true; break; }
    if (need == g_rawOn) return;
    g_edgePressure = 0;
    g_edgeBar = nullptr;
    if (!need) { StopEdgePush(); return; }
    // Gemeinsame Raw-Input-Registrierung (siehe SharedRaw): hält die Dock-Mod sie schon, bekommen
    // wir die Mausbewegung von ihr weitergereicht, statt ihre Registrierung zu überschreiben
    SharedRaw::Acquire(g_hwnd);
    g_rawOn = true;
    g_rawBlind = false;
    g_lastRawMs = NowMs();
    g_pollPt = POINT{-32768, -32768};
    // Läuft Raw Input nicht (Admin-Fenster im Vordergrund), übernimmt dieses Polling
    SetTimer(g_hwnd, TIMER_EDGE, 15, nullptr);
}

// Auslöse-Streifen: 2 px hoch, Deckkraft 1/255 (unsichtbar, aber trefferfähig). Es gibt ihn nur,
// solange die Leiste ausgeblendet ist – sonst gibt es keinen Bereich, der Mausereignisse abfängt.
void EnsureTrigger(BarWin* b) {
    if (b->trig || g_s.edgePush > 0) return;  // mit Druck-Schwelle braucht es den Streifen nicht
    RECT mr;
    if (!MonitorRect(b->device, mr)) return;
    b->trig = CreateWindowExW(WS_EX_TOOLWINDOW | WS_EX_TOPMOST | WS_EX_NOACTIVATE | WS_EX_LAYERED,
                              kTrigClass, L"", WS_POPUP, mr.left, mr.top, mr.right - mr.left, 2,
                              nullptr, nullptr, (HINSTANCE)&__ImageBase, nullptr);
    if (!b->trig) return;
    SetLayeredWindowAttributes(b->trig, 0, 1, LWA_ALPHA);
    { BOOL off = TRUE; DwmSetWindowAttribute(b->trig, 3, &off, sizeof(off)); }
    ShowWindow(b->trig, SW_SHOWNOACTIVATE);
}


// ---------- Slide-Animation der Leiste ----------
// Verschiebt nur das Fenster und schneidet den außerhalb des Monitors liegenden Teil per Region ab.
static void SlideApply(BarWin* b) {
    RECT mr, wr;
    if (!b || !b->hwnd || !MonitorRect(b->device, mr) || !GetWindowRect(b->hwnd, &wr)) return;
    int w = wr.right - wr.left, ht = wr.bottom - wr.top;
    if (w <= 0 || ht <= 0) return;
    SetWindowPos(b->hwnd, nullptr, mr.left, mr.top + b->slideOff, 0, 0,
                 SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE);
    if (b->slideOff < 0)
        SetWindowRgn(b->hwnd, CreateRectRgn(0, -b->slideOff, w, ht), FALSE);
    else
        SetWindowRgn(b->hwnd, nullptr, FALSE);
}

static void SlideTo(BarWin* b, int target, int durMs, bool hideAtEnd) {
    if (!b || !g_hwnd) return;
    b->slideFrom = b->slideOff;
    b->slideTo = target;
    b->slideStart = GetTickCount64();
    b->slideDur = durMs < 1 ? 1 : durMs;
    b->sliding = true;
    b->slideHideAtEnd = hideAtEnd;
    SetTimer(g_hwnd, TIMER_SLIDE, 8, nullptr);
}

static void SlideTick() {
    bool any = false;
    ULONGLONG now = GetTickCount64();
    for (auto b : g_bars) {
        if (!b->sliding) continue;
        double t = (double)(now - b->slideStart) / (double)b->slideDur;
        if (t > 1.0) t = 1.0;
        double e = 1.0 - std::pow(1.0 - t, 3.0);  // ease-out cubic
        b->slideOff = (int)std::lround(b->slideFrom + (b->slideTo - b->slideFrom) * e);
        SlideApply(b);
        if (t >= 1.0) {
            b->sliding = false;
            if (b->slideHideAtEnd && b->hidden && !b->peek)
                ShowWindow(b->hwnd, SW_HIDE);
        } else {
            any = true;
        }
    }
    if (!any) KillTimer(g_hwnd, TIMER_SLIDE);
}

// Schleier: Beim Ausblenden bleibt die Leiste zunächst schwarz sichtbar (der Platz ist schon frei),
// und wird erst versteckt, wenn das maximierte Fenster ganz oben angekommen ist. So entsteht keine Lücke.
// Vorhang: Beim Ein-/Ausblenden passt manche App ihr Fenster erst verzögert an (v. a. Fenster
// mit Administratorrechten, die der Explorer nicht selbst verschieben darf). Dabei blitzt unten oder
// oben kurz das Hintergrundbild auf. Ein schwarzes Fenster direkt HINTER dem maximierten Fenster
// füllt solche Lücken kurzzeitig schwarz. Es nimmt keine Mausereignisse an und verschwindet wieder.
struct CurtainCtx { std::wstring dev; HWND found = nullptr; };
BOOL CALLBACK CurtainFindProc(HWND w, LPARAM lp) {
    CurtainCtx* c = (CurtainCtx*)lp;
    if (!IsValidAutoHideMaxWindow(w)) return TRUE;
    MONITORINFOEXW mi;
    mi.cbSize = sizeof(mi);
    if (!GetMonitorInfoW(MonitorFromWindow(w, MONITOR_DEFAULTTONEAREST), &mi) || c->dev != mi.szDevice) return TRUE;
    c->found = w;
    return FALSE;  // EnumWindows läuft von oben nach unten: das oberste maximierte Fenster zählt
}

void CurtainShow(BarWin* b, ULONGLONG ms) {
    if (!b || !g_hwnd) return;
    CurtainCtx c{b->device};
    EnumWindows(CurtainFindProc, (LPARAM)&c);
    RECT mr;
    if (!c.found || !MonitorRect(b->device, mr)) return;
    if (!b->curtain) {
        b->curtain = CreateWindowExW(WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE | WS_EX_LAYERED | WS_EX_TRANSPARENT,
                                     kTrigClass, L"", WS_POPUP, mr.left, mr.top, mr.right - mr.left,
                                     mr.bottom - mr.top, nullptr, nullptr, (HINSTANCE)&__ImageBase, nullptr);
        if (!b->curtain) return;
        SetLayeredWindowAttributes(b->curtain, 0, 255, LWA_ALPHA);
        BOOL off = TRUE;
        DwmSetWindowAttribute(b->curtain, 3, &off, sizeof(off));  // keine Ein-/Ausblend-Animation
    }
    // direkt hinter das maximierte Fenster setzen (hWndInsertAfter = Fenster → liegt knapp darunter)
    SetWindowPos(b->curtain, c.found, mr.left, mr.top, mr.right - mr.left, mr.bottom - mr.top,
                 SWP_NOACTIVATE | SWP_SHOWWINDOW);
    b->curtainUntil = GetTickCount64() + ms;
    SetTimer(g_hwnd, TIMER_VEIL, 30, nullptr);
}

void CurtainHide(BarWin* b) {
    if (b && b->curtain && IsWindowVisible(b->curtain)) ShowWindow(b->curtain, SW_HIDE);
}

void BeginVeil(BarWin* b) {
    CurtainShow(b, 900);
    b->veil = true;
    b->veilStart = GetTickCount64();
    ApplyAccent(b->hwnd);  // Blur/Acryl aus, sonst scheint das Hintergrundbild durch
    Render(b->hwnd);       // schwarz (siehe blk in Render)
    SetTimer(g_hwnd, TIMER_VEIL, 30, nullptr);
}

struct VeilCtx { std::wstring dev; bool gap; };
BOOL CALLBACK VeilProc(HWND w, LPARAM lp) {
    VeilCtx* c = (VeilCtx*)lp;
    if (!IsValidAutoHideMaxWindow(w)) return TRUE;
    MONITORINFOEXW mi;
    mi.cbSize = sizeof(mi);
    if (!GetMonitorInfoW(MonitorFromWindow(w, MONITOR_DEFAULTTONEAREST), &mi) || c->dev != mi.szDevice) return TRUE;
    RECT fb{};
    if (FAILED(DwmGetWindowAttribute(w, DWMWA_EXTENDED_FRAME_BOUNDS, &fb, sizeof(fb)))) return TRUE;
    // gegen den Monitorrand prüfen: rcWork wird vom Explorer asynchron nachgezogen und würde
    // sonst zu früh "kein Spalt" melden (→ Leiste verschwindet, Hintergrundbild blitzt auf)
    if (fb.top - mi.rcMonitor.top > 2) c->gap = true;
    return TRUE;
}

void VeilTick() {
    bool any = false;
    ULONGLONG now = GetTickCount64();
    for (auto b : g_bars) {
        if (b->curtain && IsWindowVisible(b->curtain)) {
            if (now >= b->curtainUntil) CurtainHide(b);
            else any = true;
        }
        if (!b->veil) continue;
        ULONGLONG el = now - b->veilStart;
        bool done = el >= 900;
        if (!done && el >= 60) {
            VeilCtx c{b->device, false};
            EnumWindows(VeilProc, (LPARAM)&c);
            done = !c.gap;
        }
        if (done) {
            b->veil = false;
            if (b->hidden && !b->peek) {
                RECT bwr{};
                if (GetWindowRect(b->hwnd, &bwr))
                    SlideTo(b, -(bwr.bottom - bwr.top), 220, true);
                else
                    ShowWindow(b->hwnd, SW_HIDE);
            } else {
                ApplyAccent(b->hwnd);
                Render(b->hwnd);
            }  // Effekt wiederherstellen
        } else any = true;
    }
    if (!any) KillTimer(g_hwnd, TIMER_VEIL);
}

// Ausgeblendete Leiste per Maus als Overlay einblenden (ohne AppBar-Platz zu reservieren).
void RevealBar(BarWin* b) {
    if (!b || !b->hidden || b->peek) return;
    if (BarZOrder() == HWND_BOTTOM) return;  // Vollbild-App: nicht darüber einblenden
    HWND h = b->hwnd;
    b->peek = true;
    b->veil = false;
    b->peekOutside = 0;
    if (b->trig) ShowWindow(b->trig, SW_HIDE);
    PositionAppBar(h);  // hidden bleibt true: die Leiste liegt als Overlay am oberen Rand
    RECT wr{};
    if (!IsWindowVisible(h) && GetWindowRect(h, &wr))
        b->slideOff = -(wr.bottom - wr.top);
    SlideApply(b);
    ApplyAccent(h);
    SetWindowPos(h, HWND_TOPMOST, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
    ShowWindow(h, SW_SHOWNOACTIVATE);
    Render(h);  // erst nach dem Anzeigen rendern
    SlideTo(b, 0, 180, false);
    SetTimer(g_hwnd, TIMER_PEEK, 100, nullptr);
    SyncEdgePush();
}

void ConcealBar(BarWin* b) {
    if (!b || !b->peek) return;
    QuiesceBar(b->hwnd);
    b->peek = false;
    b->peekOutside = 0;
    RECT wr{};
    if (GetWindowRect(b->hwnd, &wr))
        SlideTo(b, -(wr.bottom - wr.top), 160, true);
    else
        ShowWindow(b->hwnd, SW_HIDE);
    EnsureTrigger(b);  // nur bei Stärke 0
    if (b->trig) {
        SetWindowPos(b->trig, HWND_TOPMOST, 0, 0, 0, 0,
                     SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_SHOWWINDOW);
    }
    SyncEdgePush();
}

// Läuft nur, solange mindestens eine Leiste per Maus eingeblendet ist (wie TIMER_HOVERCLOSE).
// Die Leiste bleibt, solange der Zeiger darauf ist oder eines ihrer Menüs offen ist.
void PeekTick() {
    bool any = false;
    POINT pt;
    GetCursorPos(&pt);
    ULONGLONG now = GetTickCount64();
    bool startOpen = IsStartMenuWindow(GetForegroundWindow());
    for (auto b : g_bars) {
        if (!b->peek) continue;
        RECT r, bwr{};
        if (GetWindowRect(b->hwnd, &bwr) && MonitorRect(b->device, r))
            r.bottom = r.top + (bwr.bottom - bwr.top);
        else
            r = bwr;
        bool keep = PtInRect(&r, pt) || (g_popup && g_popupBar == b->hwnd) || startOpen;
        if (keep) b->peekOutside = 0;
        else if (!b->peekOutside) b->peekOutside = now;
        else if (now - b->peekOutside > 350) {
            ConcealBar(b);
            continue;
        }
        any = true;
    }
    if (!any) KillTimer(g_hwnd, TIMER_PEEK);
}

// Leiste suchen, an deren oberen Monitorrand der Zeiger gerade klemmt.
// Bei gedrückter linker Taste (Fenster ziehen, Tabs ziehen …) nie einblenden.
BarWin* FindEdgeBar(POINT pt) {
    if (GetAsyncKeyState(VK_LBUTTON) & 0x8000) return nullptr;
    for (auto b : g_bars) {
        if (!b->hidden || b->peek || !b->hwnd) continue;
        RECT r;
        if (!MonitorRect(b->device, r)) continue;  // Fenster kann wegen der Animation oberhalb des Monitors liegen
        if (pt.x < r.left || pt.x >= r.right || pt.y > r.top) continue;
        if (MonitorFromPoint(POINT{pt.x, r.top - 1}, MONITOR_DEFAULTTONULL)) continue;  // Monitor darüber
        return b;
    }
    return nullptr;
}

// Fallback für Fenster mit höheren Rechten: UIPI verhindert, dass der Explorer (normale Rechte)
// WM_INPUT bekommt, solange ein als Administrator laufendes Fenster aktiv ist. GetCursorPos
// funktioniert aber trotzdem. Es gibt keine Maus-Counts mehr, daher zählt hier die Verweildauer
// am Rand (ähnlich der automatisch ausgeblendeten Windows-Taskleiste); die Stärke skaliert mit.
static bool TokenIsElevated(HANDLE tok) {
    TOKEN_ELEVATION e{};
    DWORD n = 0;
    return GetTokenInformation(tok, TokenElevation, &e, sizeof(e), &n) && e.TokenIsElevated;
}

// true, wenn das Fenster zu einem Prozess mit höheren Rechten gehört (oder nicht abfragbar ist)
static bool IsWindowElevated(HWND w) {
    if (!w) return false;
    DWORD pid = 0;
    GetWindowThreadProcessId(w, &pid);
    if (!pid || pid == GetCurrentProcessId()) return false;
    HANDLE p = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
    if (!p) return true;
    HANDLE t = nullptr;
    bool el = true;
    if (OpenProcessToken(p, TOKEN_QUERY, &t)) {
        el = TokenIsElevated(t);
        CloseHandle(t);
    }
    CloseHandle(p);
    return el;
}

// Raw Input ist blockiert, wenn das aktive Fenster (oder das unter dem Zeiger) höhere Rechte hat
[[maybe_unused]] static bool RawInputLikelyBlocked(POINT pt) {
    static const bool selfElevated = [] {
        HANDLE t = nullptr;
        bool e = false;
        if (OpenProcessToken(GetCurrentProcess(), TOKEN_QUERY, &t)) { e = TokenIsElevated(t); CloseHandle(t); }
        return e;
    }();
    if (selfElevated) return false;
    static ULONGLONG lastT = 0;
    static bool lastV = false;
    ULONGLONG now = GetTickCount64();
    if (now - lastT < 100) return lastV;
    lastT = now;
    HWND under = WindowFromPoint(pt);
    if (under) under = GetAncestor(under, GA_ROOT);
    lastV = IsWindowElevated(GetForegroundWindow()) || IsWindowElevated(under);
    return lastV;
}

void EdgePollTick() {
    if (!g_rawOn || g_s.edgePush <= 0) return;
    SharedRaw::Ensure(g_hwnd);  // z. B. wenn die Dock-Mod entladen wurde
    POINT pt;
    if (!GetCursorPos(&pt)) return;
    double now = NowMs();
    bool moved = pt.x != g_pollPt.x || pt.y != g_pollPt.y;
    g_pollPt = pt;

    // Zeiger bewegt sich, aber es kommt kein WM_INPUT → Raw Input ist blockiert
    if (moved && now - g_lastRawMs > 120.0) g_rawBlind = true;

    BarWin* edge = FindEdgeBar(pt);
    if (!edge) {
        g_edgeBar = nullptr;
        g_edgePressure = 0;
        return;
    }
    // Normaler Weg (Raw Input funktioniert) läuft über HandleRawMouse. Das Polling zählt NUR, wenn
    // Raw Input nachweislich blockiert ist (Zeiger bewegt sich, aber kein WM_INPUT). Sonst würden
    // beide Wege auf denselben Druck addieren und die Schwelle wäre bei Admin-Fenstern viel zu niedrig.
    if (!g_rawBlind) return;
    if (edge != g_edgeBar) {
        g_edgeBar = edge;
        g_edgePressure = 0;
        g_edgeT = now;
        return;
    }
    double dt = now - g_edgeT;
    g_edgeT = now;
    if (dt > 50.0) dt = 50.0;
    // Ohne Maus-Counts zählt nur die Verweildauer am Rand. Ein echter Druck von N Counts dauert
    // bei normalem Tempo (~500 Counts/s) etwa 2 ms pro Stärkepunkt → gleiche Schwelle wie sonst.
    // Eine Bewegung vom Rand weg setzt den Druck zurück (FindEdgeBar liefert dann nullptr).
    g_edgePressure += dt;
    if (g_edgePressure >= 80.0 + 2.0 * (double)g_s.edgePush) {
        g_edgePressure = 0;
        g_edgeBar = nullptr;
        RevealBar(edge);
    }
}

// Mausbewegung am Rand (nur solange eine Leiste ausgeblendet und edgePush > 0 ist). Sie kommt
// entweder aus dem eigenen Raw Input oder – hält die Dock-Mod die Registrierung – von ihr
// weitergereicht (siehe SharedRaw).
void HandleRawMove(USHORT flags, LONG dy) {
    if (!g_rawOn || g_s.edgePush <= 0) return;
    g_lastRawMs = NowMs();  // Raw Input kommt an → kein UIPI-Problem
    g_rawBlind = false;
    POINT pt;
    if (!GetCursorPos(&pt)) return;
    BarWin* edge = FindEdgeBar(pt);
    double now = NowMs();
    if (!edge) {
        g_edgeBar = nullptr;
        g_edgePressure = 0;
        return;
    }
    if (edge != g_edgeBar) {  // Rand gerade erst erreicht: der Anlauf zählt nicht, nur das Weiterdrücken
        g_edgeBar = edge;
        g_edgePressure = 0;
        g_edgeT = now;
        return;
    }
    double dt = now - g_edgeT;
    g_edgeT = now;
    double thr = (double)g_s.edgePush;
    g_edgePressure -= dt * thr / 1000.0;  // Druck lässt nach, wenn man nicht weiterdrückt
    if (g_edgePressure < 0) g_edgePressure = 0;

    if (flags & MOUSE_MOVE_ABSOLUTE)
        g_edgePressure += (dt < 50.0 ? dt : 50.0) * 0.25;  // absolute Geräte (RDP …): Verweilen am Rand zählt zeitbasiert
    else if (dy < 0)
        g_edgePressure += (double)(-dy);  // Bewegung nach oben gegen den Rand
    else if (dy > 0)
        g_edgePressure = 0;  // Zeiger bewegt sich vom Rand weg

    if (g_edgePressure >= thr) {
        g_edgePressure = 0;
        g_edgeBar = nullptr;
        RevealBar(edge);  // sofort einblenden
    }
}

// WM_INPUT: diese Mod hält die Raw-Input-Registrierung der Maus
void HandleRawMouse(HRAWINPUT hri) {
    RAWMOUSE m;
    if (!SharedRaw::ReadMouse((LPARAM)hri, m)) return;
    SharedRaw::Forward(m);  // die Dock-Mod braucht die Bewegung vielleicht auch
    HandleRawMove(m.usFlags, m.lLastY);
    SharedRaw::IdleCheck(g_hwnd);  // braucht sie niemand mehr: Registrierung freigeben
}

// Auslöse-Streifen (nur bei Stärke 0): Berühren des Rands blendet die Leiste ohne Verzögerung ein
LRESULT CALLBACK TrigProc(HWND h, UINT msg, WPARAM wp, LPARAM lp) {
    switch (msg) {
    case WM_MOUSEACTIVATE:
        return MA_NOACTIVATE;
    case WM_ERASEBKGND:
        if (!BarOfTrigger(h)) {  // Vorhang: schwarz füllen (der Auslöse-Streifen bleibt unbemalt)
            RECT rc;
            GetClientRect(h, &rc);
            FillRect((HDC)wp, &rc, (HBRUSH)GetStockObject(BLACK_BRUSH));
        }
        return 1;
    case WM_NCHITTEST:
        if (!BarOfTrigger(h)) return HTTRANSPARENT;
        break;
    case WM_MOUSEMOVE:
        RevealBar(BarOfTrigger(h));
        return 0;
    }
    return DefWindowProcW(h, msg, wp, lp);
}

// Nach ABM_REMOVE gibt Windows den Streifen zwar frei, manche Fenster bleiben aber an der alten
// Position stehen (Lücke mit Hintergrundbild). Solche Fenster werden hier in den freien Bereich geschoben.
// Fenster mit Administratorrechten kann der (nicht erhöhte) Explorer weder verschieben noch
// anschreiben (UIPI). Erkennung: Prozess-Token lässt sich nicht öffnen.
static bool IsElevatedWindow(HWND w) {
    DWORD pid = 0;
    GetWindowThreadProcessId(w, &pid);
    HANDLE ph = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
    if (!ph) return true;
    HANDLE tok = nullptr;
    bool elevated = false;
    if (!OpenProcessToken(ph, TOKEN_QUERY, &tok)) elevated = true;
    else {
        TOKEN_ELEVATION te{};
        DWORD n = 0;
        if (GetTokenInformation(tok, TokenElevation, &te, sizeof(te), &n)) elevated = te.TokenIsElevated != 0;
        CloseHandle(tok);
    }
    CloseHandle(ph);
    return elevated;
}

// Arbeitsbereich neu setzen: Windows ordnet dann ALLE maximierten Fenster selbst neu an,
// auch solche mit Administratorrechten. Zweistufig, damit sich der Wert wirklich ändert;
// der schwarze Vorhang verdeckt den kurzen Zwischenschritt.
static void NudgeWorkArea(const RECT& wa) {
    RECT t = wa;
    t.bottom -= 1;
    SystemParametersInfoW(SPI_SETWORKAREA, 0, &t, SPIF_SENDCHANGE);
    RECT r = wa;
    SystemParametersInfoW(SPI_SETWORKAREA, 0, &r, SPIF_SENDCHANGE);
}

BOOL CALLBACK FixGapProc(HWND w, LPARAM) {
    if (!IsValidAutoHideMaxWindow(w) || IsHungAppWindow(w)) return TRUE;
    MONITORINFOEXW mi;
    mi.cbSize = sizeof(mi);
    if (!GetMonitorInfoW(MonitorFromWindow(w, MONITOR_DEFAULTTONEAREST), &mi)) return TRUE;
    BarWin* bar = nullptr;
    for (auto b : g_bars)
        if (b->device == mi.szDevice) bar = b;
    if (!bar || !bar->hidden) return TRUE;
    RECT fb{}, wr{};
    if (FAILED(DwmGetWindowAttribute(w, DWMWA_EXTENDED_FRAME_BOUNDS, &fb, sizeof(fb))) || !GetWindowRect(w, &wr))
        return TRUE;
    bool elevated = IsElevatedWindow(w);
    if (bar->peek) return TRUE;  // Overlay: Fenster werden nicht verschoben
    int gap = fb.top - mi.rcWork.top;
    if (gap <= 2) return TRUE;
    if (elevated) {
        CurtainShow(bar, 900);  // Lücke schwarz überdecken, bis Windows das Fenster angepasst hat
        NudgeWorkArea(mi.rcWork);
    } else {
        PostMessageW(w, WM_SETTINGCHANGE, SPI_SETWORKAREA, 0);
        // sichtbare Lücke oben → Fenster um genau diese Höhe nach oben erweitern
        SetWindowPos(w, nullptr, wr.left, wr.top - gap, wr.right - wr.left, wr.bottom - wr.top + gap,
                     SWP_NOZORDER | SWP_NOACTIVATE | SWP_ASYNCWINDOWPOS);
    }
    return TRUE;
}

void FixMaxGaps() { EnumWindows(FixGapProc, 0); }

// Einzelne Leiste ein-/ausblenden. Tut nichts, wenn sich der Zustand nicht ändert.
void SetBarHidden(BarWin* b, bool hide) {
    if (!b || !b->hwnd || b->hidden == hide) return;
    HWND h = b->hwnd;
    if (hide) {
        QuiesceBar(h);
        b->sliding = false;       // vorherige Animation abbrechen
        b->slideHideAtEnd = false;
        b->slideOff = 0;
        SetWindowRgn(h, nullptr, FALSE);
        b->hidden = true;
        b->peek = false;
        BeginVeil(b);             // erst Vorhang + schwarze Leiste, dann Platz freigeben
        AppBarUnregister(h);
        EnsureTrigger(b);
        SetTimer(g_hwnd, TIMER_GAP, 16, nullptr);
    } else {
        if (b->trig) {
            DestroyWindow(b->trig);
            b->trig = nullptr;
        }
        b->sliding = false;
        b->slideHideAtEnd = false;
        b->hidden = false;
        b->veil = false;
        b->peek = false;
        b->peekOutside = 0;
        CurtainShow(b, 700);       // окно опускается: закрываем возможную щель чёрным занавесом
        AppBarRegister(h);         // peek не регистрируется как AppBar, поэтому регистрация нужна один раз
        PositionAppBar(h);
        ApplyAccent(h);
        SetWindowPos(h, BarZOrder(), 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
        RECT wr{};
        GetWindowRect(h, &wr);
        int start = IsWindowVisible(h) ? b->slideOff : -(wr.bottom - wr.top);
        b->slideOff = start;
        SlideApply(b);
        ShowWindow(h, SW_SHOWNOACTIVATE);
        Render(h);
        if (start < 0) SlideTo(b, 0, 200, false);
    }
    SyncEdgePush();
}

// Rand-Streifen (nur Stärke 0) und Raw-Input-Registrierung an die Einstellungen anpassen
void UpdateTriggers() {
    for (auto b : g_bars) {
        bool want = b->hidden && !b->peek && g_s.edgePush <= 0;
        if (want) EnsureTrigger(b);
        else if (b->trig) {
            DestroyWindow(b->trig);
            b->trig = nullptr;
        }
    }
    SyncEdgePush();
}

// Größen-/Positionsänderungen des maximierten Fensters. Der Hook muss auf den
// Thread von g_agMaxWnd zeigen, nicht nur auf den aktuellen Vordergrund-Thread: Das
// maximierte Fenster kann inzwischen im Hintergrund liegen.
void CALLBACK LocEventProc(HWINEVENTHOOK, DWORD, HWND w, LONG idObject, LONG idChild, DWORD, DWORD) {
    if (idObject != OBJID_WINDOW || idChild != 0 || !w || !g_hwnd) return;
    if (w != g_agMaxWnd && w != g_agFg) return;
    UpdateAutoHideState();  // maximiert/wiederhergestellt/minimiert: sofort umschalten
}

void SyncLocationHook() {
    DWORD pid = 0, tid = 0;
    HWND target = nullptr;
    if (g_s.autoHideMaximized || g_s.blackOnMax) {
        // Auch das aktuelle (noch nicht maximierte) Fenster beobachten, sonst wird ein
        // erneutes Maximieren nach dem Wiederherstellen nie bemerkt.
        target = g_agMaxWnd ? g_agMaxWnd : g_agFg;
        if (target && (IsTaskbarWindow(target) ||
                       GetWindowThreadProcessId(target, nullptr) == GetCurrentThreadId()))
            target = nullptr;
    }
    if (target && IsWindow(target)) tid = GetWindowThreadProcessId(target, &pid);

    if (g_locHook && tid == g_locThread) return;
    if (g_locHook) {
        UnhookWinEvent(g_locHook);
        g_locHook = nullptr;
    }
    g_locThread = 0;
    if (!tid) return;

    g_locHook = SetWinEventHook(EVENT_OBJECT_LOCATIONCHANGE, EVENT_OBJECT_LOCATIONCHANGE, nullptr,
                                LocEventProc, pid, tid, WINEVENT_OUTOFCONTEXT);
    if (g_locHook) g_locThread = tid;
}

// Zentrale Stelle: gewünschten Zustand pro Leiste bestimmen und nur bei Änderung umschalten.
// Aufgerufen bei Vordergrundwechsel, Fenster-Statusänderung, Einstellungsänderung,
// Monitor-Änderung und beim Start.
void UpdateAutoHideState() {
    PERF();
    if (!g_hwnd) return;
    {   // coalesce event bursts (EVENT_OBJECT_LOCATIONCHANGE floods from fullscreen apps/games)
        static ULONGLONG s_last = 0;
        ULONGLONG now = GetTickCount64();
        if (now - s_last < 50) {
            SetTimer(g_hwnd, TIMER_AUTOHIDE, 60, nullptr);
            return;
        }
        s_last = now;
    }
    std::vector<std::wstring> devs = MaximizedMonitorDevices();
    SyncLocationHook();
    for (auto b : g_bars) {
        bool onMax = ShouldHideOnDevice(devs, b->device);
        SetBarHidden(b, g_s.autoHideMaximized && onMax);
        bool blackNow = g_s.blackOnMax && onMax;
        if (b->maxed != blackNow) {
            b->maxed = blackNow;
            ApplyAccent(b->hwnd);
            Render(b->hwnd);
        }
    }
    // Sicherheitsnetz: Manche Übergänge (Fenster schließt sich oder geht in den Tray, virtueller
    // Desktop-Wechsel, Maximieren eines Hintergrundfensters) lösen keinen Hook-Event aus, den wir
    // sehen. Solange die Funktion aktiv ist, wird der Zustand daher kurz zyklisch neu bewertet.
    if (g_s.autoHideMaximized || g_s.blackOnMax) SetTimer(g_hwnd, TIMER_AUTOHIDE, 250, nullptr);
    else KillTimer(g_hwnd, TIMER_AUTOHIDE);
}

// Kurzer Einmal-Timer (kein Dauer-Polling): fängt Übergänge ab, die erst nach dem
// Vordergrund-Ereignis fertig werden (Minimieren per Taskleiste, Fenster schließt sich …).
void ScheduleAutoHideCheck() {
    if (g_hwnd && (g_s.autoHideMaximized || g_s.blackOnMax)) SetTimer(g_hwnd, TIMER_AUTOHIDE, 1, nullptr);
}

void CALLBACK WinEventProc(HWINEVENTHOOK, DWORD, HWND w, LONG, LONG, DWORD, DWORD) {
    PERF();
    if (!w || !g_hwnd) return;
    // Eigene Fenster (Menüs, Einstellungen, Dialoge) ignorieren.
    if (GetWindowThreadProcessId(w, nullptr) == GetCurrentThreadId()) return;

    // Taskbar and transient Shell windows are intermediate foreground targets.
    // Ignore them completely. This is important for minimizing a maximized window
    // and for Alt+Tab: changing the bar state for these intermediate targets causes
    // a visible show/hide flash.
    if (IsStartMenuWindow(w)) {
        for (auto b : g_bars) RevealBar(b);  // no-op for bars that aren't hidden
        return;
    }
    if (IsTaskbarWindow(w) || IsTransientShellUi(w))
        return;

    // Focus can land on a child control. The menu belongs to the root top-level window,
    // so normalize to that HWND before probing/hiding the native menu bar.
    HWND menuHost = GetAncestor(w, GA_ROOT);
    if (menuHost && IsWindow(menuHost)) w = menuHost;
    g_lastFg = w;
    // Native menus are detached in the owning process; Explorer only reads
    // the HMENU published asynchronously by that process.
    g_appName = IsExplorerWindow(w) ? std::wstring(L"Explorer") : GetAppName(w);
    UpdateAppMenuTitles(w);
    g_agFg = w;

    // Every real application foreground change is handled immediately.
    // Do NOT debounce normal windows: that makes the menu bar feel slow.
    // Taskbar/Shell intermediate targets were filtered above, so the state change
    // here is both instant and free of the old one-frame show/hide flash.
    UpdateAutoHideState();

    RenderAll();
}

void ShowContextMenu(HWND h) {
    ClosePopup();
    POINT pt;
    GetCursorPos(&pt);
    HMENU m = CreatePopupMenu();
    AppendMenuW(m, MF_STRING, 1, T(L"Menüleiste einstellen…"));
    AppendMenuW(m, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(m, MF_STRING, 2, T(L"Task-Manager"));
    AppendMenuW(m, MF_STRING, 3, T(L"Windows-Einstellungen"));
    SetForegroundWindow(h);
    int cmd = TrackPopupMenu(m, TPM_RETURNCMD | TPM_RIGHTBUTTON | TPM_TOPALIGN | TPM_LEFTALIGN,
                             pt.x, pt.y, 0, h, nullptr);
    PostMessageW(h, WM_NULL, 0, 0);
    DestroyMenu(m);
    switch (cmd) {
    case 1: ShowSettings(); break;
    case 2: Run(L"taskmgr.exe"); break;
    case 3: OpenUri(L"ms-settings:"); break;
    }
}

// Medien-Tasten der Leiste
bool IsMediaAct(Action a) { return a == ACT_MEDIA_PREV || a == ACT_MEDIA_PLAY || a == ACT_MEDIA_NEXT; }

bool HandleMediaClick(Action a) {
    if (!IsMediaAct(a)) return false;
    ClosePopup();
    WORD vk = a == ACT_MEDIA_PREV ? VK_MEDIA_PREV_TRACK
            : a == ACT_MEDIA_NEXT ? VK_MEDIA_NEXT_TRACK : VK_MEDIA_PLAY_PAUSE;
    PressCombo({vk});
    if (a == ACT_MEDIA_PLAY) {  // Symbol sofort umschalten, der echte Zustand folgt nach kurzer Zeit
        ULONGLONG now = GetTickCount64();
        if (g_st.playing) { g_st.playing = false; g_st.lastSound = 0; }
        else { g_st.playing = true; g_st.lastSound = now; g_st.lastPlay = now; }
        g_st.holdUntil = now + 1500;
        RenderAll();
    }
    return true;
}

// Verhalten ohne eigene Menüs (Windows-Flyouts)
void LegacyAction(HWND h, Action a) {
    switch (a) {
    case ACT_LOGO:    PressCombo({VK_LWIN}); break;
    case ACT_CLOCK:   PressCombo({VK_LWIN, 'N'}); break;
    case ACT_BATTERY:
    case ACT_WIFI:
    case ACT_OUTPUT:
    case ACT_VOLUME:  PressCombo({VK_LWIN, 'A'}); break;
    case ACT_SYSTEM:  Run(L"taskmgr.exe"); break;
    case ACT_KBD:     PressCombo({VK_LWIN, VK_SPACE}); break;
    case ACT_SEARCH:  PressCombo({VK_LWIN, 'S'}); break;
    case ACT_CONTROL: PressCombo({VK_LWIN, 'A'}); break;
    case ACT_BLUETOOTH: OpenUri(L"ms-settings:bluetooth"); break;
    case ACT_TRAY:
        // Win+B fokussiert den Pfeil "Ausgeblendete Symbole", Enter öffnet ihn
        PressCombo({VK_LWIN, 'B'});
        SetTimer(g_hwnd, TIMER_TRAY, 150, nullptr);
        break;
    default: break;
    }
}

// ---------- eine Leiste pro Monitor ----------
LRESULT CALLBACK BarProc(HWND h, UINT msg, WPARAM wp, LPARAM lp) {
    switch (msg) {
    case WM_CREATE:
        // Die AppBar-Anmeldung (ABM_NEW) erfolgt in CreateBar() über AppBarRegister(), damit eine
        // Leiste, die schon ausgeblendet startet, nie Platz reserviert.
        return 0;
    case WM_PAINT: {
        PAINTSTRUCT ps;
        BeginPaint(h, &ps);
        EndPaint(h, &ps);
        return 0;
    }
    case WM_ERASEBKGND:
        return 1;
    case WM_MOUSEACTIVATE:
        return MA_NOACTIVATE;
    case WM_TIMER:
        if (wp == TIMER_HOVER) {
            // Maus ist lange genug über einem Bereich → Menü öffnen
            KillTimer(h, TIMER_HOVER);
            POINT pt;
            GetCursorPos(&pt);
            ScreenToClient(h, &pt);
            RECT cr;
            GetClientRect(h, &cr);
            const Hit* hit = PtInRect(&cr, pt) ? HitAt(h, pt.x) : nullptr;
            if (!g_popup && hit && hit->act == g_hoverAct) {
                g_menuIdx = hit->idx;
                OpenPopup(h, hit->act, hit->l, hit->r);
            }
        }
        return 0;
    case WM_LBUTTONUP: {
        const Hit* hit = HitAt(h, (short)LOWORD(lp));
        Action a = hit ? hit->act : ACT_NONE;
        if (HandleMediaClick(a)) return 0;
        if (!g_s.customMenus && !(g_s.hideNativeMenus && a == ACT_APPMENU)) {
            LegacyAction(h, a);
            return 0;
        }
        if (a == ACT_SEARCH) {  // Suche hat kein Menü
            ClosePopup();
            PressCombo({VK_LWIN, 'S'});
            return 0;
        }
        if (a == ACT_NONE || (g_popup && g_popupAct == a && g_popupBar == h && g_menuIdx == hit->idx)) {
            ClosePopup();
            return 0;
        }
        g_menuIdx = hit->idx;
        OpenPopup(h, a, hit->l, hit->r);
        return 0;
    }
    case WM_MOUSEMOVE: {
        if (!g_barTracking) {
            TRACKMOUSEEVENT t{sizeof(t), TME_LEAVE, h, 0};
            TrackMouseEvent(&t);
            g_barTracking = true;
        }
        const Hit* hit = HitAt(h, (short)LOWORD(lp));
        Action a = hit ? hit->act : ACT_NONE;
        if (g_popup) {
            // Nur im Überfahren-Modus wechselt ein offenes Menü beim Drüberfahren
            if (g_s.menuOnHover && g_dragRow < 0 && a != ACT_NONE && a != ACT_SEARCH && !IsMediaAct(a) &&
                (a != g_popupAct || g_popupBar != h || hit->idx != g_menuIdx)) {
                g_menuIdx = hit->idx;
                OpenPopup(h, a, hit->l, hit->r);
            }
        } else if ((g_s.customMenus || (g_s.hideNativeMenus && a == ACT_APPMENU)) &&
                   g_s.menuOnHover && a != g_hoverAct) {
            g_hoverAct = a;
            KillTimer(h, TIMER_HOVER);
            if (a != ACT_NONE && a != ACT_SEARCH && !IsMediaAct(a)) SetTimer(h, TIMER_HOVER, 200, nullptr);
        }
        return 0;
    }
    case WM_MOUSELEAVE:
        g_barTracking = false;
        g_hoverAct = ACT_NONE;
        KillTimer(h, TIMER_HOVER);
        return 0;
    case WM_RBUTTONUP:
        ShowContextMenu(h);
        return 0;
    case WM_MBUTTONUP:
        if (HitTest(h, (short)LOWORD(lp)) == ACT_VOLUME) {
            ToggleMute();
            Refresh();
        }
        return 0;
    case WM_MOUSEWHEEL: {
        POINT pt{(short)LOWORD(lp), (short)HIWORD(lp)};
        ScreenToClient(h, &pt);
        if (HitTest(h, pt.x) == ACT_VOLUME) {
            ChangeVolume(GET_WHEEL_DELTA_WPARAM(wp) > 0 ? 0.02f : -0.02f);
            Refresh();
        }
        return 0;
    }
    case WM_APPBAR_CB:
        if (wp == ABN_POSCHANGED) {
            PositionAppBar(h);
            Render(h);
        } else if (wp == ABN_FULLSCREENAPP) {
            SetWindowPos(h, lp ? HWND_BOTTOM : HWND_TOPMOST, 0, 0, 0, 0,
                         SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
        }
        return 0;
    case WM_DPICHANGED:
        PositionAppBar(h);
        Render(h);
        return 0;
    case WM_DESTROY: {
        KillTimer(h, TIMER_HOVER);
        APPBARDATA abd{sizeof(abd)};
        abd.hWnd = h;
        SHAppBarMessage(ABM_REMOVE, &abd);
        return 0;
    }
    }
    return DefWindowProcW(h, msg, wp, lp);
}

BarWin* CreateBar(const MonInfo& m) {
    BarWin* b = new BarWin;
    b->device = m.device;
    g_bars.push_back(b);
    b->hwnd = CreateWindowExW(WS_EX_TOOLWINDOW | WS_EX_TOPMOST | WS_EX_NOACTIVATE | WS_EX_LAYERED,
                              kClassName, L"", WS_POPUP, m.rc.left, m.rc.top, 100, 28,
                              nullptr, nullptr, (HINSTANCE)&__ImageBase, nullptr);
    if (!b->hwnd) {
        g_bars.pop_back();
        delete b;
        return nullptr;
    }
    // Startzustand: soll die Leiste gleich ausgeblendet sein, wird sie gar nicht erst angemeldet
    // oder angezeigt (kein kurzes Aufblitzen).
    {
        bool onMax = ShouldHideOnDevice(MaximizedMonitorDevices(), b->device);
        b->hidden = g_s.autoHideMaximized && onMax;
        b->maxed = g_s.blackOnMax && onMax;
    }
    if (!b->hidden) AppBarRegister(b->hwnd);
    else EnsureTrigger(b);
    PositionAppBar(b->hwnd);  // bei ausgeblendeten Leisten: nur verschieben, keine AppBar-Aufrufe
    {
        BOOL off = TRUE;  // DWMWA_TRANSITIONS_FORCEDISABLED: Ein-/Ausblenden ohne Fade-Animation
        DwmSetWindowAttribute(b->hwnd, 3, &off, sizeof(off));
    }
    ApplyAccent(b->hwnd);
    if (!b->hidden) ShowWindow(b->hwnd, SW_SHOWNOACTIVATE);
    Render(b->hwnd);          // bei ausgeblendeten Leisten ein No-op; visible bars render after show
    return b;
}

void DestroyBar(BarWin* b) {
    if (g_popup && g_popupBar == b->hwnd) ClosePopup();
    for (size_t i = 0; i < g_bars.size(); i++)
        if (g_bars[i] == b) { g_bars.erase(g_bars.begin() + i); break; }
    if (g_cur == b) g_cur = nullptr;
    if (b->trig) DestroyWindow(b->trig);
    if (b->curtain) DestroyWindow(b->curtain);
    if (b->hwnd) DestroyWindow(b->hwnd);
    b->renderBlack.Reset();
    b->renderWhite.Reset();
    delete b;
}

// Leisten passend zur Monitor-Auswahl anlegen bzw. entfernen
void SyncBars() {
    PERF();
    std::vector<MonInfo> mons = ListMonitors();
    if (mons.empty()) return;
    std::vector<MonInfo> targets;
    if (g_s.monitor == L"all") {
        targets = mons;
    } else {
        for (auto& m : mons)
            if (m.device == g_s.monitor) targets.push_back(m);
        if (targets.empty())  // "primary" oder Monitor nicht angeschlossen
            for (auto& m : mons)
                if (m.primary) targets.push_back(m);
        if (targets.empty()) targets.push_back(mons[0]);
    }
    for (size_t i = g_bars.size(); i-- > 0;) {
        bool keep = false;
        for (auto& t : targets)
            if (t.device == g_bars[i]->device) keep = true;
        if (!keep) DestroyBar(g_bars[i]);
    }
    for (auto& t : targets) {
        bool have = false;
        for (auto b : g_bars)
            if (b->device == t.device) have = true;
        if (!have) CreateBar(t);
    }
}

// ---------- unsichtbares Steuerfenster (Timer, Systemmeldungen) ----------
LRESULT CALLBACK CtrlProc(HWND h, UINT msg, WPARAM wp, LPARAM lp) {
    if (msg == WM_TMB_NATIVE_MENU) {
        HWND target = (HWND)wp;
        HMENU menu = (HMENU)lp;
        if (target) {
            if (menu && IsWindow(target) && IsMenu(menu)) g_hiddenMenus[target] = menu;
            else g_hiddenMenus.erase(target);
            if (target == g_lastFg) {
                UpdateAppMenuTitles(target);
                RequestRender();
            }
        }
        return 0;
    }
    if (msg == SharedRaw::Msg()) {
        // Mausbewegung, von der Dock-Mod weitergereicht (siehe SharedRaw)
        if (wp == SharedRaw::kTakeOver) {
            if (g_rawOn) SharedRaw::Acquire(h);
        } else {
            HandleRawMove((USHORT)wp, (LONG)(short)HIWORD(lp));
        }
        return 0;
    }
    switch (msg) {
    case WM_TMB_RENDER:
        g_renderPending = false;
        RenderAll();
        return 0;
    case WM_TMB_STATUS:
        InterlockedExchange(&g_pollPosted, 0);
        ApplySlowStatus();
        if (BarSignature() != g_lastBarSig) RequestRender();
        if (g_popup && (g_popupAct == ACT_WIFI || g_popupAct == ACT_BLUETOOTH ||
                        g_popupAct == ACT_CONTROL || g_popupAct == ACT_SYSTEM)) {
            const ULONGLONG sig = PopupSignature();
            if (sig != g_lastPopupSig) {
                g_lastPopupSig = sig;
                g_lastPopupRefreshTick = GetTickCount64();
                PopupRefresh();
            }
        }
        return 0;
    case WM_TIMER:
        if (wp == TIMER_TICK) {
            Refresh();
            TickNativeMenus();
        } else if (wp == TIMER_TRAY) {
            KillTimer(h, TIMER_TRAY);
            PressCombo({VK_RETURN});
        } else if (wp == TIMER_KEYS) {
            KillTimer(h, TIMER_KEYS);
            if (!g_pendingKeys.empty()) PressKeys(g_pendingKeys);
            g_pendingKeys.clear();
        } else if (wp == TIMER_VEIL) {
            VeilTick();
        } else if (wp == TIMER_GAP) {
            KillTimer(h, TIMER_GAP);
            FixMaxGaps();
            static int s_retry = 0;  // Windows aktualisiert den Arbeitsbereich asynchron → gestaffelte Nachversuche
            static const UINT kGapDelay[] = {60, 200, 450};
            if (s_retry < 3) SetTimer(h, TIMER_GAP, kGapDelay[s_retry++], nullptr);
            else s_retry = 0;
        } else if (wp == TIMER_EDGE) {
            EdgePollTick();
        } else if (wp == TIMER_PEEK) {
            PeekTick();
        } else if (wp == TIMER_SLIDE) {
            SlideTick();
        } else if (wp == TIMER_AUTOHIDE) {
            UpdateAutoHideState();  // verwaltet den Timer selbst (zyklisch, solange aktiv)
        } else if (wp == TIMER_SYNC) {
            KillTimer(h, TIMER_SYNC);
            SyncBars();
            UpdateAutoHideState();  // Monitore geändert: maximiertes Fenster evtl. auf anderem Monitor
            UpdateTriggers();
            for (auto b : g_bars) PositionAppBar(b->hwnd);
            RenderAll();
        } else if (wp == TIMER_HOVERCLOSE) {
            // Überfahren-Modus: Menü schließen, wenn die Maus Leiste und Menü verlässt
            if (!g_popup || !g_s.menuOnHover || !g_popupBar) {
                KillTimer(h, TIMER_HOVERCLOSE);
                return 0;
            }
            if (g_dragRow >= 0) {
                g_outsideSince = 0;
                return 0;
            }
            POINT pt;
            GetCursorPos(&pt);
            RECT pr, br;
            GetWindowRect(g_popup, &pr);
            GetWindowRect(g_popupBar, &br);
            int m = MulDiv(10, ScaledDpi(g_popupBar), 96);
            RECT zone = pr;
            InflateRect(&zone, m, m);
            RECT gap{pr.left, br.bottom, pr.right, pr.top};
            bool inside = PtInRect(&zone, pt) || PtInRect(&br, pt) || PtInRect(&gap, pt);
            if (inside) g_outsideSince = 0;
            else if (!g_outsideSince) g_outsideSince = GetTickCount64();
            else if (GetTickCount64() - g_outsideSince > 400) ClosePopup();
        }
        return 0;
    case WM_POWERBROADCAST:
        if (wp == PBT_POWERSETTINGCHANGE && lp) {
            auto* ps = (POWERBROADCAST_SETTING*)lp;
            if (ps->DataLength >= sizeof(DWORD)) {
                DWORD v = *(DWORD*)ps->Data;
                if (IsEqualGUID(ps->PowerSetting, kGuidPowerSaving)) g_saverNotif[0] = v != 0;
                else if (IsEqualGUID(ps->PowerSetting, kGuidEnergySaver)) g_saverNotif[1] = v != 0;
                UpdateStatus();
                RequestRender();
            }
        } else if (wp == PBT_APMPOWERSTATUSCHANGE || wp == PBT_APMRESUMEAUTOMATIC) {
            UpdateStatus();
            RequestRender();
            if (wp == PBT_APMRESUMEAUTOMATIC) PollKick();  // nach dem Aufwachen WLAN/BT neu lesen
        }
        return TRUE;
    case WM_HOTKEY:
        if (wp == HOTKEY_OUTPUT) CycleOutputDevice();
        return 0;
    case WM_CYCLE_OUTPUT:
        CycleOutputDevice();
        return 0;
    case WM_TOUCHPAD_TOGGLE: {
        ToggleTouchpad();
        bool on = TouchpadIsOn();
        ShowOutputOsd(8, on ? T(L"Touchpad ein") : T(L"Touchpad aus"), 0, 0);
        if (g_popup) PopupRefresh();
        return 0;
    }
    case WM_INPUT:
        HandleRawMouse((HRAWINPUT)lp);
        break;  // DefWindowProc räumt die Raw-Input-Daten auf
    case WM_SETTINGCHANGE:
        if (wp == SPI_SETDESKWALLPAPER) {
            MarkWallDirty();
            RenderAll();
        }
        // Windows wechselt zwischen hell und dunkel
        if (lp && !wcscmp((LPCWSTR)lp, L"ImmersiveColorSet") && g_s.theme == THEME_SYSTEM) {
            ResolveTheme();
            for (auto b : g_bars) ApplyAccent(b->hwnd);
            if (g_popup) ApplyPopupAccent(g_popup);
            RenderAll();
            PopupRefresh();
            if (g_settingsWnd) PostMessageW(g_settingsWnd, WM_SETTINGS_REBUILD, 0, 0);
        }
        return 0;
    case WM_DISPLAYCHANGE:
        // Monitor angesteckt/abgesteckt/umgestellt – kurz warten, bis Windows fertig ist
        SetTimer(h, TIMER_SYNC, 400, nullptr);
        return 0;
    case WM_DESTROY:
        ShowAllNativeMenus();  // native Menüleisten aller Apps wiederherstellen
        for (auto& n : g_psn) if (n) { UnregisterPowerSettingNotification(n); n = nullptr; }
        if (g_hotkeyReg) { UnregisterHotKey(h, HOTKEY_OUTPUT); g_hotkeyReg = false; }
        if (g_kbHook) { UnhookWindowsHookEx(g_kbHook); g_kbHook = nullptr; }
        StopEdgePush();
        SharedRaw::Shutdown(h);  // übergibt die Registrierung ggf. an die Dock-Mod
        ClosePopup();
        if (g_osd) { DestroyWindow(g_osd); g_osd = nullptr; }
        if (g_settingsWnd) DestroyWindow(g_settingsWnd);
        KillTimer(h, TIMER_TICK);
        while (!g_bars.empty()) DestroyBar(g_bars.back());
        for (HFONT* f : {&g_font, &g_fontBold, &g_iconFont, &g_fontBig, &g_iconSmall, &g_fontSmall})
            if (*f) { DeleteObject(*f); *f = nullptr; }
        g_fontDpi = 0;
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProcW(h, msg, wp, lp);
}

DWORD WINAPI BarThread(LPVOID) {
    // Nur im Explorer-Prozess laufen, dem die Taskleiste gehört
    HWND tray = nullptr;
    for (int i = 0; i < 240 && !tray; i++) {
        tray = FindWindowW(L"Shell_TrayWnd", nullptr);
        if (!tray && WaitForSingleObject(g_stop, 250) == WAIT_OBJECT_0) return 0;
    }
    if (!tray) return 0;
    DWORD pid = 0;
    GetWindowThreadProcessId(tray, &pid);
    if (pid != GetCurrentProcessId()) return 0;
    g_trayWnd = tray;

    CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    ULONG_PTR gdipToken = 0;
    Gdiplus::GdiplusStartupInput gdipInput;
    Gdiplus::GdiplusStartup(&gdipToken, &gdipInput, nullptr);
    CoCreateInstance(kCLSID_MMDeviceEnumerator, nullptr, CLSCTX_ALL,
                     kIID_IMMDeviceEnumerator, (void**)&g_audioEnum);

    INITCOMMONCONTROLSEX icc{sizeof(icc), ICC_BAR_CLASSES | ICC_STANDARD_CLASSES};
    InitCommonControlsEx(&icc);

    HINSTANCE inst = (HINSTANCE)&__ImageBase;
    WNDCLASSEXW wc{sizeof(wc)};
    wc.lpfnWndProc = BarProc;
    wc.hInstance = inst;
    wc.lpszClassName = kClassName;
    wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    RegisterClassExW(&wc);

    WNDCLASSEXW sc{sizeof(sc)};
    sc.lpfnWndProc = SettingsProc;
    sc.hInstance = inst;
    sc.lpszClassName = kSettingsClass;
    sc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    sc.hbrBackground = GetSysColorBrush(COLOR_WINDOW);
    sc.hIcon = LoadIconW(nullptr, IDI_APPLICATION);
    RegisterClassExW(&sc);

    WNDCLASSEXW cw{sizeof(cw)};
    cw.lpfnWndProc = CtrlProc;
    cw.hInstance = inst;
    cw.lpszClassName = kCtrlClass;
    RegisterClassExW(&cw);

    WNDCLASSEXW pc{sizeof(pc)};
    pc.style = CS_DBLCLKS;
    pc.lpfnWndProc = PopupProc;
    pc.hInstance = inst;
    pc.lpszClassName = kPopupClass;
    pc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    RegisterClassExW(&pc);

    WNDCLASSEXW oc{sizeof(oc)};  // Umschalt-Anzeige
    oc.lpfnWndProc = OsdProc;
    oc.hInstance = inst;
    oc.lpszClassName = kOsdClass;
    oc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    RegisterClassExW(&oc);

    WNDCLASSEXW tc{sizeof(tc)};  // Auslöse-Streifen für das Einblenden per Maus
    tc.lpfnWndProc = TrigProc;
    tc.hInstance = inst;
    tc.lpszClassName = kTrigClass;
    tc.hbrBackground = (HBRUSH)GetStockObject(BLACK_BRUSH);
    RegisterClassExW(&tc);

    // unsichtbares Steuerfenster; die Leisten selbst legt SyncBars() an
    g_hwnd = CreateWindowExW(WS_EX_TOOLWINDOW, kCtrlClass, L"", WS_POPUP,
                             0, 0, 0, 0, nullptr, nullptr, inst, nullptr);
    if (g_hwnd) {
        g_hook = SetWinEventHook(EVENT_SYSTEM_FOREGROUND, EVENT_SYSTEM_FOREGROUND,
                                 nullptr, WinEventProc, 0, 0, WINEVENT_OUTOFCONTEXT);
        g_psn[0] = RegisterPowerSettingNotification(g_hwnd, &kGuidPowerSaving, DEVICE_NOTIFY_WINDOW_HANDLE);
        g_psn[1] = RegisterPowerSettingNotification(g_hwnd, &kGuidEnergySaver, DEVICE_NOTIFY_WINDOW_HANDLE);
        g_lastFg = GetForegroundWindow();
        g_agFg = IsTransientShellUi(g_lastFg) ? nullptr : g_lastFg;  // Startzustand fürs Auto-Ausblenden
        SyncNativeMenus(true);  // nur bekannten Zustand bereinigen; Prozess-Hooks erfassen Fenster selbst
        g_appName = GetAppName(g_lastFg);
        UpdateAppMenuTitles(g_lastFg);
        UpdateStatus();
        if (!StartStatusPoller(g_hwnd))
            Wh_Log(L"[Top Menu Bar] Could not start the background status poller; slow status items will remain unavailable");
        PublishPollDemand();
        PollKick();
        SyncBars();  // CreateBar() berücksichtigt den Auto-Ausblenden-Zustand schon beim Anlegen
        UpdateAutoHideState();  // installiert nur noch den Positions-Hook (Leisten sind bereits korrekt)
        UpdateTriggers();       // registriert Raw Input, falls beim Start schon eine Leiste ausgeblendet ist
        SyncHotkey();
        SetTimer(g_hwnd, TIMER_TICK, 500, nullptr);
        InstallTrayHook();
        if (WaitForSingleObject(g_stop, 0) == WAIT_OBJECT_0) PostMessageW(g_hwnd, WM_CLOSE, 0, 0);

        MSG msg;
        while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
            if (g_settingsWnd && IsDialogMessageW(g_settingsWnd, &msg)) continue;
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
    }

    StopStatusPoller();  // vor dem Zuruecksetzen von g_hwnd: der Poller postet an das Steuerfenster
    RemoveTrayHook();
    if (g_hook) { UnhookWinEvent(g_hook); g_hook = nullptr; }
    if (g_locHook) { UnhookWinEvent(g_locHook); g_locHook = nullptr; }
    g_locThread = 0;
    g_hwnd = nullptr;
    UnregisterClassW(kClassName, inst);
    UnregisterClassW(kSettingsClass, inst);
    UnregisterClassW(kPopupClass, inst);
    UnregisterClassW(kCtrlClass, inst);
    UnregisterClassW(kTrigClass, inst);
    UnregisterClassW(kOsdClass, inst);

    if (g_wlan) { WlanCloseHandle(g_wlan, nullptr); g_wlan = nullptr; }
    if (g_audioEndpoint) { g_audioEndpoint->Release(); g_audioEndpoint = nullptr; }
    if (g_audioDevice) { g_audioDevice->Release(); g_audioDevice = nullptr; }
    g_audioDeviceId.clear();
    if (g_audioEnum) { g_audioEnum->Release(); g_audioEnum = nullptr; }
    ReleaseLogoDrawSurface();
    g_logoMask.clear();
    g_logoSize = 0;
    if (gdipToken) Gdiplus::GdiplusShutdown(gdipToken);
    CoUninitialize();
    return 0;
}

// ======================================================================
// Per-application native-menu hooks
// ======================================================================
// The top bar itself lives in explorer.exe. Calling SetMenu on a foreign HWND
// from Explorer is not enough: the target application can call SetMenu again
// and its own GetMenu() calls would see NULL. Therefore this small part is also
// loaded into each target process and hooks that process' own USER32 calls.

namespace ProcessNativeMenus {

using SetMenuFn = BOOL (WINAPI*)(HWND, HMENU);
using GetMenuFn = HMENU (WINAPI*)(HWND);
using CreateWindowExWFn = HWND (WINAPI*)(DWORD, LPCWSTR, LPCWSTR, DWORD, int, int,
                                         int, int, HWND, HMENU, HINSTANCE, LPVOID);
using CreateWindowExAFn = HWND (WINAPI*)(DWORD, LPCSTR, LPCSTR, DWORD, int, int,
                                         int, int, HWND, HMENU, HINSTANCE, LPVOID);

static SetMenuFn g_setMenu = nullptr;
static GetMenuFn g_getMenu = nullptr;
static CreateWindowExWFn g_createWindowExW = nullptr;
static CreateWindowExAFn g_createWindowExA = nullptr;
static SRWLOCK g_lock = SRWLOCK_INIT;
static std::unordered_map<HWND, HMENU> g_menus;
static std::unordered_set<HWND> g_pendingNotify;
static HANDLE g_stop = nullptr;
static HANDLE g_ready = nullptr;
static HANDLE g_thread = nullptr;
static DWORD g_monitorThreadId = 0;
static HWINEVENTHOOK g_windowEventHook = nullptr;
static HWND g_lastControl = nullptr;
static thread_local HMENU g_pendingCreateMenu = nullptr;

// Thread message used to move WinEvent processing out of the callback.
static constexpr UINT WM_TMB_PROCESS_NATIVE_WINDOW_EVENT = WM_APP + 0x53B;

static bool IsCurrentProcessTopLevel(HWND w) {
    if (!w || !IsWindow(w)) return false;
    DWORD pid = 0;
    GetWindowThreadProcessId(w, &pid);
    if (pid != GetCurrentProcessId()) return false;
    LONG_PTR style = GetWindowLongPtrW(w, GWL_STYLE);
    LONG_PTR exStyle = GetWindowLongPtrW(w, GWL_EXSTYLE);
    if (style & WS_CHILD) return false;
    if (exStyle & WS_EX_TOOLWINDOW) return false;
    if (GetWindow(w, GW_OWNER)) return false;
    return true;
}

static bool FeatureEnabled() {
    if (g_sharedNativeMenuState) {
        return InterlockedCompareExchange(
            (volatile LONG*)&g_sharedNativeMenuState->enabled, 0, 0) != 0;
    }
    return Wh_GetIntValue(L"hideNativeMenus", 0) != 0 &&
           Wh_GetIntValue(L"appMenus", 1) != 0;
}

static bool CurrentProcessExcluded() {
    wchar_t listBuf[512] = L"";
    Wh_GetStringValue(L"hideExclude", listBuf, ARRAYSIZE(listBuf));
    std::wstring list = listBuf;
    if (list.empty()) return false;

    wchar_t path[MAX_PATH] = L"";
    GetModuleFileNameW(nullptr, path, ARRAYSIZE(path));
    const wchar_t* base = wcsrchr(path, L'\\');
    std::wstring exe = base ? base + 1 : path;
    if (exe.empty()) return false;
    std::wstring noExt = exe;
    if (noExt.size() > 4 && _wcsicmp(noExt.c_str() + noExt.size() - 4, L".exe") == 0)
        noExt.resize(noExt.size() - 4);

    size_t pos = 0;
    while (pos <= list.size()) {
        size_t end = list.find_first_of(L";,", pos);
        if (end == std::wstring::npos) end = list.size();
        std::wstring item = list.substr(pos, end - pos);
        size_t first = item.find_first_not_of(L" \t");
        size_t last = item.find_last_not_of(L" \t");
        if (first == std::wstring::npos) item.clear();
        else item = item.substr(first, last - first + 1);
        if (!item.empty() && (_wcsicmp(item.c_str(), exe.c_str()) == 0 ||
                              _wcsicmp(item.c_str(), noExt.c_str()) == 0))
            return true;
        if (end == list.size()) break;
        pos = end + 1;
    }
    return false;
}

static void RefreshFrame(HWND w) {
    if (!w || !IsWindow(w)) return;
    SetWindowPos(w, nullptr, 0, 0, 0, 0,
                 SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE |
                 SWP_NOOWNERZORDER | SWP_FRAMECHANGED | SWP_ASYNCWINDOWPOS);
    DrawMenuBar(w);
    RedrawWindow(w, nullptr, nullptr, RDW_INVALIDATE | RDW_FRAME | RDW_ALLCHILDREN);
}

static bool SendMenuToExplorer(HWND target, HMENU menu) {
    HWND control = FindWindowW(kCtrlClass, nullptr);
    if (!control) return false;
    // Async delivery avoids blocking an application's UI thread while it is
    // inside SetMenu/GetMenu. The monitor retries if posting fails.
    return PostMessageW(control, WM_TMB_NATIVE_MENU, (WPARAM)target, (LPARAM)menu) != FALSE;
}

static void NotifyExplorer(HWND target, HMENU menu) {
    if (!SendMenuToExplorer(target, menu)) {
        AcquireSRWLockExclusive(&g_lock);
        g_pendingNotify.insert(target);
        ReleaseSRWLockExclusive(&g_lock);
    } else {
        AcquireSRWLockExclusive(&g_lock);
        g_pendingNotify.erase(target);
        ReleaseSRWLockExclusive(&g_lock);
    }
}

static void RememberAlreadyDetached(HWND w, HMENU menu) {
    if (!menu || !IsMenu(menu) || !IsCurrentProcessTopLevel(w)) return;
    if (!FeatureEnabled() || CurrentProcessExcluded()) return;
    AcquireSRWLockExclusive(&g_lock);
    g_menus[w] = menu;
    ReleaseSRWLockExclusive(&g_lock);
    RefreshFrame(w);
    NotifyExplorer(w, menu);
    Wh_Log(L"[Top Menu Bar] Native menu %p withheld from HWND %p in PID %lu",
           menu, w, GetCurrentProcessId());
}

static void RememberAndDetach(HWND w, HMENU menu) {
    if (!menu || !IsMenu(menu) || !IsCurrentProcessTopLevel(w)) return;
    if (!FeatureEnabled() || CurrentProcessExcluded()) return;

    // Store before SetMenu(NULL), so GetMenu() from the application keeps
    // returning its original menu even after the visible menu bar is removed.
    AcquireSRWLockExclusive(&g_lock);
    g_menus[w] = menu;
    ReleaseSRWLockExclusive(&g_lock);

    if (!g_setMenu || !g_setMenu(w, nullptr)) {
        AcquireSRWLockExclusive(&g_lock);
        auto it = g_menus.find(w);
        if (it != g_menus.end() && it->second == menu) g_menus.erase(it);
        ReleaseSRWLockExclusive(&g_lock);
        return;
    }

    RefreshFrame(w);
    NotifyExplorer(w, menu);
    Wh_Log(L"[Top Menu Bar] Detached native menu %p from HWND %p in PID %lu",
           menu, w, GetCurrentProcessId());
}

static HMENU GetRememberedMenu(HWND w) {
    HMENU detached = nullptr;
    AcquireSRWLockShared(&g_lock);
    auto it = g_menus.find(w);
    if (it != g_menus.end()) detached = it->second;
    ReleaseSRWLockShared(&g_lock);
    return detached && IsMenu(detached) ? detached : nullptr;
}

static HMENU WINAPI GetMenuHook(HWND w) {
    if (!w) return nullptr;
    HMENU remembered = GetRememberedMenu(w);

    // When CreateWindowEx receives an explicit menu, it is stripped before
    // the HWND is created. During synchronous create messages, return that
    // pending handle even if the window class also has a default menu.
    if (g_pendingCreateMenu && IsCurrentProcessTopLevel(w) &&
        GetWindowThreadProcessId(w, nullptr) == GetCurrentThreadId() &&
        IsMenu(g_pendingCreateMenu))
        return remembered ? remembered : g_pendingCreateMenu;

    // If an app bypasses SetMenuHook and installs a replacement, prefer the
    // real attached menu over an older cached handle.
    HMENU attached = g_getMenu ? g_getMenu(w) : nullptr;
    if (attached) return attached;
    return remembered;
}

static BOOL WINAPI SetMenuHook(HWND w, HMENU menu) {
    if (menu && FeatureEnabled() && !CurrentProcessExcluded() &&
        IsCurrentProcessTopLevel(w) && IsMenu(menu)) {
        // Store first: SetMenu(NULL) can synchronously trigger non-client
        // recalculation, during which the app may call GetMenu again.
        AcquireSRWLockExclusive(&g_lock);
        g_menus[w] = menu;
        ReleaseSRWLockExclusive(&g_lock);

        // Do not attach it even momentarily. The original application still
        // sees it through GetMenuHook().
        if (g_setMenu && g_setMenu(w, nullptr)) {
            RefreshFrame(w);
            NotifyExplorer(w, menu);
            return TRUE;
        }

        AcquireSRWLockExclusive(&g_lock);
        auto it = g_menus.find(w);
        if (it != g_menus.end() && it->second == menu) g_menus.erase(it);
        ReleaseSRWLockExclusive(&g_lock);
    }
    return g_setMenu ? g_setMenu(w, menu) : FALSE;
}

static HWND WINAPI CreateWindowExWHook(DWORD exStyle, LPCWSTR className,
                                        LPCWSTR windowName, DWORD style, int x,
                                        int y, int width, int height, HWND parent,
                                        HMENU menu, HINSTANCE instance, LPVOID param) {
    bool strip = menu && !(style & WS_CHILD) && !parent &&
                 !(exStyle & WS_EX_TOOLWINDOW) && FeatureEnabled() &&
                 !CurrentProcessExcluded() && IsMenu(menu);
    if (strip) {
        HMENU previousPending = g_pendingCreateMenu;
        g_pendingCreateMenu = menu;
        HWND w = g_createWindowExW(exStyle, className, windowName, style, x, y,
                                   width, height, parent, nullptr, instance, param);
        if (w) {
            // Passing NULL can expose a class menu. Detach any such menu too,
            // but keep the explicit menu supplied by the application.
            HMENU attached = g_getMenu ? g_getMenu(w) : nullptr;
            if (attached && g_setMenu) {
                if (g_setMenu(w, nullptr)) RefreshFrame(w);
                else RememberAndDetach(w, attached);
            }
            HMENU installedDuringCreate = GetRememberedMenu(w);
            if (installedDuringCreate) NotifyExplorer(w, installedDuringCreate);
            else RememberAlreadyDetached(w, menu);
        }
        g_pendingCreateMenu = previousPending;
        return w;
    }
    HWND w = g_createWindowExW(exStyle, className, windowName, style, x, y,
                               width, height, parent, menu, instance, param);
    if (w) RememberAndDetach(w, g_getMenu ? g_getMenu(w) : nullptr);
    return w;
}

static HWND WINAPI CreateWindowExAHook(DWORD exStyle, LPCSTR className,
                                        LPCSTR windowName, DWORD style, int x,
                                        int y, int width, int height, HWND parent,
                                        HMENU menu, HINSTANCE instance, LPVOID param) {
    bool strip = menu && !(style & WS_CHILD) && !parent &&
                 !(exStyle & WS_EX_TOOLWINDOW) && FeatureEnabled() &&
                 !CurrentProcessExcluded() && IsMenu(menu);
    if (strip) {
        HMENU previousPending = g_pendingCreateMenu;
        g_pendingCreateMenu = menu;
        HWND w = g_createWindowExA(exStyle, className, windowName, style, x, y,
                                   width, height, parent, nullptr, instance, param);
        if (w) {
            HMENU attached = g_getMenu ? g_getMenu(w) : nullptr;
            if (attached && g_setMenu) {
                if (g_setMenu(w, nullptr)) RefreshFrame(w);
                else RememberAndDetach(w, attached);
            }
            HMENU installedDuringCreate = GetRememberedMenu(w);
            if (installedDuringCreate) NotifyExplorer(w, installedDuringCreate);
            else RememberAlreadyDetached(w, menu);
        }
        g_pendingCreateMenu = previousPending;
        return w;
    }
    HWND w = g_createWindowExA(exStyle, className, windowName, style, x, y,
                               width, height, parent, menu, instance, param);
    if (w) RememberAndDetach(w, g_getMenu ? g_getMenu(w) : nullptr);
    return w;
}

static void TryHideWindow(HWND w) {
    if (!FeatureEnabled() || CurrentProcessExcluded()) return;
    if (!IsCurrentProcessTopLevel(w)) return;
    HMENU menu = g_getMenu ? g_getMenu(w) : nullptr;
    if (menu && IsMenu(menu) && GetMenuItemCount(menu) > 0) {
        RememberAndDetach(w, menu);
        return;
    }

    // If it is already detached, retry publishing when Explorer was restarted
    // or the control window was not ready during initial app startup.
    HMENU detached = nullptr;
    AcquireSRWLockShared(&g_lock);
    auto it = g_menus.find(w);
    if (it != g_menus.end()) detached = it->second;
    ReleaseSRWLockShared(&g_lock);
    if (detached && IsMenu(detached)) NotifyExplorer(w, detached);
}

static BOOL CALLBACK EnumProcessWindowsProc(HWND w, LPARAM) {
    TryHideWindow(w);
    return TRUE;
}

static void EnumCurrentProcessWindows() {
    // EnumWindows walks every desktop window in the session. The companion is
    // injected into many processes, so enumerate only this PID's UI threads.
    HANDLE snapshot = CreateToolhelp32Snapshot(TH32CS_SNAPTHREAD, 0);
    if (snapshot == INVALID_HANDLE_VALUE) {
        Wh_Log(L"[Top Menu Bar] Thread snapshot failed (%lu); using one-time EnumWindows fallback",
               GetLastError());
        EnumWindows(EnumProcessWindowsProc, 0);
        return;
    }

    const DWORD pid = GetCurrentProcessId();
    THREADENTRY32 entry{};
    entry.dwSize = sizeof(entry);
    if (Thread32First(snapshot, &entry)) {
        do {
            if (entry.th32OwnerProcessID == pid)
                EnumThreadWindows(entry.th32ThreadID, EnumProcessWindowsProc, 0);
            entry.dwSize = sizeof(entry);
        } while (Thread32Next(snapshot, &entry));
    }
    CloseHandle(snapshot);
}

static void FlushPendingNotifications() {
    HWND control = FindWindowW(kCtrlClass, nullptr);
    if (!control) return;

    std::vector<std::pair<HWND, HMENU>> send;
    AcquireSRWLockExclusive(&g_lock);
    bool controlChanged = (control != g_lastControl);
    g_lastControl = control;
    if (controlChanged) {
        for (const auto& kv : g_menus) send.push_back(kv);
    } else {
        for (HWND w : g_pendingNotify) {
            auto it = g_menus.find(w);
            send.push_back({w, it == g_menus.end() ? nullptr : it->second});
        }
    }
    ReleaseSRWLockExclusive(&g_lock);

    for (const auto& item : send) {
        BOOL ok = PostMessageW(control, WM_TMB_NATIVE_MENU,
                               (WPARAM)item.first, (LPARAM)item.second);
        AcquireSRWLockExclusive(&g_lock);
        if (ok) g_pendingNotify.erase(item.first);
        else g_pendingNotify.insert(item.first);
        ReleaseSRWLockExclusive(&g_lock);
    }
}

static void ForgetWindow(HWND w) {
    bool removed = false;
    AcquireSRWLockExclusive(&g_lock);
    auto it = g_menus.find(w);
    if (it != g_menus.end()) {
        g_menus.erase(it);
        removed = true;
    }
    g_pendingNotify.erase(w);
    ReleaseSRWLockExclusive(&g_lock);

    if (removed) NotifyExplorer(w, nullptr);
}

static void PruneDeadWindows() {
    // Copy handles first: IsWindow/IsMenu are USER calls and should not run
    // while the shared state lock is held.
    std::vector<std::pair<HWND, HMENU>> snapshot;
    AcquireSRWLockShared(&g_lock);
    snapshot.reserve(g_menus.size());
    for (const auto& kv : g_menus) snapshot.push_back(kv);
    ReleaseSRWLockShared(&g_lock);

    std::vector<HWND> removed;
    removed.reserve(snapshot.size());
    for (const auto& kv : snapshot) {
        if (!IsWindow(kv.first) || !IsMenu(kv.second)) {
            bool erased = false;
            AcquireSRWLockExclusive(&g_lock);
            auto it = g_menus.find(kv.first);
            if (it != g_menus.end() && it->second == kv.second) {
                g_menus.erase(it);
                g_pendingNotify.erase(kv.first);
                erased = true;
            }
            ReleaseSRWLockExclusive(&g_lock);
            if (erased) removed.push_back(kv.first);
        }
    }
    for (HWND w : removed) NotifyExplorer(w, nullptr);
}

static bool HasTrackedState() {
    AcquireSRWLockShared(&g_lock);
    bool hasState = !g_menus.empty() || !g_pendingNotify.empty();
    ReleaseSRWLockShared(&g_lock);
    return hasState;
}

static void RestoreAll();

static void CALLBACK NativeWindowEventProc(HWINEVENTHOOK, DWORD event, HWND w,
                                            LONG idObject, LONG idChild,
                                            DWORD, DWORD) {
    if (!w || idObject != OBJID_WINDOW || idChild != CHILDID_SELF) return;
    if (event != EVENT_OBJECT_CREATE && event != EVENT_OBJECT_DESTROY &&
        event != EVENT_OBJECT_SHOW) return;

    // SetWinEventHook is process-filtered and this callback is delivered on
    // the monitor thread. Keep it tiny; the actual USER/menu work is queued.
    DWORD threadId = g_monitorThreadId;
    if (threadId) {
        PostThreadMessageW(threadId, WM_TMB_PROCESS_NATIVE_WINDOW_EVENT,
                           (WPARAM)event, (LPARAM)w);
    }
}

static void ProcessNativeWindowEvent(DWORD event, HWND w) {
    if (!w) return;
    switch (event) {
    case EVENT_OBJECT_DESTROY:
        ForgetWindow(w);
        break;
    case EVENT_OBJECT_CREATE:
    case EVENT_OBJECT_SHOW:
        TryHideWindow(w);
        break;
    }
}

static void RunMaintenance(ULONGLONG now, ULONGLONG& lastPrune) {
    if (!FeatureEnabled() || CurrentProcessExcluded()) {
        if (HasTrackedState()) RestoreAll();
        return;
    }

    FlushPendingNotifications();
    // Destroy events are the primary cleanup path; this slow safety sweep also
    // covers windows which disappear without a corresponding WinEvent.
    if (now - lastPrune >= 10000) {
        PruneDeadWindows();
        lastPrune = now;
    }
}

static void RestoreAll() {
    std::vector<std::pair<HWND, HMENU>> restore;
    AcquireSRWLockShared(&g_lock);
    for (const auto& kv : g_menus) restore.push_back(kv);
    ReleaseSRWLockShared(&g_lock);

    for (const auto& kv : restore) {
        HWND w = kv.first;
        HMENU menu = kv.second;
        if (IsWindow(w) && IsMenu(menu) && g_getMenu && !g_getMenu(w) && g_setMenu) {
            if (g_setMenu(w, menu)) RefreshFrame(w);
        }
        NotifyExplorer(w, nullptr);
    }
    AcquireSRWLockExclusive(&g_lock);
    g_menus.clear();
    g_pendingNotify.clear();
    ReleaseSRWLockExclusive(&g_lock);
}

static DWORD WINAPI MonitorThread(LPVOID) {
    g_monitorThreadId = GetCurrentThreadId();

    // A message queue is required because out-of-context WinEvent callbacks
    // are delivered to the thread which installed the hook.
    MSG msg{};
    PeekMessageW(&msg, nullptr, WM_USER, WM_USER, PM_NOREMOVE);

    const DWORD pid = GetCurrentProcessId();
    g_windowEventHook = SetWinEventHook(
        EVENT_OBJECT_CREATE, EVENT_OBJECT_SHOW, nullptr, NativeWindowEventProc,
        pid, 0, WINEVENT_OUTOFCONTEXT);
    if (!g_windowEventHook) {
        Wh_Log(L"[Top Menu Bar] SetWinEventHook failed (%lu); USER32 hooks remain active",
               GetLastError());
    }

    if (g_ready) SetEvent(g_ready);

    ULONGLONG lastMaintenance = GetTickCount64();
    ULONGLONG lastPrune = lastMaintenance;
    bool running = true;
    while (running) {
        DWORD wait = MsgWaitForMultipleObjects(1, &g_stop, FALSE, 2000, QS_ALLINPUT);
        if (wait == WAIT_OBJECT_0) break;

        if (wait == WAIT_OBJECT_0 + 1) {
            while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
                if (msg.message == WM_QUIT) {
                    running = false;
                    break;
                }
                if (msg.message == WM_TMB_PROCESS_NATIVE_WINDOW_EVENT) {
                    ProcessNativeWindowEvent((DWORD)msg.wParam, (HWND)msg.lParam);
                    continue;
                }
                TranslateMessage(&msg);
                DispatchMessageW(&msg);
            }
        } else if (wait == WAIT_FAILED) {
            Wh_Log(L"[Top Menu Bar] Monitor message wait failed (%lu)", GetLastError());
            break;
        }

        ULONGLONG now = GetTickCount64();
        if (now - lastMaintenance >= 2000) {
            RunMaintenance(now, lastPrune);
            lastMaintenance = now;
        }
    }

    if (g_windowEventHook) {
        UnhookWinEvent(g_windowEventHook);
        g_windowEventHook = nullptr;
    }
    g_monitorThreadId = 0;
    return 0;
}

static bool Init() {
    g_getMenu = GetMenu;
    g_setMenu = SetMenu;
    g_createWindowExW = CreateWindowExW;
    g_createWindowExA = CreateWindowExA;

    bool ok = true;
    ok = Wh_SetFunctionHook((void*)GetMenu, (void*)GetMenuHook,
                            (void**)&g_getMenu) && ok;
    ok = Wh_SetFunctionHook((void*)SetMenu, (void*)SetMenuHook,
                            (void**)&g_setMenu) && ok;
    ok = Wh_SetFunctionHook((void*)CreateWindowExW, (void*)CreateWindowExWHook,
                            (void**)&g_createWindowExW) && ok;
    ok = Wh_SetFunctionHook((void*)CreateWindowExA, (void*)CreateWindowExAHook,
                            (void**)&g_createWindowExA) && ok;
    if (!ok) return false;

    g_stop = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!g_stop) return false;
    g_ready = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!g_ready) {
        CloseHandle(g_stop);
        g_stop = nullptr;
        return false;
    }

    g_thread = CreateThread(nullptr, 0, MonitorThread, nullptr, 0, nullptr);
    if (!g_thread) {
        CloseHandle(g_ready);
        g_ready = nullptr;
        CloseHandle(g_stop);
        g_stop = nullptr;
        return false;
    }

    // Wait until the monitor thread has created its message queue and installed
    // the process-scoped WinEvent hook. The initial scan then closes the startup
    // race without recurring desktop-wide enumeration.
    DWORD ready = WaitForSingleObject(g_ready, 5000);
    CloseHandle(g_ready);
    g_ready = nullptr;
    if (ready != WAIT_OBJECT_0) {
        SetEvent(g_stop);
        WaitForSingleObject(g_thread, INFINITE);
        CloseHandle(g_thread);
        g_thread = nullptr;
        CloseHandle(g_stop);
        g_stop = nullptr;
        return false;
    }

    if (FeatureEnabled() && !CurrentProcessExcluded())
        EnumCurrentProcessWindows();  // one-time scan of this process' UI threads
    return true;
}

static void Uninit() {
    if (g_stop) SetEvent(g_stop);
    if (g_thread) {
        // Never unload while the monitor thread can still execute this module's
        // callback. It exits promptly after the stop event and unhooks WinEvent.
        WaitForSingleObject(g_thread, INFINITE);
        CloseHandle(g_thread);
        g_thread = nullptr;
    }
    RestoreAll();
    if (g_ready) {
        CloseHandle(g_ready);
        g_ready = nullptr;
    }
    if (g_stop) {
        CloseHandle(g_stop);
        g_stop = nullptr;
    }
}

} // namespace ProcessNativeMenus

static bool IsExplorerExecutable() {
    wchar_t path[MAX_PATH] = L"";
    GetModuleFileNameW(nullptr, path, ARRAYSIZE(path));
    const wchar_t* base = wcsrchr(path, L'\\');
    base = base ? base + 1 : path;
    return _wcsicmp(base, L"explorer.exe") == 0;
}

static void InitSharedNativeMenuState(bool authoritative) {
    g_sharedNativeMenuMap = CreateFileMappingW(INVALID_HANDLE_VALUE, nullptr,
        PAGE_READWRITE, 0, sizeof(SharedNativeMenuState),
        L"Local\\WhTopMenuBar.NativeMenuState.037");
    if (!g_sharedNativeMenuMap) return;
    bool created = GetLastError() != ERROR_ALREADY_EXISTS;
    g_sharedNativeMenuState = (SharedNativeMenuState*)MapViewOfFile(
        g_sharedNativeMenuMap, FILE_MAP_READ | FILE_MAP_WRITE, 0, 0,
        sizeof(SharedNativeMenuState));
    if (g_sharedNativeMenuState && (created || authoritative))
        InterlockedExchange((volatile LONG*)&g_sharedNativeMenuState->enabled,
                            (g_s.hideNativeMenus && g_s.appMenus) ? 1 : 0);
}

void UpdateSharedNativeMenuFlag() {
    if (g_sharedNativeMenuState)
        InterlockedExchange((volatile LONG*)&g_sharedNativeMenuState->enabled,
                            (g_s.hideNativeMenus && g_s.appMenus) ? 1 : 0);
}

static void ReleaseSharedNativeMenuState() {
    if (g_sharedNativeMenuState) {
        UnmapViewOfFile(g_sharedNativeMenuState);
        g_sharedNativeMenuState = nullptr;
    }
    if (g_sharedNativeMenuMap) {
        CloseHandle(g_sharedNativeMenuMap);
        g_sharedNativeMenuMap = nullptr;
    }
}

// ======================================================================
// Windhawk entry points
// ======================================================================
BOOL Wh_ModInit() {
    g_de = PRIMARYLANGID(GetUserDefaultUILanguage()) == LANG_GERMAN;
    LoadSettings();

    // The full UI belongs only in Explorer. Every other process gets only the
    // small SetMenu/GetMenu/CreateWindowEx hooks needed to detach its own menu.
    if (!IsExplorerExecutable()) {
        g_processMenuOnly = true;
        InitSharedNativeMenuState(false);
        if (!ProcessNativeMenus::Init()) {
            ProcessNativeMenus::Uninit();
            ReleaseSharedNativeMenuState();
            return FALSE;
        }
        return TRUE;
    }

    g_processMenuOnly = false;
    InitSharedNativeMenuState(true);
    LoadCycleIds();
    g_stop = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    g_wrEvent = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    g_thread = CreateThread(nullptr, 0, BarThread, nullptr, 0, nullptr);
#ifdef TMB_WINRT
    g_wrThread = CreateThread(nullptr, 0, WinrtThread, nullptr, 0, nullptr);
#endif
    return TRUE;
}

void Wh_ModSettingsChanged() {
    LoadSettings();
    UpdateSharedNativeMenuFlag();
    if (g_processMenuOnly) {
        if (g_s.hideNativeMenus && g_s.appMenus &&
            !ProcessNativeMenus::CurrentProcessExcluded()) {
            // One-shot scan on an explicit settings change; regular discovery is event-driven.
            ProcessNativeMenus::EnumCurrentProcessWindows();
        } else {
            ProcessNativeMenus::RestoreAll();
        }
        return;
    }
    if (g_hwnd) ApplyNativeMenus();
}

void Wh_ModUninit() {
    if (g_processMenuOnly) {
        ProcessNativeMenus::Uninit();
        ReleaseSharedNativeMenuState();
        return;
    }
    if (g_stop) SetEvent(g_stop);
    if (g_thread) {
        if (g_hwnd) PostMessageW(g_hwnd, WM_CLOSE, 0, 0);
        WaitForSingleObject(g_thread, 5000);
        CloseHandle(g_thread);
        g_thread = nullptr;
    }
    if (g_wrThread) {
        WaitForSingleObject(g_wrThread, 8000);
        CloseHandle(g_wrThread);
        g_wrThread = nullptr;
    }
    if (g_wrEvent) { CloseHandle(g_wrEvent); g_wrEvent = nullptr; }
    if (g_stop) { CloseHandle(g_stop); g_stop = nullptr; }
    ReleaseSharedNativeMenuState();
}