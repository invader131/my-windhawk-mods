# Windhawk Mods

My locally created and locally modified [Windhawk](https://windhawk.net/) mods for Windows 11.

This repository tracks only the `local@…` sources from the Windhawk mods source folder —
the mods that were created or edited on this machine, forks included. Mods installed straight from
the Windhawk catalog are not tracked here.

Layout: one folder per category, one folder per mod inside it, and the source file keeps the
`local@<id>.wh.cpp` name Windhawk uses. Last synced: **2026-12-24**.

## Mods

### Window management (10)

| Mod | Version | Description |
|---|---|---|
| [Always On Top Hotkey](./window-management/always-on-top-hotkey/) | 1.0.0 | `Win+Ctrl+T` toggles always-on-top for the focused window and marks it with a colored border. |
| [Center New Windows](./window-management/center-new-windows/) | 1.0.2 | Opens all new windows centered on the screen, including UWP and WinUI apps. |
| [Force Kill Active Window](./window-management/force-kill-active-window/) | 1.3 | `Win+Ctrl+Q` hard-kills, `Win+Q` closes, `Win+M` toggles minimize/maximize of the active window. |
| [GNOME-like Dynamic Desktops](./window-management/gnome-dynamic-desktops/) | 1.5 | Makes the Windows 11 virtual desktop system behave like GNOME. |
| [Instant Last-Window Switch](./window-management/last-window-instant-switch/) | 1.1.0 | Toggles between the two most recent windows with no Alt+Tab overlay; meant for a 3-finger swipe binding. |
| [macOS Gestures - Mission Control - Fork](./window-management/macos-gestures-mission-control-fork/) | 1.6.4 | Mission Control for Windows: touchpad gestures, `Win+Tab`/`Win+X`, draggable windows between desktops and a live animated overview. |
| [macOS-style Alt+Tab](./window-management/macos-style-alt-tab/) | 1.0.0 | Replaces the Windows Alt+Tab switcher with a macOS-like icon row and a configurable pre-delay. |
| [Slick Window Arrangement](./window-management/slick-window-arrangement/) | 1.1.0 | Sliding window animations and snapping using per-UI-thread hooks. |
| [Win+Tab over elevated windows](./window-management/win-tab-elevated-relay/) | 1.0.3 | Makes the Mission Control mod catch `Win+Tab`/`Win+X` while an elevated window has focus, where UIPI blocks the gestures mod's own hook. |
| [Zephium: PiP window merging](./window-management/zephium-pip-alt-tab/) | 1.1.0 | Folds Zephium's WebView2 picture-in-picture window into the Zephium Alt+Tab entry by marking it as a tool window. |

### Appearance (5)

| Mod | Version | Description |
|---|---|---|
| [Arke-style File Dialog](./appearance/arke-file-dialog/) | 1.0.0 | Replaces the Windows Open and Save As dialogs with an Arke-styled file panel: sheet layout, Favorites/Pinned sidebar, multi-select, New Folder and a Replace prompt. |
| [MacOS Style Dock - Fork + Launchpad](./appearance/macos-style-dock-fork/) | 1.7 | Turns the Windows 11 taskbar into a macOS-style dock with magnifying icons, and Start into the macOS Launchpad. Icon-layout and running-indicator fixes live in [macos-dock-fix](./appearance/macos-style-dock-fork/macos-dock-fix/). The fork also matches the macOS 26 liquid-glass plate and downloads the WACOS macOS icon pack for dock icons and Launchpad. |
| [Now Playing... - Fork](./appearance/now-playing-windhawk-fork/) | 1.0.0 | Now-playing bar that drops down from the top edge of the screen on hover. |
| [Resource Redirect](./appearance/icon-resource-redirect/) | 1.4 | Loads alternative files for system resources (e.g. icons in `imageres.dll`) so themes need no patched system files. |
| [Top Menu Bar](./appearance/top-menubar/) | 0.41.0 | macOS-style menu bar with status items; per-app hooks detach native Win32 menu bars. |

### Input and pointer (4)

| Mod | Version | Description |
|---|---|---|
| [AI Voice Typing (relay)](./input/ai-voice-typing-relay/) | 1.0.0 | Fork of AI Voice Typing that adds an optional relay URL (e.g. a Cloudflare Worker): press a shortcut, speak, and AI-cleaned text is typed at the cursor in any app. The Worker, installer and patch live in [relay/](./input/ai-voice-typing-relay/relay/). The dictation overlay uses the same saturated liquid-glass recipe as the dock. |
| [Copilot Key -> Zed](./input/copilot-key-vscode/) | 2.0 | Remaps the Copilot key (`Win+Shift+F23`) to launch Zed. |
| [Language Cursor](./input/language-cursor/) | 1.0.0 | Shows the current keyboard layout as a small badge next to the mouse pointer; switching layouts with `Ctrl+Shift+1/2/3` or Caps Lock triggers it too. |
| [Pointer Afterimage Motion Blur - Fork](./input/pointer-afterimage-motion-blur-fork/) | 1.2 | Real motion blur for the mouse pointer, built from fading afterimages of the actual cursor. |

### Productivity (4)

| Mod | Version | Description |
|---|---|---|
| [Drag n Drop Enhanced - Fork](./productivity/drag-n-drop-enhanced-fork/) | 2.0.1.1 | Dual macOS & Windows Fluent drag-and-drop shelf for files, images, text and URLs, with a taskbar status pill, shake-to-summon and edge-bump. |
| [macOS-style Password Manager](./productivity/mac-style-password-manager/) | 1.0.0 | Hotkey opens a macOS-like password picker that autofills the previous window; the vault is DPAPI-encrypted. |
| [Smart URL & Text Sanitizer on Copy](./productivity/smart-clipboard-sanitizer/) | 1.0.0 | Strips tracking parameters from copied URLs, trims trailing newlines from terminal copies and normalizes curly quotes. |
| [Spotlight for Windows (Everything)](./productivity/spotlight-everything/) | 2.5.0 | macOS Spotlight clone: Top Hit, grouped results, preview pane, Everything-backed app/file search, System Settings, commands, web search and calculator. |

### Apps (4)

| Mod | Version | Description |
|---|---|---|
| [Photoshop Horizontal Scroll Fix](./apps/photoshop-hscroll-fix/) | 1.0.0 | Reverses the horizontal scroll direction (`WM_MOUSEHWHEEL`) in Photoshop. |
| [Launch REAPER (Ctrl+Shift+R)](./apps/reaper-hotkey/) | 1.2 | Opens REAPER (x64) with `Ctrl+Shift+R`, trying the Start Menu shortcuts first and then `reaper.exe`. |
| [REAPER Power Mode](./apps/reaper-power-mode/) | 1.1 | Switches to the "Music" power plan and Best Performance while `reaper.exe` runs, then restores the previous settings (crash-safe). |
| [SoundID Reference - No GUI](./apps/soundid-reference-no-gui/) | 2.3 | Stops the SoundID Reference GUI from opening automatically; `Win+Shift+I` opens it manually. |

### System (2)

| Mod | Version | Description |
|---|---|---|
| [Bluetooth Lid Toggle](./system/bluetooth-lid-toggle/) | 1.0.0 | Turns Bluetooth off when the laptop lid is closed and back on when it is opened. |
| [Keep Auto Brightness Enabled](./system/keep-auto-brightness/) | 1.1 | Keeps adaptive brightness enabled on both AC and battery. |

Mods whose `@author` header lists someone else's name build on that author's mod — the credit is
kept in the source file. Entries with a `- Fork` suffix, and the AI Voice Typing `(relay)` fork, are
heavily modified copies; the rest are either written from scratch or smaller local edits of catalog mods.

## Archive

Mods that are no longer installed on my machine are kept under [`archive/`](./archive/) so they
stay retrievable without cluttering the main list:

| Mod | Last version |
|---|---|
| [Battery 98% Charging Notification](./archive/battery-charge-98-notification/) | 1.0 |
| [Close Explorer and Arke on Esc](./archive/close-explorer-arke-on-esc/) | 1.0 |
| [Hide File Explorer taskbar icon](./archive/hide-explorer-taskbar-icon/) | 0.1.0 |
| [Magic Pointer - Fork](./archive/magic-pointer-fork/) | 1.0.5 |
| [REAPER - Hide Native Menu Bar](./archive/reaper-hide-menu/) | 1.0.0 |

## Installation

1. Install [Windhawk](https://windhawk.net/).
2. Open the `.wh.cpp` file of the mod you want and copy its contents — grab it from the folder
   above, or download a whole category archive from the [Releases](https://github.com/invader131/my-windhawk-mods/releases) page.
3. In Windhawk, use **Create New Mod** (or the mod's *Advanced* tab → *Edit source*) and paste the code.
4. Compile, enable, and configure the mod's settings.

## Keeping this repo in sync

`tools\sync-mods.ps1` copies every `local@*.wh.cpp` from `C:\ProgramData\Windhawk\ModsSource`
into this repo, finds an existing copy wherever it sits so a mod keeps its category folder, skips
unchanged files (line endings are ignored) and reports mods that are no longer installed:

```powershell
powershell -ExecutionPolicy Bypass -File tools\sync-mods.ps1           # apply
powershell -ExecutionPolicy Bypass -File tools\sync-mods.ps1 -DryRun   # preview
```

A newly installed mod lands in `mods\` until you move it into the right category folder. After
running the script, update the tables above (versions and descriptions).

## License

Released under the MIT License unless stated otherwise in an individual mod's header.

See [LICENSE](./LICENSE) for details.
