# Windhawk Mods

My locally created and locally modified [Windhawk](https://windhawk.net/) mods for Windows 11.

This repository tracks only the `local@…` sources from `C:\ProgramData\Windhawk\ModsSource` —
the mods that were created or edited on this machine, forks included. Mods installed straight
from the Windhawk catalog are not tracked here.
Last synced: **2026-12-14**.

## Mods

| Mod | Version | Description |
|---|---|---|
| [Always On Top Hotkey](./always-on-top-hotkey/) | 1.0.0 | `Win+Ctrl+T` toggles always-on-top for the focused window and marks it with a colored border. |
| [Bluetooth Lid Toggle](./bluetooth-lid-toggle/) | 1.0.0 | Turns Bluetooth off when the laptop lid is closed and back on when it is opened. |
| [Center New Windows](./center-new-windows/) | 1.0.2 | Opens all new windows centered on the screen, including UWP and WinUI apps. |
| [Close Explorer and Arke on Esc](./close-explorer-arke-on-esc/) | 1.0 | `Esc` in File Explorer or Arke closes the window; ignores rename and input fields. |
| [Copilot Key -> Zed](./copilot-key-vscode/) | 2.0 | Remaps the Copilot key (`Win+Shift+F23`) to launch Zed. |
| [Drag n Drop Enhanced - Fork](./drag-n-drop-enhanced-fork/) | 2.0.1.1 | Dual macOS & Windows Fluent drag-and-drop shelf for files, images, text and URLs, with a taskbar status pill, shake-to-summon and edge-bump. |
| [Force Kill Active Window](./force-kill-active-window/) | 1.3 | `Win+Ctrl+Q` hard-kills, `Win+Q` closes, `Win+M` toggles minimize/maximize of the active window. |
| [GNOME-like Dynamic Desktops](./gnome-dynamic-desktops/) | 1.5 | Makes the Windows 11 virtual desktop system behave like GNOME. |
| [Resource Redirect](./icon-resource-redirect/) | 1.4 | Loads alternative files for system resources (e.g. icons in `imageres.dll`) so themes need no patched system files. |
| [Keep Auto Brightness Enabled](./keep-auto-brightness/) | 1.1 | Keeps adaptive brightness enabled on both AC and battery. |
| [Language Cursor](./language-cursor/) | 1.0.0 | Shows the current keyboard layout as a small badge next to the mouse pointer. |
| [Instant Last-Window Switch](./last-window-instant-switch/) | 1.1.0 | Toggles between the two most recent windows with no Alt+Tab overlay; meant for a 3-finger swipe binding. |
| [macOS-style Password Manager](./mac-style-password-manager/) | 1.0.0 | Hotkey opens a macOS-like password picker that autofills the previous window; the vault is DPAPI-encrypted. |
| [macOS Gestures - Mission Control - Fork](./macos-gestures-mission-control-fork/) | 1.6.4 | Mission Control for Windows: touchpad gestures, `Win+Tab`/`Win+X`, draggable windows between desktops and a live animated overview. |
| [macOS-style Alt+Tab](./macos-style-alt-tab/) | 1.0.0 | Replaces the Windows Alt+Tab switcher with a macOS-like icon row and a configurable pre-delay. |
| [MacOS Style Dock - Fork + Launchpad](./macos-style-dock-fork/) | 1.7 | Turns the Windows 11 taskbar into a macOS-style dock with magnifying icons, and Start into the macOS Launchpad. |
| [Magic Pointer - Fork](./magic-pointer-fork/) | 1.0.5 | Shake the cursor to summon a Magic Pointer, then point at anything on screen and ask Gemini, ChatGPT or Claude about it. |
| [Now Playing... - Fork](./now-playing-windhawk-fork/) | 1.0.0 | Now-playing bar that drops down from the top edge of the screen on hover. |
| [Photoshop Horizontal Scroll Fix](./photoshop-hscroll-fix/) | 1.0.0 | Reverses the horizontal scroll direction (`WM_MOUSEHWHEEL`) in Photoshop. |
| [Pointer Afterimage Motion Blur - Fork](./pointer-afterimage-motion-blur-fork/) | 1.2 | Real motion blur for the mouse pointer, built from fading afterimages of the actual cursor. |
| [Launch REAPER (Ctrl+Shift+R)](./reaper-hotkey/) | 1.0 | Opens the REAPER (x64) shortcut with `Ctrl+Shift+R`. |
| [REAPER Power Mode](./reaper-power-mode/) | 1.1 | Switches to the "Music" power plan and Best Performance while `reaper.exe` runs, then restores the previous settings (crash-safe). |
| [Slick Window Arrangement](./slick-window-arrangement/) | 1.1.0 | Sliding window animations and snapping using per-UI-thread hooks. |
| [Smart URL & Text Sanitizer on Copy](./smart-clipboard-sanitizer/) | 1.0.0 | Strips tracking parameters from copied URLs, trims trailing newlines from terminal copies and normalizes curly quotes. |
| [SoundID Reference - No GUI](./soundid-reference-no-gui/) | 2.3 | Stops the SoundID Reference GUI from opening automatically; `Win+Shift+I` opens it manually. |
| [Spotlight for Windows (Everything)](./spotlight-everything/) | 2.5.0 | macOS Spotlight clone: Top Hit, grouped results, preview pane, Everything-backed app/file search, System Settings, commands, web search and calculator. |
| [Top Menu Bar](./top-menubar/) | 0.41.0 | macOS-style menu bar with status items; per-app hooks detach native Win32 menu bars. |
| [Win+Tab over elevated windows](./win-tab-elevated-relay/) | 1.0.3 | Makes the Mission Control mod catch `Win+Tab`/`Win+X` while an elevated window has focus, where UIPI blocks the gestures mod's own hook. |

Mods whose `@author` header lists someone else's name build on that author's mod — the credit is
kept in the source file. Entries with a `- Fork` suffix are heavily modified copies; the rest are
either written from scratch or smaller local edits of catalog mods.

## Archive

Mods that are no longer installed on my machine are kept under [`archive/`](./archive/) so they
stay retrievable without cluttering the main list:

| Mod | Last version |
|---|---|
| [Battery 98% Charging Notification](./archive/battery-charge-98-notification/) | 1.0 |
| [Hide File Explorer taskbar icon](./archive/hide-explorer-taskbar-icon/) | 0.1.0 |
| [REAPER - Hide Native Menu Bar](./archive/reaper-hide-menu/) | 1.0.0 |

## Installation

1. Install [Windhawk](https://windhawk.net/).
2. Open the `.wh.cpp` file of the mod you want and copy its contents.
3. In Windhawk, use **Create New Mod** (or the mod's *Advanced* tab → *Edit source*) and paste the code.
4. Compile, enable, and configure the mod's settings.

## Keeping this repo in sync

`tools\sync-mods.ps1` copies every `local@*.wh.cpp` from
`C:\ProgramData\Windhawk\ModsSource` into `<mod-id>\local@<mod-id>.wh.cpp`, skipping identical
files, and reports folders whose mod is no longer installed:

```powershell
powershell -ExecutionPolicy Bypass -File tools\sync-mods.ps1
```

After running it, update the table above (versions and descriptions) and move removed mods to
`archive/`.

## License

Released under the MIT License unless stated otherwise in an individual mod's header.

See [LICENSE](./LICENSE) for details.
