// ==WindhawkMod==
// @id              macos-style-dock-fork
// @name            MacOS Style Dock - Fork + Launchpad
// @description     Turns the Windows 11 taskbar into a macOS-style dock with magnifying icons, and Start into the macOS Launchpad
// @version         1.7
// @author          Zach Vaughn
// @github          https://github.com/zachvdev
// @include         explorer.exe
// @architecture    amd64
// @compilerOptions -ldwmapi -lole32 -loleaut32 -lruntimeobject -lversion -lgdi32 -lshell32 -lshcore -ladvapi32 -ld2d1 -ldwrite -lwindowscodecs -luuid -lpowrprof -lcomctl32 -lhid -lntdll -lwinhttp
// @license         GPL-3.0
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# MacOS Style Dock

Turns the Windows 11 taskbar into a dock with the look and feel of macOS,
while it keeps working the way Windows does. It restyles the real taskbar
rather than replacing it, so pinned apps, jump lists, thumbnails, dragging
files onto apps and rearranging your apps all work as usual. (Unlike
"Taskbar Dock Animation", which magnifies the stock taskbar's icons, and "Mac
Island & Dock", which replaces the taskbar with a separate dock window.)

![The dock in action](https://i.imgur.com/z2GaRW8.gif)

## The look

- **A frosted glass dock.** Your icons sit on a rounded plate of blurred,
  tinted glass with a thin edge, floating just above the bottom of the
  screen, in place of the taskbar's flat background. It's dark, light, or
  follows your Windows theme.
- **Bigger icons, no boxes.** Icons are shown larger, without the square
  highlight Windows draws behind them on hover or for the active app.
- **Sharp at any size.** Icons are loaded at the size they're shown at when
  fully magnified, so they stay crisp as they grow.
- **Running indicators.** A small dot under each running app, just above
  the bottom of the dock.
- **No name tooltips, thumbnails on the dock.** Icon names can be hidden, and
  window thumbnails open just above the dock, not above the taller taskbar.
  The thumbnails can also be hidden completely (Behavior > Hide window
  thumbnails).
- **Dividers.** A thin line separates Start from your other apps, and your
  apps from the Recycle Bin.
- **A tidier system tray.** The clock, notifications and tray icons on the
  right keep a fixed size and position, with even margins from the screen
  edges, whatever size the dock is.

## How it works

- **Magnification.** Icons grow as the pointer passes over them, smoothly
  falling off with distance, and push their neighbors aside. As on a Mac,
  the dock grows from one end: with the pointer right of its middle, its
  left end stays put and its right end moves, and the other way around. The
  dock shrinks back as soon as the pointer leaves it.
- **Over your windows.** Maximized windows reach down to the top of the
  dock, and magnified icons rise over them. Windows still keeps the dock's
  own strip of the screen free.
- **Auto-hide (optional), WACOS engine.** The dock slips off the bottom of
  the screen on a critically damped spring as soon as the pointer leaves the
  bottom edge (it is "near" within 1 px of the edge, or, with the dock more
  than half out, within the dock's height plus 30). Touch the bottom edge
  with the pointer and it springs back up; a thin bar is left at the edge
  while it's away. With "Only when a window covers the dock" on (smart
  mode), it hides only while the front app window, or a dialog of that app,
  covers the dock's footprint, and stays out otherwise. Works alongside the
  "Top Menu Bar" mod: the two still share the mouse's raw input block, the
  dock just no longer needs it.
- **Only Start before the divider.** Start comes first, then a divider, then
  your apps. File Explorer, Task View, Search, Widgets and any other system
  button are always hidden, whether pinned or open, and stay hidden if
  Windows tries to show them again.
- **Jump lists in the right place.** Right-click menus open above the icon
  you clicked.
- **A Recycle Bin** at the right end of the dock, using Windows' own icon,
  which shows whether it's empty or full. Click it to open it, drag files
  onto it to delete them (they can be restored), or right-click it to open
  or empty it.

## Launchpad

Start's place in the dock is taken by the macOS Launchpad icon, and a click on
it opens a Launchpad instead of the Start menu (Windows-key combinations
remain available).

- **Like on a Mac.** A full-screen grid of your apps over a blurred copy of the
  screen, a search field and pages with page dots. The dock slides away while
  Launchpad is open.
  Click an app to open it; click empty space or press Esc to close. Typing
  searches (Enter opens the first result, Esc clears the search).
- **Pages.** Scroll the mouse wheel, swipe sideways with two fingers on a
  touchpad (the pages follow your fingers), drag empty space, press the arrow
  keys or click the dots.
- **Rearranging.** Drag an icon to move it (hold it at the edge of the screen to
  change page). Hold an icon, or right-click and pick Rearrange Icons, and the
  icons jiggle: click the x on one to remove it from Launchpad. Right-click the
  dock icon or Launchpad itself for Reset Layout.
- **Your own shortcuts.** Drag an app, file or folder onto Launchpad, or use
  Add App... in the right-click menu, or type paths in the settings.
  Everything in your Start menu (Store apps too) is listed by itself.
- **Folders.** Drop an icon on another one and hold it there for a moment to
  make a folder (drop it on a folder to add it). Click a folder to open it;
  drag icons around inside it to rearrange them, or out of it to take them
  out. Click its name to rename it, or right-click for Disband Folder. A
  folder left with one app goes away by itself.
- **Always on top.** Launchpad stays above every other window; the dock hides
  while Launchpad is open.
- **Animations.** Icons grow a little under the pointer (and their neighbors
  less), dip when pressed and spring back, and the one you open zooms as
  Launchpad closes. The Launchpad and Recycle Bin icons in the dock dip when
  pressed.
- **Hot key and hot corner**: the Windows key by itself opens Launchpad by
  default (the hot key can be changed or turned off; the hot corner is off by default),
  like the Launchpad shortcut
  and the hot corners in macOS settings.
- **macOS icons, automatically.** Each app is looked up in the WACOS icon pack
  (the one WACOS ships in its repository) by its name and program file, the
  same way WACOS picks its icons, and gets that macOS-style icon; apps the
  pack doesn't know keep their own Windows icon. Right-click an app for
  Use Windows Icon / Use macOS Icon, or Change Icon... to pick any icon from
  the online catalog.

Folders can't be put inside other folders.

## Settings

- **Launchpad:** the grid (columns and rows, icon size, names), the search
  field, the background blur and darkness, animation, when it closes, whether
  all installed apps are listed and get automatic macOS icons, the hot key and
  hot corner, and a list of extra app shortcuts.
- **Dock Panel:** the size of the icons and dock, and the dock's color
  (System, Dark or Light), tint and blur.
- **Magnification:** how much icons grow, how far from the pointer they
  grow, how long the animation takes, and whether icons magnify over
  maximized windows. With that turned off, the space above the dock is kept
  free for magnified icons instead, so maximized windows get a little less
  of the screen. Either way, the empty space above the system tray and beside
  the dock doesn't catch clicks: the taskbar window is cut down to the dock
  and the tray.
- **Dock Items:** the divider after File Explorer, the Recycle Bin, and whether
  the system tray (clock and notification icons) is shown at all.
- **Behavior:** auto-hide the dock, and whether it hides only when a window
  covers it (smart mode).

## Volume

Scroll the mouse wheel over an app's icon to change that app's volume, and
Ctrl+click the icon to mute or unmute it. A small tooltip shows the volume (or
"No audio session" if the app isn't playing anything). Based on m417z's
"Taskbar Volume Control Per-App" mod, which shouldn't be enabled at the same
time. Some touchpads don't send scrolling over the taskbar; the pinch gesture
works as a substitute there.

## Compatibility

- Windows 11 only, with the taskbar at the bottom of the screen.
- x64 PCs only for now; ARM64 isn't supported yet.
- The "Small taskbar buttons" setting isn't supported.
- Leave Windows' "Automatically hide the taskbar" setting off. While
  "Magnify over windows" or "Auto-hide" is on, the mod turns it on behind the
  scenes and keeps Windows from hiding the taskbar itself (the mod hides and
  shows the dock on its own), and puts it back as it was when the setting or
  the mod is turned off. If the mod can't put it back, for
  example when Windhawk is uninstalled while Explorer isn't running, turn it
  off yourself in Windows' taskbar settings.
- Icons are loaded at high resolution on Windows 11 with the October 2024
  update (KB5044384) or later. On older builds, magnified icons are blurrier.
- Not designed to be used with other taskbar mods. In particular, it sets
  the taskbar's height and icon size, lays out and animates its icons
  itself, and places their right-click menus, so don't combine it with
  "Taskbar height and icon size", "Taskbar Dock Animation", "Taskbar Dock
  Animation Plus", "Mac Island & Dock", "Taskbar Multirow" or "Start button
  always on the left".
- If Windows' Smart App Control is on, it blocks this mod (as it does all
  Windhawk mods), because the mod is compiled on your PC and isn't signed.

## Credits

The taskbar height code is based on m417z's "Taskbar height and icon size"
mod. The way it handles dragging icons and places right-click menus follows
his "Taskbar Multirow" mod, and the way it keeps the taskbar shown follows
his "Taskbar auto-hide when maximized" mod (all GPL-3.0).
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- dock:
  - size: 55
    $name: Size (0-100)
    $description: Size of the icons and the dock. (Default = 55)
  - color: auto
    $name: Color
    $description: The color of the dock panel.
    $options:
    - auto: System
    - dark: Dark
    - light: Light
  - tint: 39
    $name: Tint (0-100)
    $description: How opaque the dock panel is. (Default = 39, the macOS Tahoe glass tint)
  - blur: 27
    $name: Blur (0-100)
    $description: How blurred the dock panel is. (Default = 27, the macOS Tahoe frost)
  - goldenGate: false
    $name: Golden Gate glass
    $description: WACOS Golden Gate look - a soft vertical white sheen on top of the liquid glass (macOS Tahoe has none).
  $name: Dock Panel
- magnification:
  - amount: 60
    $name: Amount (0-100)
    $description: How much the icons grow when hovered. (Default = 60)
  - range: 55
    $name: Range (0-100)
    $description: How far from the pointer icons grow. (Default = 55)
  - smoothing: 100
    $name: Smoothing (ms)
    $description: Duration of animation transitions. (Default = 100)
  - overWindows: true
    $name: Magnify over windows
    $description: Maximized windows reach down to the dock, and magnified icons rise over them.
  $name: Magnification
- items:
  - appsDivider: true
    $name: Divider after Start
    $description: A divider between Start and the rest of your apps.
  - systemTray: false
    $name: System tray
    $description: Show the clock and notification icons at the right of the screen. Off removes them (and the area they take up) completely.
  - recycleBin: true
    $name: Recycle Bin
    $description: Show the Recycle Bin at the right end of the dock, after a divider.
  $name: Dock Items
- behavior:
  - autoHide: false
    $name: Auto-hide
    $description: Hide the dock when the pointer leaves it (WACOS slip: a critically damped spring, with a thin bar left at the screen edge). Touch the bottom edge of the screen with the pointer to show it again.
  - onlyWhenMaximized: true
    $name: Only when a window covers the dock
    $description: Smart auto-hide (WACOS "ocultar=inteligente"): hide the dock only while the front window, or a dialog of its app, covers the dock's area; show it again when nothing does. Off hides the dock whenever the pointer leaves it.
  - hideNames: true
    $name: Hide icon names
    $description: Don't show the name tooltip when the pointer rests on an icon.
  - hideThumbnailsV2: true
    $name: Hide window thumbnails
    $description: Never show taskbar window preview thumbnails. With several windows of one app, use Alt+Tab or Task View to choose a window. Overrides the two thumbnail position settings below. (Default = on)
  - thumbnailsOnDock: true
    $name: Lower window thumbnails onto the dock
    $description: Move the window thumbnails down so they sit just above the dock, instead of above the taller (invisible) taskbar.
  - thumbnailAdjust: 0
    $name: Thumbnail position adjust (px, -100 to 100)
    $description: Fine-tune the thumbnails' height. Positive moves them down, negative up. (Default = 0)
  - clickAnimation: true
    $name: Click animations
    $description: The Launchpad and Recycle Bin icons dip when pressed, and icons in Launchpad dip when pressed.
  - minimizeAnimation: genie
    $name: Minimize animation
    $description: 'Genie: windows minimize into and restore out of their icon on the dock, using the "MacOS Minimize Animation" mod (it has to be installed and enabled). Windows default: the normal taskbar minimize animation.'
    $options:
    - genie: Genie
    - default: Windows default
  $name: Behavior
- volume:
  - enabled: true
    $name: Per-app volume
    $description: Scroll over an app's icon to change its volume, Ctrl+click it to mute or unmute.
  - step: 10
    $name: Volume step (1-100)
    $description: How much the volume changes with each notch of the mouse wheel. (Default = 10)
  - touchpadScroll: true
    $name: Touchpad scrolling
    $description: Read two-finger scrolling directly from a precision touchpad when normal scrolling does not work over the taskbar. Moving two fingers up raises the volume.
  - terseFormat: false
    $name: Compact tooltip
    $description: 'Show the volume with an emoji ("ðŸ”Š 64%") instead of text ("Volume: 64%").'
  - noAutoMute: false
    $name: No automatic mute toggle
    $description: By default an app is muted when its volume reaches zero and unmuted on any change to a non-zero volume. Turn this on to leave the mute state alone.
  $name: Volume
- launchpad:
  - enabled: true
    $name: Replace Start with Launchpad
    $description: Show the Launchpad icon where Start was, and open Launchpad from it.
  - columns: 7
    $name: Columns (3-12)
    $description: Icons per row on each page. (macOS default = 7)
  - rows: 5
    $name: Rows (2-8)
    $description: Rows of icons on each page. (macOS default = 5)
  - iconSize: 100
    $name: Icon size (40-130 %)
    $description: How big the icons are within their cells. (Default = 100)
  - showNames: true
    $name: Show app names
    $description: Show the name under each icon.
  - showSearch: true
    $name: Show search field
    $description: Show the search field at the top. Typing still searches when it's off.
  - blur: 60
    $name: Background blur (0-100)
    $description: How blurred the screen behind Launchpad is. (Default = 60)
  - dim: 35
    $name: Background darkness (0-100)
    $description: How much the background is darkened. (Default = 35)
  - animation: 250
    $name: Animation (ms)
    $description: How long opening and closing take. 0 turns it off. (Default = 250)
  - magnification: 40
    $name: Icon magnification (0-100)
    $description: How much the icon under the pointer grows (its neighbors grow a little too). 0 turns it off. (Default = 40)
  - closeOnLaunch: true
    $name: Close when an app is opened
    $description: Close Launchpad after opening an app.
  - closeOnClickOutside: true
    $name: Close when clicking empty space
    $description: Clicking the background between the icons closes Launchpad.
  - allApps: true
    $name: List all installed apps
    $description: List everything in the Start menu. Off lists only the shortcuts you add.
  - autoIcons: true
    $name: Automatic macOS icons
    $description: Give each app the matching macOS-style icon from the WACOS icon pack (listed from the WACOS repository on GitHub and cached). An icon you picked yourself always wins; right-click an app to switch between its Windows and macOS icon.
  - hotkey: win
    $name: Hot key
    $description: The Windows key by itself opens Launchpad; Windows-key combinations keep working.
    $options:
    - none: Off
    - win: Windows key
    - f4: F4
    - ctrlAltSpace: Ctrl+Alt+Space
    - ctrlAltL: Ctrl+Alt+L
    - winShiftW: Win+Shift+W
  - hotCorner: none
    $name: Hot corner
    $description: Show Launchpad when the pointer rests in this corner of the screen.
    $options:
    - none: Off
    - topLeft: Top left
    - topRight: Top right
    - bottomLeft: Bottom left
    - bottomRight: Bottom right
  - pinch: true
    $name: Four-finger pinch
    $description: Pinch with four fingers on a precision touchpad to open Launchpad.
  - shortcuts: [""]
    $name: App shortcuts
    $description: Full paths of apps, shortcuts, files or folders to show in Launchpad. Environment variables like %ProgramFiles% work.
  $name: Launchpad
*/
// ==/WindhawkModSettings==

#include <windhawk_utils.h>

#include <dwmapi.h>
#include <shellapi.h>
#include <shellscalingapi.h>
#include <powrprof.h>
#include <sddl.h>
#include <shlobj.h>
#include <shobjidl.h>
#include <dxgiformat.h>
#include <d2d1.h>
#include <dwrite.h>
#include <wincodec.h>
#include <commctrl.h>
#include <audiopolicy.h>
#include <endpointvolume.h>
#include <hidusage.h>
#include <mmdeviceapi.h>
#include <tlhelp32.h>
#include <winternl.h>
#include <winhttp.h>

#include <algorithm>
#include <atomic>
#include <charconv>
#include <chrono>
#include <cmath>
#include <functional>
#include <iterator>
#include <limits>
#include <list>
#include <memory>
#include <mutex>
#include <numeric>
#include <optional>
#include <regex>
#include <string>
#include <string_view>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>

#undef GetCurrentTime

#include <hidpi.h>  // Depends on hidusage.h.

#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.Foundation.Numerics.h>
#include <winrt/Windows.Graphics.Effects.h>
#include <winrt/Windows.ApplicationModel.DataTransfer.h>
#include <winrt/Windows.Storage.h>
#include <winrt/Windows.Storage.Streams.h>
#include <winrt/Windows.UI.h>
#include <winrt/Windows.UI.Composition.h>
#include <winrt/Windows.UI.Input.h>
#include <winrt/Windows.UI.ViewManagement.h>
#include <winrt/Windows.UI.Xaml.h>
#include <winrt/Windows.UI.Xaml.Automation.h>
#include <winrt/Windows.UI.Xaml.Controls.h>
#include <winrt/Windows.UI.Xaml.Controls.Primitives.h>
#include <winrt/Windows.UI.Xaml.Hosting.h>
#include <winrt/Windows.UI.Xaml.Input.h>
#include <winrt/Windows.UI.Xaml.Media.h>
#include <winrt/Windows.UI.Xaml.Media.Imaging.h>

namespace wadt = winrt::Windows::ApplicationModel::DataTransfer;
namespace wf = winrt::Windows::Foundation;
namespace wux = winrt::Windows::UI::Xaml;
namespace wuxc = winrt::Windows::UI::Xaml::Controls;
namespace wuxh = winrt::Windows::UI::Xaml::Hosting;
namespace wuxi = winrt::Windows::UI::Xaml::Input;
namespace wuxm = winrt::Windows::UI::Xaml::Media;
namespace wuc = winrt::Windows::UI::Composition;
namespace wge = winrt::Windows::Graphics::Effects;

// ---- Settings, as the user set them ----
int g_dockSize = 55;           // 0-100
float g_scale = 1.6f;          // from Magnification Amount: 0-100 -> 1.0-2.0
int g_dockTint = 20;           // 0-100
int g_dockBlur = 35;           // 0-100
int g_magnificationRange = 55; // 0-100
int g_dockTheme = 0;           // 0 = System (follows Windows), 1 = dark, 2 = light
bool g_dockGoldenGate = true;  // WACOS Golden Gate: glass sheen on the plate
int g_animationMs = 100;
bool g_showTrash = true;
bool g_appsDivider = true;
bool g_magnifyOverWindows = true;
bool g_autoHide = false;
bool g_hideNames = true;
bool g_thumbnailsOnDock = true;
bool g_hideThumbnails = true;
// When the mod (or a right-click menu) last opened a popup of its own, so that
// "Hide window thumbnails" doesn't mistake it for a thumbnail flyout.
ULONGLONG g_lastOwnPopupTick = 0;
int g_thumbnailAdjust = 0;
bool g_hideOnlyMaximized = true;
bool g_showTray = false;
bool g_clickAnim = true;
ULONGLONG g_lpLastToggleTick = 0;
bool g_lpPressOnStart = false;

// ---- Launchpad settings ----
bool g_lpEnabled = true;
int g_lpColumns = 7;
int g_lpRows = 5;
int g_lpIconSize = 100;
bool g_lpShowNames = true;
bool g_lpShowSearch = true;
int g_lpBlur = 60;
int g_lpDim = 35;
int g_lpAnimMs = 250;
int g_lpMagnify = 40;
bool g_lpCloseOnLaunch = true;
bool g_lpCloseOnClickOutside = true;
bool g_lpAllApps = true;
bool g_lpAutoIcons = true;  // macOS icons from the WACOS pack, see "WACOS icon pack"
int g_lpHotkey = 5;      // 0 = off, 1 = F4, 2 = Ctrl+Alt+Space, 3 = Ctrl+Alt+L, 4 = Win+Shift+W, 5 = Win
int g_lpHotCorner = 0;   // 0 = off, 1 = top left, 2 = top right, 3 = bottom left, 4 = bottom right
bool g_lpPinch = true;

// ---- Sizes derived from the settings (see ComputeSizes) ----
float g_iconSize = 39.0f;
float g_radius = 130.0f;       // effect radius
float g_buttonWidth = 47.0f;   // widened to fit the icon (see ApplyButtonWidth)
float g_buttonMargin = 2.5f;   // per side; negative pulls buttons together
float g_dockHeight = 65.0f;
float g_dockSidePadding = 15.0f;
float g_dockRadius = 20.0f;
float g_dockBottomGap = 7.0f;
int g_taskbarHeight = 85;      // 0 = leave the taskbar at its normal height
float g_iconLoadSize = 63;     // resolution icons are loaded at; 0 = Windows' own
float g_dividerSpace = 14.0f;  // room for a divider
float g_dividerHeight = 36.0f; // height of the divider line
float g_windowIconSize = 31.0f;  // art size of Windows' own icons (80% of the tile)
float g_trashSlot = 48.0f;     // room for the Recycle Bin itself
float g_trashSpace = 62.0f;    // room reserved after the last icon: divider + Recycle Bin

constexpr float kStockIconSize = 24;      // Windows 11 taskbar icon size
constexpr float kStockButtonWidth = 44;   // Windows 11 taskbar button width
constexpr int kMinTaskbarHeight = 40;     // keeps the clock from being squashed
constexpr float kButtonIconPadding = 8;   // a button is at least its icon + this wide

// Windows' own icons fill their square, while the macOS pack icons carry their
// own margin, so the Windows ones are drawn at 80% of the tile and the pack
// ones fill it (WACOS dock.rs art_win() / art_pack()).
constexpr float kWinIconArt = 0.80f;
// The Recycle Bin is a Windows icon with empty space around it; drawn at the
// tile size its glyph matches the macOS icons beside it.
constexpr float kTrashIconScale = 1.0f;

void ComputeSizes() {
    // Exponential, so every step of the slider feels the same:
    // 0 -> 18px, 20 -> 24px (Windows' own size), 55 -> 39px, 100 -> 73px.
    float icon = std::round(kStockIconSize * std::exp2((g_dockSize - 20) / 50.0f));
    g_iconSize = icon;

    // WACOS's Tahoe dock (dock.rs): the plate is the tile plus 0.156 above and
    // 0.148 below, 0.125 to each side, its corners 0.40 of the tile, and it
    // sits 0.10 above the screen edge. The icons stay centered in the plate,
    // which gives the same padding above and below.
    g_dockHeight = std::round(icon * (1.0f + 0.156f + 0.148f));
    g_dockSidePadding = std::round(icon * 0.125f);
    g_dockRadius = std::round(icon * 0.40f);
    g_dockBottomGap = std::round(icon * 0.10f);
    // Range 0-100: icons grow up to 1-6 icons from the pointer.
    g_radius = icon * (1 + g_magnificationRange / 20.0f);

    // Buttons stay at the stock width unless the icon needs more room.
    // The slot is 1.0625 tiles (WACOS), so the gap between the icons is 1/16
    // of a tile; the margins make every button take up exactly icon + gap.
    g_buttonWidth = std::max(kStockButtonWidth, icon + kButtonIconPadding);
    float gap = icon * 0.0625f;
    g_buttonMargin = (icon + gap - g_buttonWidth) / 2;

    g_windowIconSize = std::round(icon * kWinIconArt);

    // Separators: a 1px line 0.93 of a tile tall, centered in a 0.484-tile slot.
    g_dividerSpace = std::round(icon * 0.484f);
    g_dividerHeight = std::round(icon * 0.93f);

    // The Recycle Bin takes one slot, like any other icon.
    g_trashSlot = std::round(icon * 1.0625f);
    g_trashSpace = g_dividerSpace + g_trashSlot;

    // Icons are loaded at the largest size they're ever shown at: fully
    // magnified. Shown smaller, they're scaled down, which stays sharp.
    g_iconLoadSize = std::ceil(icon * g_scale);

    // The highest point the dock reaches: the top of the dock itself, or of a
    // fully magnified icon. The icon sits centered in the dock and grows
    // upward from its bottom edge, so its top ends up
    // bottomGap + (dock - icon) / 2 + scale * icon above the screen's bottom.
    // With little magnification, that's lower than the top of the dock.
    // The Recycle Bin is drawn larger (kTrashIconScale), so when magnified it
    // rises higher than any icon; include it, or the top edge of the taskbar
    // window would cut it.
    float element = g_showTrash ? std::max(icon, icon * kTrashIconScale) : icon;
    float dockTop = g_dockBottomGap + g_dockHeight;
    float iconTop = g_dockBottomGap + (g_dockHeight - element) / 2 + g_scale * element;
    float highest = std::max(dockTop, iconTop);

    // The taskbar is just tall enough for that (+2px so a magnified icon never
    // touches the edge).
    g_taskbarHeight = std::max((int)std::ceil(highest + 2), kMinTaskbarHeight);
}

// ---------------------------------------------------------------------------
// Shell jobs
// ---------------------------------------------------------------------------
// Things done through the Windows shell (recycling files, emptying the
// Recycle Bin) run on a thread pool thread, one at a time: they can take a
// while and show Windows' own progress and confirmation windows, which
// mustn't hold up the taskbar.

std::mutex g_shellJobsLock;
std::vector<std::function<void()>> g_shellJobs;
PTP_WORK g_shellJobWork = nullptr;  // created in Wh_ModInit

void CALLBACK RunShellJob(PTP_CALLBACK_INSTANCE, PVOID, PTP_WORK) {
    std::function<void()> job;
    {
        std::lock_guard lock(g_shellJobsLock);
        if (g_shellJobs.empty()) return;
        job = std::move(g_shellJobs.front());
        g_shellJobs.erase(g_shellJobs.begin());
    }
    HRESULT co = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    job();
    if (SUCCEEDED(co)) CoUninitialize();
}

void QueueShellJob(std::function<void()> job) {
    if (!g_shellJobWork) return;
    {
        std::lock_guard lock(g_shellJobsLock);
        g_shellJobs.push_back(std::move(job));
    }
    SubmitThreadpoolWork(g_shellJobWork);
}

// ---------------------------------------------------------------------------
// The mod's window
// ---------------------------------------------------------------------------
// A hidden window on the taskbar's thread, where Windows reports Recycle Bin
// changes, and where the mod's own updates are posted to run outside the
// taskbar's code. The app bars (see "Magnify over windows") are windows of
// the same class, and get screen and app bar changes.

constexpr WCHAR kWindowClass[] = L"Windhawk_" WH_MOD_ID;
constexpr UINT kAppBarMessage = WM_APP;              // ABN_* from the shell
constexpr UINT kUpdateOverWindowsMessage = WM_APP + 1;
constexpr UINT kTrashChangedMessage = WM_APP + 2;    // from SHChangeNotifyRegister
constexpr UINT kTrashCheckedMessage = WM_APP + 3;    // from CheckRecycleBin

std::atomic<HWND> g_modWindow = nullptr;

HINSTANCE ModuleInstance() {
    HMODULE module = nullptr;
    GetModuleHandleEx(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                          GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                      (LPCWSTR)&ModuleInstance, &module);
    return module;
}

LRESULT CALLBACK ModWindowProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);
void ScheduleOverWindows(bool autoHide);  // see "Magnify over windows"

// Launchpad (see the "Launchpad" sections)
void LaunchpadRequestToggle();
void LaunchpadRequestAdd();
void LaunchpadResetLayout();
void LaunchpadApplySettings();
void LaunchpadScanSoon();
void LaunchpadInit();
void LaunchpadDestroy();
void LaunchpadShutdownWork();
bool LaunchpadModMessage(UINT msg, WPARAM wParam, LPARAM lParam);
extern std::atomic<bool> g_unloading;

namespace Launchpad {
void TrackDockIcon(wux::FrameworkElement const& button, wux::FrameworkElement const& icon);
void PruneDockIcons();
void RestoreDockIcons();
void ReapplyDockIcons();
}  // namespace Launchpad

bool RegisterWindowClass() {
    static bool registered = [] {
        WNDCLASS wc{};
        wc.lpfnWndProc = ModWindowProc;
        wc.hInstance = ModuleInstance();
        wc.lpszClassName = kWindowClass;
        return RegisterClass(&wc) != 0;
    }();
    return registered;
}

// Run on the taskbar's thread.
HWND EnsureModWindow() {
    if (!g_modWindow && RegisterWindowClass()) {
        g_modWindow = CreateWindowEx(0, kWindowClass, L"", 0, 0, 0, 0, 0, HWND_MESSAGE, nullptr,
                                     ModuleInstance(), nullptr);
    }
    return g_modWindow;
}

// ---------------------------------------------------------------------------
// Shared raw mouse input
// ---------------------------------------------------------------------------
// "Top Menu Bar"'s push-to-show needs the mouse's raw movement, because the
// pointer stops at the edge of the screen. Windows allows only ONE raw-input
// registration for the mouse per process, and that mod shares explorer.exe
// with this one ("MacOS Style Dock" and "Top Menu Bar"): registering again
// silently replaces the other mod's registration, and removing it removes both.
//
// So they share it. Whoever registers first receives WM_INPUT and passes the
// movement on to the other mod's window, which asks for it through a "want"
// flag in a small block of shared memory. A mod never takes over a
// registration the other one is using, and never removes it while the other
// still needs it. This mod has no push to show any more (WACOS auto-hide only
// looks at the pointer's position), so it never asks for the movement itself:
// it just keeps a registration it may still hold for the bar alive while the
// bar wants it, and lets go when nobody does.
namespace SharedRaw {

constexpr int kDock = 0, kBar = 1;
constexpr int kMe = kDock, kPeer = kBar;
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
        Wh_Log(L"Raw mouse input failed (%u)", GetLastError());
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

// ---------------------------------------------------------------------------
// The actual feature
// ---------------------------------------------------------------------------

struct Button {
    winrt::weak_ref<wux::FrameworkElement> element;
    wf::IInspectable originalMargin{nullptr};  // local value, may be UnsetValue
    int64_t marginToken = 0;
    // Buttons that don't belong in the dock (File Explorer, Task View, Search,
    // Widgets...) are kept collapsed (see ShouldHideButton). The visibility
    // the taskbar itself wants is remembered, to put back on unload.
    wux::Visibility originalVisibility = wux::Visibility::Visible;
    int64_t visibilityToken = 0;
    bool hiddenByMod = false;
    bool selfChange = false;  // we're the one changing its Visibility
    wux::FrameworkElement::SizeChanged_revoker sizeChanged;
    // The button's template root, widened to fit the icon (ApplyButtonWidth).
    winrt::weak_ref<wux::FrameworkElement> root;
    wf::IInspectable originalRootMinWidth{nullptr};
    // Its icon column, for app buttons (ApplyIconColumn): the taskbar's own
    // width, and the one we last set.
    double originalIconColumn = 0;
    double appliedIconColumn = 0;
    // Room on either side, beyond the spacing: for a divider or the Recycle
    // Bin, and to move File Explorer (see LayOutButtons).
    float extraLeft = 0, extraRight = 0;
    // The name tooltip, taken off while "Hide icon names" is on.
    wf::IInspectable originalToolTip{nullptr};
    bool toolTipTaken = false;
    bool toolTipSelf = false;  // we're the one changing it
    int64_t toolTipToken = 0;
};

// Containers holding event revokers or XAML objects are marked no_destroy:
// when Explorer exits, XAML shuts down before globals are destroyed, and
// destroying them then could crash it. They're wrapped in std::optional so
// that ResetAll can destroy them when the mod is unloaded (.reset()).
// Globals holding only weak references and plain values don't need this.
[[clang::no_destroy]] std::optional<std::list<Button>> g_buttons{std::in_place};

Button* FindButton(wux::FrameworkElement const& el) {
    if (!g_buttons) return nullptr;
    for (auto& b : *g_buttons) {
        if (b.element.get() == el) return &b;
    }
    return nullptr;
}

// Side margins set the space between buttons: negative pulls neighbors
// closer together, positive pushes them apart. Some buttons get extra room on
// top (see LayOutButtons), which the taskbar lays the dock out with. Only
// writes when different, since it also runs from the Margin change callback
// (see OnButtonAdded).
void ApplySpacing(wux::FrameworkElement const& el) {
    Button* b = FindButton(el);
    wux::Thickness want{g_buttonMargin + (b ? b->extraLeft : 0), 0,
                        g_buttonMargin + (b ? b->extraRight : 0), 0};
    auto m = el.Margin();
    if (m.Left != want.Left || m.Top != want.Top || m.Right != want.Right ||
        m.Bottom != want.Bottom) {
        el.Margin(want);
    }
}

// Puts back a property's value as read with ReadLocalValue: the value set
// on the element itself, or none (UnsetValue).
void RestoreLocalValue(wux::FrameworkElement const& el, wux::DependencyProperty const& dp,
                       wf::IInspectable const& value) {
    if (!value || value == wux::DependencyProperty::UnsetValue()) {
        el.ClearValue(dp);
    } else {
        el.SetValue(dp, value);
    }
}

float GetRowOffsetY(wux::DependencyObject const& row);
void PlaceIndicator(wux::FrameworkElement const& button, float s);

// The point a button is magnified around: the bottom edge of its icon. The
// icon is centered in its button, so that's half an icon below the center.
float ButtonPivotY(wux::FrameworkElement const& button) {
    return (float)button.ActualHeight() / 2 + g_iconSize / 2;
}

// Scale the icon (growing upward from the icon's bottom edge), shift it
// sideways by `tx` pixels, and move it down onto the dock by its row's
// vertical offset (see MeasurePlate). None of this affects the taskbar's
// layout.
void SetScale(wux::FrameworkElement const& el, float s, float tx = 0) {
    if (!std::isfinite(s) || !std::isfinite(tx)) return;  // bad measurement: leave it be
    auto visual = wuxh::ElementCompositionPreview::GetElementVisual(el);
    visual.CenterPoint({(float)el.ActualWidth() / 2, ButtonPivotY(el), 0});
    visual.Scale({s, s, 1});
    float ty = GetRowOffsetY(wuxm::VisualTreeHelper::GetParent(el));
    wuxh::ElementCompositionPreview::SetIsTranslationEnabled(el, true);
    visual.Properties().InsertVector3(L"Translation", {tx, ty, 0});
    // Everything inside the button moves with it; the running indicator gets
    // pulled back down to the bottom of the dock.
    PlaceIndicator(el, s);
}

// The row of icons the pointer is currently over. Its positions are re-read
// every frame (see OnFrame), so it follows apps opening, closing and being
// dragged to a new spot.
struct RowItem {
    winrt::weak_ref<wux::FrameworkElement> element;
    float center = 0;  // horizontal center, in the row's coordinates
    float width = 0;
    float scale = 1.0f;
    float shift = 0;
    bool trash = false;  // the Recycle Bin, which isn't a taskbar button
};

std::vector<RowItem> g_row;
// OnFrame is UI-thread-owned; retain capacity across frames to avoid heap
// allocation whenever the dock animates at the display refresh rate.
std::vector<float> g_frameScales;
winrt::weak_ref<wux::UIElement> g_rowParent;

// Latest pointer state. Pointer events only write these; the per-frame
// update below reads them.
bool g_pointerOver = false;
bool g_dockExpanded = false;  // icons magnified or about to be (see ClipTaskbars)
// The plate's Composition backdrop blur drops out while a virtual desktop
// slides and runs blank for a moment after it lands, so the current desktop
// id is watched on a timer and the plates' blur visuals are re-created for a
// short while after every change (see GlassTick).
constexpr UINT_PTR kGlassTimer = 5;  // on the mod's window
constexpr ULONGLONG kGlassRefreshMs = 1800;
constexpr UINT kGlassTickMs = 40;
BYTE g_lastDesktopId[16] = {};
bool g_haveDesktopId = false;
ULONGLONG g_glassRefreshUntil = 0;

// Auto-hide: the dock slides down out of the taskbar window (see
// ApplyHideOffset) and the pointer is watched to bring it back (see
// AutoHideTick).
bool g_dockHidden = false;     // auto-hide target
bool g_launchpadOpen = false;  // Launchpad has its own hide request
float g_hideProgress = 0;      // 0 = shown, 1 = completely hidden
// Launchpad drives a separate, time-bounded transition so the dock finishes
// moving with the Launchpad animation instead of trailing behind it.
bool g_lpHideAnimationActive = false;
float g_lpHideFrom = 0.0f;
float g_lpHideTo = 0.0f;
float g_lpHideElapsed = 0.0f;
float g_lpHideDuration = 0.0f;
bool g_hiddenFull = false;     // completely hidden: the window catches nothing
void ApplyHideOffset();

// Critically damped spring for the auto-hide reveal (WACOS dock.rs
// reveal_spring = Spring::at(1.0, 19.0), anim.rs Spring::step): it starts and
// ends without a jolt, and keeps its velocity when the pointer turns around
// mid-way, so the dock reverses smoothly instead of starting over.
// Windows' "Show animations in Windows" switch (WACOS anim.rs reduce_motion:
// the dock then appears and disappears without sliding).
bool SystemAnimationsOn() {
    static BOOL on = TRUE;
    static ULONGLONG checked = 0;
    ULONGLONG now = GetTickCount64();
    if (!checked || now - checked >= 1000) {
        checked = now;
        on = TRUE;
        SystemParametersInfoW(0x1042 /*SPI_GETCLIENTAREAANIMATION*/, 0, &on, 0);
    }
    return on != FALSE;
}

struct Spring {
    float value = 1.0f;     // 1 = shown (WACOS reveal), 0 = hidden
    float velocity = 0.0f;
    float target = 1.0f;
    float omega = 19.0f;
    void snap(float v) {
        value = target = v;
        velocity = 0.0f;
    }
    bool settled() const { return value == target && velocity == 0.0f; }
    float step(float dt) {
        if (!std::isfinite(target)) {
            snap(0.0f);
            return 0.0f;
        }
        if (!SystemAnimationsOn() || !std::isfinite(dt) || dt <= 0.0f ||
            !std::isfinite(value) || !std::isfinite(velocity) || !(omega > 0.0f)) {
            // reduce_motion() snaps straight to the target (anim.rs Spring::step).
            value = target;
            velocity = 0.0f;
            return value;
        }
        dt = std::min(dt, 0.1f);
        float distance = value - target;
        float c = velocity + omega * distance;
        float decay = std::exp(-omega * dt);
        float next = (distance + c * dt) * decay;
        velocity = (c - omega * (distance + c * dt)) * decay;
        value = target + next;
        if (!std::isfinite(value) || !std::isfinite(velocity)) {
            value = target;
            velocity = 0.0f;
        } else if (std::fabs(next) < 0.001f && std::fabs(velocity) < 0.01f) {
            value = target;
            velocity = 0.0f;
        }
        return value;
    }
};
Spring g_revealSpring;

// WACOS anim.rs bezier(): cubic-bezier through (x1,y1),(x2,y2); y at x = t.
float BezierEase(float t, float x1, float y1, float x2, float y2) {
    if (t <= 0.0f) return 0.0f;
    if (t >= 1.0f) return 1.0f;
    auto bx = [=](float u) {
        float v = 1.0f - u;
        return 3.0f * v * v * u * x1 + 3.0f * v * u * u * x2 + u * u * u;
    };
    auto by = [=](float u) {
        float v = 1.0f - u;
        return 3.0f * v * v * u * y1 + 3.0f * v * u * u * y2 + u * u * u;
    };
    auto dx = [=](float u) {
        float v = 1.0f - u;
        return 3.0f * v * v * x1 + 6.0f * v * u * (x2 - x1) + 3.0f * u * u * (1.0f - x2);
    };
    float u = t;
    for (int i = 0; i < 6; i++) {
        float e = bx(u) - t, d = dx(u);
        if (std::fabs(e) < 1e-4f || std::fabs(d) < 1e-6f) break;
        u -= e / d;
    }
    if (!(u >= 0.0f && u <= 1.0f) || std::fabs(bx(u) - t) > 1e-3f) {
        float lo = 0.0f, hi = 1.0f;
        u = t;
        for (int i = 0; i < 30; i++) {
            float x = bx(u);
            if (std::fabs(x - t) < 1e-5f) break;
            if (x < t) lo = u;
            else hi = u;
            u = (lo + hi) / 2.0f;
        }
    }
    return by(u);
}

// WACOS anim.rs ease_in_out: cubic-bezier(0.42, 0, 0.58, 1).
float EaseInOut(float t) {
    return BezierEase(t, 0.42f, 0.0f, 0.58f, 1.0f);
}

// How far the dock slides down to hide: WACOS dock.rs hide = (1 -
// ease_in_out(reveal)) * (tile + pads + margin + 2), which in the dock's own
// terms is the plate, the gap under it and 2, in layout (DIP) units.
float HideOffsetY() {
    float reveal = std::clamp(1.0f - g_hideProgress, 0.0f, 1.0f);
    return (1.0f - EaseInOut(reveal)) * (g_dockHeight + g_dockBottomGap + 2.0f);
}
void GlassTick();
float g_pointerX = 0;

// Which end of the dock stays put as it grows and shrinks, and the most it
// has grown during this hover (see OnFrame).
bool g_anchorLeftEnd = true;
float g_maxGrowth = 0, g_lastGrowth = 0;

// ---- Hidden taskbar background ----

struct HiddenBackground {
    winrt::weak_ref<wux::FrameworkElement> element;
    double originalOpacity = 1.0;
};

std::list<HiddenBackground> g_backgrounds;

// Makes the taskbar's background invisible (opacity 0), remembering how to
// put it back. Opacity rather than Collapsed, so it still catches clicks on
// the taskbar's empty space.
void HideBackground(wux::FrameworkElement const& el) {
    if (el.Name() != L"BackgroundControl") return;
    g_backgrounds.remove_if([](HiddenBackground const& b) { return !b.element.get(); });
    for (auto& b : g_backgrounds) {
        if (b.element.get() == el) return;
    }
    g_backgrounds.push_back({winrt::make_weak(el), el.Opacity()});
    el.Opacity(0);
    Wh_Log(L"Taskbar background hidden");
}

void RestoreHidden(HiddenBackground const& b) {
    if (auto el = b.element.get()) {
        try { el.Opacity(b.originalOpacity); } catch (...) {}
    }
}

void RestoreBackgrounds() {
    for (auto& b : g_backgrounds) RestoreHidden(b);
    g_backgrounds.clear();
}

// ---- Finding the taskbar's elements ----

// Calls `f` for every element under `parent`, at most `depth` levels down.
// `f` returns false to skip that element's own children.
template <typename F>
void ForEachDescendant(wux::DependencyObject const& parent, int depth, F& f) {
    int count = wuxm::VisualTreeHelper::GetChildrenCount(parent);
    for (int i = 0; i < count; i++) {
        auto child = wuxm::VisualTreeHelper::GetChild(parent, i);
        bool descend = true;
        if (auto el = child.try_as<wux::FrameworkElement>()) descend = f(el);
        if (descend && depth > 1) ForEachDescendant(child, depth - 1, f);
    }
}

// The taskbar (Taskbar.TaskbarFrame) that `el` is in, or null.
wux::FrameworkElement FindTaskbarFrame(wux::FrameworkElement const& el) {
    wux::DependencyObject current = el;
    for (int depth = 0; current && depth < 20; depth++) {
        if (winrt::get_class_name(current) == L"Taskbar.TaskbarFrame") {
            return current.try_as<wux::FrameworkElement>();
        }
        current = wuxm::VisualTreeHelper::GetParent(current);
    }
    return nullptr;
}

// ---- Button highlight ----
// The rounded box behind each icon when it's hovered or its window is active
// ("BackgroundElement"), and its stacked copy for apps with several windows
// ("MultiWindowElement"). Each is hidden two ways at once: Opacity 0, and
// Collapsed, which isn't drawn at all whatever its opacity. The taskbar fades
// a new app's highlight in with an animation on Opacity, and an animation
// always beats a value we set, so opacity alone would leave it visible. If
// the taskbar later sets either property itself, it's hidden again.

struct HiddenHighlight {
    winrt::weak_ref<wux::FrameworkElement> element;
    double originalOpacity = 1.0;
    wux::Visibility originalVisibility = wux::Visibility::Visible;
    int64_t opacityToken = 0, visibilityToken = 0;
};

std::vector<HiddenHighlight> g_highlights;

void ApplyHighlightHidden(wux::UIElement const& el) {
    if (el.Opacity() != 0) el.Opacity(0);
    if (el.Visibility() != wux::Visibility::Collapsed) el.Visibility(wux::Visibility::Collapsed);
}

void HideHighlight(wux::FrameworkElement const& el) {
    // Forget the highlights of buttons that are gone.
    g_highlights.erase(std::remove_if(g_highlights.begin(), g_highlights.end(),
                                      [](HiddenHighlight& h) { return !h.element.get(); }),
                       g_highlights.end());
    for (auto& h : g_highlights) {
        if (h.element.get() == el) return;
    }
    auto& h = g_highlights.emplace_back();
    h.element = winrt::make_weak(el);
    h.originalOpacity = el.Opacity();
    h.originalVisibility = el.Visibility();
    auto rehide = [](wux::DependencyObject const& sender, wux::DependencyProperty const&) {
        try {
            if (auto ui = sender.try_as<wux::UIElement>()) ApplyHighlightHidden(ui);
        } catch (...) {}
    };
    h.opacityToken = el.RegisterPropertyChangedCallback(wux::UIElement::OpacityProperty(), rehide);
    h.visibilityToken =
        el.RegisterPropertyChangedCallback(wux::UIElement::VisibilityProperty(), rehide);
    ApplyHighlightHidden(el);
}

void RestoreHighlights() {
    for (auto& h : g_highlights) {
        auto el = h.element.get();
        if (!el) continue;
        try {
            el.UnregisterPropertyChangedCallback(wux::UIElement::OpacityProperty(),
                                                 h.opacityToken);
            el.UnregisterPropertyChangedCallback(wux::UIElement::VisibilityProperty(),
                                                 h.visibilityToken);
            el.Opacity(h.originalOpacity);
            el.Visibility(h.originalVisibility);
        } catch (...) {}
    }
    g_highlights.clear();
}

// ---- Icon size ----
// The image named "Icon" inside each button. Windows sizes it at 24px; we
// give it the dock's icon size, and set it again whenever the taskbar puts
// its own size back. Resizing the image (rather than scaling the button)
// lets Windows draw the icon from its full-resolution source, so it stays
// sharp as long as that source is big enough.

struct IconImage {
    winrt::weak_ref<wux::FrameworkElement> element;
    wf::IInspectable originalWidth{nullptr};   // local values, may be UnsetValue
    wf::IInspectable originalHeight{nullptr};
    int64_t widthToken = 0, heightToken = 0;
};

[[clang::no_destroy]] std::optional<std::list<IconImage>> g_iconImages{std::in_place};

float TileArtSize(wux::FrameworkElement const& el);

void ApplyIconSize(wux::FrameworkElement const& el) {
    float size = TileArtSize(el);
    // Width() is NaN when unset, and NaN != anything, so this also covers it.
    if (el.Width() != size) el.Width(size);
    if (el.Height() != size) el.Height(size);
}

void TrackIconImage(wux::FrameworkElement const& el) {
    for (auto& i : *g_iconImages) {
        if (i.element.get() == el) return;
    }
    auto& i = g_iconImages->emplace_back();
    i.element = winrt::make_weak(el);
    i.originalWidth = el.ReadLocalValue(wux::FrameworkElement::WidthProperty());
    i.originalHeight = el.ReadLocalValue(wux::FrameworkElement::HeightProperty());
    auto reapply = [](wux::DependencyObject const& sender, wux::DependencyProperty const&) {
        try {
            if (auto fe = sender.try_as<wux::FrameworkElement>()) ApplyIconSize(fe);
        } catch (...) {}
    };
    i.widthToken =
        el.RegisterPropertyChangedCallback(wux::FrameworkElement::WidthProperty(), reapply);
    i.heightToken =
        el.RegisterPropertyChangedCallback(wux::FrameworkElement::HeightProperty(), reapply);
    ApplyIconSize(el);
}

// Undoes TrackIconImage for one image.
void ReleaseIconImage(IconImage const& i) {
    auto el = i.element.get();
    if (!el) return;
    try {
        el.UnregisterPropertyChangedCallback(wux::FrameworkElement::WidthProperty(),
                                             i.widthToken);
        el.UnregisterPropertyChangedCallback(wux::FrameworkElement::HeightProperty(),
                                             i.heightToken);
        RestoreLocalValue(el, wux::FrameworkElement::WidthProperty(), i.originalWidth);
        RestoreLocalValue(el, wux::FrameworkElement::HeightProperty(), i.originalHeight);
    } catch (...) {}
}

void RestoreIconImages() {
    for (auto& i : *g_iconImages) ReleaseIconImage(i);
    g_iconImages->clear();
    Launchpad::RestoreDockIcons();
}

// A visible taskbar button and where it sits inside its row.
struct Icon {
    wux::FrameworkElement element{nullptr};
    float left = 0;  // in the row's coordinates
    float top = 0;
    float width = 0;
    float height = 0;
    // The space the taskbar laid it out in, margins included. These tile the
    // row in the taskbar's own order, whatever the margins move the buttons to.
    float slotLeft = 0, slotWidth = 0;
};

// All visible tracked buttons whose parent is `parent`.
std::vector<Icon> GetIcons(wux::UIElement const& parent) {
    std::vector<Icon> icons;
    for (auto& b : *g_buttons) {
        auto other = b.element.get();
        // A NaN size (during a layout pass) must be skipped too: it fails
        // every comparison, so it would otherwise poison the measurements.
        float width = other ? (float)other.ActualWidth() : 0;
        float height = other ? (float)other.ActualHeight() : 0;
        if (!other || other.Visibility() != wux::Visibility::Visible ||
            !(width > 0) || !std::isfinite(width) || !std::isfinite(height)) {
            continue;
        }
        if (wuxm::VisualTreeHelper::GetParent(other) != parent) continue;
        // Where the taskbar laid the button out. Unlike TransformToVisual,
        // this ignores the scaling/shifting we apply, so measurements taken
        // while icons are magnified are still correct.
        auto slot = wuxc::Primitives::LayoutInformation::GetLayoutSlot(other);
        auto margin = other.Margin();
        float x = slot.X + (float)margin.Left;
        float y = slot.Y + (float)margin.Top;
        if (!std::isfinite(x) || !std::isfinite(y) || !std::isfinite(slot.Width)) continue;
        // Skip recycled buttons parked out of view by the taskbar.
        if (y < -height || y > height) continue;
        icons.push_back({other, x, y, width, height, slot.X, slot.Width});
    }
    return icons;
}

// ---- Dock plate: a rounded box drawn behind each taskbar's icons ----

// Blur 100 = this much Gaussian blur. 50 gives 30, the same as Windows' own
// acrylic material.
constexpr float kMaxBlur = 60;
// WACOS liquid glass vibrancy: the frost is blurred and boosted in saturation.
constexpr float kGlassSaturation = 1.65f;

// A Gaussian blur for Windows.UI.Composition. Composition takes effects as
// descriptions it hands to Direct2D, normally built with the Win2D library;
// Explorer doesn't ship Win2D, so this describes the one effect we need
// ourselves, the same way Win2D does.
enum DOCK_EFFECT_PROPERTY_MAPPING : int {
    DOCK_EFFECT_PROPERTY_MAPPING_UNKNOWN = 0,
    DOCK_EFFECT_PROPERTY_MAPPING_DIRECT = 1,
};

MIDL_INTERFACE("2FC57384-A068-44D7-A331-30982FCF7177")
IDockGraphicsEffectD2D1Interop : public IUnknown {
public:
    virtual HRESULT STDMETHODCALLTYPE GetEffectId(GUID* id) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetNamedPropertyMapping(
        LPCWSTR name, UINT* index, DOCK_EFFECT_PROPERTY_MAPPING* mapping) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetPropertyCount(UINT* count) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetProperty(UINT index, void** value) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetSource(UINT index, void** source) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetSourceCount(UINT* count) = 0;
};
__CRT_UUID_DECL(IDockGraphicsEffectD2D1Interop, 0x2fc57384, 0xa068, 0x44d7, 0xa3, 0x31, 0x30,
                0x98, 0x2f, 0xcf, 0x71, 0x77)

// CLSID_D2D1GaussianBlur
constexpr GUID kGaussianBlurId = {
    0x1feb6d69, 0x2fe6, 0x4ac9, {0x8c, 0x58, 0x1d, 0x7f, 0x93, 0xe7, 0xa6, 0xa5}};

class GaussianBlurEffect
    : public winrt::implements<GaussianBlurEffect, wge::IGraphicsEffect,
                               wge::IGraphicsEffectSource, IDockGraphicsEffectD2D1Interop> {
public:
    GaussianBlurEffect(float amount, wge::IGraphicsEffectSource const& source)
        : m_amount(amount), m_source(source) {}

    winrt::hstring Name() { return m_name; }
    void Name(winrt::hstring const& name) { m_name = name; }

    HRESULT STDMETHODCALLTYPE GetEffectId(GUID* id) override {
        *id = kGaussianBlurId;
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE GetNamedPropertyMapping(
        LPCWSTR name, UINT* index, DOCK_EFFECT_PROPERTY_MAPPING* mapping) override {
        if (_wcsicmp(name, L"BlurAmount") != 0) return E_INVALIDARG;
        *index = 0;
        *mapping = DOCK_EFFECT_PROPERTY_MAPPING_DIRECT;
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE GetPropertyCount(UINT* count) override {
        *count = 3;
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE GetProperty(UINT index, void** value) override {
        try {
            wf::IInspectable v;
            switch (index) {
                case 0: v = wf::PropertyValue::CreateSingle(m_amount); break;  // std. deviation
                case 1: v = wf::PropertyValue::CreateUInt32(1); break;  // optimization: balanced
                case 2: v = wf::PropertyValue::CreateUInt32(1); break;  // border mode: hard
                default: return E_INVALIDARG;
            }
            *value = winrt::detach_abi(v.as<wf::IPropertyValue>());
            return S_OK;
        } catch (...) {
            return winrt::to_hresult();
        }
    }
    HRESULT STDMETHODCALLTYPE GetSource(UINT index, void** source) override {
        if (index != 0) return E_INVALIDARG;
        winrt::copy_to_abi(m_source, *source);
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE GetSourceCount(UINT* count) override {
        *count = 1;
        return S_OK;
    }

private:
    float m_amount;
    wge::IGraphicsEffectSource m_source;
    winrt::hstring m_name;
};

// CLSID_D2D1Saturation
constexpr GUID kSaturationId = {
    0x5cb2d9cf, 0x327d, 0x459f, {0xa0, 0xce, 0x40, 0xc0, 0xb2, 0x08, 0x6b, 0xf7}};

// Saturation, the second half of the liquid glass frost (WACOS: blur sigma
// 16 + saturation 1.65). Described to Composition the same way as the blur.
class SaturationEffect
    : public winrt::implements<SaturationEffect, wge::IGraphicsEffect,
                               wge::IGraphicsEffectSource, IDockGraphicsEffectD2D1Interop> {
public:
    SaturationEffect(float saturation, wge::IGraphicsEffectSource const& source)
        : m_saturation(saturation), m_source(source) {}

    winrt::hstring Name() { return m_name; }
    void Name(winrt::hstring const& name) { m_name = name; }

    HRESULT STDMETHODCALLTYPE GetEffectId(GUID* id) override {
        *id = kSaturationId;
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE GetNamedPropertyMapping(
        LPCWSTR name, UINT* index, DOCK_EFFECT_PROPERTY_MAPPING* mapping) override {
        if (_wcsicmp(name, L"Saturation") != 0) return E_INVALIDARG;
        *index = 0;
        *mapping = DOCK_EFFECT_PROPERTY_MAPPING_DIRECT;
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE GetPropertyCount(UINT* count) override {
        *count = 1;
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE GetProperty(UINT index, void** value) override {
        if (index != 0) return E_INVALIDARG;
        try {
            *value = winrt::detach_abi(wf::PropertyValue::CreateSingle(m_saturation));
            return S_OK;
        } catch (...) {
            return winrt::to_hresult();
        }
    }
    HRESULT STDMETHODCALLTYPE GetSource(UINT index, void** source) override {
        if (index != 0) return E_INVALIDARG;
        winrt::copy_to_abi(m_source, *source);
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE GetSourceCount(UINT* count) override {
        *count = 1;
        return S_OK;
    }

private:
    float m_saturation;
    wge::IGraphicsEffectSource m_source;
    winrt::hstring m_name;
};

// Liquid glass frost: what's behind the plate, blurred and a little more
// saturated (macOS vibrancy). Falls back to a plain blur, then to the system
// backdrop, if an effect isn't available.
wuc::CompositionBrush MakeFrostBrush(wuc::Compositor const& compositor, float amount,
                                     float saturation) {
    auto source = wuc::CompositionEffectSourceParameter(L"Backdrop");
    if (amount > 0.01f) {
        try {
            auto blur = winrt::make<GaussianBlurEffect>(amount, source);
            if (saturation > 0.01f) {
                try {
                    auto effect = winrt::make<SaturationEffect>(saturation, blur);
                    auto brush = compositor.CreateEffectFactory(effect).CreateBrush();
                    brush.SetSourceParameter(L"Backdrop", compositor.CreateBackdropBrush());
                    return brush;
                } catch (...) {
                    Wh_Log(L"Dock glass: saturation unavailable: 0x%08X", winrt::to_hresult());
                }
            }
            auto brush = compositor.CreateEffectFactory(blur).CreateBrush();
            brush.SetSourceParameter(L"Backdrop", compositor.CreateBackdropBrush());
            return brush;
        } catch (...) {
            Wh_Log(L"Dock glass: blur unavailable: 0x%08X", winrt::to_hresult());
        }
    } else if (saturation > 0.01f) {
        // No blur, but the colour boost on its own still works.
        try {
            auto effect = winrt::make<SaturationEffect>(saturation, source);
            auto brush = compositor.CreateEffectFactory(effect).CreateBrush();
            brush.SetSourceParameter(L"Backdrop", compositor.CreateBackdropBrush());
            return brush;
        } catch (...) {
            Wh_Log(L"Dock glass: saturation unavailable: 0x%08X", winrt::to_hresult());
        }
    }
    return compositor.CreateBackdropBrush();
}

// Puts a blurred (and saturated) copy of what's behind `host` inside it, with
// rounded corners. Returns the corner shape so its radius can be changed
// later, or nothing when the blur is off.
wuc::CompositionRoundedRectangleGeometry SetBlurVisual(wux::UIElement const& host, float amount,
                                                       float saturation) {
    if (amount <= 0) {
        wuxh::ElementCompositionPreview::SetElementChildVisual(host, nullptr);
        return nullptr;
    }
    auto hostVisual = wuxh::ElementCompositionPreview::GetElementVisual(host);
    auto compositor = hostVisual.Compositor();

    auto brush = MakeFrostBrush(compositor, amount, saturation);

    auto sprite = compositor.CreateSpriteVisual();
    sprite.Brush(brush);

    // Follow the host element's size, and clip to the dock's rounded shape.
    auto size = compositor.CreateExpressionAnimation(L"host.Size");
    size.SetReferenceParameter(L"host", hostVisual);
    sprite.StartAnimation(L"Size", size);
    auto shape = compositor.CreateRoundedRectangleGeometry();
    shape.CornerRadius({g_dockRadius, g_dockRadius});
    shape.StartAnimation(L"Size", size);
    sprite.Clip(compositor.CreateGeometricClip(shape));

    wuxh::ElementCompositionPreview::SetElementChildVisual(host, sprite);
    return shape;
}

// ---- Click animations ----
// A press makes an icon dip, and letting go springs it back. They're Composition animations on
// the icon's own picture (not the button around it, which the magnification moves
// and scales), so they run smoothly by themselves and add to the magnification.

// The picture inside a Launchpad or Recycle Bin button.
wux::UIElement IconOf(wf::IInspectable const& sender) {
    if (auto grid = sender.try_as<wuxc::Grid>()) {
        if (grid.Children().Size() > 0) return grid.Children().GetAt(0);
    }
    return nullptr;
}

void PressIcon(wux::UIElement const& el, bool down) {
    if (!g_clickAnim || !el) return;
    auto visual = wuxh::ElementCompositionPreview::GetElementVisual(el);
    auto compositor = visual.Compositor();
    if (auto fe = el.try_as<wux::FrameworkElement>()) {
        visual.CenterPoint({(float)fe.ActualWidth() / 2, (float)fe.ActualHeight() / 2, 0});
    }
    if (down) {
        auto dip = compositor.CreateVector3KeyFrameAnimation();
        dip.InsertKeyFrame(1.0f, {0.84f, 0.84f, 1.0f},
                           compositor.CreateCubicBezierEasingFunction({0.2f, 0.7f}, {0.3f, 1.0f}));
        dip.Duration(std::chrono::milliseconds(90));
        visual.StartAnimation(L"Scale", dip);
    } else {
        auto spring = compositor.CreateSpringVector3Animation();
        using Float3 = winrt::Windows::Foundation::Numerics::float3;
        spring.FinalValue(
            winrt::box_value(Float3{1.0f, 1.0f, 1.0f})
                .as<wf::IReference<Float3>>());
        spring.DampingRatio(0.45f);
        spring.Period(std::chrono::milliseconds(60));
        visual.StartAnimation(L"Scale", spring);
    }
}

// Liquid glass rim pieces (see BuildRim).
struct RimPart {
    wuc::CompositionRoundedRectangleGeometry geometry{nullptr};
    float inset = 0;
};
struct RimGradient {
    wuc::CompositionLinearGradientBrush brush{nullptr};
    bool back = false;  // bottom-right corner; the other one is the top-left
};

// The plate is a stack of layers in a grid: the blur at the bottom, the tint
// over it, and the liquid glass rim (plus an optional Golden Gate sheen) on
// top.
struct Plate {
    winrt::weak_ref<wux::UIElement> row;     // the icons' parent
    winrt::weak_ref<wuxc::Panel> panel;      // the row's parent; the plate lives here
    wuxc::Grid root{nullptr};                // gets positioned and sized
    wuxc::Border blurHost{nullptr};
    wuxc::Border tint{nullptr};
    wuxc::Border glass{nullptr};  // rim host (and optional Golden Gate sheen)
    winrt::weak_ref<wux::FrameworkElement> frame;  // the taskbar it's in
    wuc::CompositionRoundedRectangleGeometry blurShape{nullptr};
    float appliedBlur = -1;
    // Liquid glass rim, drawn as Composition shapes in the glass layer.
    wuc::ShapeVisual rim{nullptr};
    std::vector<RimPart> rimParts;
    std::vector<RimGradient> rimGradients;
    float rimW = -1, rimH = -1, rimRadius = -1;
    wux::FrameworkElement::SizeChanged_revoker glassSizeChanged;
    float baseLeft = 0, baseWidth = 0;       // size when nothing is magnified
    float top = 0;
    float left = -1, width = -1;             // last applied
    float offsetY = 0;                       // how far the row's icons are moved down
    float dockBottom = 0;                    // bottom edge of the dock, in the row's coordinates
    wux::FrameworkElement::SizeChanged_revoker rowSizeChanged;
    wux::FrameworkElement::SizeChanged_revoker panelSizeChanged;
    wux::FrameworkElement::ActualThemeChanged_revoker panelThemeChanged;
    // The Recycle Bin at the dock's right end, after a divider. They aren't
    // in the row (the taskbar owns it); they sit in the panel over the space
    // reserved after the last button (see LayOutButtons).
    wuxc::Grid trash{nullptr};
    wuxc::Image trashImage{nullptr};
    wuxc::Border divider{nullptr};
    wux::UIElement::Tapped_revoker trashTapped;
    wux::UIElement::RightTapped_revoker trashRightTapped;
    wux::UIElement::PointerPressed_revoker trashPressed;
    wux::UIElement::PointerReleased_revoker trashReleased;
    wux::UIElement::PointerExited_revoker trashExited;
    wux::UIElement::DragEnter_revoker trashDragEnter;
    wux::UIElement::DragOver_revoker trashDragOver;
    wux::UIElement::Drop_revoker trashDrop;
    winrt::weak_ref<wux::FrameworkElement> beforeTrash;  // the last button
    float trashCenter = 0;  // in the row's coordinates
    int trashState = -2;    // icon shown: -1 unknown, 0 empty, 1 full
    // The divider between Start, Task View, File Explorer and the other apps,
    // in the space reserved after the button before it (see AppsDividerButton).
    wuxc::Border appsDivider{nullptr};
    winrt::weak_ref<wux::FrameworkElement> beforeAppsDivider;
    float appsDividerShift = 0;  // last applied, for magnification
    // The thin bar at the screen edge while the dock is hidden (WACOS
    // dock.rs barra_oculta). A child of the panel like the plate, drawn behind
    // it; see UpdateHideBar.
    wuxc::Border hideBar{nullptr};
    float hideBarLeft = -1, hideBarTop = -1, hideBarWidth = -1;
    float hideBarTy = -1;
    int hideBarFillA = -1, hideBarLineA = -1;
};

[[clang::no_destroy]] std::optional<std::list<Plate>> g_plates{std::in_place};

Plate* GetRowPlate(wux::DependencyObject const& row) {
    if (!row) return nullptr;
    for (auto& p : *g_plates) {
        if (p.row.get() == row) return &p;
    }
    return nullptr;
}

bool IsFileExplorer(wux::FrameworkElement const& button) {
    // Pinned File Explorer is "Appid: Microsoft.Windows.Explorer"; an open
    // window that isn't grouped with it can have the path of explorer.exe.
    std::wstring id = wux::Automation::AutomationProperties::GetAutomationId(button).c_str();
    for (auto& c : id) c = (wchar_t)towlower(c);
    return id.find(L"microsoft.windows.explorer") != std::wstring::npos ||
           id.find(L"\\explorer.exe") != std::wstring::npos;
}

// Before the divider only Start is shown: File Explorer, and every other
// system button (Task View, Search, Widgets, Copilot...), is kept hidden.
// Decided from the button's automation id each time, since a button can be
// set up before its id is known and can be recycled for another app.
bool ShouldHideButton(wux::FrameworkElement const& button) {
    auto type = winrt::get_class_name(button);
    if (type == L"Taskbar.TaskListButton") return IsFileExplorer(button);
    if (type == L"Taskbar.ExperienceToggleButton") {
        auto id = wux::Automation::AutomationProperties::GetAutomationId(button);
        return !id.empty() && id != L"StartButton";
    }
    return false;
}

// The button the apps divider goes after, given the dock's buttons from left
// to right: File Explorer when it's the first app, otherwise the last of the
// system buttons before the apps (Start, Task View). None when there's nothing
// on one side of it.
wux::FrameworkElement AppsDividerButton(std::vector<wux::FrameworkElement> const& buttons) {
    size_t i = 0;
    while (i < buttons.size() && winrt::get_class_name(buttons[i]) != L"Taskbar.TaskListButton") {
        i++;
    }
    if (i < buttons.size() && IsFileExplorer(buttons[i])) i++;
    // The divider goes just before buttons[i].
    if (i == 0 || i >= buttons.size()) return nullptr;
    return buttons[i - 1];
}

// Moves the apps divider with the magnification's spreading.
void SetAppsDividerShift(Plate& p, float tx) {
    if (!p.appsDivider || std::fabs(tx - p.appsDividerShift) < 0.01f) return;
    p.appsDividerShift = tx;
    auto visual = wuxh::ElementCompositionPreview::GetElementVisual(p.appsDivider);
    wuxh::ElementCompositionPreview::SetIsTranslationEnabled(p.appsDivider, true);
    visual.Properties().InsertVector3(L"Translation", {tx, 0, 0});
}

// How far the icons in `row` are moved down to sit on its dock plate.
float GetRowOffsetY(wux::DependencyObject const& row) {
    Plate* p = GetRowPlate(row);
    return p ? p->offsetY : 0;
}

// Frames left in which to re-measure the plates. Set when buttons come or go,
// and counted down over a few frames so the taskbar has laid them out first.
int g_platesDirtyFrames = 0;

void StartFrames();

void MarkPlatesDirty() {
    g_platesDirtyFrames = 3;
    StartFrames();
}

void CollapseButton(Button& b, wux::FrameworkElement const& el) {
    if (el.Visibility() == wux::Visibility::Collapsed) return;
    b.selfChange = true;
    try { el.Visibility(wux::Visibility::Collapsed); } catch (...) {}
    b.selfChange = false;
}

// Keeps the button collapsed if it doesn't belong in the dock, and gives it
// back what the taskbar wants if it was hidden but now is a different app.
void ApplyHiddenState(Button& b, wux::FrameworkElement const& el) {
    if (ShouldHideButton(el)) {
        if (!b.hiddenByMod) {
            b.originalVisibility = el.Visibility();
            b.hiddenByMod = true;
            MarkPlatesDirty();
        }
        CollapseButton(b, el);
    } else if (b.hiddenByMod) {
        b.hiddenByMod = false;
        b.selfChange = true;
        try { el.Visibility(b.originalVisibility); } catch (...) {}
        b.selfChange = false;
        MarkPlatesDirty();
    }
}

// Frosted glass: the desktop behind the dock, blurred (Blur), under a
// translucent color (Tint), dark or light (Color). The dividers are drawn in
// the opposite color.
winrt::Windows::UI::Color RimColor(float r, float g, float b, float a) {
    auto c = [](float v) -> uint8_t {
        return (uint8_t)std::lround((v <= 0.0f ? 0.0f : (v >= 1.0f ? 1.0f : v)) * 255.0f);
    };
    return winrt::Windows::UI::Color{c(a), c(r), c(g), c(b)};
}

// Keeps the rim strokes on the plate's current size and corner radius.
void UpdateRimGeometry(Plate& p) {
    if (!p.rim || !p.glass) return;
    float w = (float)p.glass.ActualWidth();
    float h = (float)p.glass.ActualHeight();
    if (w <= 0 || h <= 0) return;
    if (std::fabs(w - p.rimW) < 0.05f && std::fabs(h - p.rimH) < 0.05f &&
        p.rimRadius == g_dockRadius) {
        return;
    }
    p.rimW = w;
    p.rimH = h;
    p.rimRadius = g_dockRadius;
    for (auto& part : p.rimParts) {
        float iw = std::max(0.0f, w - 2 * part.inset);
        float ih = std::max(0.0f, h - 2 * part.inset);
        part.geometry.Offset({part.inset, part.inset});
        part.geometry.Size({iw, ih});
        float r = std::max(0.0f, g_dockRadius - part.inset);
        part.geometry.CornerRadius({r, r});
    }
    // The corner highlights run diagonally about this far into the plate
    // (WACOS vidro.rs: half the short side + 18% of the long one).
    float span = std::min(w, h) * 0.5f + std::max(w, h) * 0.18f;
    float d = span / 1.41421356f;
    float u = d / w, v = d / h;
    for (auto& g : p.rimGradients) {
        if (!g.brush) continue;
        if (g.back) {
            g.brush.StartPoint({1.0f, 1.0f});
            g.brush.EndPoint({1.0f - u, 1.0f - v});
        } else {
            g.brush.StartPoint({0.0f, 0.0f});
            g.brush.EndPoint({u, v});
        }
    }
}

// The Tahoe / WACOS liquid glass rim (WACOS vidro.rs border), drawn with
// Composition shapes above the tint:
//  1. a light stroke that is brighter at the top and bottom and almost
//     gone on the sides;
//  2. a thin dark outline, so the edge stays readable over bright content;
//  3. specular highlights on the top-left and bottom-right corners, a crisp
//     inner stroke and a faint second one;
//  4. a faint hairline all around, so the glass never loses its edge.
// Static vector strokes: the GPU draws them for free, and only a size or
// theme change touches them.
void BuildRim(Plate& p, bool dark) {
    if (!p.glass) return;
    auto hostVisual = wuxh::ElementCompositionPreview::GetElementVisual(p.glass);
    auto compositor = hostVisual.Compositor();
    if (!p.rim) {
        p.rim = compositor.CreateShapeVisual();
        auto size = compositor.CreateExpressionAnimation(L"host.Size");
        size.SetReferenceParameter(L"host", hostVisual);
        p.rim.StartAnimation(L"Size", size);
        wuxh::ElementCompositionPreview::SetElementChildVisual(p.glass, p.rim);
    }
    auto shapes = p.rim.Shapes();
    shapes.Clear();
    p.rimParts.clear();
    p.rimGradients.clear();
    p.rimW = p.rimH = p.rimRadius = -1;

    auto addSolid = [&](float inset, float thickness, winrt::Windows::UI::Color color) {
        auto geo = compositor.CreateRoundedRectangleGeometry();
        auto shape = compositor.CreateSpriteShape(geo);
        shape.StrokeBrush(compositor.CreateColorBrush(color));
        shape.StrokeThickness(thickness);
        shape.FillBrush(nullptr);
        shapes.Append(shape);
        p.rimParts.push_back({geo, inset});
    };
    auto addVertical = [&](float inset, float hi, float lo) {
        auto brush = compositor.CreateLinearGradientBrush();
        brush.StartPoint({0.0f, 0.0f});
        brush.EndPoint({0.0f, 1.0f});
        brush.ColorStops().Append(compositor.CreateColorGradientStop(0.0f, RimColor(1, 1, 1, hi)));
        brush.ColorStops().Append(compositor.CreateColorGradientStop(0.35f, RimColor(1, 1, 1, lo)));
        brush.ColorStops().Append(compositor.CreateColorGradientStop(0.65f, RimColor(1, 1, 1, lo)));
        brush.ColorStops().Append(
            compositor.CreateColorGradientStop(1.0f, RimColor(1, 1, 1, hi * 0.75f)));
        auto geo = compositor.CreateRoundedRectangleGeometry();
        auto shape = compositor.CreateSpriteShape(geo);
        shape.StrokeBrush(brush);
        shape.StrokeThickness(1.0f);
        shape.FillBrush(nullptr);
        shapes.Append(shape);
        p.rimParts.push_back({geo, inset});
    };
    auto addSpecular = [&](float inset, float strength, bool back) {
        // White fading from the corner: 1.0 -> 0.28 at 45% -> 0 (vidro.rs).
        auto brush = compositor.CreateLinearGradientBrush();
        brush.ColorStops().Append(
            compositor.CreateColorGradientStop(0.0f, RimColor(1, 1, 1, strength)));
        brush.ColorStops().Append(
            compositor.CreateColorGradientStop(0.45f, RimColor(1, 1, 1, strength * 0.28f)));
        brush.ColorStops().Append(compositor.CreateColorGradientStop(1.0f, RimColor(1, 1, 1, 0.0f)));
        auto geo = compositor.CreateRoundedRectangleGeometry();
        auto shape = compositor.CreateSpriteShape(geo);
        shape.StrokeBrush(brush);
        shape.StrokeThickness(1.0f);
        shape.FillBrush(nullptr);
        shapes.Append(shape);
        p.rimParts.push_back({geo, inset});
        p.rimGradients.push_back({brush, back});
    };

    addVertical(0.5f, dark ? 0.24f : 0.42f, dark ? 0.06f : 0.12f);
    addSolid(0.5f, 1.0f, RimColor(0, 0, 0, dark ? 0.38f : 0.10f));
    float gain = dark ? 0.75f : 0.95f;
    float lit = 0.42f * gain, back = 0.20f * gain;
    for (int i = 0; i < 2; i++) {
        float inset = 1.0f + (float)i;
        float k = i == 0 ? 0.85f : 0.10f;
        addSpecular(inset, lit * k, false);
        addSpecular(inset, back * k, true);
    }
    addSolid(1.0f, 1.0f, RimColor(1, 1, 1, dark ? 0.16f : 0.22f));
    UpdateRimGeometry(p);
}

// The plate's frost: a blurred, slightly more saturated copy of what is
// behind the taskbar, with the tint and rim layered on top.
void RefreshPlateBlur(Plate& p) {
    // WACOS liquid glass frost: the Blur setting gives the blur sigma
    // (100 = 60, 27 = ~16 like WACOS), backed by a 1.65x saturation boost.
    float blur = g_dockBlur * kMaxBlur / 100;
    if (blur != p.appliedBlur) {
        p.appliedBlur = blur;
        try {
            p.blurShape = SetBlurVisual(p.blurHost, blur, kGlassSaturation);
        } catch (...) {
            p.blurShape = nullptr;
            Wh_Log(L"Dock blur failed: 0x%08X %s", winrt::to_hresult(),
                   winrt::to_message().c_str());
        }
    } else if (p.blurShape) {
        p.blurShape.CornerRadius({g_dockRadius, g_dockRadius});
    }
}

void ApplyPlateLook(Plate& p) {
    bool light = g_dockTheme == 2;
    if (g_dockTheme == 0) {
        auto panel = p.panel.get();
        light = panel && panel.ActualTheme() == wux::ElementTheme::Light;
    }
    using winrt::Windows::UI::Color;
    uint8_t alpha = (uint8_t)(g_dockTint * 255 / 100);
    // macOS 26 Tahoe dock glass tint (WACOS dock.rs glass_tint): neutral grey,
    // darker in dark mode and lighter in light mode.
    Color tint = light ? Color{alpha, 143, 143, 145} : Color{alpha, 71, 71, 74};
    // WACOS dock.rs separator: black at 18% in the light theme, white at 22%
    // in the dark one.
    Color line = light ? Color{46, 0, 0, 0} : Color{56, 255, 255, 255};
    for (auto& divider : {p.divider, p.appsDivider}) {
        if (divider) divider.Background(wuxm::SolidColorBrush(line));
    }
    p.tint.Background(wuxm::SolidColorBrush(tint));
    // The rim is drawn by BuildRim: it needs a dark outer line and light
    // strokes at once, which a single XAML border can't do.
    p.tint.BorderThickness({0, 0, 0, 0});
    p.tint.BorderBrush(nullptr);
    p.tint.CornerRadius({g_dockRadius, g_dockRadius, g_dockRadius, g_dockRadius});
    if (p.glass) {
        // The glass layer hosts the rim, so it must always be there.
        p.glass.Visibility(wux::Visibility::Visible);
        // Golden Gate sheen, off by default: Tahoe's glass has no white
        // highlight across the top.
        try {
            if (g_dockGoldenGate) {
                wuxm::LinearGradientBrush sheen;
                wuxm::GradientStop gs0; gs0.Color(light ? Color{26, 255, 255, 255} : Color{34, 255, 255, 255}); gs0.Offset(0.0f);
                wuxm::GradientStop gs1; gs1.Color(light ? Color{8, 255, 255, 255} : Color{12, 255, 255, 255}); gs1.Offset(0.45f);
                wuxm::GradientStop gs2; gs2.Color(Color{0, 255, 255, 255}); gs2.Offset(1.0f);
                sheen.StartPoint({0.5f, 0.0f});
                sheen.EndPoint({0.5f, 1.0f});
                sheen.GradientStops().Append(gs0);
                sheen.GradientStops().Append(gs1);
                sheen.GradientStops().Append(gs2);
                p.glass.Background(sheen);
                p.glass.CornerRadius({g_dockRadius, g_dockRadius, g_dockRadius, g_dockRadius});
            } else {
                p.glass.Background(nullptr);
            }
        } catch (...) {
        }
        try {
            BuildRim(p, !light);
        } catch (...) {
            Wh_Log(L"Dock rim failed: 0x%08X", winrt::to_hresult());
        }
    }

    RefreshPlateBlur(p);
}

// The thin bar at the screen edge while the dock is hidden (WACOS dock.rs
// barra_oculta): a third of the taskbar wide (at least 80), 5 tall, 4 above
// the bottom, light grey with a faint dark outline. It fades out as the dock
// comes back. The taskbar's whole content slides down while the dock hides, so
// the bar gets the opposite translation to stay at the edge.
void UpdateHideBar(Plate& p) {
    auto bar = p.hideBar;
    auto panel = p.panel.get();
    if (!bar || !panel) return;
    // WACOS dock.rs barra_rect: shown while reveal <= 0.98 (hide progress >= 0.02).
    bool show = g_autoHide && !g_launchpadOpen && g_hideProgress > 0.02f;
    auto vis = bar.Visibility();
    if (!show) {
        if (vis != wux::Visibility::Collapsed) bar.Visibility(wux::Visibility::Collapsed);
        return;
    }
    float pw = (float)panel.ActualWidth(), ph = (float)panel.ActualHeight();
    if (!(pw > 0) || !(ph > 0)) return;
    // WACOS dock.rs barra_rect: "1/3 da tela, centrada, a 4 pt da borda" - a
    // third of the strip's length (axis_len() is the monitor's width, which
    // the taskbar's panel spans), at least 80, centered, 4 above the bottom.
    float width = std::max(pw / 3.0f, 80.0f);
    float x = (pw - width) / 2.0f;
    float y = ph - 4.0f - 5.0f;
    if (std::fabs(x - p.hideBarLeft) > 0.25f || std::fabs(y - p.hideBarTop) > 0.25f ||
        std::fabs(width - p.hideBarWidth) > 0.25f) {
        p.hideBarLeft = x;
        p.hideBarTop = y;
        p.hideBarWidth = width;
        bar.Width(width);
        bar.Height(5);
        bar.Margin({x, y, 0, 0});
    }
    float ty = HideOffsetY();  // the taskbar content's slide, undone
    try {
        auto visual = wuxh::ElementCompositionPreview::GetElementVisual(bar);
        wuxh::ElementCompositionPreview::SetIsTranslationEnabled(bar, true);
        if (std::fabs(ty - p.hideBarTy) > 0.01f) {
            p.hideBarTy = ty;
            visual.Properties().InsertVector3(L"Translation", {0, -ty, 0});
        }
    } catch (...) {}
    float a = std::clamp(g_hideProgress, 0.0f, 1.0f);
    int fillA = (int)std::lround(0.55f * a * 255);
    int lineA = (int)std::lround(0.12f * a * 255);
    if (fillA != p.hideBarFillA || lineA != p.hideBarLineA) {
        p.hideBarFillA = fillA;
        p.hideBarLineA = lineA;
        using winrt::Windows::UI::Color;
        bar.Background(wuxm::SolidColorBrush(Color{(uint8_t)fillA, 219, 219, 224}));
        bar.BorderBrush(wuxm::SolidColorBrush(Color{(uint8_t)lineA, 0, 0, 0}));
        bar.BorderThickness({0.5, 0.5, 0.5, 0.5});
    }
    if (vis != wux::Visibility::Visible) bar.Visibility(wux::Visibility::Visible);
}

void StartTrash();
void UpdateTrashIcons();
void HookUpTrash(Plate& p);

// Lays `el` out from the panel's top-left corner, positioned by its margin
// (spanning the whole grid, if it's one, so that's where it's measured from).
void PlaceInPanel(wuxc::Panel const& panel, wux::FrameworkElement const& el) {
    el.HorizontalAlignment(wux::HorizontalAlignment::Left);
    el.VerticalAlignment(wux::VerticalAlignment::Top);
    el.Visibility(wux::Visibility::Collapsed);
    if (panel.try_as<wuxc::Grid>()) {
        wuxc::Grid::SetRowSpan(el, 100);
        wuxc::Grid::SetColumnSpan(el, 100);
    }
}

// A thin vertical line, an icon tall. Put right after the icon row (like the
// Recycle Bin) so it's drawn above it.
wuxc::Border AddDivider(wuxc::Panel const& panel, wux::UIElement const& row) {
    wuxc::Border divider;
    PlaceInPanel(panel, divider);
    divider.IsHitTestVisible(false);
    divider.Width(1);
    divider.Height(g_dividerHeight);
    uint32_t index = 0;
    if (!panel.Children().IndexOf(row, index)) return nullptr;
    panel.Children().InsertAt(index + 1, divider);
    return divider;
}

// The divider and the Recycle Bin.
void AddTrash(Plate& p, wuxc::Panel const& panel, wux::UIElement const& row) {
    wuxc::Grid trash;
    PlaceInPanel(panel, trash);
    trash.Width(g_iconSize * kTrashIconScale);
    trash.Height(g_iconSize * kTrashIconScale);
    // A transparent background makes the whole square clickable.
    trash.Background(wuxm::SolidColorBrush(winrt::Windows::UI::Color{0, 0, 0, 0}));
    if (!g_hideNames) {
        wuxc::ToolTipService::SetToolTip(trash, winrt::box_value(L"Recycle Bin"));
    }
    wuxc::Image image;
    image.Stretch(wuxm::Stretch::Uniform);
    trash.Children().Append(image);

    uint32_t index = 0;
    if (!panel.Children().IndexOf(row, index)) return;
    panel.Children().InsertAt(index + 1, trash);
    auto divider = AddDivider(panel, row);

    p.trash = trash;
    p.trashImage = image;
    p.divider = divider;
    HookUpTrash(p);
    StartTrash();
}

void EnsurePlate(wux::FrameworkElement const& button) {
    // Only rows in a taskbar: not, say, the overflow flyout's.
    if (!FindTaskbarFrame(button)) return;
    auto row = wuxm::VisualTreeHelper::GetParent(button).try_as<wux::FrameworkElement>();
    if (!row) return;
    for (auto& p : *g_plates) {
        if (p.row.get() == row) return;
    }
    auto panel = wuxm::VisualTreeHelper::GetParent(row).try_as<wuxc::Panel>();
    if (!panel) {
        Wh_Log(L"The icon row's parent isn't a panel; no dock plate");
        return;
    }

    wuxc::Grid root;
    PlaceInPanel(panel, root);
    root.IsHitTestVisible(false);
    wuxc::Border blurHost;
    wuxc::Border tint;
    wuxc::Border glass;
    root.Children().Append(blurHost);
    root.Children().Append(tint);  // later children draw on top
    root.Children().Append(glass);  // Golden Gate sheen, above the tint
    // Placed exactly, not rounded to whole pixels. The plate's left edge and
    // width are set separately, and each rounded on its own made the right
    // edge wobble by a pixel while the left one moved (see ApplyPlate).
    for (wux::FrameworkElement el : {wux::FrameworkElement(root), wux::FrameworkElement(blurHost),
                                     wux::FrameworkElement(tint), wux::FrameworkElement(glass)}) {
        el.UseLayoutRounding(false);
    }

    // The thin bar at the screen edge while the dock is hidden: behind the
    // plate, which slides over it as the dock goes down.
    wuxc::Border hideBar;
    PlaceInPanel(panel, hideBar);
    hideBar.IsHitTestVisible(false);
    hideBar.CornerRadius({2.5, 2.5, 2.5, 2.5});

    // Insert it right before the icon row: drawn above whatever comes earlier
    // (the taskbar background), below the icons.
    uint32_t index = 0;
    if (!panel.Children().IndexOf(row, index)) index = 0;
    panel.Children().InsertAt(index, hideBar);
    panel.Children().InsertAt(index + 1, root);

    auto& p = g_plates->emplace_back();
    p.row = winrt::make_weak(row.as<wux::UIElement>());
    p.panel = winrt::make_weak(panel);
    p.root = root;
    p.blurHost = blurHost;
    p.tint = tint;
    p.glass = glass;
    p.hideBar = hideBar;

    auto onSize = [](wf::IInspectable const&, wux::SizeChangedEventArgs const&) {
        MarkPlatesDirty();
    };
    p.rowSizeChanged = row.SizeChanged(winrt::auto_revoke, onSize);
    p.panelSizeChanged = panel.SizeChanged(winrt::auto_revoke, onSize);
    if (g_showTrash) AddTrash(p, panel, row);
    if (g_appsDivider) p.appsDivider = AddDivider(panel, row);
    ApplyPlateLook(p);
    // Windows switched between light and dark mode (for System).
    p.panelThemeChanged = panel.ActualThemeChanged(
        winrt::auto_revoke, [](wux::FrameworkElement const&, wf::IInspectable const&) {
            for (auto& plate : *g_plates) {
                try { ApplyPlateLook(plate); } catch (...) {}
            }
        });
    p.glassSizeChanged = glass.SizeChanged(
        winrt::auto_revoke, [](wf::IInspectable const&, wux::SizeChangedEventArgs const&) {
            for (auto& plate : *g_plates) {
                try { UpdateRimGeometry(plate); } catch (...) {}
            }
        });
    Wh_Log(L"Dock plate added");
}

// Re-applies a button's transform with its current magnification.
void ReapplyButton(wux::FrameworkElement const& button) {
    float s = 1.0f, tx = 0;
    for (auto& item : g_row) {
        if (item.element.get() == button) {
            s = item.scale;
            tx = item.shift;
            break;
        }
    }
    SetScale(button, s, tx);
}

// Works out the room each of the row's buttons gets beyond the spacing, and
// applies it where it changed (see ApplySpacing). The taskbar then lays them
// out again, and they're measured again. `icons` are the row's buttons, in
// any order. Returns the buttons the Recycle Bin and the apps divider go
// after.
//
// - The Recycle Bin and its divider: room after the last button.
// - The apps divider: room after its button (see AppsDividerButton).
// - File Explorer, when it isn't the first app in the taskbar's own order
//   (opened without being pinned, or another app was dragged before it): the
//   first app gets room before it for File Explorer and the divider, and
//   File Explorer is moved back into that room by its left margin, with a
//   right margin that makes its own space zero wide, so the buttons around
//   it stay where they are. Clicks still land on the right button, since
//   this is the taskbar's own layout.
std::pair<wux::FrameworkElement, wux::FrameworkElement> LayOutButtons(
    Plate& p, std::vector<Icon> const& icons) {
    // The taskbar's own order. A moved File Explorer's space is zero wide,
    // at the same place as the next one's, which it comes before.
    std::vector<size_t> order(icons.size());
    std::iota(order.begin(), order.end(), 0);
    std::sort(order.begin(), order.end(), [&](size_t a, size_t b) {
        if (icons[a].slotLeft != icons[b].slotLeft) return icons[a].slotLeft < icons[b].slotLeft;
        return icons[a].slotWidth < icons[b].slotWidth;
    });

    constexpr size_t kNone = SIZE_MAX;
    size_t firstApp = kNone, explorer = kNone;
    for (size_t i : order) {
        if (winrt::get_class_name(icons[i].element) != L"Taskbar.TaskListButton") continue;
        if (firstApp == kNone) firstApp = i;
        if (explorer == kNone && IsFileExplorer(icons[i].element)) explorer = i;
    }
    bool moveExplorer = explorer != kNone && explorer != firstApp;

    std::vector<float> left(icons.size()), right(icons.size());
    size_t last = order.back();  // as shown
    if (moveExplorer && last == explorer) last = order[order.size() - 2];
    if (p.trash) right[last] += g_trashSpace;

    wux::FrameworkElement beforeAppsDivider{nullptr};
    float dividerSpace = p.appsDivider ? g_dividerSpace : 0;
    if (moveExplorer) {
        // Its button stretches to fill the room it's given, so the room is
        // worked out from the button width, not from its measured one.
        auto& e = icons[explorer];
        float pitch = g_buttonWidth + 2 * g_buttonMargin;
        left[firstApp] += pitch + dividerSpace;
        left[explorer] = icons[firstApp].slotLeft - e.slotLeft;
        right[explorer] = -pitch - left[explorer];
        beforeAppsDivider = e.element;
    } else if (p.appsDivider) {
        std::vector<wux::FrameworkElement> buttons;
        for (size_t i : order) buttons.push_back(icons[i].element);
        beforeAppsDivider = AppsDividerButton(buttons);
        for (size_t i = 0; i < icons.size(); i++) {
            if (icons[i].element == beforeAppsDivider) right[i] += g_dividerSpace;
        }
    }

    bool changed = false;
    for (size_t i = 0; i < icons.size(); i++) {
        Button* b = FindButton(icons[i].element);
        if (!b || (std::fabs(b->extraLeft - left[i]) < 0.5f &&
                   std::fabs(b->extraRight - right[i]) < 0.5f)) {
            continue;
        }
        b->extraLeft = left[i];
        b->extraRight = right[i];
        ApplySpacing(icons[i].element);
        changed = true;
    }
    if (changed) MarkPlatesDirty();
    return {icons[last].element, beforeAppsDivider};
}

// Re-measure the plate around the icons, as if nothing were magnified.
void MeasurePlate(Plate& p) {
    auto row = p.row.get();
    auto panel = p.panel.get();
    if (!row || !panel || !p.root) return;

    // The taskbar it's in, for the pointer hooks. Looked up here, once it's
    // surely in the tree.
    if (!p.frame.get()) {
        if (auto frame = FindTaskbarFrame(row.as<wux::FrameworkElement>())) {
            p.frame = winrt::make_weak(frame);
        }
    }

    auto icons = GetIcons(row);
    if (icons.empty()) {
        for (wux::UIElement el : {wux::UIElement(p.root), wux::UIElement(p.trash),
                                  wux::UIElement(p.divider), wux::UIElement(p.appsDivider)}) {
            if (el) el.Visibility(wux::Visibility::Collapsed);
        }
        return;
    }
    std::sort(icons.begin(), icons.end(),
              [](Icon const& a, Icon const& b) { return a.left < b.left; });

    float minLeft = icons[0].left, maxRight = icons[0].left + icons[0].width;
    float minTop = icons[0].top, maxBottom = icons[0].top + icons[0].height;
    for (auto& icon : icons) {
        minLeft = std::min(minLeft, icon.left);
        maxRight = std::max(maxRight, icon.left + icon.width);
        minTop = std::min(minTop, icon.top);
        maxBottom = std::max(maxBottom, icon.top + icon.height);
    }

    // Horizontally: the buttons are wider than their icons (empty space on
    // each side), so pull the edges in by that much, then add the padding
    // measured from the icons themselves.
    float avgWidth = 0;
    for (auto& icon : icons) avgWidth += icon.width;
    avgWidth /= icons.size();
    float emptyPerSide = std::max(0.0f, (avgWidth - g_iconSize) / 2);
    float padX = g_dockSidePadding - emptyPerSide;
    auto origin = row.TransformToVisual(panel).TransformPoint({0, 0});
    p.baseLeft = origin.X + minLeft - padX;
    p.baseWidth = (maxRight - minLeft) + 2 * padX;
    if (!std::isfinite(p.baseLeft) || !std::isfinite(p.baseWidth) || p.baseWidth <= 0) {
        MarkPlatesDirty();  // a layout in progress: measure again soon
        return;
    }

    // Vertically: the dock sits at the bottom of the taskbar, and the icons
    // are moved down onto its center. Layout can't do this: the taskbar
    // stretches its buttons to its full height and centers each icon in its
    // button, so the icons always end up in the middle of the taskbar.
    float height = g_dockHeight;
    p.top = (float)panel.ActualHeight() - g_dockBottomGap - height;
    // Vertical center of the icons, from the full-height buttons only, so one
    // transient or parked button can't skew it.
    float maxH = 0;
    for (auto& icon : icons) maxH = std::max(maxH, icon.height);
    float sumCy = 0;
    int cyCount = 0;
    for (auto& icon : icons) {
        if (icon.height >= maxH * 0.9f) {
            sumCy += icon.top + icon.height / 2;
            cyCount++;
        }
    }
    float iconCenterY = origin.Y + (cyCount ? sumCy / cyCount : (minTop + maxBottom) / 2);
    float offsetY = p.top + height / 2 - iconCenterY;

    // A layout in progress gives nonsense: don't apply it, measure again soon.
    if (!std::isfinite(offsetY) || std::fabs(offsetY) > (float)panel.ActualHeight() ||
        panel.ActualHeight() <= 0 || row.as<wux::FrameworkElement>().ActualHeight() <= 0) {
        MarkPlatesDirty();
        return;
    }

    // A new element's Height is NaN, and any comparison with NaN is false, so
    // check for it explicitly.
    double current = p.root.Height();
    if (std::isnan(current) || std::fabs(current - height) > 0.5) p.root.Height(height);
    p.left = p.width = -1;  // force ApplyPlate to write
    p.root.Visibility(wux::Visibility::Visible);
    try {
        UpdateHideBar(p);
    } catch (...) {}

    // Room between the buttons for the dividers and the Recycle Bin, and File
    // Explorer moved into place.
    auto [beforeTrash, beforeAppsDivider] = LayOutButtons(p, icons);
    p.beforeTrash = winrt::make_weak(beforeTrash);
    p.beforeAppsDivider = beforeAppsDivider ? winrt::make_weak(beforeAppsDivider) : nullptr;
    auto iconOf = [&](wux::FrameworkElement const& el) -> Icon const& {
        for (auto& icon : icons) {
            if (icon.element == el) return icon;
        }
        return icons.back();
    };

    // Where a divider goes: centered in the space after `icon`, which starts
    // at the end of the icon's own space (half the gap past it).
    float centerY = p.top + height / 2;
    auto placeDivider = [&](wuxc::Border const& divider, Icon const& icon) {
        float x = icon.left + icon.width + g_buttonMargin + g_dividerSpace / 2;
        divider.Margin({origin.X + x - 0.5f, centerY - g_dividerHeight / 2, 0, 0});
        divider.Visibility(wux::Visibility::Visible);
    };

    // The Recycle Bin goes past the last button, after its divider.
    if (p.trash) {
        auto& last = iconOf(beforeTrash);
        p.trashCenter = last.left + last.width + g_buttonMargin + g_dividerSpace + g_trashSlot / 2;
        p.baseWidth += g_trashSpace;

        float trashSize = g_iconSize * kTrashIconScale;
        p.trash.Margin({origin.X + p.trashCenter - trashSize / 2, centerY - trashSize / 2, 0, 0});
        p.trash.Visibility(wux::Visibility::Visible);
        placeDivider(p.divider, last);
        UpdateTrashIcons();
    }

    // The divider after File Explorer. Its space is between buttons, so the
    // plate's width above already includes it.
    if (p.appsDivider) {
        p.appsDivider.Visibility(wux::Visibility::Collapsed);
        if (beforeAppsDivider) placeDivider(p.appsDivider, iconOf(beforeAppsDivider));
    }

    // Re-apply every icon's transform so the new offset and dock bottom take
    // effect, keeping any magnification currently in progress.
    p.offsetY = offsetY;
    p.dockBottom = p.top + height - origin.Y;
    for (auto& icon : icons) {
        try {
            ReapplyButton(icon.element);
        } catch (...) {
        }  // one recycled button shouldn't leave the rest unmoved
    }
}

// Position the plate, widened by `extra` px in all, `extraLeft` of it to the
// left. Its height stays the dock's resting height: magnified icons rise above
// it, as they do on a Mac, and the taskbar window is tall enough (and its
// region open) for them to do so without being cut.
bool g_platesMoved = false;  // a plate changed size or position (see OnFrame)

void ApplyPlate(Plate& p, float extraLeft, float extra) {
    if (!p.root) return;
    try { UpdateRimGeometry(p); } catch (...) {}
    float left = p.baseLeft - extraLeft;
    float width = p.baseWidth + extra;
    if (std::fabs(left - p.left) > 0.25f || std::fabs(width - p.width) > 0.25f) {
        p.root.Margin({left, p.top, 0, 0});
        p.root.Width(width);
        p.left = left;
        p.width = width;
        g_platesMoved = true;
    }
}

void RemovePlates() {
    for (auto& p : *g_plates) {
        p.rowSizeChanged.revoke();
        p.panelSizeChanged.revoke();
        p.panelThemeChanged.revoke();
        p.glassSizeChanged.revoke();
        if (p.blurHost) {
            try { wuxh::ElementCompositionPreview::SetElementChildVisual(p.blurHost, nullptr); }
            catch (...) {}
        }
        if (p.rim) {
            try { p.rim.Shapes().Clear(); } catch (...) {}
        }
        if (p.glass) {
            try { wuxh::ElementCompositionPreview::SetElementChildVisual(p.glass, nullptr); }
            catch (...) {}
        }
        p.trashTapped.revoke();
        p.trashRightTapped.revoke();
        p.trashPressed.revoke();
        p.trashReleased.revoke();
        p.trashExited.revoke();
        p.trashDragEnter.revoke();
        p.trashDragOver.revoke();
        p.trashDrop.revoke();
        auto panel = p.panel.get();
        if (!panel) continue;
        for (wux::UIElement el : {wux::UIElement(p.root), wux::UIElement(p.hideBar),
                                  wux::UIElement(p.trash), wux::UIElement(p.divider),
                                  wux::UIElement(p.appsDivider)}) {
            uint32_t index;
            if (el && panel.Children().IndexOf(el, index)) panel.Children().RemoveAt(index);
        }
        p.hideBar = nullptr;
    }
    g_plates->clear();
}

// ---- Recycle Bin ----

// Raw access to a WriteableBitmap's pixels (IBufferByteAccess).
MIDL_INTERFACE("905a0fef-bc53-11df-8c49-001e4fc686da")
IDockBufferByteAccess : public IUnknown {
public:
    virtual HRESULT STDMETHODCALLTYPE Buffer(BYTE** value) = 0;
};
__CRT_UUID_DECL(IDockBufferByteAccess, 0x905a0fef, 0xbc53, 0x11df, 0x8c, 0x49, 0x00, 0x1e, 0x4f,
                0xc6, 0x86, 0xda)

// Windows' own Recycle Bin icon, `px` pixels square.
wuxm::ImageSource LoadStockTrashIcon(bool full, int px) {
    SHSTOCKICONINFO info{sizeof(info)};
    HICON icon = nullptr;
    if (FAILED(SHGetStockIconInfo(full ? SIID_RECYCLERFULL : SIID_RECYCLER, SHGSI_ICONLOCATION,
                                  &info)) ||
        SHDefExtractIconW(info.szPath, info.iIcon, 0, &icon, nullptr, px) != S_OK || !icon) {
        Wh_Log(L"[trash] couldn't load Windows' icon");
        return nullptr;
    }

    // Its pixels, top row first, in the BGRA order XAML uses.
    ICONINFO ii{};
    BITMAP bm{};
    std::vector<BYTE> pixels;
    if (GetIconInfo(icon, &ii)) {
        if (ii.hbmColor && GetObject(ii.hbmColor, sizeof(bm), &bm)) {
            BITMAPINFO bi{};
            bi.bmiHeader = {sizeof(BITMAPINFOHEADER), bm.bmWidth, -bm.bmHeight, 1, 32, BI_RGB};
            pixels.resize((size_t)bm.bmWidth * bm.bmHeight * 4);
            HDC dc = GetDC(nullptr);
            if (GetDIBits(dc, ii.hbmColor, 0, bm.bmHeight, pixels.data(), &bi, DIB_RGB_COLORS) !=
                bm.bmHeight) {
                pixels.clear();
            }
            ReleaseDC(nullptr, dc);
        }
        if (ii.hbmColor) DeleteObject(ii.hbmColor);
        if (ii.hbmMask) DeleteObject(ii.hbmMask);
    }
    DestroyIcon(icon);
    if (pixels.empty()) return nullptr;

    // XAML wants the colors premultiplied by their transparency.
    for (size_t i = 0; i < pixels.size(); i += 4) {
        BYTE a = pixels[i + 3];
        for (int c = 0; c < 3; c++) pixels[i + c] = (BYTE)(pixels[i + c] * a / 255);
    }
    wuxm::Imaging::WriteableBitmap bitmap(bm.bmWidth, bm.bmHeight);
    BYTE* data = nullptr;
    winrt::check_hresult(bitmap.PixelBuffer().as<IDockBufferByteAccess>()->Buffer(&data));
    memcpy(data, pixels.data(), pixels.size());
    bitmap.Invalidate();
    return bitmap;
}

// The icons, loaded once and shared by every taskbar's Recycle Bin.
[[clang::no_destroy]] wuxm::ImageSource g_trashIcons[2] = {nullptr, nullptr};

// Windows' icon for the Recycle Bin's state, loaded at the size it's shown at
// fully magnified.
wuxm::ImageSource TrashIcon(bool full, wux::UIElement const& el) {
    auto& icon = g_trashIcons[full];
    if (icon) return icon;
    double dpiScale = 1;
    try {
        if (auto root = el.XamlRoot()) dpiScale = root.RasterizationScale();
    } catch (...) {}
    return icon = LoadStockTrashIcon(
               full, (int)std::ceil(g_iconLoadSize * kTrashIconScale * dpiScale));
}

// Whether the Recycle Bin has anything in it: -1 = not known yet, 0 = empty,
// 1 = full. Checked whenever Windows reports a change to it, on a thread pool
// thread since it can take a moment with many drives.
std::atomic<int> g_trashFull = -1;
std::atomic<bool> g_trashChecking = false;
PTP_WORK g_trashWork = nullptr;
ULONG g_trashNotify = 0;  // the SHChangeNotifyRegister registration

void CALLBACK CheckRecycleBin(PTP_CALLBACK_INSTANCE, PVOID, PTP_WORK) {
    HRESULT co = CoInitializeEx(nullptr, COINIT_MULTITHREADED);
    SHQUERYRBINFO info{sizeof(info)};
    if (SUCCEEDED(SHQueryRecycleBinW(nullptr, &info))) g_trashFull = info.i64NumItems > 0;
    if (SUCCEEDED(co)) CoUninitialize();
    g_trashChecking = false;
    if (HWND w = g_modWindow) PostMessage(w, kTrashCheckedMessage, 0, 0);  // show it
}

void CheckRecycleBinSoon() {
    if (g_trashWork && !g_trashChecking.exchange(true)) SubmitThreadpoolWork(g_trashWork);
}

// Shows each Recycle Bin's icon for the latest known state.
void UpdateTrashIcons() {
    int full = g_trashFull;
    for (auto& p : *g_plates) {
        if (!p.trashImage || p.trashState == full) continue;
        p.trashState = full;
        try {
            p.trashImage.Source(TrashIcon(full == 1, p.trashImage));
        } catch (...) {
            Wh_Log(L"[trash] icon failed: 0x%08X", winrt::to_hresult());
        }
    }
}

// Asks Windows to report changes to the Recycle Bin to the mod's window,
// which then checks it again (see ModWindowProc).
void StartTrash() {
    if (!g_trashWork) g_trashWork = CreateThreadpoolWork(CheckRecycleBin, nullptr, nullptr);
    HWND w = EnsureModWindow();  // first, as it's sent the result
    CheckRecycleBinSoon();
    if (g_trashNotify) return;
    PIDLIST_ABSOLUTE bin;
    if (!w || FAILED(SHGetFolderLocation(nullptr, CSIDL_BITBUCKET, nullptr, 0, &bin))) return;
    SHChangeNotifyEntry entry{bin, TRUE};
    g_trashNotify = SHChangeNotifyRegister(w, SHCNRF_ShellLevel, SHCNE_ALLEVENTS,
                                           kTrashChangedMessage, 1, &entry);
    CoTaskMemFree(bin);
    if (!g_trashNotify) Wh_Log(L"[trash] can't watch the Recycle Bin for changes");
}

// Stops watching it and lets go of the icons. The check that may still be
// running is waited for in Wh_ModBeforeUninit, off the taskbar's thread.
void StopTrash() {
    if (g_trashNotify) {
        SHChangeNotifyDeregister(g_trashNotify);
        g_trashNotify = 0;
    }
    g_trashIcons[0] = g_trashIcons[1] = nullptr;
}

void OpenRecycleBin() {
    ShellExecuteW(nullptr, L"open", L"shell:RecycleBinFolder", nullptr, nullptr, SW_SHOWNORMAL);
}

// Moves files to the Recycle Bin, so they can be restored; Windows warns
// first if one is too big for it and would be deleted for good. `paths` is a
// list of paths, each ending in a null character. Run as a shell job.
void RecycleFiles(std::wstring const& paths) {
    SHFILEOPSTRUCTW op{};
    op.wFunc = FO_DELETE;
    op.pFrom = paths.c_str();  // its own final null ends the list
    op.fFlags = FOF_ALLOWUNDO | FOF_NOCONFIRMATION | FOF_WANTNUKEWARNING;
    if (int error = SHFileOperationW(&op)) Wh_Log(L"[trash] recycling failed: %d", error);
    CheckRecycleBinSoon();
}

// Asks first, like emptying it anywhere else in Windows. Run as a shell job.
void EmptyRecycleBin() {
    SHEmptyRecycleBinW(nullptr, nullptr, 0);
    CheckRecycleBinSoon();
}

// Right-click: Open, and Empty Recycle Bin (unavailable when it's empty).
void ShowTrashMenu(wux::FrameworkElement const& target) {
    g_lastOwnPopupTick = GetTickCount64();
    wuxc::MenuFlyoutItem open;
    open.Text(L"Open");
    open.Click([](wf::IInspectable const&, wux::RoutedEventArgs const&) { OpenRecycleBin(); });
    wuxc::MenuFlyoutItem empty;
    empty.Text(L"Empty Recycle Bin");
    empty.IsEnabled(g_trashFull != 0);
    empty.Click([](wf::IInspectable const&, wux::RoutedEventArgs const&) {
        QueueShellJob(EmptyRecycleBin);
    });
    wuxc::MenuFlyout menu;
    menu.Items().Append(open);
    menu.Items().Append(empty);
    menu.ShowAt(target);
}

// Files dragged over the Recycle Bin: offer to move them there.
void AcceptTrashDrag(wux::DragEventArgs const& e) {
    if (!e.DataView().Contains(wadt::StandardDataFormats::StorageItems())) return;
    e.AcceptedOperation(wadt::DataPackageOperation::Move);
    if (auto ui = e.DragUIOverride()) ui.Caption(L"Move to Recycle Bin");
    e.Handled(true);
}

// Files dropped on the Recycle Bin: their paths are read (which Windows does
// asynchronously), then they're recycled, both in a shell job, so the mod
// waits for them before it unloads.
//
// The drop finishes right away, without waiting for that. While it hasn't
// finished, the window the files were dragged from is stuck waiting for it,
// and that window is also what the paths are read from: waiting would freeze
// both for good. It also reports that nothing happened to the files, so the
// window they came from doesn't treat them as moved and delete them itself.
void OnTrashDrop(wux::DragEventArgs const& e) {
    e.Handled(true);
    e.AcceptedOperation(wadt::DataPackageOperation::None);
    if (!e.DataView().Contains(wadt::StandardDataFormats::StorageItems())) return;
    QueueShellJob([items = winrt::make_agile(e.DataView().GetStorageItemsAsync())] {
        std::wstring paths;
        try {
            for (auto const& item : items.get().get()) {
                auto path = item.Path();
                if (path.empty()) continue;  // not a file on disk
                paths.append(path.c_str(), path.size());
                paths.push_back(L'\0');
            }
        } catch (...) {
            Wh_Log(L"[trash] reading the dropped files failed: 0x%08X", winrt::to_hresult());
            return;
        }
        if (!paths.empty()) RecycleFiles(paths);
    });
}

void HookUpTrash(Plate& p) {
    p.trash.AllowDrop(true);
    p.trashTapped = p.trash.Tapped(
        winrt::auto_revoke, [](wf::IInspectable const& sender, wuxi::TappedRoutedEventArgs const& e) {
            e.Handled(true);
            OpenRecycleBin();
        });
    p.trashPressed = p.trash.PointerPressed(
        winrt::auto_revoke, [](wf::IInspectable const& sender, wuxi::PointerRoutedEventArgs const&) {
            try { PressIcon(IconOf(sender), true); } catch (...) {}
        });
    p.trashReleased = p.trash.PointerReleased(
        winrt::auto_revoke, [](wf::IInspectable const& sender, wuxi::PointerRoutedEventArgs const&) {
            try { PressIcon(IconOf(sender), false); } catch (...) {}
        });
    p.trashExited = p.trash.PointerExited(
        winrt::auto_revoke, [](wf::IInspectable const& sender, wuxi::PointerRoutedEventArgs const&) {
            try { PressIcon(IconOf(sender), false); } catch (...) {}
        });
    p.trashRightTapped = p.trash.RightTapped(
        winrt::auto_revoke,
        [](wf::IInspectable const& sender, wuxi::RightTappedRoutedEventArgs const& e) {
            e.Handled(true);
            try { ShowTrashMenu(sender.as<wux::FrameworkElement>()); } catch (...) {
                Wh_Log(L"[trash] menu failed: 0x%08X", winrt::to_hresult());
            }
        });
    auto accept = [](wf::IInspectable const&, wux::DragEventArgs const& e) {
        try { AcceptTrashDrag(e); } catch (...) {}
    };
    p.trashDragEnter = p.trash.DragEnter(winrt::auto_revoke, accept);
    p.trashDragOver = p.trash.DragOver(winrt::auto_revoke, accept);
    p.trashDrop = p.trash.Drop(
        winrt::auto_revoke, [](wf::IInspectable const&, wux::DragEventArgs const& e) {
            try { OnTrashDrop(e); } catch (...) {
                Wh_Log(L"[trash] drop failed: 0x%08X", winrt::to_hresult());
            }
        });
}

// Magnifies the Recycle Bin like a button (growing upward from its bottom
// edge) and shifts it and the divider sideways.
void SetTrashScale(Plate& p, float s, float tx, float dividerTx) {
    if (!p.trash) return;
    if (!std::isfinite(s) || !std::isfinite(tx) || !std::isfinite(dividerTx)) return;
    auto visual = wuxh::ElementCompositionPreview::GetElementVisual(p.trash);
    // Its pivot is on the same line as the buttons': the bottom of an icon.
    float size = g_iconSize * kTrashIconScale;
    visual.CenterPoint({size / 2, size / 2 + g_iconSize / 2, 0});
    visual.Scale({s, s, 1});
    wuxh::ElementCompositionPreview::SetIsTranslationEnabled(p.trash, true);
    visual.Properties().InsertVector3(L"Translation", {tx, 0, 0});
    auto divider = wuxh::ElementCompositionPreview::GetElementVisual(p.divider);
    wuxh::ElementCompositionPreview::SetIsTranslationEnabled(p.divider, true);
    divider.Properties().InsertVector3(L"Translation", {dividerTx, 0, 0});
}

// ---- Running indicators ----
// The little pill under each running app. It's part of its button, so it
// moves and grows with it; PlaceIndicator undoes that, keeping it at its
// normal size, centered under the icon, just above the bottom of the dock.
//
// While an app reports taskbar progress, Windows shows a progress bar there
// instead of the pill (the same slot, the same kind of element inside the
// button), so those are tracked and placed the same way.

// Windows animates and resets the indicator when an app opens, closes or
// changes focus, which can throw it back to its normal spot under the dock.
// So after anything that touches an indicator it's put back for a while.
int g_indicatorFrames = 0;
void NudgeIndicators(int frames = 60) {
    g_indicatorFrames = std::max(g_indicatorFrames, frames);
    StartFrames();
}

struct Indicator {
    winrt::weak_ref<wux::FrameworkElement> element;
    winrt::weak_ref<wux::FrameworkElement> button;
    wux::FrameworkElement::SizeChanged_revoker sizeChanged;
};

[[clang::no_destroy]] std::optional<std::list<Indicator>> g_indicators{std::in_place};

// Keeps one indicator-like element (the running pill or the progress bar)
// at its normal size, centered under the icon, just above the bottom of the
// dock, undoing the button's scale and vertical offset.
void PlaceIndicatorEl(wux::FrameworkElement const& el, wux::FrameworkElement const& button,
                      float s) {
    auto visual = wuxh::ElementCompositionPreview::GetElementVisual(el);
    wuxh::ElementCompositionPreview::SetIsTranslationEnabled(el, true);

    auto reset = [&] {
        visual.Scale({1, 1, 1});
        visual.Properties().InsertVector3(L"Translation", {0, 0, 0});
    };
    // A hidden element (a progress bar the taskbar kept around, say) has no
    // size; don't ask for frames for it, or the frame loop would never stop.
    if (el.Visibility() != wux::Visibility::Visible) return reset();
    Plate* p = GetRowPlate(wuxm::VisualTreeHelper::GetParent(button));
    if (!p || s <= 0) return reset();

    // The indicator's vertical center within the button, as laid out.
    float w = (float)el.ActualWidth(), h = (float)el.ActualHeight();
    if (w <= 0 || h <= 0) {  // not laid out yet: try again on the next frames
        NudgeIndicators();
        return;
    }
    float centerY = h / 2;
    wux::DependencyObject current = el;
    while (current && current != button) {
        if (auto ui = current.try_as<wux::UIElement>()) centerY += ui.ActualOffset().y;
        current = wuxm::VisualTreeHelper::GetParent(current);
    }
    if (!current) return reset();  // not inside this button after all

    // Where it should be: just above the dock's bottom edge.
    auto slot = wuxc::Primitives::LayoutInformation::GetLayoutSlot(button);
    float buttonTop = slot.Y + (float)button.Margin().Top;
    float inset = std::max(2.0f, std::round(g_iconSize / 10));
    float targetY = p->dockBottom - buttonTop - inset - h / 2;

    // The button scales by s around its pivot, then moves down by offsetY.
    // Scale the indicator by 1/s around its own center to cancel the growth,
    // and move it so that after the button's transform it lands on targetY.
    float pivotY = ButtonPivotY(button);
    float ty = (targetY - p->offsetY - pivotY) / s + pivotY - centerY;
    visual.CenterPoint({w / 2, h / 2, 0});
    visual.Scale({1 / s, 1 / s, 1});
    visual.Properties().InsertVector3(L"Translation", {0, ty, 0});
}

void PlaceIndicator(wux::FrameworkElement const& button, float s) {
    // A button can have more than one of these at a time (the pill and a
    // progress bar while Windows swaps between them), so place every one.
    for (auto& i : *g_indicators) {
        if (i.button.get() != button) continue;
        auto el = i.element.get();
        if (!el) continue;
        try {
            PlaceIndicatorEl(el, button, s);
        } catch (...) {}
    }
}

void WatchIndicatorSize(Indicator& indicator) {
    auto el = indicator.element.get();
    if (!el) return;

    // Keep the callback attached to the button that currently owns this
    // indicator. Windows can recycle/reparent RunningIndicator elements.
    indicator.sizeChanged = el.SizeChanged(
        winrt::auto_revoke, [weakButton = indicator.button](wf::IInspectable const&,
                                                             wux::SizeChangedEventArgs const&) {
            try {
                if (auto b = weakButton.get()) ReapplyButton(b);
                NudgeIndicators();
            } catch (...) {}
        });
}

void TrackIndicator(wux::FrameworkElement const& el, wux::FrameworkElement const& button) {
    for (auto& i : *g_indicators) {
        if (i.element.get() != el) continue;

        // A taskbar button can be recycled for a different app. The indicator
        // element may survive that change, so refresh its owner and callback
        // instead of leaving it tied to the old button.
        if (i.button.get() != button) {
            i.sizeChanged.revoke();
            i.button = winrt::make_weak(button);
            WatchIndicatorSize(i);
            ReapplyButton(button);
        }
        return;
    }

    auto& i = g_indicators->emplace_back();
    i.element = winrt::make_weak(el);
    i.button = winrt::make_weak(button);
    WatchIndicatorSize(i);

    // Position new indicators immediately; don't wait for magnification or a
    // later size change to move the dot onto the dock.
    ReapplyButton(button);
}

void RestoreIndicators() {
    for (auto& i : *g_indicators) {
        i.sizeChanged.revoke();
        if (auto el = i.element.get()) {
            try {
                auto visual = wuxh::ElementCompositionPreview::GetElementVisual(el);
                visual.Scale({1, 1, 1});
                visual.Properties().InsertVector3(L"Translation", {0, 0, 0});
                wuxh::ElementCompositionPreview::SetIsTranslationEnabled(el, false);
            } catch (...) {}
        }
    }
    g_indicators->clear();
}

// (Re)builds the list of icons in `parent`. Icons that were already in the
// list keep their current size, so rebuilding mid-hover doesn't jump; icons
// that dropped out (e.g. the pointer moved to another monitor's taskbar) go
// back to normal size right away.
void BuildRow(wux::UIElement const& parent) {
    std::vector<RowItem> old = std::move(g_row);
    Plate* oldPlate = GetRowPlate(g_rowParent.get());
    if (g_rowParent.get() != parent) g_maxGrowth = g_lastGrowth = 0;  // another taskbar
    g_row.clear();
    g_rowParent = nullptr;

    if (parent) {
        for (auto& icon : GetIcons(parent)) {
            // The margins change how far apart buttons sit, so spread by the
            // space each one actually takes up rather than its own width.
            float pitch = std::max(1.0f, icon.width + 2 * g_buttonMargin);
            RowItem item{winrt::make_weak(icon.element), icon.left + icon.width / 2, pitch};
            for (auto& o : old) {
                if (o.element.get() == icon.element) {
                    item.scale = o.scale;
                    item.shift = o.shift;
                    o.element = nullptr;  // still in the row; don't reset it below
                    break;
                }
            }
            g_row.push_back(item);
        }
        // Left to right, so the spreading below shifts icons in the right order.
        std::sort(g_row.begin(), g_row.end(),
                  [](RowItem const& a, RowItem const& b) { return a.center < b.center; });
        g_rowParent = winrt::make_weak(parent);
        Plate* p = GetRowPlate(parent);

        // The Recycle Bin comes last.
        if (p && p->trash && !g_row.empty() &&
            p->trash.Visibility() == wux::Visibility::Visible) {
            RowItem item{nullptr, p->trashCenter, g_trashSlot};
            item.trash = true;
            for (auto& o : old) {
                if (o.trash && oldPlate == p) {
                    item.scale = o.scale;
                    item.shift = o.shift;
                    o.trash = false;  // still in the row; don't reset it below
                }
            }
            g_row.push_back(item);
        }
    }

    for (auto& o : old) {
        if (auto icon = o.element.get()) SetScale(icon, 1.0f);
        if (o.trash && oldPlate) SetTrashScale(*oldPlate, 1.0f, 0, 0);
    }
    if (oldPlate && oldPlate != GetRowPlate(parent)) SetAppsDividerShift(*oldPlate, 0);
}

// ---- Once-per-frame update ----
// CompositionTarget::Rendering fires once per screen refresh. We only
// subscribe while icons are moving toward their target size.

winrt::event_token g_frameToken{};
bool g_frameRunning = false;
std::chrono::steady_clock::time_point g_lastFrame;

void ScanTaskbars();
void ClipTaskbars();
void GeniePublishProps();  // see "Genie minimize integration"

void StopFrames() {
    if (!g_frameRunning) return;
    wuxm::CompositionTarget::Rendering(g_frameToken);
    g_frameRunning = false;
}

void OnFrame() {
    auto now = std::chrono::steady_clock::now();
    float dt = std::chrono::duration<float>(now - g_lastFrame).count();
    g_lastFrame = now;
    if (dt > 0.1f) dt = 0.1f;

    // How far to move toward the target this frame. animationMs is roughly
    // the time to get (almost) all the way there.
    float alpha = 1.0f;
    if (g_animationMs > 0) {
        float tau = g_animationMs / 1000.0f / 3.0f;
        alpha = 1.0f - std::exp(-dt / tau);
    }

    // 0. If buttons recently came, went or were laid out: find any the hooks
    //    haven't reported, create missing plates and re-measure them. Done
    //    here rather than in the hooks, because the taskbar doesn't like its
    //    tree being changed while it's updating a button.
    if (g_platesDirtyFrames > 0) {
        g_platesDirtyFrames--;
        try { ScanTaskbars(); } catch (...) {
            Wh_Log(L"ScanTaskbars failed: 0x%08X", winrt::to_hresult());
        }
        for (auto& b : *g_buttons) {
            if (auto el = b.element.get()) {
                try { EnsurePlate(el); } catch (...) {
                    Wh_Log(L"EnsurePlate failed: 0x%08X", winrt::to_hresult());
                }
            }
        }
        for (auto& p : *g_plates) {
            try {
                MeasurePlate(p);
            } catch (...) {
                // One bad plate (a button recycled mid-layout) mustn't freeze
                // every icon by aborting the frame.
                Wh_Log(L"MeasurePlate failed: 0x%08X", winrt::to_hresult());
            }
        }
        ScheduleOverWindows(false);  // the taskbar may have changed size
        try { GeniePublishProps(); } catch (...) {}
    }

    // While the pointer is over the dock, keep following live drag/reorder
    // movement. Away from it, the dirty-layout hooks are sufficient.
    if (g_pointerOver) {
        if (auto rowParent = g_rowParent.get()) {
            try {
                BuildRow(rowParent);
            } catch (...) {
                Wh_Log(L"BuildRow failed: 0x%08X", winrt::to_hresult());
            }
        }
    }

    // 0c. Put the running indicators back where they belong, for a short
    //     while after anything changed (see NudgeIndicators).
    if (g_indicatorFrames > 0) {
        g_indicatorFrames--;
        for (auto& i : *g_indicators) {
            try {
                if (auto b = i.button.get()) ReapplyButton(b);
            } catch (...) {}
        }
    }

    // 1. Move each icon's scale toward its target. While the mouse button is
    //    held down over the dock the icons hold still: a press that lands as
    //    they start to magnify (a click right after the dock appears, e.g. on
    //    a minimized window's icon) would otherwise release on a different
    //    button once they spread, and the click would be lost - the "click
    //    twice" to restore a minimized window. Holding the layout still keeps
    //    press and release on the same button; the magnification resumes on
    //    release.
    bool heldDown = g_pointerOver && (GetAsyncKeyState(VK_LBUTTON) & 0x8000) != 0;
    bool settled = g_platesDirtyFrames == 0 && g_indicatorFrames == 0;
    g_frameScales.resize(g_row.size());
    for (size_t i = 0; i < g_row.size(); i++) {
        auto& item = g_row[i];

        float target = 1.0f;
        if (g_pointerOver) {
            float d = std::fabs(g_pointerX - item.center);
            if (d < g_radius) {
                // Cosine falloff: full size under the pointer, normal at the radius.
                float k = (std::cos(d / g_radius * 3.14159265f) + 1.0f) / 2.0f;
                target = 1.0f + (g_scale - 1.0f) * k;
            }
        }

        float s;
        if (heldDown) {
            s = item.scale;
            if (std::fabs(target - s) >= 0.001f) settled = false;
        } else {
            s = item.scale + (target - item.scale) * alpha;
            if (std::fabs(target - s) < 0.001f) {
                s = target;
            } else {
                settled = false;
            }
        }
        g_frameScales[i] = s;
    }

    // 2. Spread: each icon is pushed right by the extra width of the icons
    //    before it, then the whole row is pulled back left by part of the
    //    total (growLeft). As on a Mac, the ends of the dock are where they'd
    //    be if it had grown evenly on both sides to its widest so far
    //    (maxGrowth), and one of them stays there: the left end with the
    //    pointer right of the dock's middle, so the dock grows and shrinks
    //    on the right, and the other way around. Crossing the middle doesn't
    //    move anything, since that's where the dock is widest.
    float total = 0;
    for (size_t i = 0; i < g_row.size(); i++) {
        total += (g_frameScales[i] - 1.0f) * g_row[i].width;
    }
    if (g_pointerOver && !heldDown) {
        if (!g_row.empty()) {
            float middle = (g_row.front().center - g_row.front().width / 2 +
                            g_row.back().center + g_row.back().width / 2) / 2;
            g_anchorLeftEnd = g_pointerX > middle;
        }
        g_maxGrowth = std::max(g_maxGrowth, total);
    } else if (g_lastGrowth > 0) {
        // Left the dock: shrink back keeping the same shape, so neither end
        // jumps.
        g_maxGrowth *= total / g_lastGrowth;
    } else {
        g_maxGrowth = total;
    }
    g_lastGrowth = total;
    if (total <= 0) g_maxGrowth = 0;  // nothing magnified: the dock is back to its size
    // The end away from the pointer stays put as the dock grows, but never
    // outside where the dock actually is: past half its widest, the old end
    // would otherwise stay put and leave the whole row shifted (frozen) once
    // the icons have shrunk back.
    float growLeft = g_anchorLeftEnd ? std::min(g_maxGrowth / 2, total)
                                     : std::max(total - g_maxGrowth / 2, 0.0f);
    if (!std::isfinite(growLeft)) {
        g_maxGrowth = g_lastGrowth = 0;
        growLeft = 0;
    }

    auto rowParent = g_rowParent.get();
    Plate* plate = GetRowPlate(rowParent);
    auto beforeAppsDivider = plate ? plate->beforeAppsDivider.get() : nullptr;
    float appsDividerShift = 0;
    float before = 0;
    for (size_t i = 0; i < g_row.size(); i++) {
        auto& item = g_row[i];
        float extra = (g_frameScales[i] - 1.0f) * item.width;
        float shift = before + extra / 2 - growLeft;
        float gapShift = before - growLeft;  // of the space just before this item
        before += extra;
        // The apps divider sits in the space just after its button.
        if (beforeAppsDivider && item.element.get() == beforeAppsDivider) {
            appsDividerShift = before - growLeft;
        }

        if (item.trash) {
            // Its divider sits in the space just before it.
            if (plate && (g_frameScales[i] != item.scale || std::fabs(shift - item.shift) > 0.01f)) {
                try {
                    SetTrashScale(*plate, g_frameScales[i], shift, gapShift);
                    item.scale = g_frameScales[i];
                    item.shift = shift;
                } catch (...) {
                }
            }
            continue;
        }

        auto icon = item.element.get();
        if (!icon) continue;
        if (g_frameScales[i] != item.scale || std::fabs(shift - item.shift) > 0.01f) {
            try {
                SetScale(icon, g_frameScales[i], shift);
                item.scale = g_frameScales[i];
                item.shift = shift;
            } catch (...) {
            }  // a recycled button shouldn't stop the others
        }
    }
    if (plate) {
        try {
            SetAppsDividerShift(*plate, appsDividerShift);
        } catch (...) {
        }
    }

    // 3. Widen the plate under the current row the same way.
    for (auto& p : *g_plates) {
        bool current = rowParent && p.row.get() == rowParent;
        try {
            ApplyPlate(p, current ? growLeft : 0, current ? total : 0);
        } catch (...) {
        }
    }

    // While the pointer is on the dock or icons are still magnified, the
    // taskbar window's region has to leave the dock's column open all the way
    // up. Its top edge otherwise sits exactly at the plate's top (where the
    // resting strip ends), and cuts every icon that rises above the plate.
    // Apply the region in this same frame, after the plate has been widened:
    // the posted update in ScheduleOverWindows can arrive a frame late, and a
    // magnified icon would be sliced along the strip's edge until it did.
    bool expanded = g_pointerOver;
    for (float scale : g_frameScales) expanded |= scale > 1.0f;
    bool clipNow = false;
    if (expanded != g_dockExpanded) {
        g_dockExpanded = expanded;
        clipNow = true;
        ScheduleOverWindows(false);
    }
    if (g_platesMoved) {
        g_platesMoved = false;
        if (g_dockExpanded) clipNow = true;
        try { GeniePublishProps(); } catch (...) {}
    }
    if (clipNow) {
        try { ClipTaskbars(); } catch (...) {}
    }

    // 5. Auto-hide: slide the dock out of (or back into) the window.
    float hideTarget = ((g_autoHide && g_dockHidden) || g_launchpadOpen) ? 1.0f : 0.0f;
    if (g_lpHideAnimationActive && std::fabs(hideTarget - g_lpHideTo) < 0.001f) {
        // Smoothstep has zero velocity at both ends: no abrupt start, no
        // long exponential tail, and it completes in sync with Launchpad.
        g_lpHideElapsed += dt;
        float t = std::clamp(g_lpHideElapsed / g_lpHideDuration, 0.0f, 1.0f);
        float eased = t * t * (3.0f - 2.0f * t);
        float next = g_lpHideFrom + (g_lpHideTo - g_lpHideFrom) * eased;
        if (std::fabs(next - g_hideProgress) > 0.00001f) {
            g_hideProgress = next;
            ApplyHideOffset();
        }
        if (t >= 1.0f) {
            g_hideProgress = g_lpHideTo;
            g_lpHideAnimationActive = false;
            g_revealSpring.snap(1.0f - g_hideProgress);
            ApplyHideOffset();
        } else {
            settled = false;
        }
    } else {
        // Auto-hide: the reveal follows a critically damped spring (WACOS
        // reveal_spring, omega 19), so it eases in and out and carries its
        // velocity into a turn-around instead of starting over.
        g_lpHideAnimationActive = false;
        float reveal = 1.0f - g_hideProgress;
        if (std::fabs(g_revealSpring.value - reveal) > 0.00001f) {
            g_revealSpring.snap(reveal);  // Launchpad moved it by hand
        }
        g_revealSpring.target = hideTarget != 0.0f ? 0.0f : 1.0f;
        if (!g_revealSpring.settled()) {
            float next = 1.0f - std::clamp(g_revealSpring.step(dt), 0.0f, 1.0f);
            if (next != g_hideProgress) {
                g_hideProgress = next;
                ApplyHideOffset();
            }
            settled = false;
        }
    }
    bool hiddenFull = g_hideProgress >= 1.0f;
    if (hiddenFull != g_hiddenFull) {
        g_hiddenFull = hiddenFull;
        ScheduleOverWindows(false);  // nothing to catch clicks while hidden
    }

    // Work may have been queued during this frame (an indicator nudged from
    // PlaceIndicator, a plate marked dirty): don't stop on the snapshot of
    // `settled` taken before it, or that work never gets its frames.
    if (settled && g_platesDirtyFrames == 0 && g_indicatorFrames == 0) StopFrames();
}

void StartFrames() {
    if (g_frameRunning) return;
    g_lastFrame = std::chrono::steady_clock::now();
    g_frameToken = wuxm::CompositionTarget::Rendering(
        [](wf::IInspectable const&, wf::IInspectable const&) {
            try {
                OnFrame();
            } catch (...) {
                Wh_Log(L"OnFrame error: 0x%08X %s", winrt::to_hresult(),
                       winrt::to_message().c_str());
                StopFrames();
            }
        });
    g_frameRunning = true;
}

// ---- Taskbar buttons ----

Button& OnButtonAdded(wux::FrameworkElement const& el) {
    for (auto& b : *g_buttons) {
        if (b.element.get() == el) return b;
    }
    auto& b = g_buttons->emplace_back();
    b.element = winrt::make_weak(el);
    b.originalMargin = el.ReadLocalValue(wux::FrameworkElement::MarginProperty());

    // Keep File Explorer and the other system buttons collapsed, even when
    // the taskbar tries to show them again.
    b.originalVisibility = el.Visibility();
    b.visibilityToken = el.RegisterPropertyChangedCallback(
        wux::UIElement::VisibilityProperty(),
        [](wux::DependencyObject const& sender, wux::DependencyProperty const&) {
            try {
                auto fe = sender.try_as<wux::FrameworkElement>();
                Button* bb = fe ? FindButton(fe) : nullptr;
                if (!bb || bb->selfChange) return;
                bb->originalVisibility = fe.Visibility();  // what the taskbar wants
                MarkPlatesDirty();
                if (ShouldHideButton(fe)) {
                    bb->hiddenByMod = true;
                    CollapseButton(*bb, fe);
                }
            } catch (...) {}
        });
    ApplyHiddenState(b, el);

    // A button for a newly opened app is still being set up when we see it;
    // if the taskbar sets its own margin afterwards, put the dock's back.
    b.marginToken = el.RegisterPropertyChangedCallback(
        wux::FrameworkElement::MarginProperty(),
        [](wux::DependencyObject const& sender, wux::DependencyProperty const&) {
            try {
                if (auto fe = sender.try_as<wux::FrameworkElement>()) ApplySpacing(fe);
            } catch (...) {}
        });
    // It's also laid out (or resized) later than the plates' few-frame
    // re-measure; re-measure again when it is, so it gets moved onto the dock.
    b.sizeChanged = el.SizeChanged(
        winrt::auto_revoke,
        [](wf::IInspectable const&, wux::SizeChangedEventArgs const&) { MarkPlatesDirty(); });
    ApplySpacing(el);
    MarkPlatesDirty();  // the plate is created on the next frame
    return b;
}

// Makes the button wide enough for the dock's icon. The taskbar keeps its
// buttons at the stock width, since its layout code sees the stock 24px icon,
// and that cuts off bigger icons. The button's template root (for app
// buttons, "IconPanel") is given a minimum width instead, the way "Taskbar
// Labels" widens buttons; the button sizes itself to fit.
void ApplyButtonWidth(Button& b, wux::FrameworkElement const& button) {
    auto root = b.root.get();
    if (!root) {
        if (wuxm::VisualTreeHelper::GetChildrenCount(button) == 0) return;  // no template yet
        root = wuxm::VisualTreeHelper::GetChild(button, 0).try_as<wux::FrameworkElement>();
        if (!root) return;
        b.root = winrt::make_weak(root);
        b.originalRootMinWidth = root.ReadLocalValue(wux::FrameworkElement::MinWidthProperty());
    }
    if (root.MinWidth() != g_buttonWidth) root.MinWidth(g_buttonWidth);
}

// App buttons' template root ("IconPanel") is a grid whose first column holds
// the icon. The taskbar sizes that column for the stock icon (in
// TaskListButton::UpdateIconColumnDefinition, hooked below), which cuts off
// bigger icons whatever the button's width, so it's widened to fill the
// button. Not needed when the column sizes itself, or isn't there.
void ApplyIconColumn(Button& b) {
    auto root = b.root.get();
    auto grid = root ? root.try_as<wuxc::Grid>() : nullptr;
    if (!grid) return;
    auto columns = grid.ColumnDefinitions();
    if (columns.Size() == 0) return;
    auto column = columns.GetAt(0);
    auto width = column.Width();
    if (width.GridUnitType != wux::GridUnitType::Pixel) return;

    // A value we didn't set is the taskbar's own (it sets it again on updates),
    // kept to put back on unload.
    if (width.Value != b.appliedIconColumn) b.originalIconColumn = width.Value;
    auto padding = grid.Padding();
    double target = g_buttonWidth - padding.Left - padding.Right;
    if (width.Value != target) column.Width({target, wux::GridUnitType::Pixel});
    b.appliedIconColumn = target;
}

void ReleaseToolTip(Button& b, wux::FrameworkElement const& el);  // see "Icon names"

// Undoes OnButtonAdded for one button.
void ReleaseButton(Button& b) {
    b.sizeChanged.revoke();
    auto el = b.element.get();
    if (!el) return;
    ReleaseToolTip(b, el);
    if (b.marginToken) {
        el.UnregisterPropertyChangedCallback(wux::FrameworkElement::MarginProperty(),
                                             b.marginToken);
        b.marginToken = 0;
    }
    if (b.visibilityToken) {
        el.UnregisterPropertyChangedCallback(wux::UIElement::VisibilityProperty(),
                                             b.visibilityToken);
        b.visibilityToken = 0;
    }
    if (b.hiddenByMod) {
        el.Visibility(b.originalVisibility);
        b.hiddenByMod = false;
    }
    RestoreLocalValue(el, wux::FrameworkElement::MarginProperty(), b.originalMargin);
    if (auto root = b.root.get()) {
        if (b.originalIconColumn > 0) {
            if (auto grid = root.try_as<wuxc::Grid>(); grid && grid.ColumnDefinitions().Size()) {
                auto column = grid.ColumnDefinitions().GetAt(0);
                if (column.Width().Value == b.appliedIconColumn) {
                    column.Width({b.originalIconColumn, wux::GridUnitType::Pixel});
                }
            }
        }
        RestoreLocalValue(root, wux::FrameworkElement::MinWidthProperty(),
                          b.originalRootMinWidth);
    }
}

// ---- Icon names (tooltips) ----

// Takes the name tooltip off a button (or gives it back, with "Hide icon
// names" off). The taskbar sets it again when a button changes state, so this
// runs from ProcessButton and from a change callback.
void ApplyToolTip(Button& b, wux::FrameworkElement const& el) {
    if (b.toolTipSelf) return;
    b.toolTipSelf = true;
    try {
        if (g_hideNames) {
            auto tip = wuxc::ToolTipService::GetToolTip(el);
            if (tip) {
                if (!b.toolTipTaken) {
                    b.originalToolTip = tip;
                    b.toolTipTaken = true;
                }
                wuxc::ToolTipService::SetToolTip(el, wf::IInspectable{nullptr});
            }
            if (!b.toolTipToken) {
                b.toolTipToken = el.RegisterPropertyChangedCallback(
                    wuxc::ToolTipService::ToolTipProperty(),
                    [](wux::DependencyObject const& sender, wux::DependencyProperty const&) {
                        try {
                            auto fe = sender.try_as<wux::FrameworkElement>();
                            Button* bb = fe ? FindButton(fe) : nullptr;
                            if (bb) ApplyToolTip(*bb, fe);
                        } catch (...) {}
                    });
            }
        } else if (b.toolTipTaken) {
            wuxc::ToolTipService::SetToolTip(el, b.originalToolTip);
            b.originalToolTip = nullptr;
            b.toolTipTaken = false;
        }
    } catch (...) {}
    b.toolTipSelf = false;
}

void ReleaseToolTip(Button& b, wux::FrameworkElement const& el) {
    if (b.toolTipToken) {
        try {
            el.UnregisterPropertyChangedCallback(wuxc::ToolTipService::ToolTipProperty(),
                                                 b.toolTipToken);
        } catch (...) {}
        b.toolTipToken = 0;
    }
    if (b.toolTipTaken) {
        b.toolTipSelf = true;
        try { wuxc::ToolTipService::SetToolTip(el, b.originalToolTip); } catch (...) {}
        b.toolTipSelf = false;
        b.originalToolTip = nullptr;
        b.toolTipTaken = false;
    }
}

// ---------------------------------------------------------------------------
// Launchpad in place of Start
// ---------------------------------------------------------------------------
// Start's icon in the dock is covered by the Launchpad icon, and a click on it
// opens Launchpad instead of Windows' Start menu. The cover is a transparent
// grid over the whole button that takes the pointer events itself, so the
// button never sees them. Start's own icon stays where it is, drawn invisible
// (so the layout doesn't change). Right-click gives Launchpad's menu. A bare
// Windows-key tap opens Launchpad; Windows-key combinations remain available.

// The Launchpad icon, a PNG.
static const char kLaunchpadIconPng[] =
    "iVBORw0KGgoAAAANSUhEUgAAAPoAAAD6CAYAAACI7Fo9AACsBElEQVR42uz9aZAl2XUeCH7n3uv+3os9t8qqrKpE7QtqwY4CWEQVBYIAQZAEuE"
    "GgKA4pEqTEFiXSZLJWj0lkgzYm2cimRZsem7XNNGo2pR6JlLg0WxI3gECBJFAobLVnVWVW7ntkxv7ec/d7z5kf97o/d39rZERmRJHpMEdlRLzF"
    "3e8923fO+Q7hrXkQAPrc5z6Hz33ucwJAhrxOAzAA9JNPPqnvv/9+DaCZJMm+JEkWjDHzWut5Y8x8o9GYVkrNRFE0HUXRlNZ6Looio7WeVUrNGG"
    "OiKIqaIjJl/BErpVoAGkSkh12oiNR/FiKi/L8j3lf8XcKHjHr9uM/Yju8e975R3z3s9/WX1O/VOSci4pxzKTN3mDnJsoyZuZ1lWYeZMxHZcM6t"
    "Oeey9fX1VWZuM/OGc27dWrueZdmKtXaFmVdFZLnZbF7Jsqx7+fJld/z4cXfu3DkHwAJwo/Zbfokj9tuuFpi/CoLdOHz48NRTTz3VvPPOO2c3Nj"
    "ZuJ6LbG43Gba1W61ZjzMFms3mg1WrtmZ6eXgAwZ4yJtdJkIkMASGtNSimVf59zjpRSFDY4ASARIecche8nZqY0TWnMhsfNY8TCjtEb1lqIPwAA"
    "xhgmypdFRCklzCwlAZTwN4gIp2kqzjnJskyYWdI0TQGsJkmy3O12lzqdzuUsyy622+3zSZKcZ+ZzxpizFy9eXHv11Ve7p06dagNI3uqCv9sFnT"
    "73uc9RTbgJwOwPf/yH5975wXfuUUrdB+Deqampe6empu6ampq6o9ls7o+iKNJaGyLSIqKttTrLMiUiyjmnsixDkiRI0xQiAuccRATMDOdc8XP+"
    "N2YGM4OIKn93zuGmoF8/QXfOgYgqryMiGGOglILWGkSEno72h1Kq+J1SClEUQWsNYwystay15jiOOU1T5/wiWmuts9ZmSZIsttvtM2manlhdXT"
    "3mnDumlDp64sSJpRdeeGH16tWra7X9SLtd4GmXX1f+4OInnnhiz0c/+tFb5ufn79VaPxLH8SMHDhx4II7j22ZmZprMHDvn4iRJoiRJaHV1Fd1u"
    "F0nilXGSJOh0OsLMyLIM1loAQJqmcM4hy7KKAOeuY5ZlFYHN31cX8GECfVPQt0fQlVLQSoMU9b2XiKC1hlIKRCS5Isj/rpSCMaZ4jYjkQk8ACi"
    "XQbDZzBSEAMmZOQ8jQXV9fP7++vv56mqYvZ1n2cpIkx06dOnXp2WefXQKQDtm3NwV9gkO95z3v2fvJT37yYLPZfHRhYeG9e/fufc+ePXseEJHZ"
    "VqvV3NjYiFdWVtBut9Fut7G+vo6NjQ1JkkQ6nQ6laYr19fVcgMk5Vwi2tbYQ7AGuIgCAmQthzX9X/++4jXpT0Lcm6OPel/9Xaz3w73EcV37fbD"
    "YrP8dxLGWLr7UWYww1Gg3KfxdFEeI4hlIqTdO02+121zqdzmvdbvcb3W73GxsbGy+dO3fu4je+8Y0ru9Wq70ZBb3zmM5+55bHHHrtPKfX0/fff"
    "/zf27t379larNQsgXl5epuWlZVxduoq1tTVZWVmRtbU1Wl9fR6fTQafTKQTaWlu43Ln7XXfFxwnnsNeUXcRRx7j3/3U/xj2/SRVEXfCHKdq64O"
    "cufm7tc+tvjBGtNVqtFqIokiiKKIoiajab5b+nGxsba+vr6y+vra19sdvtfnF1dfXYuXPnLh09ejS5KejV7y/c85/5mZ+544EHHnj/wsLC9z/4"
    "4IPfe+DAgb1pmtKVK1dw4cIFLC0t4fz589Jut7GysoI0TWlpaQlZlqHT6YCZkSRJEWuXN0HZApctdnmjDbIu4yzOTYu+MxZ9QDaj7/Pq3teo78"
    "33QR4G5LF/HtfHcQyttTSbzdzNLyz+9PQ0siyTtbW1q+vr63/Y6XT+YGNj42vPPPPMGQDZgL3+10bQK7HMhz/84ds/8pGPfPSee+75W/fdd993"
    "3nLLLc1Lly7J0aNH6cKFC1heXpbFxUVaW1vD0tIS1tfX0W63wczodDowxlTi5xCrDdT6k7jcIUYfucFuuu47K+ijBHzU5+ah2iAPoLy2ueBnWV"
    "YIeh7n5z9HUYTIRBLF3tLHcSzGGOp0Ot21tbUvt9vt//X8+fN/8vzzz5/d6Rj+Rgt6BUU/dOjQ/s9+9rMff+yxx376wQcf/I7p6enm6dOn5cyZ"
    "M7hw4QKtrKzg7NmzWFxcxJUrVwrALHfBt2Oj3DxuHps5rLUwxhQxfaPRQBRFaDQaHgAESWuqhampKcqyLOl0On+xtLT0b06ePPmHr7/++iJ2CK"
    "WnHRByBjD/q7/6q089/vjjP/HII498L4DZS5cu4fjx43ThwgW6fPkyzp8/jytXrmB9fR1ZlsGnP7ffItw8bh6b8R5yb6+cvouiKI/bYYxBo9FA"
    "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";

std::vector<BYTE> Base64Decode(const char* s) {
    std::vector<BYTE> out;
    uint32_t acc = 0;
    int bits = 0;
    for (; *s; s++) {
        int v;
        char c = *s;
        if (c >= 'A' && c <= 'Z') v = c - 'A';
        else if (c >= 'a' && c <= 'z') v = c - 'a' + 26;
        else if (c >= '0' && c <= '9') v = c - '0' + 52;
        else if (c == '+') v = 62;
        else if (c == '/') v = 63;
        else continue;
        acc = (acc << 6) | (uint32_t)v;
        bits += 6;
        if (bits >= 8) {
            bits -= 8;
            out.push_back((BYTE)((acc >> bits) & 0xFF));
        }
    }
    return out;
}

// The icon as premultiplied BGRA, `px` pixels square.
bool DecodeLaunchpadIcon(int px, std::vector<BYTE>& out) {
    std::vector<BYTE> png = Base64Decode(kLaunchpadIconPng);
    winrt::com_ptr<IWICImagingFactory> factory;
    if (FAILED(CoCreateInstance(CLSID_WICImagingFactory, nullptr, CLSCTX_INPROC_SERVER,
                                IID_PPV_ARGS(factory.put())))) {
        return false;
    }
    winrt::com_ptr<IWICStream> stream;
    winrt::com_ptr<IWICBitmapDecoder> decoder;
    winrt::com_ptr<IWICBitmapFrameDecode> frame;
    winrt::com_ptr<IWICFormatConverter> converter;
    winrt::com_ptr<IWICBitmapScaler> scaler;
    if (FAILED(factory->CreateStream(stream.put())) ||
        FAILED(stream->InitializeFromMemory(png.data(), (DWORD)png.size())) ||
        FAILED(factory->CreateDecoderFromStream(stream.get(), nullptr,
                                                WICDecodeMetadataCacheOnLoad, decoder.put())) ||
        FAILED(decoder->GetFrame(0, frame.put())) ||
        FAILED(factory->CreateFormatConverter(converter.put())) ||
        FAILED(converter->Initialize(frame.get(), GUID_WICPixelFormat32bppPBGRA,
                                     WICBitmapDitherTypeNone, nullptr, 0.0,
                                     WICBitmapPaletteTypeCustom)) ||
        FAILED(factory->CreateBitmapScaler(scaler.put())) ||
        FAILED(scaler->Initialize(converter.get(), px, px, WICBitmapInterpolationModeFant))) {
        return false;
    }
    out.resize((size_t)px * px * 4);
    return SUCCEEDED(scaler->CopyPixels(nullptr, px * 4, (UINT)out.size(), out.data()));
}

[[clang::no_destroy]] wuxm::ImageSource g_lpIconSource{nullptr};
int g_lpIconSourcePx = 0;

wuxm::ImageSource LaunchpadIcon(int px) {
    if (g_lpIconSource && g_lpIconSourcePx == px) return g_lpIconSource;
    std::vector<BYTE> pixels;
    if (!DecodeLaunchpadIcon(px, pixels)) {
        Wh_Log(L"[launchpad] couldn't decode the icon");
        return nullptr;
    }
    wuxm::Imaging::WriteableBitmap bitmap(px, px);
    BYTE* data = nullptr;
    winrt::check_hresult(bitmap.PixelBuffer().as<IDockBufferByteAccess>()->Buffer(&data));
    memcpy(data, pixels.data(), pixels.size());
    bitmap.Invalidate();
    g_lpIconSourcePx = px;
    return g_lpIconSource = bitmap;
}

struct LpButton {
    winrt::weak_ref<wux::FrameworkElement> button;
    winrt::weak_ref<wuxc::Grid> host;  // where the cover was put
    wuxc::Grid cover{nullptr};
    wuxc::Image image{nullptr};
    winrt::weak_ref<wux::FrameworkElement> stockIcon;  // Start's own icon, hidden
    double stockOpacity = 1.0;
    int64_t opacityToken = 0;
    wux::UIElement::PointerPressed_revoker pressed;
    wux::UIElement::PointerReleased_revoker released;
    wux::UIElement::PointerExited_revoker exited;
    wux::UIElement::Tapped_revoker tapped;
    wux::UIElement::RightTapped_revoker rightTapped;
    wux::UIElement::ContextRequested_revoker contextRequested;
};

[[clang::no_destroy]] std::optional<std::list<LpButton>> g_lpButtons{std::in_place};
int g_lpRetries = 0;

void OpenWindowsStart() {
    INPUT in[2]{};
    in[0].type = in[1].type = INPUT_KEYBOARD;
    in[0].ki.wVk = in[1].ki.wVk = VK_LWIN;
    in[1].ki.dwFlags = KEYEVENTF_KEYUP;
    SendInput(2, in, sizeof(INPUT));
}

void ShowLaunchpadMenu(wux::FrameworkElement const& target) {
    g_lastOwnPopupTick = GetTickCount64();
    wuxc::MenuFlyout menu;
    auto add = [&](PCWSTR text, void (*fn)()) {
        wuxc::MenuFlyoutItem item;
        item.Text(text);
        item.Click([fn](wf::IInspectable const&, wux::RoutedEventArgs const&) {
            try { fn(); } catch (...) {}
        });
        menu.Items().Append(item);
    };
    add(L"Open Launchpad", LaunchpadRequestToggle);
    menu.Items().Append(wuxc::MenuFlyoutSeparator());
    add(L"Add App...", LaunchpadRequestAdd);
    add(L"Reset Launchpad Layout", LaunchpadResetLayout);
    menu.Items().Append(wuxc::MenuFlyoutSeparator());
    add(L"Open Windows Start Menu", OpenWindowsStart);
    menu.ShowAt(target);
}

void UpdateLaunchpadButton(LpButton& l) {
    if (!l.image) return;
    if (l.image.Width() != g_iconSize) {
        l.image.Width(g_iconSize);
        l.image.Height(g_iconSize);
    }
    double dpi = 1;
    try {
        if (auto button = l.button.get()) {
            if (auto root = button.XamlRoot()) dpi = root.RasterizationScale();
        }
    } catch (...) {}
    int px = std::clamp((int)std::ceil(g_iconLoadSize * dpi), 32, 512);
    if (auto source = LaunchpadIcon(px)) {
        if (l.image.Source() != source) l.image.Source(source);
    }
}

void SetUpLaunchpadButton(wux::FrameworkElement const& button) {
    if (!g_lpEnabled || g_unloading) return;
    if (wux::Automation::AutomationProperties::GetAutomationId(button) != L"StartButton") return;
    for (auto& l : *g_lpButtons) {
        if (l.button.get() == button) {
            UpdateLaunchpadButton(l);
            return;
        }
    }

    // The first grid down the button's template.
    wuxc::Grid host{nullptr};
    wux::DependencyObject current = button;
    for (int i = 0; i < 6 && current; i++) {
        if (wuxm::VisualTreeHelper::GetChildrenCount(current) == 0) break;
        current = wuxm::VisualTreeHelper::GetChild(current, 0);
        if (auto grid = current.try_as<wuxc::Grid>()) {
            host = grid;
            break;
        }
    }
    if (!host) {
        // Not built yet; look again on the next frames, for a while.
        if (g_lpRetries++ < 30) MarkPlatesDirty();
        else if (g_lpRetries == 31) Wh_Log(L"[launchpad] the Start button's layout wasn't found");
        return;
    }

    wux::FrameworkElement stock{nullptr};
    auto findIcon = [&](wux::FrameworkElement const& el) {
        if (!stock && el.Name() == L"Icon") stock = el;
        return !stock;
    };
    ForEachDescendant(button, 8, findIcon);

    auto& l = g_lpButtons->emplace_back();
    l.button = winrt::make_weak(button);
    l.host = winrt::make_weak(host);

    wuxc::Grid cover;
    cover.Background(wuxm::SolidColorBrush(winrt::Windows::UI::Color{0, 0, 0, 0}));
    cover.HorizontalAlignment(wux::HorizontalAlignment::Stretch);
    cover.VerticalAlignment(wux::VerticalAlignment::Stretch);
    wuxc::Grid::SetRowSpan(cover, 100);
    wuxc::Grid::SetColumnSpan(cover, 100);
    wuxc::Image image;
    image.Stretch(wuxm::Stretch::Uniform);
    image.IsHitTestVisible(false);
    image.HorizontalAlignment(wux::HorizontalAlignment::Center);
    image.VerticalAlignment(wux::VerticalAlignment::Center);
    cover.Children().Append(image);
    host.Children().Append(cover);
    l.cover = cover;
    l.image = image;

    static bool s_pressedOnCover = false;  // a left press started on the cover

    l.pressed = cover.PointerPressed(
        winrt::auto_revoke,
        [](wf::IInspectable const& sender, wuxi::PointerRoutedEventArgs const& e) {
            e.Handled(true);  // keeps Start's own button from seeing it
            try {
                auto fe = sender.as<wux::FrameworkElement>();
                s_pressedOnCover =
                    e.GetCurrentPoint(fe).Properties().IsLeftButtonPressed();
                if (s_pressedOnCover) PressIcon(IconOf(sender), true);
            } catch (...) {}
        });
    l.released = cover.PointerReleased(
        winrt::auto_revoke,
        [](wf::IInspectable const& sender, wuxi::PointerRoutedEventArgs const& e) {
            e.Handled(true);
            try {
                PressIcon(IconOf(sender), false);
                auto fe = sender.as<wux::FrameworkElement>();
                auto p = e.GetCurrentPoint(fe).Position();
                bool inside = p.X >= 0 && p.Y >= 0 && p.X < fe.ActualWidth() &&
                              p.Y < fe.ActualHeight();
                if (s_pressedOnCover && inside) LaunchpadRequestToggle();
            } catch (...) {}
            s_pressedOnCover = false;
        });
    l.exited = cover.PointerExited(
        winrt::auto_revoke, [](wf::IInspectable const& sender, wuxi::PointerRoutedEventArgs const&) {
            s_pressedOnCover = false;
            try { PressIcon(IconOf(sender), false); } catch (...) {}
        });
    l.tapped = cover.Tapped(
        winrt::auto_revoke, [](wf::IInspectable const&, wuxi::TappedRoutedEventArgs const& e) {
            e.Handled(true);  // the toggle now happens on release
        });
    l.rightTapped = cover.RightTapped(
        winrt::auto_revoke,
        [](wf::IInspectable const&, wuxi::RightTappedRoutedEventArgs const& e) {
            e.Handled(true);
        });
    l.contextRequested = cover.ContextRequested(
        winrt::auto_revoke, [](wux::UIElement const& sender, wuxi::ContextRequestedEventArgs const& e) {
            e.Handled(true);
            try {
                ShowLaunchpadMenu(sender.as<wux::FrameworkElement>());
            } catch (...) {
                Wh_Log(L"[launchpad] menu failed: 0x%08X", winrt::to_hresult());
            }
        });

    if (stock) {
        l.stockIcon = winrt::make_weak(stock);
        l.stockOpacity = stock.Opacity();
        stock.Opacity(0);
        l.opacityToken = stock.RegisterPropertyChangedCallback(
            wux::UIElement::OpacityProperty(),
            [](wux::DependencyObject const& sender, wux::DependencyProperty const&) {
                try {
                    if (auto ui = sender.try_as<wux::UIElement>()) {
                        if (ui.Opacity() != 0) ui.Opacity(0);
                    }
                } catch (...) {}
            });
    }
    UpdateLaunchpadButton(l);
    Wh_Log(L"[launchpad] Start replaced");
}

void UpdateLaunchpadButtons() {
    for (auto& l : *g_lpButtons) {
        try { UpdateLaunchpadButton(l); } catch (...) {}
    }
}

// Puts Start back as it was.
void ReleaseLaunchpadButtons() {
    for (auto& l : *g_lpButtons) {
        try {
            l.pressed.revoke();
            l.released.revoke();
            l.exited.revoke();
            l.tapped.revoke();
            l.rightTapped.revoke();
            l.contextRequested.revoke();
            if (auto host = l.host.get()) {
                uint32_t index = 0;
                if (host.Children().IndexOf(l.cover, index)) host.Children().RemoveAt(index);
            }
            if (auto stock = l.stockIcon.get()) {
                stock.UnregisterPropertyChangedCallback(wux::UIElement::OpacityProperty(),
                                                        l.opacityToken);
                stock.Opacity(l.stockOpacity);
            }
        } catch (...) {}
    }
    g_lpButtons->clear();
    g_lpIconSource = nullptr;
    g_lpIconSourcePx = 0;
    g_lpRetries = 0;
}

// Everything the mod changes in one taskbar button (an app, Start, Task
// View...): its spacing, icon, running indicator and highlights. Safe to call
// again; whatever is already handled is skipped.
void ProcessButton(wux::FrameworkElement const& button) {
    Button& b = OnButtonAdded(button);
    ApplyHiddenState(b, button);
    ApplyButtonWidth(b, button);
    ApplyIconColumn(b);
    ApplyToolTip(b, button);
    auto type = winrt::get_class_name(button);
    bool taskListButton = type == L"Taskbar.TaskListButton";
    auto visit = [&](wux::FrameworkElement const& el) {
        auto name = el.Name();
        if (name == L"Icon") {
            TrackIconImage(el);
            if (taskListButton) Launchpad::TrackDockIcon(button, el);
        } else if (name == L"RunningIndicator" || name == L"ProgressIndicator") {
            // Windows shows the progress bar in the pill's place while an app
            // reports taskbar progress; it's inside the button as well, so it
            // has to be kept on the dock the same way.
            TrackIndicator(el, button);
            NudgeIndicators();
        } else if ((name == L"BackgroundElement" || name == L"MultiWindowElement") &&
                   el.try_as<wuxc::Border>()) {
            HideHighlight(el);
        }
        return true;
    };
    ForEachDescendant(button, 6, visit);
    if (type == L"Taskbar.ExperienceToggleButton") {
        SetUpLaunchpadButton(button);
    }
}

// ---- Taskbars ----
// Each taskbar (one per monitor) is a Taskbar.TaskbarFrame. The hooks report
// them, and on the next frames their trees are walked for every button and
// the background (see ScanTaskbars). That also catches buttons that existed
// before the mod loaded, which the button hooks may not have reported yet.

std::vector<winrt::weak_ref<wux::FrameworkElement>> g_frames;

// ---- Launchpad click fallback (hit-testing ignores composition transforms) ----
wuxi::PointerEventHandler g_lpFramePressed{nullptr}, g_lpFrameReleased{nullptr};
std::vector<winrt::weak_ref<wux::FrameworkElement>> g_lpHookedFrames;

bool PointerOverStartVisual(wuxi::PointerRoutedEventArgs const& e) {
    auto row = g_rowParent.get();
    Plate* plate = GetRowPlate(row);
    auto panel = plate ? plate->panel.get() : nullptr;
    if (!row || !plate || !panel) return false;
    auto pr = e.GetCurrentPoint(row).Position();
    auto pp = e.GetCurrentPoint(panel).Position();
    if (pp.Y < plate->top - g_iconSize * g_scale) return false;
    for (auto& item : g_row) {
        auto el = item.element.get();
        if (!el || item.trash) continue;
        if (wux::Automation::AutomationProperties::GetAutomationId(el) != L"StartButton") continue;
        float cx = item.center + item.shift;           // where the icon is drawn
        float half = g_iconSize * item.scale / 2 + 6;
        return std::fabs(pr.X - cx) <= half;
    }
    return false;
}

void HookFrameClicks(wux::FrameworkElement const& frame) {
    for (auto& f : g_lpHookedFrames) if (f.get() == frame) return;
    if (!g_lpFramePressed) {
        g_lpFramePressed = wuxi::PointerEventHandler(
            [](wf::IInspectable const&, wuxi::PointerRoutedEventArgs const& e) {
                try {
                    g_lpPressOnStart = g_lpEnabled && !g_unloading &&
                                       e.GetCurrentPoint(nullptr).Properties().IsLeftButtonPressed() &&
                                       PointerOverStartVisual(e);
                } catch (...) { g_lpPressOnStart = false; }
            });
        g_lpFrameReleased = wuxi::PointerEventHandler(
            [](wf::IInspectable const&, wuxi::PointerRoutedEventArgs const& e) {
                bool wasOn = g_lpPressOnStart;
                g_lpPressOnStart = false;
                try {
                    if (wasOn && g_lpEnabled && !g_unloading && PointerOverStartVisual(e)) {
                        Wh_Log(L"[launchpad] click via frame fallback");
                        LaunchpadRequestToggle();
                    }
                } catch (...) {}
            });
    }
    frame.AddHandler(wux::UIElement::PointerPressedEvent(), winrt::box_value(g_lpFramePressed), true);
    frame.AddHandler(wux::UIElement::PointerReleasedEvent(), winrt::box_value(g_lpFrameReleased), true);
    g_lpHookedFrames.push_back(winrt::make_weak(frame));
}

void NoteTaskbarFrame(wux::FrameworkElement const& frame) {
    if (!frame) return;
    for (auto& f : g_frames) {
        if (f.get() == frame) return;
    }
    g_frames.push_back(winrt::make_weak(frame));
    try { HookFrameClicks(frame); } catch (...) {}
    Wh_Log(L"Taskbar found");
    LaunchpadApplySettings();
    MarkPlatesDirty();
    ScheduleOverWindows(true);
}

// ---- System tray ----
// The clock and the icons beside it are kept at Windows' usual size, at the
// bottom of the screen where they normally are, rather than stretched to the
// full height of the taller taskbar (which made their hover highlights tall
// and left the clock floating). Their row, "SystemTrayFrameGrid", is given
// the normal taskbar's height and aligned to the bottom.

constexpr double kStockTaskbarHeight = 48;

struct TrayRow {
    winrt::weak_ref<wux::FrameworkElement> element;
    wf::IInspectable originalHeight{nullptr};  // local values, may be UnsetValue
    wf::IInspectable originalAlignment{nullptr};
};

[[clang::no_destroy]] std::optional<std::list<TrayRow>> g_trayRows{std::in_place};

void FixTrayRow(wux::FrameworkElement const& row) {
    g_trayRows->remove_if([](TrayRow const& t) { return !t.element.get(); });
    bool known = false;
    for (auto& t : *g_trayRows) known |= t.element.get() == row;
    if (!known) {
        g_trayRows->push_back(
            {winrt::make_weak(row), row.ReadLocalValue(wux::FrameworkElement::HeightProperty()),
             row.ReadLocalValue(wux::FrameworkElement::VerticalAlignmentProperty())});
        Wh_Log(L"System tray found");
    }
    if (row.Height() != kStockTaskbarHeight) row.Height(kStockTaskbarHeight);
    if (row.VerticalAlignment() != wux::VerticalAlignment::Bottom) {
        row.VerticalAlignment(wux::VerticalAlignment::Bottom);
    }
}

// ---- Removing the system tray ----
// With "System tray" off, the whole tray (SystemTray.SystemTrayFrame: clock,
// notification icons...) is collapsed. If the taskbar sets its visibility
// again, it's collapsed again.

struct HiddenTray {
    winrt::weak_ref<wux::FrameworkElement> element;
    wux::Visibility original = wux::Visibility::Visible;
    int64_t token = 0;
};

std::list<HiddenTray> g_hiddenTray;

void HideTrayFrame(wux::FrameworkElement const& el) {
    g_hiddenTray.remove_if([](HiddenTray const& t) { return !t.element.get(); });
    for (auto& t : g_hiddenTray) {
        if (t.element.get() == el) return;
    }
    auto& t = g_hiddenTray.emplace_back();
    t.element = winrt::make_weak(el);
    t.original = el.Visibility();
    t.token = el.RegisterPropertyChangedCallback(
        wux::UIElement::VisibilityProperty(),
        [](wux::DependencyObject const& sender, wux::DependencyProperty const&) {
            try {
                if (auto ui = sender.try_as<wux::UIElement>()) {
                    if (!g_showTray && ui.Visibility() != wux::Visibility::Collapsed) {
                        ui.Visibility(wux::Visibility::Collapsed);
                    }
                }
            } catch (...) {}
        });
    el.Visibility(wux::Visibility::Collapsed);
    Wh_Log(L"System tray hidden");
}

void RestoreHiddenTray() {
    for (auto& t : g_hiddenTray) {
        auto el = t.element.get();
        if (!el) continue;
        try {
            el.UnregisterPropertyChangedCallback(wux::UIElement::VisibilityProperty(), t.token);
            el.Visibility(t.original);
        } catch (...) {}
    }
    g_hiddenTray.clear();
}

void RestoreTrayRows() {
    RestoreHiddenTray();
    for (auto& t : *g_trayRows) {
        auto el = t.element.get();
        if (!el) continue;
        try {
            RestoreLocalValue(el, wux::FrameworkElement::HeightProperty(), t.originalHeight);
            RestoreLocalValue(el, wux::FrameworkElement::VerticalAlignmentProperty(),
                              t.originalAlignment);
        } catch (...) {}
    }
    g_trayRows->clear();
}

// Finds the system tray next to `frame` (it's elsewhere in the same tree).
void ScanTray(wux::FrameworkElement const& frame) {
    auto root = frame.XamlRoot();
    auto content = root ? root.Content() : nullptr;
    if (!content) return;
    auto visit = [](wux::FrameworkElement const& el) {
        auto type = winrt::get_class_name(el);
        if (type == L"Taskbar.TaskbarFrame") return false;  // the dock; scanned elsewhere
        if (type == L"SystemTray.SystemTrayFrame") {
            if (!g_showTray) HideTrayFrame(el);
            auto findRow = [](wux::FrameworkElement const& child) {
                if (child.Name() == L"SystemTrayFrameGrid") FixTrayRow(child);
                return false;
            };
            ForEachDescendant(el, 1, findRow);
            return false;
        }
        return true;
    };
    ForEachDescendant(content, 10, visit);
}

void ScanTaskbars() {
    // Forget whatever is gone.
    g_frames.erase(std::remove_if(g_frames.begin(), g_frames.end(),
                                  [](auto& f) { return !f.get(); }),
                   g_frames.end());
    g_buttons->remove_if([](Button const& b) { return !b.element.get(); });
    g_iconImages->remove_if([](IconImage const& i) { return !i.element.get(); });
    Launchpad::PruneDockIcons();
    g_indicators->remove_if([](Indicator const& i) { return !i.element.get(); });

    auto visit = [](wux::FrameworkElement const& el) {
        auto type = winrt::get_class_name(el);
        if (type == L"Taskbar.TaskListButton" || type == L"Taskbar.ExperienceToggleButton") {
            ProcessButton(el);
            return false;
        }
        if (type == L"Taskbar.TaskbarBackground") {
            HideBackground(el);
            return false;
        }
        return true;
    };
    for (auto& f : g_frames) {
        auto frame = f.get();
        if (!frame) continue;
        ForEachDescendant(frame, 12, visit);
        ScanTray(frame);
    }
}

// ---- Pointer (reported by the TaskbarFrame hooks) ----

// The pointer moved over a taskbar. It counts as over the dock when it's
// within the plate's width, gaps between icons included.
void OnTaskbarPointerMoved(wux::FrameworkElement const& frame,
                           wuxi::PointerRoutedEventArgs const& e) {
    NoteTaskbarFrame(frame);
    Plate* plate = nullptr;
    for (auto& p : *g_plates) {
        if (p.frame.get() == frame) {
            plate = &p;
            break;
        }
    }
    wux::UIElement row{nullptr};
    bool over = false;
    if (plate && plate->width > 0 && plate->root.Visibility() == wux::Visibility::Visible) {
        row = plate->row.get();
        auto panel = plate->panel.get();
        if (row && panel) {
            // Measured against the dock as it's shown, and never less than its
            // unmagnified size: an edge that shrinks back past a still pointer
            // would otherwise grow again under it, making the icons jitter.
            // Above the dock only counts once it's magnifying, where the
            // magnified icons are.
            auto point = e.GetCurrentPoint(panel).Position();
            over = point.X >= std::min(plate->left, plate->baseLeft) &&
                   point.X <= std::max(plate->left + plate->width,
                                       plate->baseLeft + plate->baseWidth) &&
                   (point.Y >= plate->top || (g_pointerOver && g_rowParent.get() == row));
        }
    }
    if (!over) {
        if (g_pointerOver) {
            g_pointerOver = false;
            StartFrames();
        }
        return;
    }
    if (g_rowParent.get() != row) BuildRow(row);
    g_pointerX = e.GetCurrentPoint(row).Position().X;
    g_pointerOver = true;
    // Open the dock's column in the taskbar window's region right away, before
    // the first frame scales any icon above the plate (see OnFrame).
    if (!g_dockExpanded) {
        g_dockExpanded = true;
        try { ClipTaskbars(); } catch (...) {}
    }
    StartFrames();
}

void OnTaskbarPointerExited() {
    g_pointerOver = false;
    StartFrames();
}

void RemoveAppBars();
void ClipTaskbars();

// Moves each taskbar's whole content down by the hide progress, out of the
// bottom of its window.
void ApplyHideOffset() {
    // WACOS dock.rs: hide = (1 - ease_in_out(reveal)) * (tile + pads + margin + 2).
    float ty = HideOffsetY();
    for (auto& f : g_frames) {
        auto frame = f.get();
        auto root = frame ? frame.XamlRoot() : nullptr;
        auto content = root ? root.Content() : nullptr;
        if (!content) continue;
        try {
            auto visual = wuxh::ElementCompositionPreview::GetElementVisual(content);
            wuxh::ElementCompositionPreview::SetIsTranslationEnabled(content, true);
            visual.Properties().InsertVector3(L"Translation", {0, ty, 0});
        } catch (...) {}
    }
    bool barsShown = false, barsHidden = false;
    for (auto& p : *g_plates) {
        try {
            UpdateHideBar(p);
        } catch (...) {}
        if (p.hideBar) {
            bool v = p.hideBar.Visibility() == wux::Visibility::Visible;
            barsShown = barsShown || v;
            barsHidden = barsHidden || !v;
        }
    }
    // The window region has to make room for the bar as soon as it shows (and
    // let it go when it's gone): the region is otherwise the dock's column.
    if (barsShown != barsHidden) ClipTaskbars();
}

void UnhookThumbnails();
void GenieCleanup();  // see "Genie minimize integration"

void ResetAll() {
    if (HWND w = g_modWindow) KillTimer(w, kGlassTimer);
    g_glassRefreshUntil = 0;
    UnhookThumbnails();
    try { ReleaseLaunchpadButtons(); } catch (...) {}
    LaunchpadDestroy();
    g_dockHidden = false;
    g_launchpadOpen = false;
    g_hideProgress = 0;
    g_revealSpring.snap(1.0f);
    g_lpHideAnimationActive = false;
    g_lpHideFrom = g_lpHideTo = g_lpHideElapsed = g_lpHideDuration = 0.0f;
    g_hiddenFull = false;
    try { ApplyHideOffset(); } catch (...) {}
    StopFrames();
    try { RemovePlates(); } catch (...) {}
    try { StopTrash(); } catch (...) {}
    RestoreBackgrounds();
    RestoreHighlights();
    RestoreIconImages();
    for (auto& b : *g_buttons) {
        if (auto el = b.element.get()) {
            try {
                wuxh::ElementCompositionPreview::GetElementVisual(el).IsVisible(true);
                ReleaseButton(b);
                SetScale(el, 1.0f, 0);
                wuxh::ElementCompositionPreview::SetIsTranslationEnabled(el, false);
            } catch (...) {}
        }
    }
    RestoreIndicators();
    RestoreTrayRows();
    RemoveAppBars();
    GenieCleanup();
    ClipTaskbars();  // unclipped, as g_unloading is set
    if (HWND w = g_modWindow.exchange(nullptr)) {
        SharedRaw::Shutdown(w);  // hands the raw mouse input to the other mod, if it needs it
        DestroyWindow(w);
    } else {
        SharedRaw::Shutdown(nullptr);
    }
    g_row.clear();
    g_rowParent = nullptr;
    for (auto& f : g_lpHookedFrames) {
        if (auto fr = f.get()) {
            try {
                fr.RemoveHandler(wux::UIElement::PointerPressedEvent(), winrt::box_value(g_lpFramePressed));
                fr.RemoveHandler(wux::UIElement::PointerReleasedEvent(), winrt::box_value(g_lpFrameReleased));
            } catch (...) {}
        }
    }
    g_lpHookedFrames.clear();
    g_lpFramePressed = g_lpFrameReleased = nullptr;
    g_frames.clear();
    // Last, since everything above still reads them (see the no_destroy note
    // at g_buttons). Nothing touches them after this: the hooks check
    // g_unloading, and every callback and event handler is removed above.
    g_buttons.reset();
    g_iconImages.reset();
    g_plates.reset();
    g_indicators.reset();
    g_trayRows.reset();
}

// ---------------------------------------------------------------------------
// Helpers
// ---------------------------------------------------------------------------

using RunProc_t = void (*)(void*);

bool RunFromWindowThread(HWND hWnd, RunProc_t proc, void* param) {
    static const UINT msg = RegisterWindowMessage(L"Windhawk_RunFromWindowThread_" WH_MOD_ID);
    struct Param { RunProc_t proc; void* param; };

    DWORD tid = GetWindowThreadProcessId(hWnd, nullptr);
    if (!tid) return false;
    if (tid == GetCurrentThreadId()) { proc(param); return true; }

    HHOOK hook = SetWindowsHookEx(WH_CALLWNDPROC, [](int code, WPARAM w, LPARAM l) -> LRESULT {
        if (code == HC_ACTION) {
            auto* cwp = (const CWPSTRUCT*)l;
            if (cwp->message == msg) {
                auto* p = (Param*)cwp->lParam;
                p->proc(p->param);
            }
        }
        return CallNextHookEx(nullptr, code, w, l);
    }, nullptr, tid);
    if (!hook) return false;

    Param p{proc, param};
    SendMessage(hWnd, msg, 0, (LPARAM)&p);
    UnhookWindowsHookEx(hook);
    return true;
}

HWND FindTaskbar() {
    HWND result = nullptr;
    EnumWindows([](HWND hWnd, LPARAM l) -> BOOL {
        DWORD pid; WCHAR cls[32];
        if (GetWindowThreadProcessId(hWnd, &pid) && pid == GetCurrentProcessId() &&
            GetClassName(hWnd, cls, ARRAYSIZE(cls)) && _wcsicmp(cls, L"Shell_TrayWnd") == 0) {
            *(HWND*)l = hWnd;
            return FALSE;
        }
        return TRUE;
    }, (LPARAM)&result);
    return result;
}

// A periodic pass catches thumbnail flyouts whose initial window events arrive
// before Windows has assigned their final size or position.
bool LooksLikeThumbnail(HWND hwnd, HWND tbw, POINT pt, RECT const& taskbarRect, float dpi) {
    if (!IsWindowVisible(hwnd) || hwnd == tbw) return false;

    DWORD pid = 0;
    GetWindowThreadProcessId(hwnd, &pid);
    if (pid != GetCurrentProcessId()) return false;

    WCHAR cls[96] = L"";
    GetClassNameW(hwnd, cls, ARRAYSIZE(cls));
    if (wcsstr(cls, L"_Launchpad")) return false;
    if (wcscmp(cls, L"TaskListThumbnailWnd") == 0) return true;

    if (GetTickCount64() - g_lastOwnPopupTick < 2000) return false;
    if (!PtInRect(&taskbarRect, pt)) return false;
    if ((GetAsyncKeyState(VK_LBUTTON) & 0x8000) ||
        (GetAsyncKeyState(VK_RBUTTON) & 0x8000)) return false;

    RECT r{};
    if (!GetWindowRect(hwnd, &r)) return false;

    const bool above = r.bottom <= taskbarRect.bottom &&
                       r.bottom >= taskbarRect.top - (int)(300 * dpi);
    const bool big = r.right - r.left >= 40 && r.bottom - r.top >= 40;
    const bool overlaps = r.right > taskbarRect.left && r.left < taskbarRect.right;
    if (!above || !big || !overlaps) return false;

    HWND owner = GetWindow(hwnd, GW_OWNER);
    return owner == tbw || GetAncestor(hwnd, GA_ROOTOWNER) == tbw ||
           wcsstr(cls, L"humbnail") != nullptr ||
           wcsstr(cls, L"WindowedPopup") != nullptr;
}

// Diagnostic-only inventory: snapshots visible top-level HWNDs around the taskbar
// while the pointer is over it. This catches an already-existing XAML host window
// even when showing the preview does not create a new top-level HWND.
void ProbeTaskbarWindowSnapshot() {
    static ULONGLONG lastSnapshot = 0;
    const ULONGLONG now = GetTickCount64();
    if (now - lastSnapshot < 1000 || g_unloading) return;

    HWND tbw = FindTaskbar();
    RECT taskbarRect{};
    POINT pt{};
    if (!tbw || !GetWindowRect(tbw, &taskbarRect) || !GetCursorPos(&pt)) return;

    const float dpi = (float)GetDpiForWindow(tbw) / 96.0f;
    const LONG cursorXMargin = (LONG)(100 * dpi);
    const LONG cursorYMargin = (LONG)(200 * dpi);
    const bool cursorNearTaskbar =
        pt.x >= taskbarRect.left - cursorXMargin &&
        pt.x <= taskbarRect.right + cursorXMargin &&
        pt.y >= taskbarRect.top - cursorYMargin &&
        pt.y <= taskbarRect.bottom + cursorYMargin;
    if (!cursorNearTaskbar) return;

    lastSnapshot = now;
    RECT zone{
        taskbarRect.left - (LONG)(100 * dpi),
        taskbarRect.top - (LONG)(800 * dpi),
        taskbarRect.right + (LONG)(100 * dpi),
        taskbarRect.bottom + (LONG)(150 * dpi)
    };

    Wh_Log(L"[probe-snapshot] cursor=%ld,%ld inside=%d taskbar=%p rect=%ld,%ld,%ld,%ld",
           pt.x, pt.y, PtInRect(&taskbarRect, pt) != 0, tbw,
           taskbarRect.left, taskbarRect.top, taskbarRect.right, taskbarRect.bottom);

    EnumWindows([](HWND hwnd, LPARAM lParam) -> BOOL {
        const RECT* area = (const RECT*)lParam;
        if (!IsWindowVisible(hwnd)) return TRUE;

        RECT r{};
        if (!GetWindowRect(hwnd, &r) || r.right <= area->left ||
            r.left >= area->right || r.bottom <= area->top || r.top >= area->bottom)
            return TRUE;
        if (r.right - r.left < 30 || r.bottom - r.top < 30) return TRUE;

        WCHAR cls[96] = L"", title[96] = L"", exe[MAX_PATH] = L"?";
        GetClassNameW(hwnd, cls, ARRAYSIZE(cls));
        GetWindowTextW(hwnd, title, ARRAYSIZE(title));
        DWORD pid = 0;
        DWORD tid = GetWindowThreadProcessId(hwnd, &pid);
        if (HANDLE h = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid)) {
            DWORD n = ARRAYSIZE(exe);
            QueryFullProcessImageNameW(h, 0, exe, &n);
            CloseHandle(h);
        }
        HWND owner = GetWindow(hwnd, GW_OWNER);
        HWND rootOwner = GetAncestor(hwnd, GA_ROOTOWNER);
        Wh_Log(L"[probe-snapshot] hwnd=%p class=\"%s\" title=\"%s\" pid=%lu tid=%lu exe=%s rect=%ld,%ld,%ld,%ld owner=%p rootOwner=%p",
               hwnd, cls, title, pid, tid,
               wcsrchr(exe, L'\\') ? wcsrchr(exe, L'\\') + 1 : exe,
               r.left, r.top, r.right, r.bottom, owner, rootOwner);
        return TRUE;
    }, (LPARAM)&zone);
}

void SweepThumbnails() {
    if (g_unloading) return;
    // ProbeTaskbarWindowSnapshot(); // Disabled: noisy one-second snapshot spam.
    if (!g_hideThumbnails) return;

    HWND tbw = FindTaskbar();
    RECT taskbarRect{};
    POINT pt{};
    if (!tbw || !GetWindowRect(tbw, &taskbarRect) || !GetCursorPos(&pt) ||
        !PtInRect(&taskbarRect, pt)) return;

    const float dpi = (float)GetDpiForWindow(tbw) / 96.0f;
    struct Context {
        HWND taskbar;
        POINT cursor;
        RECT taskbarRect;
        float dpi;
    } context{tbw, pt, taskbarRect, dpi};

    EnumWindows([](HWND hwnd, LPARAM lParam) -> BOOL {
        const auto* c = (const Context*)lParam;
        if (LooksLikeThumbnail(hwnd, c->taskbar, c->cursor, c->taskbarRect, c->dpi)) {
            // Cloaking is persistent across ordinary ShowWindow calls, unlike
            // hiding alone. Keep SWP_HIDEWINDOW as a fallback for the flyout.
            const DWORD cloak = TRUE;
            DwmSetWindowAttribute(hwnd, (DWMWINDOWATTRIBUTE)13, &cloak, sizeof(cloak));
            SetWindowPos(hwnd, nullptr, 0, 0, 0, 0,
                         SWP_HIDEWINDOW | SWP_NOMOVE | SWP_NOSIZE |
                             SWP_NOZORDER | SWP_NOACTIVATE);
        }
        return TRUE;
    }, (LPARAM)&context);
}

// ---------------------------------------------------------------------------
// Reaching the taskbar's elements from its own code
// ---------------------------------------------------------------------------
// The taskbar's button and frame classes are XAML elements. In a hook on one
// of their methods, the element is the interface at pThis + 3 pointers (the
// same as in "Taskbar Labels").

// Set while the mod unloads, so the hooks stop touching the taskbar.
std::atomic<bool> g_unloading = false;

wux::FrameworkElement ElementFromThis(void* pThis) {
    winrt::Windows::Foundation::IUnknown unknown;
    winrt::copy_from_abi(unknown, (void**)pThis + 3);
    return unknown.try_as<wux::FrameworkElement>();
}

// A taskbar app button (TaskListButton) updated itself: apply the dock's
// changes to it right away, before it's drawn, and note its taskbar so the
// rest is found on the next frames.
void OnTaskListButtonUpdated(void* pThis) {
    if (g_unloading) return;
    try {
        if (auto button = ElementFromThis(pThis)) {
            ProcessButton(button);
            NoteTaskbarFrame(FindTaskbarFrame(button));
        }
    } catch (...) {
        Wh_Log(L"Button update failed: 0x%08X", winrt::to_hresult());
    }
}

// ---- The pointer over the taskbar (as in "Taskbar Dock Animation") ----

using TaskbarFrame_OnPointer_t = int(WINAPI*)(void* pThis, void* pArgs);

// The TaskbarFrame these hooks were called for, or null for any other class.
wux::FrameworkElement TaskbarFrameFromThis(void* pThis) {
    wux::FrameworkElement element{nullptr};
    ((::IUnknown*)pThis)->QueryInterface(winrt::guid_of<wux::FrameworkElement>(),
                                         winrt::put_abi(element));
    if (!element || winrt::get_class_name(element) != L"Taskbar.TaskbarFrame") return nullptr;
    return element;
}

TaskbarFrame_OnPointer_t TaskbarFrame_OnPointerMoved_Original;
int WINAPI TaskbarFrame_OnPointerMoved_Hook(void* pThis, void* pArgs) {
    int result = TaskbarFrame_OnPointerMoved_Original(pThis, pArgs);
    if (g_unloading) return result;
    try {
        if (auto frame = TaskbarFrameFromThis(pThis)) {
            wuxi::PointerRoutedEventArgs args{nullptr};
            ((::IUnknown*)pArgs)->QueryInterface(
                winrt::guid_of<wuxi::PointerRoutedEventArgs>(), winrt::put_abi(args));
            if (args) OnTaskbarPointerMoved(frame, args);
        }
    } catch (...) {}
    return result;
}

TaskbarFrame_OnPointer_t TaskbarFrame_OnPointerExited_Original;
int WINAPI TaskbarFrame_OnPointerExited_Hook(void* pThis, void* pArgs) {
    int result = TaskbarFrame_OnPointerExited_Original(pThis, pArgs);
    if (g_unloading) return result;
    try {
        if (TaskbarFrameFromThis(pThis)) OnTaskbarPointerExited();
    } catch (...) {}
    return result;
}

// ---- Where a button's right-click menu opens (as in "Taskbar Multirow") ----
// Windows centers a taskbar button's right-click menu (its jump list) on
// where the taskbar's layout put the button. For File Explorer, moved into its
// spot by its margins (see LayOutButtons), that's somewhere else entirely. So
// while the menu is being placed, it's centered on where the button is.

bool g_placingJumpList = false;   // in CTaskListWnd::_ComputeJumpViewPosition
bool g_hasJumpListButton = false;  // a button's menu is being opened
wf::Rect g_jumpListButton{};       // its bounds, in its taskbar's XAML content

// Notes where the button whose menu is being opened is, and opens it.
template <typename F>
void OpenJumpListFor(wux::UIElement const& sender, F original) {
    g_lastOwnPopupTick = GetTickCount64();
    g_hasJumpListButton = false;
    if (!g_unloading) {
        try {
            auto button = sender.try_as<wux::FrameworkElement>();
            auto root = button ? button.XamlRoot() : nullptr;
            auto content = root ? root.Content() : nullptr;
            if (content && FindButton(button)) {
                g_jumpListButton = button.TransformToVisual(content).TransformBounds(
                    {0, 0, (float)button.ActualWidth(), (float)button.ActualHeight()});
                g_hasJumpListButton = true;
            }
        } catch (...) {}
    }
    original();
    g_hasJumpListButton = false;
}

using TaskbarResources_OnTaskListButtonContextRequested_t =
    void(WINAPI*)(void* pThis, wux::UIElement const& sender, void* args);
TaskbarResources_OnTaskListButtonContextRequested_t
    TaskbarResources_OnTaskListButtonContextRequested_Original;
void WINAPI TaskbarResources_OnTaskListButtonContextRequested_Hook(
    void* pThis, wux::UIElement const& sender, void* args) {
    OpenJumpListFor(sender, [&] {
        TaskbarResources_OnTaskListButtonContextRequested_Original(pThis, sender, args);
    });
}

// The same, on builds that skip the one above.
using TaskListButtonHandlers_HandleContextRequested_t =
    void(WINAPI*)(wux::UIElement const& sender, void* args);
TaskListButtonHandlers_HandleContextRequested_t
    TaskListButtonHandlers_HandleContextRequested_Original;
void WINAPI TaskListButtonHandlers_HandleContextRequested_Hook(wux::UIElement const& sender,
                                                              void* args) {
    OpenJumpListFor(sender, [&] {
        TaskListButtonHandlers_HandleContextRequested_Original(sender, args);
    });
}

using CTaskListWnd_ComputeJumpViewPosition_t =
    HRESULT(WINAPI*)(void* pThis, void* taskBtnGroup, int param2, wf::Point* point,
                     wux::HorizontalAlignment* horizontal, wux::VerticalAlignment* vertical);
CTaskListWnd_ComputeJumpViewPosition_t CTaskListWnd_ComputeJumpViewPosition_Original;
HRESULT WINAPI CTaskListWnd_ComputeJumpViewPosition_Hook(void* pThis, void* taskBtnGroup,
                                                         int param2, wf::Point* point,
                                                         wux::HorizontalAlignment* horizontal,
                                                         wux::VerticalAlignment* vertical) {
    g_placingJumpList = true;
    HRESULT hr = CTaskListWnd_ComputeJumpViewPosition_Original(pThis, taskBtnGroup, param2,
                                                               point, horizontal, vertical);
    g_placingJumpList = false;
    return hr;
}

// Converts the button's bounds to screen pixels for placing the menu.
using ToRawPixelsInDesktopCoordinates_t = RECT(WINAPI*)(wf::Rect const& rect, UINT dpi,
                                                         HWND hWnd);
ToRawPixelsInDesktopCoordinates_t ToRawPixelsInDesktopCoordinates_Original;
RECT WINAPI ToRawPixelsInDesktopCoordinates_Hook(wf::Rect const& rect, UINT dpi, HWND hWnd) {
    if (g_placingJumpList && g_hasJumpListButton && !g_unloading) {
        wf::Rect moved = rect;
        moved.X = g_jumpListButton.X;
        moved.Width = g_jumpListButton.Width;
        return ToRawPixelsInDesktopCoordinates_Original(moved, dpi, hWnd);
    }
    return ToRawPixelsInDesktopCoordinates_Original(rect, dpi, hWnd);
}

// ---- Window thumbnails (the previews above a running app) ----
// Windows opens them just above the taskbar window, which is as tall as the
// highest a magnified icon gets, so over the dock they float too high once the
// icons shrink back. A window event hook moves each thumbnail window down by
// the distance between the top of the taskbar and the top of the dock.

HWINEVENTHOOK g_thumbHook = nullptr;
HWND g_thumbWindow = nullptr;  // the thumbnail window we moved,
int g_thumbMovedTop = 0;       // and the top it was moved to

void CALLBACK ThumbWinEventProc(HWINEVENTHOOK, DWORD event, HWND hwnd, LONG idObject,
                                LONG idChild, DWORD, DWORD) {
    if (g_unloading || !hwnd) return;

#if defined(_DEBUG)
    // Expensive diagnostic probe; keep it available in debug builds only.
    // Production callback remains focused on thumbnail behavior.
    // Broad diagnostic: include WINDOW and CLIENT objects and do not assume
    // that the cursor is within a particular part of the taskbar or that the
    // event HWND is itself a root window. Only log windows near the taskbar.
    if ((event == EVENT_OBJECT_SHOW || event == EVENT_OBJECT_CREATE) &&
        (idObject == OBJID_WINDOW || idObject == OBJID_CLIENT)) {
        HWND tbp = FindTaskbar();
        RECT taskbarRect{}, rr{};
        if (tbp && GetWindowRect(tbp, &taskbarRect) && GetWindowRect(hwnd, &rr)) {
            const float dpi = (float)GetDpiForWindow(tbp) / 96.0f;
            const LONG margin = (LONG)(800 * dpi);
            const bool nearTaskbar = rr.right > taskbarRect.left - (LONG)(100 * dpi) &&
                                     rr.left < taskbarRect.right + (LONG)(100 * dpi) &&
                                     rr.bottom > taskbarRect.top - margin &&
                                     rr.top < taskbarRect.bottom + (LONG)(150 * dpi);
            if (nearTaskbar) {
                WCHAR c[96] = L"", t[96] = L"", exe[MAX_PATH] = L"?";
                GetClassNameW(hwnd, c, ARRAYSIZE(c));
                GetWindowTextW(hwnd, t, ARRAYSIZE(t));
                DWORD pid = 0;
                DWORD tid = GetWindowThreadProcessId(hwnd, &pid);
                if (HANDLE h = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid)) {
                    DWORD n = ARRAYSIZE(exe);
                    QueryFullProcessImageNameW(h, 0, exe, &n);
                    CloseHandle(h);
                }
                Wh_Log(L"[probe-event] event=%lu hwnd=%p object=%ld child=%ld class=\"%s\" title=\"%s\" pid=%lu tid=%lu exe=%s rect=%ld,%ld,%ld,%ld",
                       event, hwnd, idObject, idChild, c, t, pid, tid,
                       wcsrchr(exe, L'\\') ? wcsrchr(exe, L'\\') + 1 : exe,
                       rr.left, rr.top, rr.right, rr.bottom);
            }
        }
    }
#endif

    try {
        // The hook is global because newer taskbar builds can host the preview
        // flyout outside Explorer. Only this mod's hide setting processes
        // windows belonging to other processes.
        DWORD winPid = 0;
        GetWindowThreadProcessId(hwnd, &winPid);
        const bool ownProcess = winPid == GetCurrentProcessId();
        if (!ownProcess && !g_hideThumbnails) return;

        if (event == EVENT_OBJECT_HIDE || event == EVENT_OBJECT_DESTROY) {
            if (g_thumbWindow == hwnd) g_thumbWindow = nullptr;
            return;
        }

        if (g_hideThumbnails && IsWindowVisible(hwnd)) {
            WCHAR cls[96] = L"";
            GetClassNameW(hwnd, cls, ARRAYSIZE(cls));
            if (wcsstr(cls, L"_Launchpad")) return;

            // The legacy taskbar class is an exact match. On newer builds the
            // flyout can use a different class and/or be owned through an
            // intermediate popup, so also inspect its root-owner chain.
            bool hide = wcscmp(cls, L"TaskListThumbnailWnd") == 0;
            if (!hide) {
                HWND tbw = FindTaskbar();
                RECT r{}, t{};
                POINT pt{};
                if (tbw && hwnd != tbw && GetAncestor(hwnd, GA_ROOT) == hwnd &&
                    GetWindowRect(hwnd, &r) && GetWindowRect(tbw, &t) && GetCursorPos(&pt)) {
                    const float dpi = (float)GetDpiForWindow(tbw) / 96.0f;
                    const bool above = r.bottom <= t.bottom &&
                                       r.bottom >= t.top - (int)(300 * dpi);
                    const bool overlaps = r.right > t.left && r.left < t.right;
                    const bool big = r.right - r.left >= 40 && r.bottom - r.top >= 40;
                    const bool pointerOnTaskbar = PtInRect(&t, pt) != 0;
                    const bool noButtonDown = !(GetAsyncKeyState(VK_LBUTTON) & 0x8000) &&
                                              !(GetAsyncKeyState(VK_RBUTTON) & 0x8000);
                    const bool notOurPopup = GetTickCount64() - g_lastOwnPopupTick > 2000;

                    if (above && overlaps && big && pointerOnTaskbar && noButtonDown &&
                        notOurPopup) {
                        HWND owner = GetWindow(hwnd, GW_OWNER);
                        HWND rootOwner = GetAncestor(hwnd, GA_ROOTOWNER);
                        HWND ownerRoot = owner ? GetAncestor(owner, GA_ROOTOWNER) : nullptr;
                        const bool taskbarOwned = owner == tbw || rootOwner == tbw ||
                                                  ownerRoot == tbw;
                        const bool thumbnailClass = wcsstr(cls, L"humbnail") != nullptr;

                        Wh_Log(L"[thumbnails] popup candidate: class \"%s\", pid %lu, "
                               L"taskbarOwned=%d, ownProcess=%d",
                               cls, (unsigned long)winPid, taskbarOwned, ownProcess);

                        // Keep normal Explorer windows (including the Recycle Bin)
                        // visible. The taskbar process also owns ordinary File
                        // Explorer windows, so ownProcess alone is not evidence
                        // that a popup is a thumbnail. Hide only windows that are
                        // actually taskbar-owned or identify themselves as previews.
                        const bool fileExplorerWindow =
                            wcscmp(cls, L"CabinetWClass") == 0 ||
                            wcscmp(cls, L"ExploreWClass") == 0;
                        hide = !fileExplorerWindow && (taskbarOwned || thumbnailClass);
                    }
                }
            }

            if (hide) {
                if (SetWindowPos(hwnd, nullptr, 0, 0, 0, 0,
                                 SWP_HIDEWINDOW | SWP_NOMOVE | SWP_NOSIZE |
                                     SWP_NOZORDER | SWP_NOACTIVATE)) {
                    Wh_Log(L"[thumbnails] hidden preview window class \"%s\"", cls);
                }
                return;
            }
        }

        if (!ownProcess) return;
        if (!g_thumbnailsOnDock || g_hideProgress > 0.5f) return;
        if (!IsWindowVisible(hwnd)) return;

        HWND tb = FindTaskbar();
        if (!tb || hwnd == tb || GetAncestor(hwnd, GA_PARENT) != GetDesktopWindow()) return;

        WCHAR cls[96] = L"";
        if (!GetClassNameW(hwnd, cls, ARRAYSIZE(cls))) return;

        // Only reposition the taskbar's actual thumbnail flyout. Moving other
        // system popups changes their visual position without updating their
        // input hit-test region.
        if (wcscmp(cls, L"TaskListThumbnailWnd") != 0) return;

        RECT r{}, t{};
        if (!GetWindowRect(hwnd, &r) || !GetWindowRect(tb, &t)) return;
        if (g_thumbWindow == hwnd && r.top == g_thumbMovedTop) return;

        const float dpi = (float)GetDpiForWindow(tb) / 96.0f;
        const int w = r.right - r.left;
        const int h = r.bottom - r.top;
        const bool above = r.bottom <= t.top + (int)(10 * dpi) &&
                           r.bottom >= t.top - (int)(150 * dpi);
        const bool overlaps = r.right > t.left && r.left < t.right;
        if (w < 40 || h < 40 || !above || !overlaps) return;
        if (MonitorFromWindow(tb, MONITOR_DEFAULTTONEAREST) !=
            MonitorFromWindow(hwnd, MONITOR_DEFAULTTONEAREST)) {
            return;
        }

        Plate* plate = (g_plates && !g_plates->empty()) ? &g_plates->front() : nullptr;
        if (!plate || plate->top <= 0) return;
        const int delta = (int)std::lround(plate->top * dpi) + g_thumbnailAdjust;
        if (delta == 0) return;
        if (SetWindowPos(hwnd, nullptr, r.left, r.top + delta, 0, 0,
                         SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE)) {
            g_thumbWindow = hwnd;
            g_thumbMovedTop = r.top + delta;
            Wh_Log(L"Moved thumbnail popup \"%s\" down %d px", cls, delta);
        }
    } catch (...) {}
}

// Run on the taskbar's thread, which gets the events.
void InstallThumbnailHook() {
    HWND tb = FindTaskbar();
    if (!tb) return;
    RunFromWindowThread(tb, [](void*) {
        if (g_thumbHook) return;
        SetLastError(ERROR_SUCCESS);
        g_thumbHook = SetWinEventHook(EVENT_OBJECT_CREATE, EVENT_OBJECT_LOCATIONCHANGE, nullptr,
                                      ThumbWinEventProc, 0, 0,
                                      WINEVENT_OUTOFCONTEXT);
        Wh_Log(L"[probe] WinEvent hook install: taskbar=%p hook=%p error=%lu",
               FindTaskbar(), g_thumbHook, g_thumbHook ? 0UL : GetLastError());
    }, nullptr);
}

// Run on the taskbar's thread (from ResetAll).
void UnhookThumbnails() {
    if (g_thumbHook) {
        UnhookWinEvent(g_thumbHook);
        g_thumbHook = nullptr;
    }
    g_thumbWindow = nullptr;
}

// ---- Dragging apps to a new spot (as in "Taskbar Multirow") ----
// File Explorer has its own spot (see LayOutButtons), so dragging it doesn't
// start: the start, every move and the end of that drag are skipped. Any
// other app is dragged as usual, and the dock is laid out again once it's
// dropped.

winrt::weak_ref<wux::FrameworkElement> g_blockedDrag;  // File Explorer, while held

bool IsBlockedDrag(void* pThis) {
    try {
        auto blocked = g_blockedDrag.get();
        return blocked && ElementFromThis(pThis) == blocked;
    } catch (...) {
        return false;
    }
}

using TaskListButton_DragPoint_t = void(WINAPI*)(void* pThis, wf::Point point);
using TaskListButton_OnDragCompletedGesture_t = void(WINAPI*)(void* pThis);
TaskListButton_DragPoint_t TaskListButton_OnDragStartedGesture_Original;
void WINAPI TaskListButton_OnDragStartedGesture_Hook(void* pThis, wf::Point point) {
    if (!g_unloading) {
        try {
            auto button = ElementFromThis(pThis);
            if (button && IsFileExplorer(button)) {
                g_blockedDrag = winrt::make_weak(button);
                return;
            }
        } catch (...) {}
    }
    TaskListButton_OnDragStartedGesture_Original(pThis, point);
}

TaskListButton_DragPoint_t TaskListButton_UpdateDrag_Original;
void WINAPI TaskListButton_UpdateDrag_Hook(void* pThis, wf::Point point) {
    if (IsBlockedDrag(pThis)) return;
    TaskListButton_UpdateDrag_Original(pThis, point);
}

TaskListButton_OnDragCompletedGesture_t TaskListButton_OnDragCompletedGesture_Original;
void WINAPI TaskListButton_OnDragCompletedGesture_Hook(void* pThis) {
    if (IsBlockedDrag(pThis)) {
        g_blockedDrag = nullptr;
        return;
    }
    TaskListButton_OnDragCompletedGesture_Original(pThis);
    if (!g_unloading) MarkPlatesDirty();
}

// ---------------------------------------------------------------------------
// Taskbar height
// ---------------------------------------------------------------------------
// The taskbar window's height is decided by Explorer's own code, not by its
// XAML, so these hook the functions that report and apply it. Same strategy
// as m417z's "Taskbar height and icon size" mod, trimmed to the height only.
// Every hook passes straight through when g_taskbarHeight is 0.

std::atomic<bool> g_applyingHeight = false;

// enumTaskbarSize: 0 = small, 1 = regular, 2 = large.
bool OverrideHeight(int enumTaskbarSize) {
    return g_taskbarHeight > 0 && (enumTaskbarSize == 1 || enumTaskbarSize == 2);
}

using VoidMethod_t = void(WINAPI*)(void* pThis);
using SetDouble_t = void(WINAPI*)(void* pThis, double value);

// ---- Height of the taskbar window ----

using TaskbarConfiguration_GetFrameSize_t = double(WINAPI*)(int enumTaskbarSize);
TaskbarConfiguration_GetFrameSize_t TaskbarConfiguration_GetFrameSize_Original;
double WINAPI TaskbarConfiguration_GetFrameSize_Hook(int enumTaskbarSize) {
    if (OverrideHeight(enumTaskbarSize)) return g_taskbarHeight;
    return TaskbarConfiguration_GetFrameSize_Original(enumTaskbarSize);
}

// ---- Height of the system tray (clock, notification area) ----

using SystemTray_GetFrameSize_t = double(WINAPI*)(void* pThis, int enumTaskbarSize);
SystemTray_GetFrameSize_t SystemTrayController_GetFrameSize_Original;
double WINAPI SystemTrayController_GetFrameSize_Hook(void* pThis, int enumTaskbarSize) {
    if (OverrideHeight(enumTaskbarSize)) return g_taskbarHeight;
    return SystemTrayController_GetFrameSize_Original(pThis, enumTaskbarSize);
}

// Same, for the taskbars on other monitors.
SystemTray_GetFrameSize_t SystemTraySecondaryController_GetFrameSize_Original;
double WINAPI SystemTraySecondaryController_GetFrameSize_Hook(void* pThis, int enumTaskbarSize) {
    if (OverrideHeight(enumTaskbarSize)) return g_taskbarHeight;
    return SystemTraySecondaryController_GetFrameSize_Original(pThis, enumTaskbarSize);
}

// While the tray resizes itself, make its frame exactly the taskbar's height.
thread_local bool g_inTrayUpdateFrameSize = false;

VoidMethod_t SystemTrayController_UpdateFrameSize_Original;
void WINAPI SystemTrayController_UpdateFrameSize_Hook(void* pThis) {
    g_inTrayUpdateFrameSize = true;
    SystemTrayController_UpdateFrameSize_Original(pThis);
    g_inTrayUpdateFrameSize = false;
}

VoidMethod_t SystemTraySecondaryController_UpdateFrameSize_Original;
void WINAPI SystemTraySecondaryController_UpdateFrameSize_Hook(void* pThis) {
    g_inTrayUpdateFrameSize = true;
    SystemTraySecondaryController_UpdateFrameSize_Original(pThis);
    g_inTrayUpdateFrameSize = false;
}

SetDouble_t SystemTrayFrame_Height_Original;
void WINAPI SystemTrayFrame_Height_Hook(void* pThis, double value) {
    if (g_inTrayUpdateFrameSize && g_taskbarHeight > 0) value = g_taskbarHeight;
    SystemTrayFrame_Height_Original(pThis, value);
}

// ---- The XAML frame inside the taskbar window ----

// Without lifting MaxHeight, the frame stays at the stock height.
SetDouble_t TaskbarFrame_MaxHeight_Original;

// Windows 11 22H2/23H2 set the frame's height through this.
SetDouble_t TaskbarFrame_Height_Original;
void WINAPI TaskbarFrame_Height_Hook(void* pThis, double value) {
    if (TaskbarFrame_MaxHeight_Original) {
        TaskbarFrame_MaxHeight_Original(pThis, std::numeric_limits<double>::infinity());
    }
    TaskbarFrame_Height_Original(pThis, value);
}

// Windows 11 24H2 and newer set it in TaskbarController::UpdateFrameHeight.
// The controller keeps its TaskbarFrame at an offset that's read from the
// start of OnGroupingModeChanged:  sub rsp, 28h / mov rax|r8, [rcx+offset]
void* TaskbarController_OnGroupingModeChanged_Address;

LONG GetTaskbarFrameOffset() {
    static LONG offset = []() -> LONG {
        const BYTE* p = (const BYTE*)TaskbarController_OnGroupingModeChanged_Address;
        if (p && p[0] == 0x48 && p[1] == 0x83 && p[2] == 0xEC &&
            (p[4] == 0x48 || p[4] == 0x4C) && p[5] == 0x8B && (p[6] & 0xC0) == 0x80) {
            LONG o = *(LONG*)(p + 7);
            if (o > 0 && o <= 0xFFFF) return o;
        }
        Wh_Log(L"Taskbar frame offset not found");
        return 0;
    }();
    return offset;
}

VoidMethod_t TaskbarController_UpdateFrameHeight_Original;
void WINAPI TaskbarController_UpdateFrameHeight_Hook(void* pThis) {
    wux::FrameworkElement frame{nullptr};
    try {
        LONG offset = GetTaskbarFrameOffset();
        void* taskbarFrame = offset ? *(void**)((BYTE*)pThis + offset) : nullptr;
        if (taskbarFrame) {
            ((::IUnknown**)taskbarFrame)[1]->QueryInterface(
                winrt::guid_of<wux::FrameworkElement>(), winrt::put_abi(frame));
        }
        if (frame) frame.MaxHeight(std::numeric_limits<double>::infinity());
    } catch (...) {}

    TaskbarController_UpdateFrameHeight_Original(pThis);

    if (!frame) return;
    // A taskbar, found as soon as its height is set (at startup too).
    if (!g_unloading) {
        try { NoteTaskbarFrame(frame); } catch (...) {}
    }

    // The grid holding the frame has a height of its own; keep it matching.
    try {
        auto grid = wuxm::VisualTreeHelper::GetParent(frame).try_as<wux::FrameworkElement>();
        if (grid) {
            double height = frame.Height();
            double gridHeight = grid.Height();
            if (gridHeight > 0 && gridHeight != height) grid.Height(height);
        }
    } catch (...) {}
}

// ---------------------------------------------------------------------------
// Icon resolution
// ---------------------------------------------------------------------------
// The taskbar loads each app's icon at the size it thinks icons are shown,
// normally 24px (times the display scaling), and anything bigger is that
// small image stretched. TaskbarConfiguration::GetIconHeightInViewPixels is
// where that size comes from, so it now reports g_iconLoadSize, and the icons
// load at full magnification. The icon images are still sized by
// ApplyIconSize, so they show at the dock's icon size.
//
// The taskbar also uses the icon height to lay out its buttons (padding,
// badges, the multi-window look), and some of that code tells the taskbar
// size settings apart by it, so all of that still gets the stock 24px, the
// same as before. Start, Task View and other system buttons get the dock's
// icon size. Adapted from m417z's "Taskbar height and icon size".

// TaskbarFrame::GetMetrics picks the button width from the icon height.
thread_local bool g_inTaskbarFrameGetMetrics = false;

using GetIconHeightInViewPixels_t = double(WINAPI*)(void* pThis);
GetIconHeightInViewPixels_t TaskbarConfiguration_GetIconHeightInViewPixels_Original;
double WINAPI TaskbarConfiguration_GetIconHeightInViewPixels_Hook(void* pThis) {
    double height = TaskbarConfiguration_GetIconHeightInViewPixels_Original(pThis);
    // 16 = the "small taskbar buttons" setting, which this mod doesn't support.
    if (g_iconLoadSize <= 0 || g_inTaskbarFrameGetMetrics || height <= 16) return height;
    return g_iconLoadSize;
}

using TaskbarFrame_GetMetrics_t = void*(WINAPI*)(void* pThis, void* metrics);
TaskbarFrame_GetMetrics_t TaskbarFrame_GetMetrics_Original;
void* WINAPI TaskbarFrame_GetMetrics_Hook(void* pThis, void* metrics) {
    g_inTaskbarFrameGetMetrics = true;
    void* ret = TaskbarFrame_GetMetrics_Original(pThis, metrics);
    g_inTaskbarFrameGetMetrics = false;
    return ret;
}

// ---- App buttons: layout keeps seeing 24px ----

// Where a TaskListButton keeps its icon height, read from its setter, which
// starts by loading the current value:  movsd xmmN, qword ptr [rcx+offset]
void* TaskListButton_IconHeight_Address;

size_t GetIconHeightOffset() {
    static size_t offset = []() -> size_t {
        BYTE* p = (BYTE*)TaskListButton_IconHeight_Address;
        std::regex regex(R"(movsd xmm\d+, qword ptr \[rcx\+0x([0-9a-f]+)\])",
                         std::regex_constants::icase);
        for (int i = 0; p && i < 30; i++) {
            WH_DISASM_RESULT result;
            if (!Wh_Disasm(p, &result)) break;
            p += result.length;
            std::string_view text = result.text;
            if (text == "ret") break;
            std::match_results<std::string_view::const_iterator> match;
            if (std::regex_match(text.begin(), text.end(), match, regex)) {
                size_t o = 0;
                std::from_chars(&*match[1].first, &*match[1].first + match[1].length(), o, 16);
                Wh_Log(L"Icon height offset: 0x%zX", o);
                return o <= 0xFFFF ? o : 0;
            }
        }
        Wh_Log(L"Icon height offset not found; icon resolution unchanged");
        return 0;
    }();
    return offset;
}

// Runs `original` with the button's icon height set to the stock 24px, then
// puts the real value back.
template <typename F>
void WithStockIconHeight(void* pThis, F original) {
    size_t offset = g_iconLoadSize > 0 ? GetIconHeightOffset() : 0;
    if (!offset) return original();
    double* iconHeight = (double*)((BYTE*)pThis + offset);
    double saved = *iconHeight;
    *iconHeight = kStockIconSize;
    original();
    *iconHeight = saved;
}

#define STOCK_ICON_HEIGHT_HOOK(name)                                              \
    VoidMethod_t TaskListButton_##name##_Original;                                \
    void WINAPI TaskListButton_##name##_Hook(void* pThis) {                       \
        WithStockIconHeight(pThis, [=] { TaskListButton_##name##_Original(pThis); }); \
    }

STOCK_ICON_HEIGHT_HOOK(UpdateMultiWindowClip)
STOCK_ICON_HEIGHT_HOOK(CreateMultiWindowClip)
STOCK_ICON_HEIGHT_HOOK(UpdateBadge)

// These two also run whenever a button is set up or changes state (hover,
// active window, a second window...), which is when the dock applies its
// changes to it (see OnTaskListButtonUpdated).
VoidMethod_t TaskListButton_UpdateButtonPadding_Original;
void WINAPI TaskListButton_UpdateButtonPadding_Hook(void* pThis) {
    WithStockIconHeight(pThis, [=] { TaskListButton_UpdateButtonPadding_Original(pThis); });
    OnTaskListButtonUpdated(pThis);
}

VoidMethod_t TaskListButton_UpdateVisualStates_Original;
void WINAPI TaskListButton_UpdateVisualStates_Hook(void* pThis) {
    WithStockIconHeight(pThis, [=] { TaskListButton_UpdateVisualStates_Original(pThis); });
    OnTaskListButtonUpdated(pThis);
}

// Sets the width of the button's icon column back to the stock one; widen it
// again right after (see ApplyIconColumn).
VoidMethod_t TaskListButton_UpdateIconColumnDefinition_Original;
void WINAPI TaskListButton_UpdateIconColumnDefinition_Hook(void* pThis) {
    TaskListButton_UpdateIconColumnDefinition_Original(pThis);
    OnTaskListButtonUpdated(pThis);
}

using TaskListButton_OverlayIcon_t = void(WINAPI*)(void* pThis, void* stream);
TaskListButton_OverlayIcon_t TaskListButton_OverlayIcon_Original;
void WINAPI TaskListButton_OverlayIcon_Hook(void* pThis, void* stream) {
    WithStockIconHeight(pThis, [=] { TaskListButton_OverlayIcon_Original(pThis, stream); });
}

// ---- Start, Task View and other system buttons ----

// Their icon is shown at the dock's icon size, not the loading size.
SetDouble_t ExperienceToggleButton_IconHeight_Original;
void WINAPI ExperienceToggleButton_IconHeight_Hook(void* pThis, double height) {
    // Windows' own icons (Task View, the Start icon under Launchpad's cover)
    // are drawn at 80% of the tile.
    if (g_iconLoadSize > 0 && height > 16) height = g_windowIconSize;
    ExperienceToggleButton_IconHeight_Original(pThis, height);
}

// Their padding is worked out for the stock 24px, as before. Setting the
// height calls UpdateButtonPadding again, which the flag skips.
using GetDouble_t = double(WINAPI*)(void* pThis);
GetDouble_t ExperienceToggleButton_IconHeight_get;
thread_local bool g_settingToggleIconHeight = false;

void SetToggleIconHeight(void* pThis, double height) {
    g_settingToggleIconHeight = true;
    ExperienceToggleButton_IconHeight_Original(pThis, height);
    g_settingToggleIconHeight = false;
}

VoidMethod_t ExperienceToggleButton_UpdateButtonPadding_Original;
void WINAPI ExperienceToggleButton_UpdateButtonPadding_Hook(void* pThis) {
    if (g_settingToggleIconHeight) return;
    double height = kStockIconSize;
    if (g_iconLoadSize > 0 && ExperienceToggleButton_IconHeight_get &&
        ExperienceToggleButton_IconHeight_Original) {
        height = ExperienceToggleButton_IconHeight_get(pThis);
    }
    bool swap = height > 16 && height != kStockIconSize;
    if (swap) SetToggleIconHeight(pThis, kStockIconSize);
    ExperienceToggleButton_UpdateButtonPadding_Original(pThis);
    if (swap) SetToggleIconHeight(pThis, height);
}

// Taskbar extensions such as widgets: shown at the dock's icon size too.
SetDouble_t TaskbarComponentHost_IconHeight_Original;
void WINAPI TaskbarComponentHost_IconHeight_Hook(void* pThis, double height) {
    if (g_iconLoadSize > 0 && height > 16) height = g_windowIconSize;
    TaskbarComponentHost_IconHeight_Original(pThis, height);
}

// ---- Making Explorer apply a new height ----

// Explorer re-reads the height when it handles a settings change; this makes
// it also resize the taskbar window right away.
VoidMethod_t TrayUI__StuckTrayChange_Original;

using TrayUI__HandleSettingChange_t = void(WINAPI*)(void*, void*, void*, void*, void*);
TrayUI__HandleSettingChange_t TrayUI__HandleSettingChange_Original;
void WINAPI TrayUI__HandleSettingChange_Hook(void* pThis, void* p1, void* p2, void* p3,
                                             void* p4) {
    TrayUI__HandleSettingChange_Original(pThis, p1, p2, p3, p4);
    if (g_applyingHeight) TrayUI__StuckTrayChange_Original(pThis);
}

void ApplyTaskbarHeight() {
    HWND tb = FindTaskbar();
    if (!tb) return;
    g_applyingHeight = true;
    SendMessage(tb, WM_SETTINGCHANGE, SPI_SETLOGICALDPIOVERRIDE, 0);
    g_applyingHeight = false;

    // Make the taskbar reload its icons, at the new resolution.
    if (HWND rebar = FindWindowEx(tb, nullptr, L"ReBarWindow32", nullptr)) {
        if (HWND taskSw = FindWindowEx(rebar, nullptr, L"MSTaskSwWClass", nullptr)) {
            SendMessage(taskSw, 0x452, 3, 0);
        }
    }
}

// ---- Magnify over windows ----
// Maximized windows reach down to the top of the dock, and magnified icons
// rise over them, as on a Mac. Things Windows already does make that happen,
// managed by Explorer itself:
// - "Automatically hide the taskbar" stops Windows from keeping any space
//   free for the taskbar. It's turned on (and back off afterwards, if it was
//   off), and the taskbar is kept from actually hiding (as in "Taskbar
//   auto-hide when maximized").
// - An app bar, the way docked toolbars keep a strip of the screen free,
//   with just the dock's height, on each screen with a taskbar.
// - A window region: the taskbar window, which is taller than the dock to
//   leave room for magnified icons, is clipped to that strip while no icon is
//   magnified, so it doesn't cover the bottom of maximized windows.

// TrayUI::_HandleTrayPrivateSettingMessage: gets or sets auto-hide.
constexpr UINT kTraySettingMessage = WM_USER + 0x1CA;
constexpr WPARAM kTraySettingAutoHideGet = 3;
constexpr WPARAM kTraySettingAutoHideSet = 4;
constexpr UINT_PTR kTrayHideTimer = 2;

// Whether the mod has turned auto-hide on, and whether it was on before,
// to put it back as it was. Saved, so that's still done after Explorer
// restarts unexpectedly.
bool g_managingAutoHide = false;
bool g_autoHideBefore = false;

// Auto-hide is a per-user setting, and the mod's storage may be shared by
// every user of the PC, so what's saved is per user.
std::wstring UserValueName(PCWSTR name) {
    static std::wstring sid = [] {
        std::wstring result;
        HANDLE token;
        if (!OpenProcessToken(GetCurrentProcess(), TOKEN_QUERY, &token)) return result;
        alignas(TOKEN_USER) BYTE buffer[sizeof(TOKEN_USER) + SECURITY_MAX_SID_SIZE];
        DWORD size;
        PWSTR text;
        if (GetTokenInformation(token, TokenUser, buffer, sizeof(buffer), &size) &&
            ConvertSidToStringSidW(((TOKEN_USER*)buffer)->User.Sid, &text)) {
            result = text;
            LocalFree(text);
        }
        CloseHandle(token);
        return result;
    }();
    return std::wstring(name) + L"_" + sid;
}

// Windows' auto-hide is on, so it keeps no space free for the taskbar, but
// the taskbar is kept from hiding itself: the mod hides the dock on its own
// with "Auto-hide", and "Magnify over windows" keeps the strip free.
bool KeepTaskbarShown() { return (g_magnifyOverWindows || g_autoHide) && !g_unloading; }
bool ManageAutoHide() { return KeepTaskbarShown(); }
// Whether a strip with the dock's height is kept free at the bottom.
bool ReserveStrip() { return g_magnifyOverWindows && !g_autoHide && !g_unloading; }

void ApplyAutoHide() {
    HWND tb = FindTaskbar();
    if (!tb) return;
    if (ManageAutoHide()) {
        if (!g_managingAutoHide) {
            g_autoHideBefore = SendMessage(tb, kTraySettingMessage, kTraySettingAutoHideGet, 0);
            g_managingAutoHide = true;
        }
        SendMessage(tb, kTraySettingMessage, kTraySettingAutoHideSet, TRUE);
    } else if (g_managingAutoHide) {
        SendMessage(tb, kTraySettingMessage, kTraySettingAutoHideSet, g_autoHideBefore);
        g_managingAutoHide = false;
    }
    Wh_Log(L"[auto-hide] windows auto-hide %s, taskbar %s", ManageAutoHide() ? L"on" : L"off",
           KeepTaskbarShown() ? L"kept shown" : L"may hide");
    Wh_SetIntValue(UserValueName(L"managingAutoHide").c_str(), g_managingAutoHide);
    Wh_SetIntValue(UserValueName(L"autoHideBefore").c_str(), g_autoHideBefore);
}

using TrayUI__Hide_t = void(WINAPI*)(void* pThis);
TrayUI__Hide_t TrayUI__Hide_Original;
void WINAPI TrayUI__Hide_Hook(void* pThis) {
    if (KeepTaskbarShown()) {
        if (HWND tb = FindTaskbar()) KillTimer(tb, kTrayHideTimer);
        return;
    }
    TrayUI__Hide_Original(pThis);
}

// The same, for the taskbars on other screens.
using CSecondaryTray__AutoHide_t = void(WINAPI*)(void* pThis, bool param1);
CSecondaryTray__AutoHide_t CSecondaryTray__AutoHide_Original;
void WINAPI CSecondaryTray__AutoHide_Hook(void* pThis, bool param1) {
    if (KeepTaskbarShown()) return;
    CSecondaryTray__AutoHide_Original(pThis, param1);
}

// Calls `f` with each taskbar window (one per screen).
template <typename F>
void ForEachTaskbarWindow(F f) {
    EnumWindows(
        [](HWND w, LPARAM l) -> BOOL {
            DWORD pid;
            WCHAR cls[32];
            if (GetWindowThreadProcessId(w, &pid) && pid == GetCurrentProcessId() &&
                GetClassName(w, cls, ARRAYSIZE(cls)) &&
                (!_wcsicmp(cls, L"Shell_TrayWnd") || !_wcsicmp(cls, L"Shell_SecondaryTrayWnd"))) {
                (*(F*)l)(w);
            }
            return TRUE;
        },
        (LPARAM)&f);
}

// Whether the pointer is really over one of the taskbars, by the cursor's
// position: PointerExited can be missed (a window opening under the pointer,
// the taskbar being rebuilt), and then the hover state would stay set for
// good. Uses the windows' full rects, which stay put even while the dock is
// auto-hidden inside them.
bool PointerOverAnyTaskbar() {
    POINT pt;
    if (!GetCursorPos(&pt)) return true;  // unknown: don't second-guess the events
    bool over = false;
    ForEachTaskbarWindow([&](HWND tb) {
        RECT r;
        if (over || !GetWindowRect(tb, &r)) return;
        over = pt.x >= r.left && pt.x < r.right && pt.y >= r.top && pt.y < r.bottom;
    });
    return over;
}

// The strip kept free at the bottom of the screen, in pixels: the dock and
// the gap under it, or the system tray if that's taller.
int StripHeight(UINT dpi) {
    float height = g_dockBottomGap + g_dockHeight;
    if (g_showTray) height = std::max(height, (float)kStockTaskbarHeight);
    return MulDiv((int)std::ceil(height), dpi, 96);
}

// What each taskbar window was last cut down to (see ClipTaskbars).
struct ClipState {
    std::vector<RECT> rects;
};
std::vector<std::pair<HWND, ClipState>> g_clipped;

// Where the dock is in each taskbar window, left to right in its pixels.
std::vector<std::pair<HWND, std::pair<int, int>>> g_dockColumns;

// The taskbar window is taller than the dock, to leave room for magnified
// icons, so most of it is empty: the part above the system tray and beside
// the dock. It's cut down to just what's used, so the rest doesn't cover
// the windows beneath it:
// - the strip at the bottom, with the dock and the system tray, always;
// - the dock's own column, over the full height, while icons are magnified
//   (or about to be), so they can rise out of the strip;
// - with auto-hide, a thin line along the top, which is what's left showing
//   when Windows has hidden the taskbar.
void ClipTaskbars() {
    ForEachTaskbarWindow([](HWND tb) {
        RECT window, have;
        if (!GetWindowRect(tb, &window)) return;
        int type = GetWindowRgnBox(tb, &have);
        auto forget = [&] {
            g_clipped.erase(std::remove_if(g_clipped.begin(), g_clipped.end(),
                                           [&](auto& c) { return c.first == tb; }),
                            g_clipped.end());
        };
        if (g_unloading || !g_plates) {
            if (type != ERROR) SetWindowRgn(tb, nullptr, TRUE);
            forget();
            return;
        }

        int w = window.right - window.left, h = window.bottom - window.top;
        UINT dpi = GetDpiForWindow(tb);
        double scale = dpi / 96.0;
        int strip = std::min(h, StripHeight(dpi));

        // The dock's plates in this window (found by width, since it spans
        // its screen; if several match, all of them are kept).
        constexpr float kPad = 24;  // the plate may be a frame behind
        bool found = false;
        float left = 0, right = 0;
        std::vector<RECT> bars;  // the hidden dock's edge bar, in window pixels
        for (auto& p : *g_plates) {
            auto panel = p.panel.get();
            if (!panel || !p.root || p.root.Visibility() != wux::Visibility::Visible) continue;
            if (std::fabs(panel.ActualWidth() * scale - w) > 2) continue;
            if (p.hideBar && p.hideBar.Visibility() == wux::Visibility::Visible &&
                p.hideBarWidth > 0) {
                try {
                    auto xroot = panel.XamlRoot();
                    auto content = xroot ? xroot.Content() : nullptr;
                    if (content) {
                        // The bar's layout spot: its margin in the panel plus
                        // the panel's place in the content. ApplyHideOffset
                        // slides the content down and the bar back up by the
                        // same amount, so this is where it's really drawn.
                        auto ppos = panel.TransformToVisual(content).TransformPoint({0, 0});
                        float bx = (float)ppos.X + p.hideBarLeft;
                        float by = (float)ppos.Y + p.hideBarTop;
                        float bw = p.hideBarWidth;
                        RECT r{(LONG)std::floor(bx * scale), (LONG)std::floor(by * scale),
                               (LONG)std::ceil((bx + bw) * scale),
                               (LONG)std::ceil((by + 5.0f) * scale)};
                        InflateRect(&r, 2, 2);
                        bars.push_back(r);
                    }
                } catch (...) {}
            }
            float l = p.baseLeft, r = p.baseLeft + p.baseWidth;
            if (p.width > 0) {
                l = std::min(l, p.left);
                r = std::max(r, p.left + p.width);
            }
            left = found ? std::min(left, l) : l;
            right = found ? std::max(right, r) : r;
            found = true;
        }
        int x0 = 0, x1 = w;
        if (found) {
            x0 = std::clamp((int)std::floor((left - kPad) * scale), 0, w);
            x1 = std::clamp((int)std::ceil((right + kPad) * scale), 0, w);
        }

        bool known = false;
        for (auto& c : g_dockColumns) {
            if (c.first == tb) {
                c.second = {x0, x1};
                known = true;
            }
        }
        if (!known && found) g_dockColumns.push_back({tb, {x0, x1}});

        std::vector<RECT> rects;
        if (g_showTray) {
            rects.push_back({0, h - strip, w, h});  // dock and tray
            if (g_dockExpanded) rects.push_back(found ? RECT{x0, 0, x1, h} : RECT{0, 0, w, h});
        } else {
            // No tray: only the dock itself is left.
            rects.push_back({x0, g_dockExpanded ? 0 : h - strip, x1, h});
        }
        if (g_autoHide && g_hiddenFull) rects.clear();  // hidden: only the edge bar
        for (auto& r : bars) rects.push_back(r);

        ClipState state;
        state.rects = std::move(rects);

        // Skip when it's what's already set (and Windows hasn't reset it).
        auto same = [&](ClipState const& a) {
            if (a.rects.size() != state.rects.size()) return false;
            for (size_t i = 0; i < state.rects.size(); i++) {
                if (!EqualRect(&a.rects[i], &state.rects[i])) return false;
            }
            return true;
        };
        for (auto& c : g_clipped) {
            if (c.first == tb && type != ERROR && same(c.second)) return;
        }

        HRGN region = CreateRectRgn(0, 0, 0, 0);
        for (auto& r : state.rects) {
            HRGN part = CreateRectRgnIndirect(&r);
            if (part) {
                CombineRgn(region, region, part, RGN_OR);
                DeleteObject(part);
            }
        }
        SetWindowRgn(tb, region, TRUE);  // the window owns the region now
        forget();
        g_clipped.push_back({tb, std::move(state)});
    });
}

// The Composition backdrop behind the plate goes blank while a virtual
// desktop slides in or out, and stays blank for a moment after the new
// desktop lands. The current desktop id is watched here, and for a short
// while after every change the plates' blur visuals are re-created so the
// frost comes back as soon as the backdrop does.
bool ReadCurrentDesktopId(BYTE out[16]) {
    DWORD size = 16;
    return RegGetValueW(HKEY_CURRENT_USER,
                        L"Software\\Microsoft\\Windows\\CurrentVersion\\Explorer\\"
                        L"VirtualDesktops",
                        L"CurrentVirtualDesktop", RRF_RT_REG_BINARY, nullptr, out,
                        &size) == ERROR_SUCCESS &&
           size == 16;
}

void GlassTick() {
    if (g_unloading) return;
    ULONGLONG now = GetTickCount64();
    BYTE id[16];
    if (ReadCurrentDesktopId(id) &&
        (!g_haveDesktopId || memcmp(id, g_lastDesktopId, sizeof(id)) != 0)) {
        memcpy(g_lastDesktopId, id, sizeof(id));
        g_haveDesktopId = true;
        g_glassRefreshUntil = now + kGlassRefreshMs;
    }
    static ULONGLONG nextRefresh = 0;
    if (now < g_glassRefreshUntil && g_plates && now >= nextRefresh) {
        nextRefresh = now + 250;
        for (auto& p : *g_plates) {
            try {
                p.appliedBlur = -1;
                RefreshPlateBlur(p);
            } catch (...) {}
        }
    }
}

// ---- Auto-hide: watching the pointer ----
// The engine is WACOS's (dock.rs want_hidden / window_over_dock): the dock
// stays out while the pointer is at the bottom edge of the dock's monitor
// (within 1 px of it, or, once the dock is more than half out, within the
// dock's height + 30 of it) and hides as soon as the pointer leaves that
// zone; in smart mode it does that only while the front window covers the
// dock's area. Touching the bottom edge brings it back. The slide itself is
// the critically damped spring above (see OnFrame).
// Polled by a timer on the taskbar's thread, rather than from pointer events:
// while the dock is hidden its window catches none.

constexpr UINT_PTR kAutoHideTimer = 1;
constexpr UINT_PTR kThumbTimer = 3;
constexpr UINT_PTR kHealTimer = 4;
// Set by the MacOS Minimize Animation mod (WinMac.Dock.GenieReveal.v1): keep
// the dock shown until the genie animation has finished.
ULONGLONG g_genieRevealUntil = 0;

// True when the Start menu (or Start's search) is the foreground window.
bool IsStartMenuWindow(HWND w) {
    static HWND lastWnd = nullptr;
    static bool lastResult = false;
    if (!w) return false;
    if (w == lastWnd) return lastResult;  // cached: this runs every 30 ms
    bool result = false;
    DWORD pid = 0;
    GetWindowThreadProcessId(w, &pid);
    if (pid) {
        if (HANDLE p = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid)) {
            WCHAR path[MAX_PATH];
            DWORD n = ARRAYSIZE(path);
            if (QueryFullProcessImageNameW(p, 0, path, &n)) {
                PCWSTR name = wcsrchr(path, L'\\');
                name = name ? name + 1 : path;
                result = !_wcsicmp(name, L"StartMenuExperienceHost.exe") ||
                         !_wcsicmp(name, L"SearchHost.exe");
            }
            CloseHandle(p);
        }
    }
    lastWnd = w;
    lastResult = result;
    return result;
}

// ---- "Is a window over the dock?" (WACOS dock.rs window_over_dock) ----
// Shell surfaces that are the desktop, not apps: WACOS mesa::is_desk_class
// (the desk) and the taskbar's own windows, plus the XAML islands and helper
// windows Explorer keeps around.
bool IsDeskClass(PCWSTR cls) {
    return !_wcsicmp(cls, L"Progman") || !_wcsicmp(cls, L"WorkerW");
}

bool IsShellCoverClass(PCWSTR cls) {
    static const PCWSTR kSkip[] = {
        L"Progman", L"WorkerW", L"Shell_TrayWnd", L"Shell_SecondaryTrayWnd",
        L"MultitaskingViewFrame", L"XamlExplorerHostIslandWindow",
        L"XamlExplorerHostIslandWindow_WASDK", L"Windows.UI.Core.CoreWindow",
        L"Shell_InputSwitchTopLevelWindow", L"ForegroundStaging", L"WhTopMenuBar",
        L"Shell_LightDismissOverlay", L"ThumbnailDeviceHelperWnd",
        L"EdgeUiInputTopWndClass", L"DummyDWMListenerWindow",
    };
    for (auto skip : kSkip) {
        if (!_wcsicmp(cls, skip)) return true;
    }
    return !_wcsnicmp(cls, L"Windhawk", 8);  // the mods' own windows
}

// WACOS apps.rs lone_owned: a window with an owner that stands alone (its
// owner is hidden, or not an app of its own) still counts as the app's window.
bool IsLoneOwned(HWND w) {
    HWND owner = GetWindow(w, GW_OWNER);
    if (!owner || !IsWindowVisible(w)) return false;
    LONG_PTR ex = GetWindowLongPtrW(w, GWL_EXSTYLE);
    LONG_PTR st = GetWindowLongPtrW(w, GWL_STYLE);
    if (ex & (WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE)) return false;
    if ((st & WS_CAPTION) != WS_CAPTION && !GetPropW(w, L"MacJanela")) return false;
    HWND root = GetAncestor(w, GA_ROOTOWNER);
    if (!root || root == w) return false;
    for (HWND o = owner; o; o = GetWindow(o, GW_OWNER)) {
        if (!IsWindowVisible(o)) continue;
        DWORD cl = 0;
        if (SUCCEEDED(DwmGetWindowAttribute(o, DWMWA_CLOAKED, &cl, sizeof(cl))) && cl) {
            continue;
        }
        LONG_PTR oex = GetWindowLongPtrW(o, GWL_EXSTYLE);
        if ((oex & WS_EX_APPWINDOW) ||
            (!(oex & (WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE)) && !GetWindow(o, GW_OWNER) &&
             GetWindowTextLengthW(o) > 0)) {
            return false;  // the owner already shows as an app of its own
        }
    }
    return true;
}

// WACOS apps.rs is_taskbar_window: a window Windows would put on the taskbar
// (the Alt+Tab rules). `shellPid` is the taskbar's process: all of Explorer's
// windows are the shell, not an app (WACOS is_shell_window / nossa).
bool IsTaskbarWindow(HWND h, DWORD shellPid) {
    if (!IsWindowVisible(h)) return false;
    DWORD pid = 0;
    if (shellPid) {
        GetWindowThreadProcessId(h, &pid);
        if (pid == shellPid) return false;
    }
    LONG_PTR ex = GetWindowLongPtrW(h, GWL_EXSTYLE);
    HWND owner = GetWindow(h, GW_OWNER);
    bool lone = false;
    if (ex & WS_EX_APPWINDOW) {
        // app-styled: counts whatever owns it
    } else if (owner && IsLoneOwned(h)) {
        lone = true;
    } else if (owner || (ex & (WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE))) {
        return false;
    }
    DWORD cloaked = 0;
    if (SUCCEEDED(DwmGetWindowAttribute(h, DWMWA_CLOAKED, &cloaked, sizeof(cloaked))) && cloaked) {
        return false;
    }
    WCHAR cls[64];
    if (GetClassNameW(h, cls, ARRAYSIZE(cls)) && IsShellCoverClass(cls)) return false;
    return GetWindowTextLengthW(h) > 0 || lone;
}

// WACOS dock.rs window_over_dock: does the topmost app window on the dock's
// monitor (or a dialog of that app: any window of the same root owner) reach
// into the dock's footprint? Checked at most every 100 ms, like WACOS's
// cover_at. Deliberate simplifications: WACOS also lets a just-opened app
// (within 15 s) count while the desktop is in front, and falls back to the
// foreground window's root when there is no app window at all; neither is
// ported (no per-app "opened at" list here).
bool CoveredOn(HWND tb, HMONITOR monitor, RECT const& dock) {
    static HMONITOR cMon = nullptr;
    static RECT cDock{};
    static ULONGLONG cWhen = 0;
    static bool cResult = false;
    ULONGLONG now = GetTickCount64();
    if (cWhen && cMon == monitor && EqualRect(&cDock, &dock) && now - cWhen < 100) {
        return cResult;
    }
    DWORD shellPid = 0;
    GetWindowThreadProcessId(tb, &shellPid);

    // The frontmost app window on the dock's monitor (z-order, top to bottom).
    struct Top {
        HMONITOR monitor;
        DWORD shellPid;
        HWND hwnd;
    } top{monitor, shellPid, nullptr};
    EnumWindows(
        [](HWND w, LPARAM l) -> BOOL {
            auto* t = (Top*)l;
            if (!IsTaskbarWindow(w, t->shellPid)) return TRUE;
            if (MonitorFromWindow(w, MONITOR_DEFAULTTONEAREST) != t->monitor) return TRUE;
            if (GetWindowLongPtrW(w, GWL_EXSTYLE) & WS_EX_TOPMOST) return TRUE;
            t->hwnd = w;
            return FALSE;
        },
        (LPARAM)&top);

    // mesa_na_frente: the desktop has focus on the dock's monitor -> the dock
    // stays out (nothing counts as covering it).
    bool deskInFront = false;
    if (HWND fg = GetForegroundWindow()) {
        HWND fgRoot = GetAncestor(fg, GA_ROOTOWNER);
        WCHAR cls[64];
        deskInFront = fgRoot && GetClassNameW(fgRoot, cls, ARRAYSIZE(cls)) &&
                      IsDeskClass(cls) &&
                      MonitorFromWindow(fgRoot, MONITOR_DEFAULTTONEAREST) == monitor;
    }

    bool covered = false;
    if (top.hwnd && !deskInFront) {
        HWND root = GetAncestor(top.hwnd, GA_ROOTOWNER);
        if (!root) root = top.hwnd;
        struct Hit {
            HWND root;
            RECT dock;
            DWORD shellPid;
            bool hit;
        } hit{root, dock, shellPid, false};
        EnumWindows(
            [](HWND w, LPARAM l) -> BOOL {
                auto* h = (Hit*)l;
                if (!IsWindowVisible(w) || IsIconic(w)) return TRUE;
                if (GetAncestor(w, GA_ROOTOWNER) != h->root) return TRUE;
                LONG_PTR ex = GetWindowLongPtrW(w, GWL_EXSTYLE);
                if (!IsTaskbarWindow(w, h->shellPid)) {
                    // Not an app window: only an owned dialog counts, and
                    // only if it isn't a tool/no-activate/transparent or
                    // cloaked helper.
                    if (!GetWindow(w, GW_OWNER) ||
                        (ex & (WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE | WS_EX_TRANSPARENT))) {
                        return TRUE;
                    }
                    DWORD cl = 0;
                    if (SUCCEEDED(DwmGetWindowAttribute(w, DWMWA_CLOAKED, &cl, sizeof(cl))) && cl) {
                        return TRUE;
                    }
                }
                RECT r{};
                if (FAILED(DwmGetWindowAttribute(w, DWMWA_EXTENDED_FRAME_BOUNDS, &r, sizeof(r))) &&
                    !GetWindowRect(w, &r)) {
                    return TRUE;
                }
                RECT x;
                if (IntersectRect(&x, &r, &h->dock)) {
                    h->hit = true;
                    return FALSE;
                }
                return TRUE;
            },
            (LPARAM)&hit);
        covered = hit.hit;
    }
    cMon = monitor;
    cDock = dock;
    cWhen = now;
    cResult = covered;
    return covered;
}

// The dock's footprint on its monitor, in screen pixels: the plate (WACOS
// dock.rs: bg.left..right) and the strip up from the bottom edge
// (win_h - (tile + pads + margin)..win_h). Falls back to the whole window
// when the plate hasn't been measured yet.
RECT DockFootprint(RECT const& win, MONITORINFO const& mi, UINT dpi) {
    double scale = dpi / 96.0;
    float left = -1, right = -1;
    for (auto& p : *g_plates) {
        auto panel = p.panel.get();
        if (!panel || !p.root || p.root.Visibility() != wux::Visibility::Visible) continue;
        if (std::fabs(panel.ActualWidth() * scale - (win.right - win.left)) > 2) continue;
        if (p.baseWidth <= 0) continue;
        left = left < 0 ? p.baseLeft : std::min(left, p.baseLeft);
        right = right < 0 ? p.baseLeft + p.baseWidth
                          : std::max(right, p.baseLeft + p.baseWidth);
    }
    int strip = std::min((int)(win.bottom - win.top), StripHeight(dpi));
    int top = std::max((int)(mi.rcMonitor.bottom - strip), (int)win.top);
    if (left < 0) return RECT{win.left, top, win.right, mi.rcMonitor.bottom};
    return RECT{win.left + (LONG)std::floor(left * scale), top,
                win.left + (LONG)std::ceil(right * scale), mi.rcMonitor.bottom};
}

// True when Task View (Win+Tab) is the foreground window. It's a XAML island
// window in Explorer titled "Task View" (class MultitaskingViewFrame on older
// builds). Not cached: the class name is shared by other Explorer windows, and
// two short string reads every 30 ms cost nothing.
bool IsTaskViewWindow(HWND w) {
    if (!w) return false;
    WCHAR cls[64];
    if (!GetClassName(w, cls, ARRAYSIZE(cls))) return false;
    if (!_wcsicmp(cls, L"MultitaskingViewFrame")) return true;
    if (_wcsicmp(cls, L"XamlExplorerHostIslandWindow")) return false;
    WCHAR title[32];
    return GetWindowText(w, title, ARRAYSIZE(title)) > 0 && !_wcsicmp(title, L"Task View");
}

void SetDockHidden(bool hidden, bool snap = false) {
    if (g_dockHidden == hidden) return;
    g_dockHidden = hidden;
    if (!hidden && snap && g_hideProgress > 0.5f) {
        // A minimize/restore genie is heading for the dock: put it straight
        // on screen instead of sliding it up. A click right as it appears
        // (restoring a minimized window from a hidden dock) then lands on its
        // icon instead of on the still-moving content, which ate the click.
        // Plain edge hover slides up on the spring, as WACOS does.
        g_hideProgress = 0;
        g_revealSpring.snap(1.0f);
        ApplyHideOffset();
        if (g_hiddenFull) {
            g_hiddenFull = false;
            ScheduleOverWindows(false);
        }
    }
    StartFrames();
}

// Launchpad hides the dock independently of the user's auto-hide setting.
// Its transition uses the same duration as Launchpad itself (closing takes
// 80% of that duration), with a smoothstep curve and no trailing interpolation.
void SetLaunchpadOpen(bool open, float durationFraction = 1.0f) {
    if (g_launchpadOpen == open) return;
    g_launchpadOpen = open;
    if (open) g_pointerOver = false;  // don't restore a magnified dock afterwards

    g_lpHideFrom = g_hideProgress;
    g_lpHideTo = ((g_autoHide && g_dockHidden) || open) ? 1.0f : 0.0f;
    g_lpHideElapsed = 0.0f;
    g_lpHideDuration = (float)g_lpAnimMs / 1000.0f * std::clamp(durationFraction, 0.0f, 1.0f);
    g_lpHideAnimationActive = g_lpHideDuration > 0.001f &&
                              std::fabs(g_lpHideTo - g_lpHideFrom) > 0.0001f;

    // With Launchpad animations disabled, don't leave the dock animating on
    // its own after the Launchpad has already appeared/disappeared.
    if (!g_lpHideAnimationActive) {
        g_hideProgress = g_lpHideTo;
        ApplyHideOffset();
    }
    StartFrames();
}

// WM_INPUT, received because this mod holds the raw mouse registration.
void OnRawMouse(HWND self, LPARAM lParam) {
    RAWMOUSE m;
    if (!SharedRaw::ReadMouse(lParam, m)) return;
    SharedRaw::Forward(m);  // the other mod may need it too
    SharedRaw::IdleCheck(self);  // nobody needs it any more: let go
}

void AutoHideTick() {
    if (!g_autoHide || g_unloading) return;
    POINT pt;
    if (!GetCursorPos(&pt)) return;

    // WACOS dock.rs want_hidden: the pointer is "near the edge" while it is
    // on the dock's monitor within 1 px of the bottom edge (touching the edge
    // is what brings the dock back), or, with the dock more than half out,
    // within the dock's height + 30 of it (or the whole window while icons
    // are magnified, since they rise out of it). In smart mode the dock only
    // hides while a window covers its footprint.
    bool revealOverHalf = g_hideProgress < 0.5f;
    bool nearDock = false, covered = !g_hideOnlyMaximized;
    ForEachTaskbarWindow([&](HWND tb) {
        RECT win;
        MONITORINFO mi{sizeof(mi)};
        HMONITOR mon = MonitorFromWindow(tb, MONITOR_DEFAULTTONEAREST);
        if (!GetWindowRect(tb, &win) || !GetMonitorInfo(mon, &mi)) return;
        UINT dpi = GetDpiForWindow(tb);
        double k = dpi / 96.0;
        double zone = (g_dockHeight + 30.0) * k;
        if (g_dockExpanded) zone = std::max(zone, (double)(win.bottom - win.top));
        bool along = pt.x >= mi.rcMonitor.left && pt.x < mi.rcMonitor.right;
        int dist = mi.rcMonitor.bottom - 1 - pt.y;
        if (along && dist >= 0 && (dist <= 1 || (revealOverHalf && dist < zone))) nearDock = true;
        if (g_hideOnlyMaximized && CoveredOn(tb, mon, DockFootprint(win, mi, dpi))) {
            covered = true;
        }
    });

    ULONGLONG now = GetTickCount64();
    HWND foreground = GetForegroundWindow();
    bool revealing = g_genieRevealUntil && now < g_genieRevealUntil;
    if (g_genieRevealUntil && !revealing) g_genieRevealUntil = 0;
    if (revealing || IsStartMenuWindow(foreground) || IsTaskViewWindow(foreground) || !covered) {
        // A minimize/restore/launch genie is heading for the dock, Start or
        // Task View is open, or no window covers the dock (smart mode): keep
        // the dock out.
        SetDockHidden(false);
    } else {
        SetDockHidden(!nearDock);
    }
}

struct AppBar {
    HWND hwnd;
    RECT rect;  // the strip it keeps free
};
std::vector<AppBar> g_appBars;  // one per screen with a taskbar

void RemoveAppBars() {
    for (auto& bar : g_appBars) {
        APPBARDATA abd{sizeof(abd)};
        abd.hWnd = bar.hwnd;
        SHAppBarMessage(ABM_REMOVE, &abd);
        DestroyWindow(bar.hwnd);
    }
    g_appBars.clear();
}

// Keeps `rect` free, at the bottom of a screen.
void AddAppBar(RECT const& rect) {
    HWND w = CreateWindowEx(WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE, kWindowClass, L"", WS_POPUP, 0, 0,
                            0, 0, nullptr, nullptr, ModuleInstance(), nullptr);
    if (!w) return;
    g_appBars.push_back({w, rect});

    APPBARDATA abd{sizeof(abd)};
    abd.hWnd = w;
    abd.uCallbackMessage = kAppBarMessage;
    SHAppBarMessage(ABM_NEW, &abd);
    abd.uEdge = ABE_BOTTOM;
    abd.rc = rect;
    SHAppBarMessage(ABM_QUERYPOS, &abd);
    abd.rc.top = abd.rc.bottom - (rect.bottom - rect.top);
    SHAppBarMessage(ABM_SETPOS, &abd);
    Wh_Log(L"[magnify over windows] keeping %d px free at the bottom of a screen",
           (int)(rect.bottom - rect.top));
}

// Makes the app bars match the screens with a taskbar. Only changes them
// when they don't match: changing them is announced to every app bar, these
// included, which would otherwise make them again, and again.
void UpdateAppBars() {
    std::vector<RECT> want;
    if (ReserveStrip()) {
        ForEachTaskbarWindow([&want](HWND tb) {
            HMONITOR monitor = MonitorFromWindow(tb, MONITOR_DEFAULTTONEAREST);
            MONITORINFO info{sizeof(info)};
            UINT dpiX, dpiY;
            if (!GetMonitorInfo(monitor, &info) ||
                FAILED(GetDpiForMonitor(monitor, MDT_EFFECTIVE_DPI, &dpiX, &dpiY))) {
                return;
            }
            RECT rect = info.rcMonitor;
            rect.top = rect.bottom - StripHeight(dpiY);
            want.push_back(rect);
        });
    }
    bool same = want.size() == g_appBars.size();
    for (size_t i = 0; same && i < want.size(); i++) {
        same = EqualRect(&want[i], &g_appBars[i].rect);
    }
    if (same) return;
    RemoveAppBars();
    if (want.empty() || !RegisterWindowClass()) return;
    for (auto& rect : want) AddAppBar(rect);
}

// Updates the app bars and the clipping, and auto-hide too if `autoHide`, on
// the taskbar's thread, from its message loop: outside the taskbar's own
// code, and once for any number of requests until then.
int g_overWindowsPending = 0;  // 1 = update, 2 = and auto-hide

void ScheduleOverWindows(bool autoHide) {
    bool post = g_overWindowsPending == 0;
    g_overWindowsPending = std::max(g_overWindowsPending, autoHide ? 2 : 1);
    if (!post) return;
    HWND w = EnsureModWindow();
    if (!w || !PostMessage(w, kUpdateOverWindowsMessage, 0, 0)) g_overWindowsPending = 0;
}

void UpdateOverWindows() {
    int pending = std::exchange(g_overWindowsPending, 0);
    if (g_unloading || !pending) return;
    if (pending == 2) {
        ApplyAutoHide();
        if (HWND w = g_modWindow) {
            SetTimer(w, kHealTimer, 1000, nullptr);
            SetTimer(w, kGlassTimer, kGlassTickMs, nullptr);  // desktop watch
            if (g_hideThumbnails) SetTimer(w, kThumbTimer, 20, nullptr);
            else KillTimer(w, kThumbTimer);
            if (g_autoHide) {
                SetTimer(w, kAutoHideTimer, 30, nullptr);
            } else {
                KillTimer(w, kAutoHideTimer);
                StartFrames();  // slide back, if it was hidden
            }
            // The dock no longer reads the raw mouse; only keep a registration
            // it may still hold going while the bar wants it (see SharedRaw).
            SharedRaw::Release(w);
        }
    }
    UpdateAppBars();
    ClipTaskbars();
}

// Applies "Magnify over windows" as it's now set. Also done whenever a
// taskbar appears (see NoteTaskbarFrame), since the mod is often loaded
// before there is one.
void ApplyMagnifyOverWindows() {
    if (HWND tb = FindTaskbar()) {
        RunFromWindowThread(tb, [](void*) { ScheduleOverWindows(true); }, nullptr);
    }
}

// ---------------------------------------------------------------------------
// Launchpad
// ---------------------------------------------------------------------------
// The macOS Launchpad: a full-screen grid of apps over a blurred copy of the
// screen, with a search field, pages and page dots. It takes Start's place in
// the dock (its first icon opens it), and a hot key and a hot corner can open
// it too.
//
// It's a plain window on the taskbar's thread, drawn with Direct2D. The blur
// is made from a screenshot taken as it opens, so no window has to be hidden.
// The window sits above every other window, with only the dock over it (live and
// sharp), and clicking it (or anything outside Launchpad) closes it. It's made
// once, hidden, and shown again each time: that's what makes opening quick.
//
// The apps come from Windows' "Apps" folder (everything in the Start menu,
// Store apps included), plus the shortcuts the user adds. A thread pool
// thread lists them and loads their icons, so opening is instant.

namespace Launchpad {

constexpr WCHAR kClass[] = L"Windhawk_" WH_MOD_ID L"_Launchpad";
constexpr UINT_PTR kFrameTimer = 1;      // fallback animation timer on the Launchpad window
constexpr UINT_PTR kIdleTimer = 2;       // low-frequency z-order/caret maintenance while idle
constexpr UINT_PTR kCornerTimer = 10;    // on the mod's window
constexpr UINT_PTR kGuardTimer = 11;
constexpr UINT_PTR kReopenTimer = 12;
constexpr int kHotkeyId = 0x4C50;
constexpr UINT kAppsReadyMessage = WM_APP + 4;  // to the mod's window, from the scan
constexpr UINT kToggleMessage = WM_APP + 5;     // to the mod's window, from the dock
constexpr UINT kAddMessage = WM_APP + 6;
constexpr UINT kAddDoneMessage = WM_APP + 8;  // to the mod's window, from the file dialog
constexpr UINT kFrameMessage = WM_APP + 7;  // to the Launchpad window, once per screen refresh
constexpr UINT kPinchMessage = WM_APP + 9;
constexpr UINT kCatalogMessage = WM_APP + 10;    // to the mod's window, when the icon catalog has loaded
constexpr UINT kPickIconMessage = WM_APP + 11;   // a catalog icon's pixels for the picker are ready
constexpr UINT kPickApplyMessage = WM_APP + 12;  // the chosen icon has been saved for the app
constexpr UINT kDockIconsMessage = WM_APP + 13;  // to the mod's window, when the dock's icons can be applied
constexpr int kIconPx = 160;             // icons are loaded this big
constexpr GUID kBhidEnumItems = {0x94f60519, 0x2850, 0x4924,
                                 {0xaa, 0x5a, 0xd1, 0x5e, 0x84, 0x86, 0x80, 0x39}};
constexpr HRESULT kRecreateTarget = (HRESULT)0x8899000C;  // D2DERR_RECREATE_TARGET

// ---- Apps ----

struct App {
    std::wstring id;        // what identifies it in the saved layout
    std::wstring name;
    std::wstring lower;     // name, lowercase, for searching
    std::wstring launch;    // what ShellExecute opens
    bool custom = false;    // added by the user
    int iconSource = 0;     // 0 Windows' own icon, 1 from the WACOS pack, 2 picked by the user
    bool packPending = false;  // its pack icon is still being downloaded (see RefreshPendingPackIcons)
    int w = 0, h = 0;
    std::vector<BYTE> pixels;  // premultiplied BGRA, top row first
    // Used on the Launchpad thread only:
    winrt::com_ptr<ID2D1Bitmap> bitmap;
    winrt::com_ptr<ID2D1Bitmap> mini;  // a quarter of the size, for the previews on a folder
    float x = 0, y = 0;     // where it's drawn: the icon's center x (counting pages) and top
    bool placed = false;
    float hover = 1, press = 1, pressV = 0;  // size: pointer magnification, and the dip when pressed
    // A folder is an App too, so it can sit in the grid like one. It's made by the
    // Launchpad window, and isn't in g_apps.
    bool folder = false;
    std::vector<std::shared_ptr<App>> kids;  // the apps in the folder, in order
    // Icon picker (see "Icon picker"): this is a catalog entry, not an app, and
    // how its icon is coming along: 0 idle, 1 loading, 2 ready, 3 failed.
    int pickEntry = -1;  // the entry's index in the catalog
    int pickState = 0;
    int pickApply = 0;  // the last apply request: 0 none, 1 saved, 2 failed
};
using AppPtr = std::shared_ptr<App>;

std::mutex g_lock;
[[clang::no_destroy]] std::vector<AppPtr> g_apps;               // from the last scan
[[clang::no_destroy]] std::vector<std::wstring> g_settingPaths;  // shortcuts from the settings
std::atomic<bool> g_scanning = false;
std::atomic<bool> g_scanned = false;
std::atomic<ULONGLONG> g_scanTime = 0;
PTP_WORK g_scanWork = nullptr;
ULONGLONG g_lastDeactivateClose = 0;
ULONGLONG g_lpGraceUntil = 0;

std::vector<AppPtr> Apps() {
    std::lock_guard lock(g_lock);
    return g_apps;
}

std::wstring Lower(std::wstring s) {
    if (!s.empty()) CharLowerBuffW(s.data(), (DWORD)s.size());
    return s;
}

// <0, 0, >0, ignoring case.
int CompareNames(std::wstring const& a, std::wstring const& b) {
    int r = CompareStringEx(LOCALE_NAME_USER_DEFAULT, NORM_IGNORECASE, a.c_str(), (int)a.size(),
                            b.c_str(), (int)b.size(), nullptr, nullptr, 0);
    return r - CSTR_EQUAL;
}

// Drops quotes and spaces around a path typed or pasted into the settings, and
// expands %variables%.
std::wstring CleanPath(std::wstring p) {
    auto junk = [](wchar_t c) { return c == L'"' || iswspace(c); };
    while (!p.empty() && junk(p.front())) p.erase(p.begin());
    while (!p.empty() && junk(p.back())) p.pop_back();
    if (p.find(L'%') != std::wstring::npos) {
        WCHAR buf[4096];
        DWORD n = ExpandEnvironmentStringsW(p.c_str(), buf, ARRAYSIZE(buf));
        if (n && n <= ARRAYSIZE(buf)) p = buf;
    }
    return p;
}

std::wstring StripExtension(std::wstring n) {
    for (PCWSTR ext : {L".lnk", L".exe", L".url", L".appref-ms", L".bat", L".cmd"}) {
        size_t len = wcslen(ext);
        if (n.size() > len && _wcsicmp(n.c_str() + n.size() - len, ext) == 0) {
            n.resize(n.size() - len);
            break;
        }
    }
    return n;
}

// ---- What the user changed: saved per user, as lists of lines ----
//   lp_order   every app's id, in the order they're shown
//   lp_hidden  apps removed from Launchpad
//   lp_custom  shortcuts added from Launchpad itself (the ones typed into the
//              mod's settings are kept there)

std::vector<std::wstring> LoadList(PCWSTR name) {
    std::vector<std::wstring> out;
    std::wstring buf(1 << 16, L'\0');
    Wh_GetStringValue(UserValueName(name).c_str(), buf.data(), buf.size());
    buf.resize(wcslen(buf.c_str()));
    size_t start = 0;
    while (start < buf.size()) {
        size_t end = buf.find(L'\n', start);
        if (end == std::wstring::npos) end = buf.size();
        if (end > start) out.push_back(buf.substr(start, end - start));
        start = end + 1;
    }
    return out;
}

void SaveList(PCWSTR name, std::vector<std::wstring> const& list) {
    std::wstring joined;
    for (auto const& s : list) {
        if (!joined.empty()) joined += L'\n';
        joined += s;
    }
    Wh_SetStringValue(UserValueName(name).c_str(), joined.c_str());
}

// ---- Folders: one line each, saved as  id <tab> name <tab> app id <tab> app id ... ----

struct FolderDef {
    std::wstring id;
    std::wstring name;
    std::vector<std::wstring> items;  // ids of the apps in it, in order
};

std::vector<FolderDef> LoadFolders() {
    std::vector<FolderDef> out;
    for (auto const& line : LoadList(L"lp_folders")) {
        std::vector<std::wstring> fields;
        size_t start = 0;
        for (;;) {
            size_t end = line.find(L'\t', start);
            if (end == std::wstring::npos) {
                fields.push_back(line.substr(start));
                break;
            }
            fields.push_back(line.substr(start, end - start));
            start = end + 1;
        }
        if (fields.size() < 2 || fields[0].empty()) continue;
        FolderDef d;
        d.id = fields[0];
        d.name = fields[1];
        for (size_t i = 2; i < fields.size(); i++) {
            if (!fields[i].empty()) d.items.push_back(fields[i]);
        }
        out.push_back(std::move(d));
    }
    return out;
}

void SaveFolders(std::vector<FolderDef> const& folders) {
    std::vector<std::wstring> lines;
    for (auto const& d : folders) {
        std::wstring line = d.id;
        line += L'\t';
        line += d.name;
        for (auto const& item : d.items) {
            line += L'\t';
            line += item;
        }
        lines.push_back(std::move(line));
    }
    SaveList(L"lp_folders", lines);
}

// ---- Online icon catalog (WACOS "wacos-macos-icons") ----
// The same catalog WACOS's icon picker reads: a static index.json on GitHub
// Pages listing the Tahoe Glass, MacTahoe and WhiteSur icon sets, plus a
// per-user disk cache. Ported from rust-teste/comum/src/icones_online.rs.
//
// The safety properties of the original are kept: HTTPS only, the catalog
// host only (every redirect re-checked, redirects followed by hand, at most
// 3), byte caps and timeouts. Nothing else is sent to the network.

constexpr PCWSTR kCatalogIndexUrl =
    L"https://badalemo.github.io/wacos-macos-icons/index.json";
constexpr PCWSTR kCatalogHost = L"badalemo.github.io";
constexpr size_t kMaxIndexBytes = 16u << 20;
constexpr size_t kMaxIconBytes = 8u << 20;
constexpr int kCatalogMaxRedirects = 3;
constexpr ULONGLONG kCatalogTtlMs = 24ull * 60 * 60 * 1000;

std::wstring TrimWs(std::wstring const& s) {
    size_t a = 0, b = s.size();
    while (a < b && iswspace(s[a])) a++;
    while (b > a && iswspace(s[b - 1])) b--;
    return s.substr(a, b - a);
}

std::wstring LowerAscii(std::wstring s) {
    for (auto& c : s) {
        if (c >= L'A' && c <= L'Z') c += 32;
    }
    return s;
}

std::string Utf8Of(std::wstring const& s) {
    if (s.empty()) return {};
    int n = WideCharToMultiByte(CP_UTF8, 0, s.data(), (int)s.size(), nullptr, 0, nullptr, nullptr);
    if (n <= 0) return {};
    std::string out((size_t)n, '\0');
    WideCharToMultiByte(CP_UTF8, 0, s.data(), (int)s.size(), out.data(), n, nullptr, nullptr);
    return out;
}

std::wstring Utf8ToWide(BYTE const* data, size_t size) {
    if (!size) return {};
    if (size >= 3 && data[0] == 0xEF && data[1] == 0xBB && data[2] == 0xBF) {
        data += 3;
        size -= 3;
    }
    int n = MultiByteToWideChar(CP_UTF8, 0, (PCCH)data, (int)size, nullptr, 0);
    if (n <= 0) return {};
    std::wstring out((size_t)n, L'\0');
    MultiByteToWideChar(CP_UTF8, 0, (PCCH)data, (int)size, out.data(), n);
    return out;
}

// ---- WinHTTP: one GET, HTTPS only, the known hosts only ----

// The only hosts the mod talks to, each one only under its own path: the
// icon catalog, and the WACOS repository's icon pack (its listing through the
// GitHub API, the PNGs from raw.githubusercontent.com).
bool CatalogHostAllowed(std::wstring const& hostLower, std::wstring const& path) {
    if (hostLower == kCatalogHost) return path.rfind(L"/wacos-macos-icons/", 0) == 0;
    if (hostLower == L"api.github.com") {
        return path.rfind(L"/repos/renzyxreal/WacOS/contents/icones/", 0) == 0;
    }
    if (hostLower == L"raw.githubusercontent.com") {
        return path.rfind(L"/renzyxreal/WacOS/", 0) == 0;
    }
    return false;
}

struct CatalogUrl {
    std::wstring host, path;
};

bool ParseCatalogUrl(std::wstring const& url, CatalogUrl& out) {
    if (url.size() < 10 || url.size() > 2048) return false;
    for (wchar_t c : url) {
        if (c <= 0x20 || c == 0x7F) return false;
    }
    URL_COMPONENTS uc{};
    uc.dwStructSize = sizeof(uc);
    WCHAR host[256]{}, path[1536]{}, extra[512]{}, user[128]{}, pass[128]{};
    uc.lpszHostName = host;
    uc.dwHostNameLength = ARRAYSIZE(host);
    uc.lpszUrlPath = path;
    uc.dwUrlPathLength = ARRAYSIZE(path);
    uc.lpszExtraInfo = extra;
    uc.dwExtraInfoLength = ARRAYSIZE(extra);
    uc.lpszUserName = user;
    uc.dwUserNameLength = ARRAYSIZE(user);
    uc.lpszPassword = pass;
    uc.dwPasswordLength = ARRAYSIZE(pass);
    if (!WinHttpCrackUrl(url.c_str(), (DWORD)url.size(), 0, &uc)) return false;
    if (uc.nScheme != INTERNET_SCHEME_HTTPS || uc.nPort != INTERNET_PORT(443)) return false;
    if (uc.dwUserNameLength || uc.dwPasswordLength) return false;
    if (!uc.dwHostNameLength) return false;
    std::wstring h(host, uc.dwHostNameLength);
    std::wstring p(path, uc.dwUrlPathLength);
    if (uc.dwExtraInfoLength) {
        std::wstring x(extra, uc.dwExtraInfoLength);
        if (p.size() < x.size() || p.compare(p.size() - x.size(), x.size(), x) != 0) p += x;
    }
    if (p.empty()) p = L"/";
    if (!CatalogHostAllowed(LowerAscii(h), p)) return false;
    out.host = std::move(h);
    out.path = std::move(p);
    return true;
}

bool ResolveCatalogRedirect(std::wstring const& current, std::wstring const& location,
                            std::wstring& out) {
    std::wstring t = TrimWs(location);
    if (t.empty() || t.size() > 1800) return false;
    if (LowerAscii(t).rfind(L"https://", 0) == 0) {
        out = t;
        return true;
    }
    if (t.rfind(L"//", 0) == 0) {
        out = L"https:" + t;
        return true;
    }
    size_t scheme = current.find(L"://");
    size_t hostEnd = scheme == std::wstring::npos ? std::wstring::npos
                                                   : current.find(L'/', scheme + 3);
    std::wstring origin = hostEnd == std::wstring::npos ? current : current.substr(0, hostEnd);
    if (t[0] == L'/') {
        out = origin + t;
        return true;
    }
    std::wstring dir =
        hostEnd == std::wstring::npos ? current + L"/" : current.substr(0, current.rfind(L'/') + 1);
    out = dir + t;
    return true;
}

// Blocking; run it on a worker thread. The body is capped at `maxBytes`.
bool CatalogHttpGet(std::wstring url, size_t maxBytes, std::vector<BYTE>& body) {
    HINTERNET session = WinHttpOpen(L"WacOS-IconPicker/1.0 (Windhawk Dock)",
                                    WINHTTP_ACCESS_TYPE_AUTOMATIC_PROXY, WINHTTP_NO_PROXY_NAME,
                                    WINHTTP_NO_PROXY_BYPASS, 0);
    if (!session) {
        session = WinHttpOpen(L"WacOS-IconPicker/1.0 (Windhawk Dock)", WINHTTP_ACCESS_TYPE_DEFAULT_PROXY,
                              WINHTTP_NO_PROXY_NAME, WINHTTP_NO_PROXY_BYPASS, 0);
    }
    if (!session) return false;
    bool ok = false;
    CatalogUrl cur;
    if (!ParseCatalogUrl(url, cur)) {
        WinHttpCloseHandle(session);
        return false;
    }
    for (int hop = 0; hop <= kCatalogMaxRedirects && !ok; hop++) {
        HINTERNET conn = WinHttpConnect(session, cur.host.c_str(), 443, 0);
        if (!conn) break;
        HINTERNET req = WinHttpOpenRequest(conn, L"GET", cur.path.c_str(), nullptr,
                                           WINHTTP_NO_REFERER, WINHTTP_DEFAULT_ACCEPT_TYPES,
                                           WINHTTP_FLAG_SECURE);
        if (!req) {
            WinHttpCloseHandle(conn);
            break;
        }
        WinHttpSetTimeouts(req, 8000, 8000, 12000, 15000);
        DWORD policy = WINHTTP_OPTION_REDIRECT_POLICY_NEVER;
        WinHttpSetOption(req, WINHTTP_OPTION_REDIRECT_POLICY, &policy, sizeof(policy));
        DWORD status = 0, statusSize = sizeof(status);
        bool gotStatus = false;
        if (WinHttpSendRequest(req, WINHTTP_NO_ADDITIONAL_HEADERS, 0, WINHTTP_NO_REQUEST_DATA, 0, 0,
                               0) &&
            WinHttpReceiveResponse(req, nullptr)) {
            gotStatus = WinHttpQueryHeaders(req,
                                            WINHTTP_QUERY_STATUS_CODE | WINHTTP_QUERY_FLAG_NUMBER,
                                            WINHTTP_HEADER_NAME_BY_INDEX, &status, &statusSize,
                                            WINHTTP_NO_HEADER_INDEX) != FALSE;
        }
        if (gotStatus &&
            (status == 301 || status == 302 || status == 303 || status == 307 || status == 308)) {
            WCHAR loc[1536]{};
            DWORD locSize = sizeof(loc);
            std::wstring next;
            if (WinHttpQueryHeaders(req, WINHTTP_QUERY_LOCATION, WINHTTP_HEADER_NAME_BY_INDEX, loc,
                                    &locSize, WINHTTP_NO_HEADER_INDEX) &&
                ResolveCatalogRedirect(url, loc, next) &&
                ParseCatalogUrl(next, cur)) {
                url = next;
                WinHttpCloseHandle(req);
                WinHttpCloseHandle(conn);
                continue;
            }
        } else if (gotStatus && status >= 200 && status < 300) {
            std::vector<BYTE> data;
            bool bad = false;
            for (;;) {
                DWORD avail = 0;
                if (!WinHttpQueryDataAvailable(req, &avail)) {
                    bad = true;
                    break;
                }
                if (!avail) break;
                if (data.size() + avail > maxBytes) {
                    bad = true;
                    break;
                }
                size_t old = data.size();
                data.resize(old + avail);
                DWORD got = 0;
                if (!WinHttpReadData(req, data.data() + old, avail, &got)) {
                    bad = true;
                    break;
                }
                data.resize(old + got);
                if (!got) break;
            }
            if (!bad && !data.empty()) {
                body.swap(data);
                ok = true;
            }
        }
        WinHttpCloseHandle(req);
        WinHttpCloseHandle(conn);
        break;
    }
    WinHttpCloseHandle(session);
    return ok;
}

// ---- Cache: %APPDATA%\Shell\icones-cache (index.json, thumbs, icons) ----

std::wstring CacheRoot() {
    WCHAR buf[MAX_PATH]{};
    DWORD n = GetEnvironmentVariableW(L"APPDATA", buf, ARRAYSIZE(buf));
    std::wstring out = n && n < ARRAYSIZE(buf) ? std::wstring(buf, n) : std::wstring();
    out += L"\\Shell\\icones-cache";
    return out;
}

std::wstring CustomIconDir() {
    WCHAR buf[MAX_PATH]{};
    DWORD n = GetEnvironmentVariableW(L"APPDATA", buf, ARRAYSIZE(buf));
    std::wstring out = n && n < ARRAYSIZE(buf) ? std::wstring(buf, n) : std::wstring();
    out += L"\\Shell\\icones-dock";
    return out;
}

void EnsureDirPath(std::wstring const& dir) {
    if (dir.empty()) return;
    std::wstring cur;
    cur.reserve(dir.size());
    for (size_t i = 0; i < dir.size(); i++) {
        wchar_t c = dir[i];
        cur += c;
        if (c == L'\\' || c == L'/') {
            if (cur.size() == 3 && cur[1] == L':') continue;  // "C:\"
            CreateDirectoryW(cur.c_str(), nullptr);
        }
    }
    if (dir.back() != L'\\' && dir.back() != L'/') CreateDirectoryW(dir.c_str(), nullptr);
}

bool ReadFileBytes(std::wstring const& path, std::vector<BYTE>& out, size_t cap) {
    HANDLE h = CreateFileW(path.c_str(), GENERIC_READ,
                           FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, nullptr,
                           OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (h == INVALID_HANDLE_VALUE) return false;
    LARGE_INTEGER size{};
    if (!GetFileSizeEx(h, &size) || size.QuadPart <= 0 || (ULONGLONG)size.QuadPart > cap) {
        CloseHandle(h);
        return false;
    }
    out.resize((size_t)size.QuadPart);
    size_t off = 0;
    bool ok = true;
    while (off < out.size()) {
        DWORD got = 0;
        DWORD want = (DWORD)std::min<size_t>(out.size() - off, 1u << 20);
        if (!ReadFile(h, out.data() + off, want, &got, nullptr) || !got) {
            ok = false;
            break;
        }
        off += got;
    }
    CloseHandle(h);
    if (!ok) out.clear();
    return ok;
}

bool WriteFileAtomic(std::wstring const& path, BYTE const* data, size_t size) {
    size_t slash = path.rfind(L'\\');
    if (slash != std::wstring::npos) EnsureDirPath(path.substr(0, slash));
    // A name of its own: the scan and the dock job can write the same file at
    // once (a pack PNG, the listing), and two writers on one temp name would
    // clobber each other's half-written file.
    static std::atomic<DWORD> tmpCounter{0};
    std::wstring tmp = path + L".tmp-" + std::to_wstring(GetCurrentThreadId()) + L"-" +
                       std::to_wstring(tmpCounter.fetch_add(1));
    HANDLE h = CreateFileW(tmp.c_str(), GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS,
                           FILE_ATTRIBUTE_NORMAL, nullptr);
    if (h == INVALID_HANDLE_VALUE) return false;
    size_t off = 0;
    bool ok = true;
    while (off < size) {
        DWORD wrote = 0;
        DWORD want = (DWORD)std::min<size_t>(size - off, 1u << 20);
        if (!WriteFile(h, data + off, want, &wrote, nullptr) || !wrote) {
            ok = false;
            break;
        }
        off += wrote;
    }
    if (ok) FlushFileBuffers(h);
    CloseHandle(h);
    if (ok) ok = MoveFileExW(tmp.c_str(), path.c_str(), MOVEFILE_REPLACE_EXISTING) != FALSE;
    if (!ok) DeleteFileW(tmp.c_str());
    return ok;
}

// WACOS's cache file name: the readable part plus a FNV-1a hash of the key.
// The offset basis below is the original's (sic: ...603, not the canonical
// ...6037) so the cache files match WACOS's byte for byte.
std::wstring SafeCacheKey(std::wstring const& raw) {
    std::wstring clean;
    for (wchar_t c : raw) {
        if (clean.size() >= 48) break;
        bool keep = c < 128 && (iswalnum(c) || c == L'-' || c == L'_');
        clean += keep ? c : L'_';
    }
    if (clean.empty()) clean = L"icon";
    std::string bytes = Utf8Of(raw);
    uint64_t h = 1469598103934665603ull;
    for (unsigned char b : bytes) {
        h ^= (uint64_t)b;
        h *= 1099511628211ull;
    }
    wchar_t hex[20]{};
    swprintf(hex, ARRAYSIZE(hex), L"%016llx", (unsigned long long)h);
    return clean + L"-" + hex;
}

PCWSTR ImageExtFromMagic(BYTE const* b, size_t n) {
    static const BYTE png[8] = {0x89, 0x50, 0x4E, 0x47, 0x0D, 0x0A, 0x1A, 0x0A};
    if (n >= 8 && memcmp(b, png, 8) == 0) return L"png";
    if (n >= 4 && memcmp(b, "icns", 4) == 0) return L"icns";
    if (n >= 4 && b[0] == 0 && b[1] == 0 && b[2] == 1 && b[3] == 0) return L"ico";
    if (n >= 3 && b[0] == 0xFF && b[1] == 0xD8 && b[2] == 0xFF) return L"jpg";
    if (n >= 12 && memcmp(b, "RIFF", 4) == 0 && memcmp(b + 8, "WEBP", 4) == 0) return L"webp";
    return nullptr;
}

bool FindCachedImage(PCWSTR sub, std::wstring const& key, std::wstring& path) {
    std::wstring dir = CacheRoot() + L"\\" + sub;
    std::wstring safe = SafeCacheKey(key);
    for (PCWSTR ext : {L"png", L"icns", L"ico", L"jpg", L"webp"}) {
        std::wstring p = dir + L"\\" + safe + L"." + ext;
        if (GetFileAttributesW(p.c_str()) != INVALID_FILE_ATTRIBUTES) {
            path = p;
            return true;
        }
    }
    return false;
}

// The full-size icon for a catalog entry: from the cache, or downloaded into
// it. `bytes` gets the file (an image, checked by its magic).
bool FetchIconBytes(std::wstring const& key, std::wstring const& url, std::vector<BYTE>& bytes,
                    PCWSTR* extOut = nullptr) {
    std::wstring path;
    if (FindCachedImage(L"icons", key, path) && ReadFileBytes(path, bytes, kMaxIconBytes)) {
        PCWSTR ext = ImageExtFromMagic(bytes.data(), bytes.size());
        if (ext) {
            if (extOut) *extOut = ext;
            return true;
        }
    }
    bytes.clear();
    if (!CatalogHttpGet(url, kMaxIconBytes, bytes)) return false;
    PCWSTR ext = ImageExtFromMagic(bytes.data(), bytes.size());
    if (!ext) {
        bytes.clear();
        return false;
    }
    std::wstring dir = CacheRoot() + L"\\icons";
    std::wstring p = dir + L"\\" + SafeCacheKey(key) + L"." + ext;
    WriteFileAtomic(p, bytes.data(), bytes.size());  // best effort
    if (extOut) *extOut = ext;
    return true;
}

// ---- Decoding: image bytes to premultiplied BGRA (WIC) ----

bool DecodeImageBytes(BYTE* data, size_t size, int maxSide, std::vector<BYTE>& out, int& outW,
                      int& outH) {
    if (!data || !size) return false;
    winrt::com_ptr<IWICImagingFactory> factory;
    if (FAILED(CoCreateInstance(CLSID_WICImagingFactory, nullptr, CLSCTX_INPROC_SERVER,
                                IID_PPV_ARGS(factory.put())))) {
        return false;
    }
    winrt::com_ptr<IWICStream> stream;
    winrt::com_ptr<IWICBitmapDecoder> decoder;
    winrt::com_ptr<IWICBitmapFrameDecode> frame;
    if (FAILED(factory->CreateStream(stream.put())) ||
        FAILED(stream->InitializeFromMemory(data, (DWORD)size)) ||
        FAILED(factory->CreateDecoderFromStream(stream.get(), nullptr, WICDecodeMetadataCacheOnDemand,
                                                decoder.put())) ||
        FAILED(decoder->GetFrame(0, frame.put()))) {
        return false;
    }
    UINT fw = 0, fh = 0;
    if (FAILED(frame->GetSize(&fw, &fh)) || !fw || !fh) return false;
    winrt::com_ptr<IWICFormatConverter> conv;
    if (FAILED(factory->CreateFormatConverter(conv.put())) ||
        FAILED(conv->Initialize(frame.get(), GUID_WICPixelFormat32bppPBGRA, WICBitmapDitherTypeNone,
                                nullptr, 0.0, WICBitmapPaletteTypeCustom))) {
        return false;
    }
    IWICBitmapSource* src = conv.get();
    UINT tw = fw, th = fh;
    winrt::com_ptr<IWICBitmapScaler> scaler;
    if (maxSide > 0 && (int)std::max(fw, fh) > maxSide) {
        double k = (double)maxSide / (double)std::max(fw, fh);
        UINT sw = std::max<UINT>(1, (UINT)std::lround(fw * k));
        UINT sh = std::max<UINT>(1, (UINT)std::lround(fh * k));
        if (SUCCEEDED(factory->CreateBitmapScaler(scaler.put())) &&
            SUCCEEDED(scaler->Initialize(conv.get(), sw, sh, WICBitmapInterpolationModeFant))) {
            src = scaler.get();
            tw = sw;
            th = sh;
        }
    }
    out.resize((size_t)tw * th * 4);
    if (FAILED(src->CopyPixels(nullptr, tw * 4, (UINT)out.size(), out.data()))) {
        out.clear();
        return false;
    }
    outW = (int)tw;
    outH = (int)th;
    return true;
}

// ---- JSON (the catalog index), dependency free ----

struct JsonValue {
    enum Kind { Null, Bool, Num, Str, Arr, Obj } kind = Null;
    std::wstring str;
    std::vector<JsonValue> arr;
    std::vector<std::pair<std::wstring, JsonValue>> obj;

    JsonValue const* Find(wchar_t const* key) const {
        if (kind != Obj) return nullptr;
        for (auto const& kv : obj) {
            if (kv.first == key) return &kv.second;
        }
        return nullptr;
    }
    std::wstring const* GetStr(wchar_t const* key) const {
        JsonValue const* v = Find(key);
        return v && v->kind == Str ? &v->str : nullptr;
    }
};

struct JsonReader {
    wchar_t const* p = nullptr;
    wchar_t const* end = nullptr;
    int depth = 0;

    void Ws() {
        while (p < end && (*p == L' ' || *p == L'\t' || *p == L'\n' || *p == L'\r')) ++p;
    }
    bool Lit(wchar_t const* s, size_t n) {
        if ((size_t)(end - p) < n) return false;
        for (size_t i = 0; i < n; i++) {
            if (p[i] != s[i]) return false;
        }
        p += n;
        return true;
    }
    bool Hex4(UINT& out) {
        if (end - p < 4) return false;
        UINT v = 0;
        for (int i = 0; i < 4; i++) {
            wchar_t c = *p++;
            v <<= 4;
            if (c >= L'0' && c <= L'9') v |= (UINT)(c - L'0');
            else if (c >= L'a' && c <= L'f') v |= (UINT)(c - L'a' + 10);
            else if (c >= L'A' && c <= L'F') v |= (UINT)(c - L'A' + 10);
            else return false;
        }
        out = v;
        return true;
    }
    bool String(std::wstring& out) {
        if (p >= end || *p != L'"') return false;
        ++p;
        out.clear();
        while (p < end) {
            wchar_t c = *p++;
            if (c == L'"') return true;
            if (c != L'\\') {
                out += c;
                continue;
            }
            if (p >= end) return false;
            wchar_t e = *p++;
            switch (e) {
                case L'"': out += L'"'; break;
                case L'\\': out += L'\\'; break;
                case L'/': out += L'/'; break;
                case L'b': out += L'\b'; break;
                case L'f': out += L'\f'; break;
                case L'n': out += L'\n'; break;
                case L'r': out += L'\r'; break;
                case L't': out += L'\t'; break;
                case L'u': {
                    UINT u = 0;
                    if (!Hex4(u)) return false;
                    if (u >= 0xD800 && u <= 0xDBFF && end - p >= 6 && p[0] == L'\\' &&
                        p[1] == L'u') {
                        wchar_t const* save = p;
                        p += 2;
                        UINT lo = 0;
                        if (Hex4(lo) && lo >= 0xDC00 && lo <= 0xDFFF) {
                            out += (wchar_t)u;
                            out += (wchar_t)lo;
                        } else {
                            p = save;
                            out += (wchar_t)u;
                        }
                    } else {
                        out += (wchar_t)u;
                    }
                    break;
                }
                default: return false;
            }
        }
        return false;
    }
    bool Value(JsonValue& v) {
        Ws();
        if (p >= end || ++depth > 96) return false;
        bool ok = false;
        wchar_t c = *p;
        if (c == L'{') {
            ++p;
            v.kind = JsonValue::Obj;
            Ws();
            if (p < end && *p == L'}') {
                ++p;
                ok = true;
            } else {
                ok = true;
                for (;;) {
                    Ws();
                    std::wstring key;
                    if (!String(key)) {
                        ok = false;
                        break;
                    }
                    Ws();
                    if (p >= end || *p != L':') {
                        ok = false;
                        break;
                    }
                    ++p;
                    JsonValue child;
                    if (!Value(child)) {
                        ok = false;
                        break;
                    }
                    v.obj.emplace_back(std::move(key), std::move(child));
                    Ws();
                    if (p < end && *p == L',') {
                        ++p;
                        continue;
                    }
                    if (p < end && *p == L'}') {
                        ++p;
                        break;
                    }
                    ok = false;
                    break;
                }
            }
        } else if (c == L'[') {
            ++p;
            v.kind = JsonValue::Arr;
            Ws();
            if (p < end && *p == L']') {
                ++p;
                ok = true;
            } else {
                ok = true;
                for (;;) {
                    JsonValue child;
                    if (!Value(child)) {
                        ok = false;
                        break;
                    }
                    v.arr.push_back(std::move(child));
                    Ws();
                    if (p < end && *p == L',') {
                        ++p;
                        continue;
                    }
                    if (p < end && *p == L']') {
                        ++p;
                        break;
                    }
                    ok = false;
                    break;
                }
            }
        } else if (c == L'"') {
            v.kind = JsonValue::Str;
            ok = String(v.str);
        } else if (c == L't') {
            v.kind = JsonValue::Bool;
            ok = Lit(L"true", 4);
        } else if (c == L'f') {
            v.kind = JsonValue::Bool;
            ok = Lit(L"false", 5);
        } else if (c == L'n') {
            v.kind = JsonValue::Null;
            ok = Lit(L"null", 4);
        } else if (c == L'-' || (c >= L'0' && c <= L'9')) {
            v.kind = JsonValue::Num;
            wchar_t const* q = p;
            if (*q == L'-') ++q;
            while (q < end && ((*q >= L'0' && *q <= L'9') || *q == L'.' || *q == L'e' || *q == L'E' ||
                               *q == L'+' || *q == L'-')) {
                ++q;
            }
            ok = q > p;
            v.str.assign(p, q);
            p = q;
        } else {
            ok = false;
        }
        --depth;
        return ok;
    }
};

// ---- The catalog ----

struct IconEntry {
    std::wstring id, name, lowerName, source, license, tags, lowerTags, thumbUrl, iconUrl;
};
struct IconCatalog {
    std::wstring baseUrl, generated;
    std::vector<IconEntry> icons;
};

std::wstring ResolveCatalogUrl(std::wstring const& base, std::wstring const& raw) {
    std::wstring t = TrimWs(raw);
    if (t.empty()) return t;
    if (t.rfind(L"https://", 0) == 0) return t;
    std::wstring b = base;
    while (!b.empty() && b.back() == L'/') b.pop_back();
    if (b.empty()) return t;
    while (!t.empty() && t.front() == L'/') t.erase(t.begin());
    return b + L"/" + t;
}

std::wstring FallbackCatalogBase(std::wstring const& indexUrl) {
    size_t s = indexUrl.rfind(L'/');
    return s == std::wstring::npos ? indexUrl : indexUrl.substr(0, s);
}

bool ParseCatalogJson(std::wstring const& text, std::wstring const& fallbackBase, IconCatalog& cat) {
    JsonReader r{text.data(), text.data() + text.size(), 0};
    JsonValue root;
    if (!r.Value(root) || root.kind != JsonValue::Obj) return false;
    cat = IconCatalog{};
    std::wstring base;
    if (auto b = root.GetStr(L"base_url")) base = TrimWs(*b);
    while (!base.empty() && base.back() == L'/') base.pop_back();
    cat.baseUrl = base.empty() ? fallbackBase : base;
    if (auto g = root.GetStr(L"generated")) cat.generated = *g;
    JsonValue const* icons = root.Find(L"icons");
    if (!icons || icons->kind != JsonValue::Arr) return false;
    for (auto const& o : icons->arr) {
        if (o.kind != JsonValue::Obj) continue;
        auto nameIt = o.GetStr(L"name");
        auto urlIt = o.GetStr(L"url");
        if (!nameIt || !urlIt) continue;
        std::wstring name = TrimWs(*nameIt);
        std::wstring rawUrl = TrimWs(*urlIt);
        if (name.empty() || rawUrl.empty()) continue;
        IconEntry e;
        e.name = name;
        e.lowerName = Lower(name);
        if (auto id = o.GetStr(L"id")) e.id = *id;
        if (e.id.empty()) e.id = e.lowerName;
        if (auto src = o.GetStr(L"source")) e.source = *src;
        if (e.source.empty()) e.source = L"Catalog";
        if (auto lic = o.GetStr(L"license")) e.license = *lic;
        if (auto t = o.GetStr(L"tags")) {
            e.tags = *t;
        } else if (JsonValue const* ta = o.Find(L"tags")) {
            if (ta->kind == JsonValue::Arr) {
                for (auto const& w : ta->arr) {
                    if (w.kind != JsonValue::Str) continue;
                    if (!e.tags.empty()) e.tags += L' ';
                    e.tags += w.str;
                }
            }
        }
        e.tags = Lower(TrimWs(e.tags));
        e.lowerTags = e.tags;
        std::wstring rawThumb;
        if (auto t = o.GetStr(L"thumb")) rawThumb = TrimWs(*t);
        e.iconUrl = ResolveCatalogUrl(cat.baseUrl, rawUrl);
        e.thumbUrl = rawThumb.empty() ? e.iconUrl : ResolveCatalogUrl(cat.baseUrl, rawThumb);
        cat.icons.push_back(std::move(e));
    }
    return true;
}

// Fresh cache, else the network (which refreshes the cache), else any cached
// copy even if it is stale. Blocking; run it on a worker thread.
bool LoadCatalog(IconCatalog& out) {
    std::wstring dir = CacheRoot();
    std::wstring idxPath = dir + L"\\index.json";
    std::wstring fallback = FallbackCatalogBase(kCatalogIndexUrl);
    auto parse = [&](std::vector<BYTE> const& bytes, IconCatalog& cat) -> bool {
        if (bytes.empty()) return false;
        std::wstring text = Utf8ToWide(bytes.data(), bytes.size());
        return ParseCatalogJson(text, fallback, cat) && !cat.icons.empty();
    };
    bool fresh = false;
    WIN32_FILE_ATTRIBUTE_DATA fad{};
    if (GetFileAttributesExW(idxPath.c_str(), GetFileExInfoStandard, &fad)) {
        ULARGE_INTEGER mt;
        mt.LowPart = fad.ftLastWriteTime.dwLowDateTime;
        mt.HighPart = fad.ftLastWriteTime.dwHighDateTime;
        FILETIME nowFt;
        GetSystemTimeAsFileTime(&nowFt);
        ULARGE_INTEGER nowU;
        nowU.LowPart = nowFt.dwLowDateTime;
        nowU.HighPart = nowFt.dwHighDateTime;
        if (nowU.QuadPart > mt.QuadPart) {
            ULONGLONG ageMs = (nowU.QuadPart - mt.QuadPart) / 10000ull;
            fresh = ageMs < kCatalogTtlMs;
        }
    }
    if (fresh) {
        std::vector<BYTE> bytes;
        if (ReadFileBytes(idxPath, bytes, kMaxIndexBytes) && parse(bytes, out)) return true;
    }
    std::vector<BYTE> bytes;
    if (CatalogHttpGet(kCatalogIndexUrl, kMaxIndexBytes, bytes)) {
        IconCatalog cat;
        if (parse(bytes, cat)) {
            WriteFileAtomic(idxPath, bytes.data(), bytes.size());
            out = std::move(cat);
            return true;
        }
    }
    std::vector<BYTE> stale;
    if (ReadFileBytes(idxPath, stale, kMaxIndexBytes) && parse(stale, out)) return true;
    return false;
}

int SourceRank(std::wstring const& s) {
    if (s == L"Custom") return 0;
    if (s == L"Tahoe Glass") return 1;
    if (s == L"MacTahoe") return 2;
    if (s == L"WhiteSur") return 3;
    return 4;
}

bool HasWordStartingWith(std::wstring const& s, std::wstring const& q) {
    size_t i = 0, n = s.size();
    while (i < n) {
        while (i < n && iswspace(s[i])) i++;
        if (i >= n) break;
        if (s.compare(i, q.size(), q) == 0) return true;
        while (i < n && !iswspace(s[i])) i++;
    }
    return false;
}

bool HasExactWord(std::wstring const& s, std::wstring const& q) {
    size_t i = 0, n = s.size();
    while (i < n) {
        while (i < n && iswspace(s[i])) i++;
        if (i >= n) break;
        size_t j = i;
        while (j < n && !iswspace(s[j])) j++;
        if (j - i == q.size() && s.compare(i, q.size(), q) == 0) return true;
        i = j;
    }
    return false;
}

// WACOS's ranking, 0 best .. 6: exact name, name prefix, name word prefix,
// name contains, exact tag, tag contains, all tokens somewhere.
int IconMatchScore(IconEntry const& e, std::wstring const& q,
                   std::vector<std::wstring> const& tokens) {
    if (e.lowerName == q) return 0;
    if (e.lowerName.compare(0, q.size(), q) == 0) return 1;
    if (HasWordStartingWith(e.lowerName, q)) return 2;
    if (e.lowerName.find(q) != std::wstring::npos) return 3;
    if (HasExactWord(e.lowerTags, q)) return 4;
    if (e.lowerTags.find(q) != std::wstring::npos) return 5;
    if (tokens.size() > 1) {
        bool all = true;
        for (auto const& t : tokens) {
            if (e.lowerName.find(t) == std::wstring::npos &&
                e.lowerTags.find(t) == std::wstring::npos) {
                all = false;
                break;
            }
        }
        if (all) return 6;
    }
    return -1;
}

std::vector<int> SearchCatalog(IconCatalog const& cat, std::wstring const& query) {
    std::wstring q = Lower(TrimWs(query));
    std::vector<int> out;
    out.reserve(cat.icons.size());
    if (q.empty()) {
        for (size_t i = 0; i < cat.icons.size(); i++) out.push_back((int)i);
        std::stable_sort(out.begin(), out.end(), [&](int a, int b) {
            int ra = SourceRank(cat.icons[a].source), rb = SourceRank(cat.icons[b].source);
            if (ra != rb) return ra < rb;
            int c = cat.icons[a].lowerName.compare(cat.icons[b].lowerName);
            if (c != 0) return c < 0;
            return a < b;
        });
        return out;
    }
    std::vector<std::wstring> tokens;
    {
        size_t i = 0, n = q.size();
        while (i < n) {
            while (i < n && iswspace(q[i])) i++;
            size_t j = i;
            while (j < n && !iswspace(q[j])) j++;
            if (j > i) tokens.push_back(q.substr(i, j - i));
            i = j;
        }
    }
    struct Scored {
        int score, rank, idx;
    };
    std::vector<Scored> scored;
    for (size_t i = 0; i < cat.icons.size(); i++) {
        int sc = IconMatchScore(cat.icons[i], q, tokens);
        if (sc >= 0) scored.push_back({sc, SourceRank(cat.icons[i].source), (int)i});
    }
    std::sort(scored.begin(), scored.end(), [&](Scored const& a, Scored const& b) {
        if (a.score != b.score) return a.score < b.score;
        if (a.rank != b.rank) return a.rank < b.rank;
        int c = cat.icons[a.idx].lowerName.compare(cat.icons[b.idx].lowerName);
        if (c != 0) return c < 0;
        return a.idx < b.idx;
    });
    out.reserve(scored.size());
    for (auto const& s : scored) out.push_back(s.idx);
    return out;
}

// ---- Custom app icons: the chosen file, and which file belongs to which app ----
// Saved per user as `lp_icons`: one line per app,  app id <tab> icon file.

std::unordered_map<std::wstring, std::wstring> LoadIconMap() {
    std::unordered_map<std::wstring, std::wstring> map;
    for (auto const& line : LoadList(L"lp_icons")) {
        size_t tab = line.find(L'\t');
        if (tab == std::wstring::npos || tab == 0 || tab + 1 >= line.size()) continue;
        map[line.substr(0, tab)] = line.substr(tab + 1);
    }
    return map;
}

void SaveIconMap(std::unordered_map<std::wstring, std::wstring> const& map) {
    std::vector<std::wstring> lines;
    lines.reserve(map.size());
    for (auto const& kv : map) lines.push_back(kv.first + L'\t' + kv.second);
    SaveList(L"lp_icons", lines);
}

bool HasCustomIcon(std::wstring const& appId) {
    auto map = LoadIconMap();
    return map.find(appId) != map.end();
}

bool PersistCustomIcon(std::wstring const& appId, std::vector<BYTE> const& bytes, PCWSTR ext,
                       std::wstring& savedPath) {
    if (appId.empty() || bytes.empty() || !ext) return false;
    std::wstring dir = CustomIconDir();
    std::wstring stem = SafeCacheKey(appId);
    for (PCWSTR e : {L"png", L"icns", L"ico", L"jpg", L"webp"}) {
        if (_wcsicmp(e, ext) != 0) DeleteFileW((dir + L"\\" + stem + L"." + e).c_str());
    }
    savedPath = dir + L"\\" + stem + L"." + ext;
    if (!WriteFileAtomic(savedPath, bytes.data(), bytes.size())) return false;
    auto map = LoadIconMap();
    map[appId] = savedPath;
    SaveIconMap(map);
    return true;
}

bool ClearCustomIcon(std::wstring const& appId) {
    auto map = LoadIconMap();
    auto it = map.find(appId);
    if (it == map.end()) return false;
    DeleteFileW(it->second.c_str());
    map.erase(it);
    SaveIconMap(map);
    return true;
}

// ---- WACOS icon pack: the automatic macOS icons ----
// WACOS (rust-teste/shell/src/apps.rs, pack_icon_for) looks each app up in
// its icones/ folders by the app's name, its .exe and a table of aliases, and
// keeps the app's own icon only when none matches. The same pack is in the
// WACOS repository (renzyxreal/WacOS: icones/extra, icones/tahoe,
// icones/sequoia). It is listed with the GitHub contents API and cached under
// %APPDATA%\Shell\icones-pack; the PNGs are downloaded when first needed.
// Like WACOS with its liquid-glass theme, extra comes first, then tahoe,
// then sequoia, and the first folder with an icon wins.

constexpr PCWSTR kPackContentsBase =
    L"https://api.github.com/repos/renzyxreal/WacOS/contents/icones/";
constexpr PCWSTR kPackRef = L"main";
constexpr PCWSTR kPackSubs[] = {L"extra", L"tahoe", L"sequoia"};
constexpr size_t kMaxPackListingBytes = 4u << 20;
constexpr ULONGLONG kPackRetryMs = 10ull * 60 * 1000;

struct PackIcon {
    std::wstring key;   // normalized pack name: "Microsoft Edge.png" -> "microsoftedge"
    std::wstring name;  // the file inside the pack folder
    std::wstring sub;   // extra, tahoe or sequoia
    std::wstring url;   // its download_url
};

struct IconPack {
    bool loaded = false;
    ULONGLONG nextCheck = 0;
    std::unordered_map<std::wstring, PackIcon> byKey;
};

[[clang::no_destroy]] std::mutex g_packLock;
[[clang::no_destroy]] IconPack g_pack;

std::wstring PackRootDir() {
    WCHAR buf[MAX_PATH]{};
    DWORD n = GetEnvironmentVariableW(L"APPDATA", buf, ARRAYSIZE(buf));
    std::wstring out = n && n < ARRAYSIZE(buf) ? std::wstring(buf, n) : std::wstring();
    out += L"\\Shell\\icones-pack";
    return out;
}

// WACOS's norm(): only letters and digits, lowercased.
std::wstring PackNorm(std::wstring const& s) {
    std::wstring out;
    out.reserve(s.size());
    for (wchar_t c : s) {
        if (!IsCharAlphaNumericW(c)) continue;
        wchar_t low = c;
        CharLowerBuffW(&low, 1);
        out += low;
    }
    return out;
}

struct PackAlias {
    PCWSTR from, to;
};

// WACOS's ALIAS table (normalized), then the Windows ids for the same apps:
// the AUMID words and program names that differ from the pack's.
constexpr PackAlias kPackAliases[] = {
    {L"msedge", L"edge"},
    {L"code", L"vscode"},
    {L"winword", L"word"},
    {L"powerpnt", L"powerpoint"},
    {L"chrome", L"googlechrome"},
    {L"notepad", L"textedit"},
    {L"mspaint", L"paint"},
    {L"calculatorapp", L"calculator"},
    {L"calculadora", L"calculator"},
    {L"windowsterminal", L"terminal"},
    {L"wt", L"terminal"},
    {L"taskmgr", L"activitymonitor"},
    {L"monitoratividade", L"activitymonitor"},
    {L"monitordeatividade", L"activitymonitor"},
    {L"notas", L"notes"},
    {L"sequoiacalculator", L"calculator"},
    {L"sequoiaterminal", L"terminal"},
    {L"sequoiaactivitymonitor", L"activitymonitor"},
    {L"sequoianotes", L"notes"},
    {L"sequoiasettings", L"settings"},
    {L"systemsettings", L"settings"},
    {L"ajustes", L"settings"},
    {L"ajustesdosistema", L"settings"},
    {L"mbam", L"malwarebytes"},
    {L"steamwebhelper", L"steam"},
    {L"msteams", L"teams"},
    {L"olk", L"outlook"},
    {L"quicktime", L"quicktimeplayer"},
    // Windows' own names for the same apps.
    {L"windowscalculator", L"calculator"},
    {L"windowsnotepad", L"textedit"},
    {L"windowsalarms", L"clock"},
    {L"windowscamera", L"camera"},
    {L"windowsstore", L"appstore"},
    {L"microsoftstore", L"appstore"},
    {L"immersivecontrolpanel", L"settings"},
    {L"screensketch", L"screenshot"},
    {L"snipandsketch", L"screenshot"},
    {L"fileexplorer", L"finder"},
    {L"explorer", L"finder"},
    {L"taskmanager", L"activitymonitor"},
    {L"zunemusic", L"music"},
    {L"windowssoundrecorder", L"voicememos"},
    {L"microsoftstickynotes", L"stickynotes"},
    {L"windowspowershell", L"powershell"},
    {L"7zfm", L"7zip"},
    {L"cmd", L"terminal"},
};

std::wstring PackAliasOf(std::wstring const& key) {
    for (auto const& a : kPackAliases) {
        if (key == a.from) return a.to;
    }
    return std::wstring();
}

// Web apps run inside the browser's own .exe (Chrome, Edge...), and some app
// ids carry the browser's name: the browser's icon must not be lent to them
// (WACOS issue #84).
bool PackBrowserFileStem(std::wstring const& stem) {
    static PCWSTR const browsers[] = {L"chrome",  L"chromeproxy", L"msedge", L"msedgeproxy",
                                      L"brave",   L"braveproxy",  L"vivaldi", L"vivaldiproxy",
                                      L"opera"};
    for (PCWSTR b : browsers) {
        if (stem == b) return true;
    }
    return false;
}

bool PackVendorWord(std::wstring const& key) {
    static PCWSTR const words[] = {L"microsoft", L"windows",   L"office", L"app",
                                   L"apps",      L"auto",      L"generated", L"exe",
                                   L"client",    L"win32"};
    for (PCWSTR w : words) {
        if (key == w) return true;
    }
    return false;
}

// Words that name places in the pack (Desktop, Documents, Music...), not
// apps. An app id broken into words must not match those by itself:
// "ai.opencode.desktop.local" is not the Desktop folder.
bool PackPlaceWord(std::wstring const& key) {
    static PCWSTR const words[] = {
        L"desktop",     L"documents", L"downloads",  L"music",   L"pictures", L"photos",
        L"movies",      L"videos",    L"video",      L"home",    L"mail",     L"maps",
        L"news",        L"notes",     L"books",      L"calendar", L"contacts", L"clock",
        L"weather",     L"stocks",    L"podcasts",   L"messages", L"facetime", L"siri",
        L"preview",     L"reminders", L"apple",      L"library", L"system",  L"users",
        L"user",        L"shared",    L"public",     L"templates", L"favorites", L"recent",
        L"bin",         L"trash",     L"folder",     L"folders", L"folder3d", L"blank",
        L"custom",      L"audio",     L"program",    L"programs", L"applications",
        L"utilities",   L"cache",     L"data",       L"local",   L"roaming",  L"temp",
        L"tmp",         L"common",    L"default"};
    for (PCWSTR w : words) {
        if (key == w) return true;
    }
    return false;
}

void PackAddKey(std::vector<std::wstring>& keys, std::wstring const& raw,
                bool allowBrowser = true) {
    std::wstring k = PackNorm(raw);
    if (k.empty()) return;
    if (!allowBrowser && PackBrowserFileStem(k)) return;
    keys.push_back(k);
    std::wstring alias = PackAliasOf(k);
    if (!alias.empty()) keys.push_back(std::move(alias));
}

// The words of a dotted id ("Microsoft.Office.WINWORD.EXE.15"), each looked
// up like WACOS looks up the .exe's base name.
void PackAddTokens(std::vector<std::wstring>& keys, std::wstring const& raw,
                   bool allowBrowser) {
    PackAddKey(keys, raw, allowBrowser);
    std::wstring whole = PackNorm(raw);
    size_t start = 0;
    while (start < raw.size()) {
        size_t dot = raw.find(L'.', start);
        std::wstring tok =
            raw.substr(start, dot == std::wstring::npos ? std::wstring::npos : dot - start);
        std::wstring k = PackNorm(tok);
        if (!k.empty() && k != whole && !PackVendorWord(k) && !PackPlaceWord(k)) {
            PackAddKey(keys, tok, allowBrowser);
        }
        if (dot == std::wstring::npos) break;
        start = dot + 1;
    }
}

// The pack keys an app answers to, most specific first: WACOS's order is the
// app's name, then the .exe's base name, then its name without "WacOS".
std::vector<std::wstring> PackCandidates(std::wstring const& name,
                                         std::wstring const& hint) {
    std::vector<std::wstring> keys;
    PackAddKey(keys, name);

    std::wstring h = TrimWs(hint);
    constexpr PCWSTR kAppsFolder = L"shell:AppsFolder\\";
    if (h.rfind(kAppsFolder, 0) == 0) h = h.substr(wcslen(kAppsFolder));
    if (h.empty()) return keys;

    std::wstring lname = Lower(name);
    bool nameIsBrowser = false;
    for (PCWSTR b : {L"chrome", L"edge", L"brave", L"vivaldi", L"opera"}) {
        if (lname.find(b) != std::wstring::npos) nameIsBrowser = true;
    }

    if (h.find(L'\\') != std::wstring::npos || h.find(L'/') != std::wstring::npos) {
        std::wstring base = h;
        size_t cut = base.find_last_of(L"\\/");
        if (cut != std::wstring::npos) base = base.substr(cut + 1);
        std::wstring lowerBase = LowerAscii(base);
        for (PCWSTR ext : {L".exe", L".lnk", L".com", L".bat", L".cmd", L".msc", L".url"}) {
            size_t n = wcslen(ext);
            if (lowerBase.size() > n && lowerBase.compare(lowerBase.size() - n, n, ext) == 0) {
                base.resize(base.size() - n);
                break;
            }
        }
        std::wstring stem = PackNorm(base);
        if (stem.empty()) return keys;
        if (PackBrowserFileStem(stem) && !nameIsBrowser) return keys;
        PackAddKey(keys, base);
        if (stem.size() > 5 && stem.compare(0, 5, L"wacos") == 0) {
            PackAddKey(keys, stem.substr(5));  // WacOSNotes -> notes
        }
        return keys;
    }

    // An app id (AUMID), e.g. "Microsoft.WindowsCalculator_8wekyb3d8bbwe!App":
    // the whole id, the package name without its publisher hash, and the
    // words they are made of.
    std::wstring pkg = h;
    size_t bang = pkg.find(L'!');
    if (bang != std::wstring::npos) pkg.resize(bang);
    size_t us = pkg.rfind(L'_');
    if (us != std::wstring::npos && pkg.size() - us >= 9 &&
        pkg.find(L'.', us) == std::wstring::npos) {
        pkg.resize(us);
    }
    PackAddTokens(keys, pkg, nameIsBrowser);
    if (bang != std::wstring::npos && bang + 1 < h.size()) {
        std::wstring appPart = h.substr(bang + 1);
        if (PackNorm(appPart) != PackNorm(pkg)) PackAddTokens(keys, appPart, nameIsBrowser);
    }
    return keys;
}

bool ParsePackListing(std::wstring const& text, std::wstring const& sub,
                      std::vector<PackIcon>& out) {
    JsonReader r{text.data(), text.data() + text.size(), 0};
    JsonValue root;
    if (!r.Value(root) || root.kind != JsonValue::Arr) return false;
    for (auto const& o : root.arr) {
        if (o.kind != JsonValue::Obj) continue;
        auto type = o.GetStr(L"type");
        if (type && *type != L"file") continue;
        auto nameIt = o.GetStr(L"name");
        auto urlIt = o.GetStr(L"download_url");
        if (!nameIt || !urlIt) continue;
        std::wstring name = TrimWs(*nameIt);
        std::wstring url = TrimWs(*urlIt);
        if (name.size() < 6 || name.size() > 100) continue;
        if (name.find(L'/') != std::wstring::npos || name.find(L'\\') != std::wstring::npos) {
            continue;
        }
        if (LowerAscii(name).compare(name.size() - 4, 4, L".png") != 0) continue;
        CatalogUrl parsed;
        if (!ParseCatalogUrl(url, parsed)) continue;
        PackIcon e;
        e.name = name;
        e.sub = sub;
        e.url = url;
        e.key = PackNorm(name.substr(0, name.size() - 4));
        if (e.key.empty()) continue;
        out.push_back(std::move(e));
    }
    return true;
}

// One pack folder: its cached listing, refreshed when older than a day.
// `freshOut` is false when only a stale listing could be used.
bool LoadPackSub(std::wstring const& sub, std::vector<PackIcon>& out, bool& freshOut) {
    freshOut = false;
    std::wstring dir = PackRootDir();
    EnsureDirPath(dir);
    std::wstring cachePath = dir + L"\\listing-" + sub + L".json";
    auto parse = [&](std::vector<BYTE> const& bytes, std::vector<PackIcon>& into) -> bool {
        if (bytes.empty()) return false;
        std::wstring text = Utf8ToWide(bytes.data(), bytes.size());
        return ParsePackListing(text, sub, into) && !into.empty();
    };
    bool fresh = false;
    WIN32_FILE_ATTRIBUTE_DATA fad{};
    if (GetFileAttributesExW(cachePath.c_str(), GetFileExInfoStandard, &fad)) {
        ULARGE_INTEGER mt;
        mt.LowPart = fad.ftLastWriteTime.dwLowDateTime;
        mt.HighPart = fad.ftLastWriteTime.dwHighDateTime;
        FILETIME nowFt;
        GetSystemTimeAsFileTime(&nowFt);
        ULARGE_INTEGER nowU;
        nowU.LowPart = nowFt.dwLowDateTime;
        nowU.HighPart = nowFt.dwHighDateTime;
        if (nowU.QuadPart > mt.QuadPart) {
            fresh = (nowU.QuadPart - mt.QuadPart) / 10000ull < kCatalogTtlMs;
        }
    }
    if (fresh) {
        std::vector<BYTE> bytes;
        if (ReadFileBytes(cachePath, bytes, kMaxPackListingBytes) && parse(bytes, out)) {
            freshOut = true;
            return true;
        }
    }
    std::vector<BYTE> bytes;
    std::wstring url = std::wstring(kPackContentsBase) + sub + L"?ref=" + kPackRef;
    if (CatalogHttpGet(url, kMaxPackListingBytes, bytes)) {
        std::vector<PackIcon> parsed;
        if (parse(bytes, parsed)) {
            WriteFileAtomic(cachePath, bytes.data(), bytes.size());  // best effort
            out = std::move(parsed);
            freshOut = true;
            return true;
        }
    }
    std::vector<BYTE> stale;
    if (ReadFileBytes(cachePath, stale, kMaxPackListingBytes) && parse(stale, out)) return true;
    return false;
}

// Reads (or refreshes) the pack's listing. Blocking when a folder has to be
// fetched: run it on a worker thread. True when there is a pack to look in.
bool EnsureIconPack() {
    ULONGLONG now = GetTickCount64();
    {
        std::lock_guard lock(g_packLock);
        if (g_pack.loaded && now < g_pack.nextCheck) return !g_pack.byKey.empty();
    }
    IconPack pack;
    bool allFresh = true;
    for (PCWSTR sub : kPackSubs) {
        std::vector<PackIcon> list;
        bool fresh = false;
        if (!LoadPackSub(sub, list, fresh)) {
            allFresh = false;
            continue;
        }
        if (!fresh) allFresh = false;
        std::sort(list.begin(), list.end(), [](PackIcon const& a, PackIcon const& b) {
            return CompareNames(a.name, b.name) < 0;
        });
        for (auto& e : list) pack.byKey.emplace(e.key, std::move(e));  // the first folder wins
    }
    std::lock_guard lock(g_packLock);
    if (!pack.byKey.empty()) g_pack.byKey = std::move(pack.byKey);
    g_pack.loaded = true;
    g_pack.nextCheck = now + (allFresh && !g_pack.byKey.empty() ? kCatalogTtlMs : kPackRetryMs);
    return !g_pack.byKey.empty();
}

bool PackLookupLocked(std::wstring const& name, std::wstring const& hint, PackIcon& out) {
    for (auto const& k : PackCandidates(name, hint)) {
        auto it = g_pack.byKey.find(k);
        if (it != g_pack.byKey.end()) {
            out = it->second;
            return true;
        }
    }
    return false;
}

// Looks the app up in the pack; may refresh the listing first.
bool PackLookup(std::wstring const& name, std::wstring const& hint, PackIcon& out) {
    EnsureIconPack();
    std::lock_guard lock(g_packLock);
    return PackLookupLocked(name, hint, out);
}

// Same, but never touches the network: for the menus and the dock.
bool PackLookupLoaded(std::wstring const& name, std::wstring const& hint, PackIcon& out) {
    std::lock_guard lock(g_packLock);
    if (g_pack.byKey.empty()) return false;
    return PackLookupLocked(name, hint, out);
}

std::wstring PackIconLocalPath(PackIcon const& e) {
    return PackRootDir() + L"\\files\\" + e.sub + L"\\" + e.name;
}

// The icon's PNG, downloaded once and kept on disk.
bool FetchPackIconFile(PackIcon const& e, std::wstring& path) {
    path = PackIconLocalPath(e);
    WIN32_FILE_ATTRIBUTE_DATA fad{};
    if (GetFileAttributesExW(path.c_str(), GetFileExInfoStandard, &fad) &&
        fad.nFileSizeLow > 0) {
        return true;
    }
    std::vector<BYTE> bytes;
    if (!CatalogHttpGet(e.url, kMaxIconBytes, bytes)) return false;
    if (!ImageExtFromMagic(bytes.data(), bytes.size())) return false;
    return WriteFileAtomic(path, bytes.data(), bytes.size());
}

bool LoadPackIconPixels(PackIcon const& e, std::vector<BYTE>& px, int& w, int& h,
                        bool allowDownload = true) {
    std::wstring path = PackIconLocalPath(e);
    if (allowDownload && !FetchPackIconFile(e, path)) return false;
    std::vector<BYTE> bytes;
    if (!ReadFileBytes(path, bytes, kMaxIconBytes)) return false;
    return DecodeImageBytes(bytes.data(), bytes.size(), 512, px, w, h);
}

// Apps the user set to keep their Windows icon (`lp_icons_off`: one id per
// line), the counterpart of WACOS's "Use App Icon".
std::vector<std::wstring> LoadPackOffList() {
    return LoadList(L"lp_icons_off");
}

bool InIdList(std::vector<std::wstring> const& list, std::wstring const& id) {
    for (auto const& s : list) {
        if (s == id) return true;
    }
    return false;
}

bool IsPackOff(std::wstring const& id) {
    return InIdList(LoadPackOffList(), id);
}

void SetPackOff(std::wstring const& id, bool off) {
    if (id.empty()) return;
    auto list = LoadPackOffList();
    auto it = std::find(list.begin(), list.end(), id);
    if (off && it == list.end()) {
        list.push_back(id);
    } else if (!off && it != list.end()) {
        list.erase(it);
    } else {
        return;
    }
    SaveList(L"lp_icons_off", list);
}

// ---- Dock icons: the same macOS icons on the dock's buttons ----
// Every taskbar button's icon is the Image named "Icon", whose Source Windows
// sets to the app's own icon (and sets again when the app starts or stops or
// the button is reused for another app). When the app has one of the pack's
// icons, or one the user picked in Launchpad, a WriteableBitmap of it takes
// the Image's Source instead. The choice follows Launchpad's, so a picked
// icon and "Use Windows Icon" apply to the dock too.

constexpr PCWSTR kDockAppId = L"Appid:";  // the taskbar button's AutomationId
constexpr size_t kMaxDockBitmaps = 64;

std::wstring ItemString(IShellItem* item, SIGDN kind);  // defined below

struct DockIcon {
    winrt::weak_ref<wux::FrameworkElement> button;
    winrt::weak_ref<wuxc::Image> image;
    int64_t token = 0;                    // the Image's Source callback
    wuxm::ImageSource applied{nullptr};   // our bitmap, while it's showing
    wuxm::ImageSource original{nullptr};  // Windows' own Source, to put back
    bool applying = false;                // inside ApplyDockIcon (its own Source set calls back)
};
[[clang::no_destroy]] std::optional<std::list<DockIcon>> g_dockIcons{std::in_place};
[[clang::no_destroy]] std::unordered_map<std::wstring, wuxm::ImageSource> g_dockBitmaps;  // by file and size
[[clang::no_destroy]] std::unordered_map<std::wstring, std::pair<std::wstring, std::wstring>>
    g_dockNames;  // "Appid:" value -> the app's name and launch

// Pack icons to fetch off the taskbar's thread, and the one job that does it.
struct DockIconJob {
    std::mutex lock;
    std::vector<PackIcon> todo;
    bool running = false;
    bool again = false;
    PTP_WORK work = nullptr;
};
[[clang::no_destroy]] DockIconJob g_dockJob;

bool PackLoaded() {
    std::lock_guard lock(g_packLock);
    return g_pack.loaded;
}

void CALLBACK DockIconWorkProc(PTP_CALLBACK_INSTANCE, PVOID, PTP_WORK) {
    HRESULT co = CoInitializeEx(nullptr, COINIT_MULTITHREADED);
    std::vector<PackIcon> todo;
    size_t next = 0;
    try {
        for (;;) {
            {
                std::lock_guard lock(g_dockJob.lock);
                if (g_dockJob.todo.empty() && !g_dockJob.again) {
                    g_dockJob.running = false;
                    break;
                }
                g_dockJob.again = false;
            }
            EnsureIconPack();  // the listing, also when only an icon was queued
            {
                std::lock_guard lock(g_dockJob.lock);
                todo.clear();
                todo.swap(g_dockJob.todo);
            }
            for (next = 0; next < todo.size(); ++next) {
                std::wstring path;
                FetchPackIconFile(todo[next], path);
            }
            todo.clear();
            if (HWND w = g_modWindow) PostMessageW(w, kDockIconsMessage, 0, 0);
        }
    } catch (...) {
        // Nothing may unwind out of the threadpool callback, and the job must
        // not stay marked busy: that would stop every later fetch. Put the
        // icons that were not fetched yet back, so the next queue retries them.
        std::lock_guard lock(g_dockJob.lock);
        for (; next < todo.size(); ++next) {
            g_dockJob.todo.push_back(std::move(todo[next]));
        }
        todo.clear();
        g_dockJob.running = false;
    }
    if (SUCCEEDED(co)) CoUninitialize();
}

// Runs one icon's download (or just the pack's listing when null) and asks
// for the dock's icons to be applied again once it's done.
void DockIconQueue(PackIcon const* icon) {
    if (g_unloading) return;
    {
        std::lock_guard lock(g_dockJob.lock);
        if (!g_dockJob.work) return;
        if (icon) {
            bool known = false;
            for (auto& e : g_dockJob.todo) {
                if (e.sub == icon->sub && e.name == icon->name) {
                    known = true;
                    break;
                }
            }
            if (!known) g_dockJob.todo.push_back(*icon);
        } else {
            g_dockJob.again = true;
        }
        if (g_dockJob.running) return;
        g_dockJob.running = true;
    }
    SubmitThreadpoolWork(g_dockJob.work);
}

// The app's name and launch, as Launchpad knows them; for an app Launchpad
// hasn't listed, the shell's display name.
bool DockAppName(std::wstring const& rel, std::wstring& name, std::wstring& launch) {
    auto it = g_dockNames.find(rel);
    if (it != g_dockNames.end()) {
        name = it->second.first;
        launch = it->second.second;
        return !name.empty();
    }
    std::pair<std::wstring, std::wstring> e;
    {
        std::lock_guard lock(g_lock);
        for (auto& a : g_apps) {
            if (a->id == rel) {
                e = {a->name, a->launch};
                break;
            }
        }
    }
    if (e.first.empty()) {
        // "shell:AppsFolder\<id>" for an app id (an AUMID or a Start menu
        // shortcut's parsing name); the path itself for a program file.
        std::wstring full = L"shell:AppsFolder\\" + rel;
        winrt::com_ptr<IShellItem> item;
        if (FAILED(SHCreateItemFromParsingName(full.c_str(), nullptr, IID_PPV_ARGS(item.put())))) {
            SHCreateItemFromParsingName(rel.c_str(), nullptr, IID_PPV_ARGS(item.put()));
        }
        if (item) {
            std::wstring n = ItemString(item.get(), SIGDN_NORMALDISPLAY);
            if (rel.find(L'\\') != std::wstring::npos) n = StripExtension(n);
            if (!n.empty()) e = {n, full};
        }
    }
    bool named = !e.first.empty();
    g_dockNames[rel] = e;  // an empty name is tried again when the app list changes
    name = e.first;
    launch = e.second;
    return named;
}

// The icon file the app should show on the dock right now: the one the user
// picked, else its pack icon (fetched in the background when missing), else
// empty for Windows' own icon.
std::wstring DockIconPath(std::wstring const& rel) {
    std::wstring name, launch;
    DockAppName(rel, name, launch);
    auto iconMap = LoadIconMap();
    auto it = iconMap.find(rel);
    if (it != iconMap.end()) return it->second;
    if (!g_lpAutoIcons || IsPackOff(rel)) return std::wstring();
    PackIcon pack;
    if (!PackLookupLoaded(name, launch, pack)) {
        if (!PackLoaded()) DockIconQueue(nullptr);  // the listing isn't in yet
        return std::wstring();
    }
    std::wstring path = PackIconLocalPath(pack);
    if (GetFileAttributesW(path.c_str()) == INVALID_FILE_ATTRIBUTES) {
        DockIconQueue(&pack);
        return std::wstring();
    }
    return path;
}

// The icon file as a bitmap for XAML, its largest side `px` pixels.
wuxm::ImageSource DockIconBitmap(std::wstring const& path, int px) {
    std::wstring key = path + L"|" + std::to_wstring(px);
    auto it = g_dockBitmaps.find(key);
    if (it != g_dockBitmaps.end()) return it->second;
    std::vector<BYTE> bytes, pixels;
    int w = 0, h = 0;
    if (!ReadFileBytes(path, bytes, kMaxIconBytes) ||
        !DecodeImageBytes(bytes.data(), bytes.size(), px, pixels, w, h)) {
        return nullptr;
    }
    wuxm::Imaging::WriteableBitmap bitmap(w, h);
    BYTE* data = nullptr;
    winrt::check_hresult(bitmap.PixelBuffer().as<IDockBufferByteAccess>()->Buffer(&data));
    memcpy(data, pixels.data(), pixels.size());
    bitmap.Invalidate();
    // Drop the oldest entry when full (a full wipe would re-decode every icon
    // on the next reapply, e.g. after an icon-size change).
    while (g_dockBitmaps.size() >= kMaxDockBitmaps) g_dockBitmaps.erase(g_dockBitmaps.begin());
    g_dockBitmaps.insert_or_assign(key, bitmap);
    return bitmap;
}

// The bitmap a button should show, or null for Windows' own icon.
wuxm::ImageSource DockIconFor(wux::FrameworkElement const& button) {
    std::wstring id = wux::Automation::AutomationProperties::GetAutomationId(button).c_str();
    size_t n = wcslen(kDockAppId);
    if (id.size() <= n || _wcsnicmp(id.c_str(), kDockAppId, n) != 0) return nullptr;
    std::wstring rel = TrimWs(id.substr(n));
    if (rel.empty()) return nullptr;
    std::wstring path = DockIconPath(rel);
    if (path.empty()) return nullptr;
    double dpi = 1.0;
    try {
        if (auto root = button.XamlRoot()) dpi = root.RasterizationScale();
    } catch (...) {}
    float load = std::max(g_iconLoadSize, g_iconSize);
    int px = std::clamp((int)std::ceil(load * dpi), 32, 512);
    return DockIconBitmap(path, px);
}

// Makes the button's icon match what its app should have now.
void ApplyDockIcon(DockIcon& d) {
    // Setting Source below fires the Image's Source callback; ignore that call.
    if (d.applying) return;
    d.applying = true;
    struct Applying {
        DockIcon& d;
        ~Applying() { d.applying = false; }
    } applying{d};
    auto el = d.image.get();
    auto btn = d.button.get();
    if (!el || !btn) return;
    wuxm::ImageSource cur{nullptr}, want{nullptr};
    try {
        cur = el.Source();
        want = DockIconFor(btn);
    } catch (...) {
        return;
    }
    if (want) {
        if (cur != want) {
            if (cur != d.applied) d.original = cur;  // Windows set it since
            try {
                el.Source(want);
            } catch (...) {}
        }
        d.applied = want;
    } else if (d.applied) {
        if (cur == d.applied) {
            try {
                if (d.original) el.Source(d.original);
                else el.ClearValue(wuxc::Image::SourceProperty());
            } catch (...) {}
        }
        d.applied = nullptr;
        d.original = nullptr;
    }
    // Pack icons fill the tile, Windows' own icons are drawn at 80% of it.
    ApplyIconSize(el);
}

void TrackDockIcon(wux::FrameworkElement const& button, wux::FrameworkElement const& icon) {
    if (g_unloading) return;
    auto img = icon.try_as<wuxc::Image>();
    if (!img) return;
    for (auto& d : *g_dockIcons) {
        if (d.image.get() == img) {
            if (d.button.get() != button) d.button = winrt::make_weak(button);
            ApplyDockIcon(d);
            return;
        }
    }
    DockIcon& d = g_dockIcons->emplace_back();
    d.button = winrt::make_weak(button);
    d.image = winrt::make_weak(img);
    DockIcon* rec = &d;
    try {
        d.token = img.RegisterPropertyChangedCallback(
            wuxc::Image::SourceProperty(),
            [rec](wux::DependencyObject const&, wux::DependencyProperty const&) {
                try {
                    ApplyDockIcon(*rec);
                } catch (...) {}
            });
    } catch (...) {}
    ApplyDockIcon(d);
}

void PruneDockIcons() {
    for (auto it = g_dockIcons->begin(); it != g_dockIcons->end();) {
        if (it->button.get() && it->image.get()) {
            ++it;
            continue;
        }
        // The record goes: the Image's callback must go with it (it points at
        // the record), and the Image gets its own Source back if it's still
        // alive without its button.
        if (auto el = it->image.get()) {
            try {
                el.UnregisterPropertyChangedCallback(wuxc::Image::SourceProperty(), it->token);
                if (it->applied && el.Source() == it->applied) {
                    if (it->original) el.Source(it->original);
                    else el.ClearValue(wuxc::Image::SourceProperty());
                }
                ApplyIconSize(el);  // Windows' own icon again: 80% of the tile
            } catch (...) {}
        }
        it = g_dockIcons->erase(it);
    }
}

void RestoreDockIcons() {
    for (auto& d : *g_dockIcons) {
        auto el = d.image.get();
        if (!el) continue;
        try {
            el.UnregisterPropertyChangedCallback(wuxc::Image::SourceProperty(), d.token);
            if (d.applied && el.Source() == d.applied) {
                if (d.original) el.Source(d.original);
                else el.ClearValue(wuxc::Image::SourceProperty());
            }
            ApplyIconSize(el);
        } catch (...) {}
    }
    g_dockIcons->clear();
    g_dockBitmaps.clear();
    g_dockNames.clear();
}

void ReapplyDockIcons() {
    for (auto& d : *g_dockIcons) {
        try {
            ApplyDockIcon(d);
        } catch (...) {}
    }
}

// ---- Picker work, off the taskbar's thread ----

[[clang::no_destroy]] std::mutex g_pickLock;  // g_catalog, and the picker apps' pixels/state
[[clang::no_destroy]] IconCatalog g_catalog;
std::atomic<bool> g_catalogLoading = false;
std::atomic<int> g_pickGen = 0;  // bumped when the picker opens or closes

struct PickIconJob {
    int entry = -1;
    int generation = 0;
    std::wstring key, url;
    AppPtr app;
};

void CALLBACK PickIconJobProc(PTP_CALLBACK_INSTANCE, PVOID param) {
    std::unique_ptr<PickIconJob> job(static_cast<PickIconJob*>(param));
    if (g_unloading || g_pickGen.load() != job->generation) return;
    HRESULT co = CoInitializeEx(nullptr, COINIT_MULTITHREADED);
    std::vector<BYTE> bytes, px;
    int w = 0, h = 0;
    bool ok = FetchIconBytes(job->key, job->url, bytes) &&
              DecodeImageBytes(bytes.data(), bytes.size(), 512, px, w, h);
    if (SUCCEEDED(co)) CoUninitialize();
    {
        std::lock_guard lock(g_pickLock);
        if (ok) {
            job->app->pixels = std::move(px);
            job->app->w = w;
            job->app->h = h;
            job->app->pickState = 2;
        } else {
            job->app->pickState = 3;
        }
    }
    if (!ok || g_unloading || g_pickGen.load() != job->generation) return;
    if (HWND mw = g_modWindow) {
        PostMessageW(mw, kPickIconMessage, (WPARAM)job->entry, (LPARAM)job->generation);
    }
}

struct PickApplyJob {
    int entry = -1;
    int generation = 0;
    std::wstring key, url, appId;
    AppPtr source;  // the catalog item's App: carries the pixels and the result
};

void CALLBACK PickApplyJobProc(PTP_CALLBACK_INSTANCE, PVOID param) {
    std::unique_ptr<PickApplyJob> job(static_cast<PickApplyJob*>(param));
    if (g_unloading || g_pickGen.load() != job->generation) return;
    HRESULT co = CoInitializeEx(nullptr, COINIT_MULTITHREADED);
    std::vector<BYTE> bytes, px;
    int w = 0, h = 0;
    PCWSTR ext = nullptr;
    bool ok = FetchIconBytes(job->key, job->url, bytes, &ext);
    if (ok) {
        {
            std::lock_guard lock(g_pickLock);
            if (job->source && !job->source->pixels.empty() &&
                job->source->w > 0 && job->source->h > 0) {
                px = job->source->pixels;
                w = job->source->w;
                h = job->source->h;
            }
        }
        if (px.empty()) ok = DecodeImageBytes(bytes.data(), bytes.size(), 512, px, w, h);
    }
    std::wstring saved;
    if (ok && ext) ok = PersistCustomIcon(job->appId, bytes, ext, saved);
    if (SUCCEEDED(co)) CoUninitialize();
    {
        std::lock_guard lock(g_pickLock);
        if (job->source) {
            if (ok) {
                job->source->pixels = std::move(px);
                job->source->w = w;
                job->source->h = h;
                job->source->pickState = 2;
                job->source->pickApply = 1;
            } else {
                job->source->pickApply = 2;
            }
        }
    }
    if (g_unloading || g_pickGen.load() != job->generation) return;
    if (HWND mw = g_modWindow) {
        PostMessageW(mw, kPickApplyMessage, (WPARAM)job->entry, (LPARAM)job->generation);
    }
}

void CALLBACK CatalogLoadProc(PTP_CALLBACK_INSTANCE, PVOID) {
    HRESULT co = CoInitializeEx(nullptr, COINIT_MULTITHREADED);
    IconCatalog cat;
    bool ok = LoadCatalog(cat);
    if (SUCCEEDED(co)) CoUninitialize();
    if (ok) {
        std::lock_guard lock(g_pickLock);
        g_catalog = std::move(cat);
    }
    g_catalogLoading = false;
    if (HWND mw = g_modWindow) PostMessageW(mw, kCatalogMessage, ok ? 1 : 0, 0);
}

// ---- Listing the apps and loading their icons (thread pool thread) ----

std::wstring ItemString(IShellItem* item, SIGDN kind) {
    std::wstring out;
    PWSTR s = nullptr;
    if (SUCCEEDED(item->GetDisplayName(kind, &s)) && s) {
        out = s;
        CoTaskMemFree(s);
    }
    return out;
}

// Uninstallers, readmes and help links sit in the Start menu next to the apps.
bool IsJunk(std::wstring const& name) {
    static PCWSTR const words[] = {L"uninstall",     L"readme",       L"read me",
                                   L"release notes", L"documentation", L"user guide",
                                   L"user manual",   L"website",      L"web site",
                                   L"online help",   L"license agreement"};
    std::wstring l = Lower(name);
    for (PCWSTR w : words) {
        if (l.find(w) != std::wstring::npos) return true;
    }
    return l.size() > 5 && l.compare(l.size() - 5, 5, L" help") == 0;
}

// Windows may give the icon with straight alpha, premultiplied, or none at
// all. Out of that comes premultiplied BGRA.
void FixAlpha(std::vector<BYTE>& px) {
    bool anyAlpha = false, straight = false;
    for (size_t i = 0; i + 3 < px.size(); i += 4) {
        BYTE a = px[i + 3];
        if (a) anyAlpha = true;
        if (px[i] > a || px[i + 1] > a || px[i + 2] > a) straight = true;
    }
    if (!anyAlpha) {
        for (size_t i = 3; i < px.size(); i += 4) px[i] = 255;
    } else if (straight) {
        for (size_t i = 0; i + 3 < px.size(); i += 4) {
            BYTE a = px[i + 3];
            for (int c = 0; c < 3; c++) px[i + c] = (BYTE)(px[i + c] * a / 255);
        }
    }
}

bool GrabIcon(IShellItem* item, App& app) {
    winrt::com_ptr<IShellItemImageFactory> factory;
    if (FAILED(item->QueryInterface(IID_PPV_ARGS(factory.put())))) return false;
    HBITMAP hbm = nullptr;
    SIZE size{kIconPx, kIconPx};
    if (FAILED(factory->GetImage(size, SIIGBF_ICONONLY, &hbm)) || !hbm) return false;
    BITMAP bm{};
    bool ok = GetObject(hbm, sizeof(bm), &bm) && bm.bmWidth > 0 && bm.bmHeight > 0;
    if (ok) {
        BITMAPINFO bi{};
        bi.bmiHeader = {sizeof(BITMAPINFOHEADER), bm.bmWidth, -bm.bmHeight, 1, 32, BI_RGB};
        app.pixels.resize((size_t)bm.bmWidth * bm.bmHeight * 4);
        HDC dc = GetDC(nullptr);
        ok = GetDIBits(dc, hbm, 0, bm.bmHeight, app.pixels.data(), &bi, DIB_RGB_COLORS) ==
             bm.bmHeight;
        ReleaseDC(nullptr, dc);
        app.w = bm.bmWidth;
        app.h = bm.bmHeight;
    }
    DeleteObject(hbm);
    if (!ok) {
        app.pixels.clear();
        return false;
    }
    FixAlpha(app.pixels);
    return true;
}

void RunScan() {
    std::vector<AppPtr> previous = Apps();  // their icons are reused
    std::vector<AppPtr> result;
    auto iconMap = LoadIconMap();  // icons the user picked from the online catalog
    EnsureIconPack();              // the automatic macOS icons (WACOS's pack)
    auto packOff = LoadPackOffList();

    auto add = [&](IShellItem* item, std::wstring const& id, std::wstring const& name,
                   std::wstring const& launch, bool custom) {
        if (name.empty()) return;
        for (auto& r : result) {
            if (r->id == id) return;
        }
        // Which icon this app is meant to have now: 2 the user's pick, 1 the
        // pack's, 0 Windows' own. Only an app whose icon is still the right
        // kind is reused, so a settings change or a new pick takes effect.
        bool hasUserIcon = iconMap.find(id) != iconMap.end();
        PackIcon packIcon;
        bool hasPack = false;
        if (!hasUserIcon && g_lpAutoIcons && !InIdList(packOff, id)) {
            hasPack = PackLookup(name, launch, packIcon);
        }
        int desired = hasUserIcon ? 2 : hasPack ? 1 : 0;
        for (auto& p : previous) {
            if (p->id == id) {
                int have;
                bool pending;
                {
                    std::lock_guard lock(g_lock);  // the UI thread rewrites these
                    have = p->iconSource;
                    pending = p->packPending;
                }
                if (have == desired) {
                    // Its pack icon was still being fetched: try the download again.
                    if (pending && hasPack) DockIconQueue(&packIcon);
                    result.push_back(p);
                    return;
                }
                break;
            }
        }
        auto app = std::make_shared<App>();
        app->id = id;
        app->name = name;
        app->lower = Lower(name);
        app->launch = launch;
        app->custom = custom;
        bool got = false;
        if (hasUserIcon) {
            std::vector<BYTE> bytes, px;
            int w = 0, h = 0;
            if (ReadFileBytes(iconMap[id], bytes, kMaxIconBytes) &&
                DecodeImageBytes(bytes.data(), bytes.size(), 512, px, w, h)) {
                app->pixels = std::move(px);
                app->w = w;
                app->h = h;
                app->iconSource = 2;
                got = true;
            }
        }
        if (!got && hasPack) {
            std::vector<BYTE> px;
            int w = 0, h = 0;
            if (LoadPackIconPixels(packIcon, px, w, h, false)) {
                app->pixels = std::move(px);
                app->w = w;
                app->h = h;
                app->iconSource = 1;
                got = true;
            } else {
                // Not on disk yet: the dock job fetches it (the scan shouldn't
                // wait on the network for each icon); Windows' own icon shows
                // until then, and RefreshPendingPackIcons swaps it in.
                DockIconQueue(&packIcon);
                app->packPending = true;
            }
        }
        if (!got) {
            got = GrabIcon(item, *app);
            // The kind it's meant to have, so a scan that keeps this app (the
            // GrabIcon success below) reuses it instead of rebuilding it.
            // While a pack icon is still pending the pixels are Windows' own
            // (packPending); RefreshPendingPackIcons swaps the pack icon in.
            app->iconSource = desired;
        }
        if (got) result.push_back(app);
    };

    if (g_lpAllApps) {
        winrt::com_ptr<IShellItem> folder;
        winrt::com_ptr<IEnumShellItems> items;
        if (SUCCEEDED(SHCreateItemFromParsingName(L"shell:AppsFolder", nullptr,
                                                  IID_PPV_ARGS(folder.put()))) &&
            SUCCEEDED(folder->BindToHandler(nullptr, kBhidEnumItems, IID_PPV_ARGS(items.put())))) {
            for (;;) {
                winrt::com_ptr<IShellItem> item;
                ULONG got = 0;
                if (items->Next(1, item.put(), &got) != S_OK || !got) break;
                std::wstring name = ItemString(item.get(), SIGDN_NORMALDISPLAY);
                std::wstring rel = ItemString(item.get(), SIGDN_PARENTRELATIVEPARSING);
                if (name.empty() || rel.empty() || IsJunk(name)) continue;
                std::wstring launch = L"shell:AppsFolder\\" + rel;
                add(item.get(), launch, name, launch, false);
            }
        }
    }

    std::vector<std::wstring> paths;
    {
        std::lock_guard lock(g_lock);
        paths = g_settingPaths;
    }
    for (auto& p : LoadList(L"lp_custom")) paths.push_back(p);
    for (auto& raw : paths) {
        std::wstring path = CleanPath(raw);
        if (path.empty()) continue;
        winrt::com_ptr<IShellItem> item;
        if (FAILED(SHCreateItemFromParsingName(path.c_str(), nullptr, IID_PPV_ARGS(item.put())))) {
            continue;
        }
        add(item.get(), path, StripExtension(ItemString(item.get(), SIGDN_NORMALDISPLAY)), path,
            true);
    }

    std::lock_guard lock(g_lock);
    g_apps = std::move(result);
}

void CALLBACK ScanCallback(PTP_CALLBACK_INSTANCE, PVOID, PTP_WORK) {
    HRESULT co = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    try {
        RunScan();
    } catch (...) {
        Wh_Log(L"[launchpad] listing the apps failed");
    }
    if (SUCCEEDED(co)) CoUninitialize();
    g_scanTime = GetTickCount64();
    g_scanned = true;
    g_scanning = false;
    if (HWND w = g_modWindow) PostMessage(w, kAppsReadyMessage, 0, 0);
}

void ScanSoon() {
    if (!g_scanWork || g_unloading || !g_lpEnabled) return;
    if (g_scanning.exchange(true)) return;
    SubmitThreadpoolWork(g_scanWork);
}

// ---- The window ----

constexpr int kNoHover = -1000000;

// The folder that's open, if any. While it opens it grows out of its icon.
struct FolderView {
    AppPtr app;                  // null when no folder is open
    float t = 0;                 // 0 = closed, 1 = open
    bool closing = false;
    bool renaming = false;
    std::wstring edit;           // the name, while it's being typed
    D2D1_RECT_F panel{}, title{};
    float gx = 0, gy = 0;        // where the first icon's cell starts
    float cw = 0, ch = 0;        // cell size
    float scale = 1;             // how much smaller than the grid's icons, if it has to fit
    int cols = 1, rows = 1;
    D2D1_POINT_2F origin{};      // the center of the folder's icon: it opens from there
    int downItem = -1, dragIdx = -1;
    bool dragging = false;
    float grabDx = 0, grabDy = 0, dragX = 0, dragY = 0;
};

struct Ui {
    HWND hwnd = nullptr;
    HWND taskbar = nullptr;
    RECT mon{};
    int W = 0, H = 0;
    float s = 1.0f;          // display scaling
    float dockReserve = 0;   // how much of the bottom the taskbar covers
    bool visible = false;    // the window is kept, hidden, between uses: that's what makes opening quick
    bool stale = false;      // the screen changed: the next use makes a new window

    // Direct2D. Declared in the order they must be released in, backwards.
    winrt::com_ptr<ID2D1Factory> d2d;
    winrt::com_ptr<IDWriteFactory> dw;
    winrt::com_ptr<ID2D1HwndRenderTarget> rt;
    winrt::com_ptr<ID2D1SolidColorBrush> brush;
    winrt::com_ptr<IDWriteTextFormat> labelFmt, fieldFmt, pillFmt, bigFmt, titleFmt;
    winrt::com_ptr<ID2D1Bitmap> bgSharp, bgBlur;
    winrt::com_ptr<ID2D1Bitmap> dockPatch;
    RECT dockPatchRect;  // bbox of the dock plate in the capture screenshot
    winrt::com_ptr<ID2D1Bitmap> folderBlur;
    std::vector<BYTE> sharp;

    // Layout, in pixels
    float gx = 0, gy = 0, cellW = 0, cellH = 0, icon = 0, labelH = 0, dotsY = 0;
    float fieldX = 0, fieldY = 0, fieldW = 0, fieldH = 0;
    int cols = 7, rows = 5, perPage = 35, pages = 1;

    // Content
    std::vector<AppPtr> shown;
    std::vector<std::wstring> order;
    std::unordered_set<std::wstring> hidden;
    std::vector<FolderDef> folders;
    std::unordered_map<std::wstring, AppPtr> folderApps;  // a folder's App, by folder id
    std::wstring query;
    int sel = -1;
    int page = 0;
    float pageOffset = 0, pageVel = 0;
    FolderView fv;

    // State
    float openT = 0;  // 0 = closed, 1 = open
    bool closing = false, busy = false, needRender = true, edit = false, caret = true;
    bool frameLoop = false;  // true only while an animation or interaction needs frames
    ULONGLONG shownAt = 0, lastZ = 0, lastWheel = 0, lastHWheel = 0, edgeSince = 0, lastRaise = 0;
    int zRetries = 0;
    double lastT = 0;  // seconds, from the performance counter
    float wheelAcc = 0;

    // Two-finger swipes on a touchpad
    bool touching = false, gestureDone = false;
    int gesturePage = 0;
    float gestureBase = 0, gestureAcc = 0;

    // Mouse
    bool down = false, dragging = false, swiping = false, suppressClick = false;
    bool downInFolder = false, downPower = false;
    float ptrX = 0, ptrY = 0;  // the pointer, while it's over the window
    bool ptrIn = false, trackLeave = false;
    std::wstring launchedId;   // the app just opened: it zooms as Launchpad closes
    POINT downPt{};
    ULONGLONG downTime = 0;
    int downItem = -1;
    int downBadge = -1;
    int dragIdx = -1;
    float grabDx = 0, grabDy = 0, dragX = 0, dragY = 0, swipeBase = 0;
    float dragPtX = 0, dragPtY = 0;  // where the pointer is, while dragging an icon
    // Holding a dragged icon over the middle of another one makes a folder
    std::wstring mergeId;
    ULONGLONG hoverSince = 0;
    int hoverKey = kNoHover;
    bool mergeReady = false;
    D2D1_RECT_F addBtn{}, doneBtn{};

    // Icon picker (see "Icon picker" below)
    bool picking = false;
    std::wstring pickAppId;        // the app whose icon is being replaced
    std::vector<AppPtr> pickApps;  // one per catalog entry, made as they are seen
    bool pickReady = false, pickLoading = false, pickFailed = false;
    bool pickSetFailed = false;  // the last click on an icon couldn't be saved
    bool pickApplying = false;
    int pickApplyEntry = -1;
    int pickGeneration = 0;
};

Ui* g_ui = nullptr;

void WakeFrameLoop(Ui& u);
void PauseFrameLoop(Ui& u);
void IdleTick(Ui& u);
void DispatchVisiblePickIcons(Ui& u);

// ---- One frame per screen refresh ----
// A thread waits for the compositor (DwmFlush) and posts a message to the window
// each time, and the window draws one frame for each. A timer can't do this
// well: it ticks at about 15 ms, which drifts against a 60 Hz screen and shows as
// judder, and drawing then waits for the screen on top of that.

struct VSyncState {
    HANDLE thread = nullptr;
    HANDLE wake = nullptr;  // set while frames are wanted
    std::atomic<bool> quit = false;
    std::atomic<bool> pending = false;  // a frame message is on its way
    std::atomic<HWND> target = nullptr;
};
VSyncState g_vsync;

DWORD WINAPI VSyncThread(LPVOID) {
    while (!g_vsync.quit) {
        WaitForSingleObject(g_vsync.wake, INFINITE);
        if (g_vsync.quit) break;
        if (FAILED(DwmFlush())) Sleep(8);  // no compositor: don't spin
        HWND h = g_vsync.target;
        if (h && !g_vsync.pending.exchange(true)) {
            if (!PostMessageW(h, kFrameMessage, 0, 0)) g_vsync.pending = false;
        }
    }
    return 0;
}

bool VSyncStart(HWND hwnd) {
    if (!g_vsync.wake) g_vsync.wake = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!g_vsync.wake) return false;
    if (!g_vsync.thread) {
        g_vsync.quit = false;
        g_vsync.thread = CreateThread(nullptr, 0, VSyncThread, nullptr, 0, nullptr);
        if (!g_vsync.thread) return false;
    }
    g_vsync.pending = false;
    g_vsync.target = hwnd;
    SetEvent(g_vsync.wake);
    return true;
}

void VSyncPause() {
    g_vsync.target = nullptr;
    if (g_vsync.wake) ResetEvent(g_vsync.wake);
}

void VSyncStop() {
    g_vsync.quit = true;
    g_vsync.target = nullptr;
    if (g_vsync.wake) SetEvent(g_vsync.wake);
    if (g_vsync.thread) {
        WaitForSingleObject(g_vsync.thread, 2000);
        CloseHandle(g_vsync.thread);
        g_vsync.thread = nullptr;
    }
    if (g_vsync.wake) {
        CloseHandle(g_vsync.wake);
        g_vsync.wake = nullptr;
    }
}

// Seconds, from the performance counter: GetTickCount64 only moves every ~15 ms,
// which makes animations step unevenly.
double NowSec() {
    static LARGE_INTEGER freq = [] {
        LARGE_INTEGER f;
        QueryPerformanceFrequency(&f);
        return f;
    }();
    LARGE_INTEGER c;
    QueryPerformanceCounter(&c);
    return (double)c.QuadPart / (double)freq.QuadPart;
}

float Ease(float t) {
    t = std::clamp(t, 0.0f, 1.0f);
    float u = 1.0f - t;
    return 1.0f - u * u * u;
}

ID2D1SolidColorBrush* Brush(Ui& u, float r, float g, float b, float a) {
    D2D1_COLOR_F c{r, g, b, a};
    u.brush->SetColor(&c);
    return u.brush.get();
}

winrt::com_ptr<IDWriteTextFormat> MakeFormat(Ui& u, float size, DWRITE_FONT_WEIGHT weight,
                                             DWRITE_TEXT_ALIGNMENT align) {
    winrt::com_ptr<IDWriteTextFormat> f;
    if (SUCCEEDED(u.dw->CreateTextFormat(L"Segoe UI", nullptr, weight, DWRITE_FONT_STYLE_NORMAL,
                                         DWRITE_FONT_STRETCH_NORMAL, size, L"en-us", f.put()))) {
        f->SetTextAlignment(align);
        f->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
        f->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
        winrt::com_ptr<IDWriteInlineObject> sign;
        if (SUCCEEDED(u.dw->CreateEllipsisTrimmingSign(f.get(), sign.put()))) {
            DWRITE_TRIMMING trim{DWRITE_TRIMMING_GRANULARITY_CHARACTER, 0, 0};
            f->SetTrimming(&trim, sign.get());
        }
    }
    return f;
}

float TextWidth(Ui& u, IDWriteTextFormat* fmt, std::wstring const& t) {
    if (t.empty()) return 0;
    winrt::com_ptr<IDWriteTextLayout> layout;
    if (FAILED(u.dw->CreateTextLayout(t.c_str(), (UINT32)t.size(), fmt, 4000.0f, 200.0f,
                                      layout.put()))) {
        return 0;
    }
    DWRITE_TEXT_METRICS m{};
    layout->GetMetrics(&m);
    return m.widthIncludingTrailingWhitespace;
}

bool MakeBitmap(Ui& u, BYTE const* px, int w, int h, ID2D1Bitmap** out) {
    D2D1_BITMAP_PROPERTIES bp{{DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_PREMULTIPLIED},
                              96.0f,
                              96.0f};
    D2D1_SIZE_U size{(UINT32)w, (UINT32)h};
    return SUCCEEDED(u.rt->CreateBitmap(size, px, (UINT32)w * 4, &bp, out));
}

bool InitGraphics(Ui& u) {
    if (FAILED(D2D1CreateFactory(D2D1_FACTORY_TYPE_MULTI_THREADED, __uuidof(ID2D1Factory), nullptr,
                                 u.d2d.put_void()))) {
        return false;
    }
    if (FAILED(DWriteCreateFactory(DWRITE_FACTORY_TYPE_SHARED, __uuidof(IDWriteFactory),
                                   reinterpret_cast<IUnknown**>(u.dw.put())))) {
        return false;
    }
    D2D1_RENDER_TARGET_PROPERTIES rtp{};
    rtp.type = D2D1_RENDER_TARGET_TYPE_DEFAULT;
    rtp.pixelFormat = {DXGI_FORMAT_UNKNOWN, D2D1_ALPHA_MODE_UNKNOWN};
    rtp.dpiX = 96.0f;
    rtp.dpiY = 96.0f;
    D2D1_HWND_RENDER_TARGET_PROPERTIES hp{};
    hp.hwnd = u.hwnd;
    hp.pixelSize = {(UINT32)u.W, (UINT32)u.H};
    hp.presentOptions = D2D1_PRESENT_OPTIONS_NONE;
    if (FAILED(u.d2d->CreateHwndRenderTarget(&rtp, &hp, u.rt.put()))) return false;
    D2D1_COLOR_F white{1, 1, 1, 1};
    if (FAILED(u.rt->CreateSolidColorBrush(&white, nullptr, u.brush.put()))) return false;
    u.rt->SetTextAntialiasMode(D2D1_TEXT_ANTIALIAS_MODE_GRAYSCALE);

    float s = u.s;
    u.labelFmt = MakeFormat(u, 13.0f * s, DWRITE_FONT_WEIGHT_NORMAL, DWRITE_TEXT_ALIGNMENT_CENTER);
    u.fieldFmt = MakeFormat(u, 14.0f * s, DWRITE_FONT_WEIGHT_NORMAL, DWRITE_TEXT_ALIGNMENT_LEADING);
    u.pillFmt = MakeFormat(u, 13.0f * s, DWRITE_FONT_WEIGHT_SEMI_BOLD, DWRITE_TEXT_ALIGNMENT_CENTER);
    u.bigFmt = MakeFormat(u, 20.0f * s, DWRITE_FONT_WEIGHT_NORMAL, DWRITE_TEXT_ALIGNMENT_CENTER);
    u.titleFmt = MakeFormat(u, 22.0f * s, DWRITE_FONT_WEIGHT_NORMAL, DWRITE_TEXT_ALIGNMENT_CENTER);
    return u.labelFmt && u.fieldFmt && u.pillFmt && u.bigFmt && u.titleFmt;
}

// ---- The backdrop: a screenshot, and a blurred copy of it ----

bool CaptureScreen(Ui& u) {
    HDC screen = GetDC(nullptr);
    HDC mem = CreateCompatibleDC(screen);
    BITMAPINFO bi{};
    bi.bmiHeader = {sizeof(BITMAPINFOHEADER), u.W, -u.H, 1, 32, BI_RGB};
    void* bits = nullptr;
    HBITMAP dib = CreateDIBSection(screen, &bi, DIB_RGB_COLORS, &bits, nullptr, 0);
    bool ok = dib && bits;
    if (ok) {
        HGDIOBJ old = SelectObject(mem, dib);
        BitBlt(mem, 0, 0, u.W, u.H, screen, u.mon.left, u.mon.top, SRCCOPY | CAPTUREBLT);
        GdiFlush();
        u.sharp.resize((size_t)u.W * u.H * 4);
        memcpy(u.sharp.data(), bits, u.sharp.size());
        UINT32* px = reinterpret_cast<UINT32*>(u.sharp.data());
        for (size_t i = 0, n = (size_t)u.W * u.H; i < n; i++) px[i] |= 0xFF000000u;
        SelectObject(mem, old);
    }
    if (dib) DeleteObject(dib);
    DeleteDC(mem);
    ReleaseDC(nullptr, screen);
    return ok;
}

// One box blur pass over the colors, horizontally or vertically.
void BoxBlurPass(std::vector<BYTE>& img, int w, int h, int r, bool horizontal) {
    std::vector<BYTE> tmp(img.size());
    int lines = horizontal ? h : w, len = horizontal ? w : h;
    size_t step = horizontal ? 4 : (size_t)w * 4;
    size_t lineStep = horizontal ? (size_t)w * 4 : 4;
    int div = 2 * r + 1;
    for (int l = 0; l < lines; l++) {
        BYTE const* in = &img[(size_t)l * lineStep];
        BYTE* out = &tmp[(size_t)l * lineStep];
        for (int c = 0; c < 3; c++) {
            int sum = 0;
            for (int i = -r; i <= r; i++) sum += in[(size_t)std::clamp(i, 0, len - 1) * step + c];
            for (int i = 0; i < len; i++) {
                out[(size_t)i * step + c] = (BYTE)(sum / div);
                sum += in[(size_t)std::min(i + r + 1, len - 1) * step + c] -
                       in[(size_t)std::max(i - r, 0) * step + c];
            }
        }
        for (int i = 0; i < len; i++) out[(size_t)i * step + 3] = 255;
    }
    img.swap(tmp);
}

// The screenshot, shrunk, blurred and darkened. The strip the taskbar covers is
// filled in from the rows above it (mirrored), so the dock doesn't show up
// blurred behind the real one.
bool BuildBackdrop(Ui& u, int taskbarTop) {
    const int scale = 6;
    int bw = std::max(1, u.W / scale), bh = std::max(1, u.H / scale);
    std::vector<BYTE> small((size_t)bw * bh * 4);
    auto sourceRow = [&](int y) {
        if (y >= taskbarTop) y = std::max(0, 2 * taskbarTop - 1 - y);
        return std::min(y, u.H - 1);
    };
    for (int y = 0; y < bh; y++) {
        for (int x = 0; x < bw; x++) {
            int sum[3] = {0, 0, 0}, count = 0;
            for (int j = 0; j < scale; j += 2) {  // every other pixel is plenty for a blur
                size_t row = (size_t)sourceRow(y * scale + j) * u.W;
                for (int i = 0; i < scale; i += 2) {
                    int sx = std::min(x * scale + i, u.W - 1);
                    BYTE const* p = &u.sharp[(row + sx) * 4];
                    sum[0] += p[0];
                    sum[1] += p[1];
                    sum[2] += p[2];
                    count++;
                }
            }
            BYTE* o = &small[((size_t)y * bw + x) * 4];
            o[0] = (BYTE)(sum[0] / count);
            o[1] = (BYTE)(sum[1] / count);
            o[2] = (BYTE)(sum[2] / count);
            o[3] = 255;
        }
    }
    int radius = std::max(1, (int)((8.0f + g_lpBlur * 0.9f) * u.s / scale));
    for (int pass = 0; pass < 3; pass++) {
        BoxBlurPass(small, bw, bh, radius, true);
        BoxBlurPass(small, bw, bh, radius, false);
    }
    float shade = 1.0f - g_lpDim * 0.55f / 100.0f;
    for (size_t i = 0; i + 3 < small.size(); i += 4) {
        for (int c = 0; c < 3; c++) small[i + c] = (BYTE)(small[i + c] * shade);
    }
    return MakeBitmap(u, small.data(), bw, bh, u.bgBlur.put()) &&
           MakeBitmap(u, u.sharp.data(), u.W, u.H, u.bgSharp.put());
}
bool BuildDockPatch(Ui& u) {
    RECT rg{};
    if (GetWindowRgnBox(u.taskbar, &rg) != ERROR_SUCCESS || rg.right - rg.left < 2 || rg.bottom - rg.top < 2)
        return false;
    RECT r = rg;
    r.left = (r.left > 8) ? r.left - 8 : 0;
    r.right = (r.right + 8 < u.W) ? r.right + 8 : u.W;
    r.top = (r.top > 8) ? r.top - 8 : 0;
    r.bottom = (r.bottom + 8 < u.H) ? r.bottom + 8 : u.H;
    if (r.right - r.left < 2 || r.bottom - r.top < 2) return false;
    if (r.left <= 0 && r.right >= u.W) return false;
    int w = r.right - r.left, h = r.bottom - r.top;
    std::vector<BYTE> patch(w * h * 4);
    BYTE const* src = &u.sharp[0];
    for (int y = 0; y < h; y++) {
        int sy = (r.top + y < u.H) ? r.top + y : u.H - 1;
        BYTE const* row = &src[sy * u.W * 4];
        for (int x = 0; x < w; x++) {
            int sx = r.left + x;
            int lx = (sx > 8) ? sx - 8 : 0;
            int rx = (sx + 8 < u.W) ? sx + 8 : u.W - 1;
            BYTE const* pl = &row[lx * 4];
            BYTE const* pr = &row[rx * 4];
            for (int c = 0; c < 3; c++) {
                patch[((size_t)y * w + x) * 4 + c] = (BYTE)((pl[c] + pr[c]) / 2);
            }
            patch[((size_t)y * w + x) * 4 + 3] = 255;
        }
    }
    return MakeBitmap(u, patch.data(), w, h, u.dockPatch.put()) &&
           (u.dockPatchRect = RECT{r.left, r.top, r.right, r.top + h}, true);
}

// Captures the current Launchpad (the desktop backdrop plus the app grid),
// downsamples it and blurs it once when a folder is opened. The resulting
// bitmap is drawn over the sharp grid while the folder is visible.
bool BuildFolderBackdrop(Ui& u) {
    constexpr int scale = 6;
    const int bw = std::max(1, u.W / scale);
    const int bh = std::max(1, u.H / scale);
    std::vector<BYTE> small((size_t)bw * bh * 4);

    HDC screen = GetDC(nullptr);
    if (!screen) return false;
    HDC mem = CreateCompatibleDC(screen);
    if (!mem) {
        ReleaseDC(nullptr, screen);
        return false;
    }

    BITMAPINFO bi{};
    bi.bmiHeader = {sizeof(BITMAPINFOHEADER), u.W, -u.H, 1, 32, BI_RGB};
    void* bits = nullptr;
    HBITMAP dib = CreateDIBSection(screen, &bi, DIB_RGB_COLORS, &bits, nullptr, 0);
    bool ok = dib && bits;
    HGDIOBJ old = nullptr;
    if (ok) {
        old = SelectObject(mem, dib);
        ok = old && old != HGDI_ERROR &&
             BitBlt(mem, 0, 0, u.W, u.H, screen, u.mon.left, u.mon.top, SRCCOPY | CAPTUREBLT);
    }
    if (ok) {
        GdiFlush();
        BYTE const* src = static_cast<BYTE const*>(bits);
        for (int y = 0; y < bh; y++) {
            for (int x = 0; x < bw; x++) {
                int sum[3] = {0, 0, 0};
                int count = 0;
                for (int j = 0; j < scale; j += 2) {
                    size_t row = (size_t)std::min(y * scale + j, u.H - 1) * u.W;
                    for (int i = 0; i < scale; i += 2) {
                        int sx = std::min(x * scale + i, u.W - 1);
                        BYTE const* px = &src[(row + sx) * 4];
                        sum[0] += px[0];
                        sum[1] += px[1];
                        sum[2] += px[2];
                        count++;
                    }
                }
                BYTE* out = &small[((size_t)y * bw + x) * 4];
                out[0] = (BYTE)(sum[0] / count);
                out[1] = (BYTE)(sum[1] / count);
                out[2] = (BYTE)(sum[2] / count);
                out[3] = 255;
            }
        }
    }
    if (old && old != HGDI_ERROR) SelectObject(mem, old);
    if (dib) DeleteObject(dib);
    DeleteDC(mem);
    ReleaseDC(nullptr, screen);
    if (!ok) return false;

    const int radius = std::max(1, (int)((8.0f + g_lpBlur * 0.9f) * u.s / scale));
    for (int pass = 0; pass < 3; pass++) {
        BoxBlurPass(small, bw, bh, radius, true);
        BoxBlurPass(small, bw, bh, radius, false);
    }
    return MakeBitmap(u, small.data(), bw, bh, u.folderBlur.put());
}

// ---- Which apps are shown, and where ----

FolderDef* FindDef(Ui& u, std::wstring const& id) {
    for (auto& d : u.folders) {
        if (d.id == id) return &d;
    }
    return nullptr;
}

void LayoutFolder(Ui& u);  // below

void BuildShown(Ui& u) {
    std::vector<AppPtr> all = Apps();
    std::vector<AppPtr> list;
    if (u.query.empty()) {
        std::unordered_map<std::wstring, AppPtr> byId;
        for (auto& a : all) byId.emplace(a->id, a);
        // Apps in a folder aren't in the grid; the folder is, as an App of its own.
        std::unordered_set<std::wstring> inFolder;
        for (auto& d : u.folders) {
            AppPtr& fa = u.folderApps[d.id];
            if (!fa) {
                fa = std::make_shared<App>();
                fa->id = d.id;
                fa->folder = true;
            }
            fa->name = d.name;
            fa->lower = Lower(d.name);
            fa->kids.clear();
            for (auto& id : d.items) {
                inFolder.insert(id);
                auto it = byId.find(id);
                if (it != byId.end() && !u.hidden.count(id)) fa->kids.push_back(it->second);
            }
            if (!fa->kids.empty()) list.push_back(fa);
        }
        for (auto& a : all) {
            if (!u.hidden.count(a->id) && !inFolder.count(a->id)) list.push_back(a);
        }
        std::unordered_map<std::wstring, size_t> rank;
        for (size_t i = 0; i < u.order.size(); i++) rank.emplace(u.order[i], i);
        std::stable_sort(list.begin(), list.end(), [&](AppPtr const& a, AppPtr const& b) {
            auto ra = rank.find(a->id), rb = rank.find(b->id);
            bool ha = ra != rank.end(), hb = rb != rank.end();
            if (ha && hb) return ra->second < rb->second;
            if (ha != hb) return ha;  // apps that are new go last
            return CompareNames(a->name, b->name) < 0;
        });
    } else {
        // Searching looks at every app, folders or not.
        for (auto& a : all) {
            if (!u.hidden.count(a->id)) list.push_back(a);
        }
        std::wstring q = Lower(u.query);
        list.erase(std::remove_if(list.begin(), list.end(),
                                  [&](AppPtr const& a) {
                                      return a->lower.find(q) == std::wstring::npos;
                                  }),
                   list.end());
        std::stable_sort(list.begin(), list.end(), [&](AppPtr const& a, AppPtr const& b) {
            bool pa = a->lower.compare(0, q.size(), q) == 0;
            bool pb = b->lower.compare(0, q.size(), q) == 0;
            if (pa != pb) return pa;
            return CompareNames(a->name, b->name) < 0;
        });
    }
    u.shown = std::move(list);
    u.pages = std::max(1, (int)((u.shown.size() + u.perPage - 1) / u.perPage));
    u.page = std::clamp(u.page, 0, u.pages - 1);
    if (u.sel >= (int)u.shown.size()) u.sel = (int)u.shown.size() - 1;

    // An open folder that's gone (or empty) closes; one that changed is laid out again.
    if (u.fv.app) {
        if (FindDef(u, u.fv.app->id) && !u.fv.app->kids.empty()) LayoutFolder(u);
        else u.fv = FolderView{};
    }
}

void Relayout(Ui& u) {
    float s = u.s, W = (float)u.W, H = (float)u.H;
    u.cols = g_lpColumns;
    u.rows = g_lpRows;
    u.perPage = u.cols * u.rows;
    u.fieldW = std::clamp(W * 0.15f, 200.0f * s, 300.0f * s);
    u.fieldH = 30.0f * s;
    u.fieldY = std::max(24.0f * s, H * 0.045f);
    u.fieldX = (W - u.fieldW) / 2;
    u.dotsY = std::min(H * 0.885f, H - u.dockReserve - 18.0f * s);
    float top = u.fieldY + u.fieldH + std::max(28.0f * s, H * 0.045f);
    float bottom = u.dotsY - std::max(22.0f * s, H * 0.03f);
    u.gx = W * 0.085f;
    float gw = W * 0.83f;
    u.cellW = gw / u.cols;
    u.cellH = std::max(40.0f * s, (bottom - top) / u.rows);
    u.gy = top;
    u.labelH = 13.0f * s * 1.6f;
    float byWidth = u.cellW * 0.52f;
    float byHeight = (u.cellH - u.labelH - 14.0f * s) * 0.78f;
    u.icon = std::max(24.0f * s, std::min(byWidth, byHeight) * g_lpIconSize / 100.0f);
}

// Where item `i` goes: its icon's center x (page by page) and its top.
void CellPos(Ui& u, int i, float& x, float& y) {
    int pg = i / u.perPage, k = i % u.perPage;
    int col = k % u.cols, row = k / u.cols;
    x = u.gx + (col + 0.5f) * u.cellW + pg * (float)u.W;
    float block = u.icon + 8.0f * u.s + (g_lpShowNames ? u.labelH : 0);
    y = u.gy + row * u.cellH + (u.cellH - block) / 2;
}

// Where item `i` of the open folder goes: its icon's center x and its top.
void FolderCellPos(Ui& u, int i, float& x, float& y) {
    FolderView& f = u.fv;
    int col = i % f.cols, row = i / f.cols;
    x = f.gx + (col + 0.5f) * f.cw;
    float block = (u.icon + 8.0f * u.s + (g_lpShowNames ? u.labelH : 0)) * f.scale;
    y = f.gy + row * f.ch + (f.ch - block) / 2;
}

// The panel an open folder shows its apps on: centered above the dock, with its
// name on top. If there are too many apps for the screen, everything shrinks.
void LayoutFolder(Ui& u) {
    FolderView& f = u.fv;
    if (!f.app) return;
    float s = u.s, W = (float)u.W, H = (float)u.H;
    int n = std::max(1, (int)f.app->kids.size());
    f.cols = n <= 1 ? 1 : n <= 4 ? 2 : n <= 9 ? 3 : n <= 16 ? 4 : n <= 25 ? 5 : 6;
    f.rows = (n + f.cols - 1) / f.cols;
    float cw = std::max(u.icon * 1.5f, 96.0f * s);
    float chh = u.icon + 8.0f * s + (g_lpShowNames ? u.labelH : 0) + 30.0f * s;
    float padX = 36.0f * s, titleH = 70.0f * s, padB = 22.0f * s;
    float w = std::max(f.cols * cw + 2 * padX, 340.0f * s);
    float h = titleH + f.rows * chh + padB;
    float availH = H - u.dockReserve - 40.0f * s;
    float sc = std::min({1.0f, W * 0.84f / w, availH * 0.92f / h});
    f.scale = sc;
    f.cw = cw * sc;
    f.ch = chh * sc;
    float pw = w * sc, ph = h * sc;
    float cx = W / 2, cy = (H - u.dockReserve) * 0.5f;
    f.panel = {cx - pw / 2, cy - ph / 2, cx + pw / 2, cy + ph / 2};
    float margin = 24.0f * s * sc, top = f.panel.top + 16.0f * s * sc;
    f.title = {f.panel.left + margin, top, f.panel.right - margin, top + 44.0f * s * sc};
    f.gx = f.panel.left + (pw - f.cols * f.cw) / 2;
    f.gy = f.panel.top + titleH * sc;
}

// ---- Drawing ----

void EnsureBitmap(Ui& u, App& a) {
    if (a.pickEntry >= 0) {
        // A catalog icon's pixels are filled in by worker threads.
        if (a.bitmap) return;
        std::lock_guard lock(g_pickLock);
        if (!a.bitmap && !a.pixels.empty()) {
            MakeBitmap(u, a.pixels.data(), a.w, a.h, a.bitmap.put());
        }
        return;
    }
    if (!a.bitmap && !a.pixels.empty()) MakeBitmap(u, a.pixels.data(), a.w, a.h, a.bitmap.put());
}

// A quarter-size copy of an icon: the small previews on a folder look much cleaner
// from it than from the full-size icon shrunk by a lot.
void EnsureMini(Ui& u, App& a) {
    if (a.mini || a.pixels.empty() || a.w < 8 || a.h < 8) return;
    int w = a.w / 4, h = a.h / 4;
    std::vector<BYTE> px((size_t)w * h * 4);
    for (int y = 0; y < h; y++) {
        for (int x = 0; x < w; x++) {
            int sum[4] = {0, 0, 0, 0};
            for (int j = 0; j < 4; j++) {
                for (int i = 0; i < 4; i++) {
                    BYTE const* p = &a.pixels[((size_t)(y * 4 + j) * a.w + (x * 4 + i)) * 4];
                    for (int c = 0; c < 4; c++) sum[c] += p[c];
                }
            }
            BYTE* o = &px[((size_t)y * w + x) * 4];
            for (int c = 0; c < 4; c++) o[c] = (BYTE)(sum[c] / 16);
        }
    }
    MakeBitmap(u, px.data(), w, h, a.mini.put());
}

// Makes the bitmaps for icons that don't have one yet, at most `budget` of them.
// Returns how many it made. Done ahead of time so that nothing is made while the
// window is opening or being swiped.
D2D1_MATRIX_3X2_F RotationAbout(float cx, float cy, float angle) {
    float co = std::cos(angle), si = std::sin(angle);
    D2D1_MATRIX_3X2_F m;
    m._11 = co;
    m._12 = si;
    m._21 = -si;
    m._22 = co;
    m._31 = cx - (cx * co - cy * si);
    m._32 = cy - (cx * si + cy * co);
    return m;
}

D2D1_MATRIX_3X2_F Identity() {
    D2D1_MATRIX_3X2_F m;
    m._11 = 1;
    m._12 = 0;
    m._21 = 0;
    m._22 = 1;
    m._31 = 0;
    m._32 = 0;
    return m;
}

void BadgeCenter(Ui& u, App const& a, float& x, float& y) {
    x = a.x - u.pageOffset * u.W - u.icon / 2 + 3.0f * u.s;
    y = a.y + 3.0f * u.s;
}

// A folder's icon: a rounded plate with up to nine of its apps on it, small.
void DrawFolderGlyph(Ui& u, App& f, D2D1_RECT_F const& r, float alpha) {
    float size = r.right - r.left, rad = size * 0.23f;
    D2D1_ROUNDED_RECT rr{r, rad, rad};
    u.rt->FillRoundedRectangle(&rr, Brush(u, 1, 1, 1, 0.26f * alpha));
    u.rt->DrawRoundedRectangle(&rr, Brush(u, 1, 1, 1, 0.38f * alpha), 1.0f, nullptr);
    float pad = size * 0.11f, cell = (size - 2 * pad) / 3.0f, sz = cell * 0.9f;
    int n = std::min((int)f.kids.size(), 9);
    for (int i = 0; i < n; i++) {
        App& k = *f.kids[i];
        EnsureMini(u, k);
        const int row = i / 3;
        float cx = r.left + pad + (i % 3 + 0.5f) * cell;
        float cy = r.top + pad + (static_cast<float>(row) + 0.5f) * cell;
        D2D1_RECT_F kr{cx - sz / 2, cy - sz / 2, cx + sz / 2, cy + sz / 2};
        ID2D1Bitmap* bmp = k.mini.get();
        if (!bmp) {
            EnsureBitmap(u, k);
            bmp = k.bitmap.get();
        }
        if (bmp) {
            u.rt->DrawBitmap(bmp, &kr, alpha, D2D1_BITMAP_INTERPOLATION_MODE_LINEAR, nullptr);
        } else {
            D2D1_ROUNDED_RECT kk{kr, 4.0f * u.s, 4.0f * u.s};
            u.rt->FillRoundedRectangle(&kk, Brush(u, 1, 1, 1, 0.2f * alpha));
        }
    }
}

// `k` shrinks the icon (for a folder that has to fit the screen), `still` keeps
// it from jiggling or showing the remove badge (inside a folder).
void DrawItem(Ui& u, App& a, int index, float cx, float top, float scaleItem, float e, float g,
              bool dragged, float k = 1.0f, bool still = false, float lift = 0.0f) {
    float s = u.s, W = (float)u.W, H = (float)u.H;
    if (cx < -u.cellW || cx > W + u.cellW) return;
    float mx = W / 2, my = H / 2;
    float x = mx + (cx - mx) * g;
    float yTop = my + (top - my) * g;
    float icon = u.icon * k, labelH = u.labelH * k;
    float size = icon * g * scaleItem;
    float ccx = x, ccy = yTop + icon * g / 2 - lift * g;
    float half = size / 2;
    float alpha = e * (dragged ? 0.9f : 1.0f);
    if (u.down && !u.dragging && !u.swiping && u.downItem == index && !u.edit) alpha *= 0.85f;

    if (u.sel == index) {
        float bw = std::max(icon * 1.4f, 70.0f * s) * g, bt = yTop - 8.0f * s * g;
        float bb = yTop + (icon + 8.0f * s + (g_lpShowNames ? labelH : 0) + 6.0f * s) * g;
        D2D1_ROUNDED_RECT rr{{ccx - bw / 2, bt, ccx + bw / 2, bb}, 14.0f * s, 14.0f * s};
        u.rt->FillRoundedRectangle(&rr, Brush(u, 1, 1, 1, 0.18f * e));
    }

    bool jiggle = u.edit && !dragged && !still;
    if (jiggle) {
        float t = (float)(GetTickCount64() % 100000) / 1000.0f;
        D2D1_MATRIX_3X2_F m = RotationAbout(ccx, ccy, std::sin(t * 22.0f + index * 1.7f) * 0.04f);
        u.rt->SetTransform(&m);
    }

    D2D1_RECT_F ir{ccx - half, ccy - half, ccx + half, ccy + half};
    if (a.folder) {
        DrawFolderGlyph(u, a, ir, alpha);
    } else {
        EnsureBitmap(u, a);
        if (a.bitmap) {
            u.rt->DrawBitmap(a.bitmap.get(), &ir, alpha, D2D1_BITMAP_INTERPOLATION_MODE_LINEAR,
                             nullptr);
        } else {
            D2D1_ROUNDED_RECT rr{ir, 12.0f * s, 12.0f * s};
            u.rt->FillRoundedRectangle(&rr, Brush(u, 1, 1, 1, 0.2f * alpha));
        }
    }

    if (g_lpShowNames) {
        float lw = u.cellW * 0.92f * g * k;
        float ly = yTop + (icon + 8.0f * s) * g;
        D2D1_RECT_F lr{ccx - lw / 2, ly, ccx + lw / 2, ly + labelH * g};
        D2D1_RECT_F shadow{lr.left, lr.top + 1.0f * s, lr.right, lr.bottom + 1.0f * s};
        u.rt->DrawText(a.name.c_str(), (UINT32)a.name.size(), u.labelFmt.get(), &shadow,
                       Brush(u, 0, 0, 0, 0.55f * alpha), D2D1_DRAW_TEXT_OPTIONS_NONE,
                       DWRITE_MEASURING_MODE_NATURAL);
        u.rt->DrawText(a.name.c_str(), (UINT32)a.name.size(), u.labelFmt.get(), &lr,
                       Brush(u, 1, 1, 1, 0.96f * alpha), D2D1_DRAW_TEXT_OPTIONS_NONE,
                       DWRITE_MEASURING_MODE_NATURAL);
    }

    if (u.edit && !dragged && !still && !a.folder) {
        float bx = ccx - half + 3.0f * s, by = ccy - half + 3.0f * s, r = 9.0f * s;
        D2D1_ELLIPSE el{{bx, by}, r, r};
        u.rt->FillEllipse(&el, Brush(u, 0.32f, 0.32f, 0.35f, 0.95f * e));
        float kk = r * 0.38f;
        ID2D1SolidColorBrush* w = Brush(u, 1, 1, 1, e);
        u.rt->DrawLine(D2D1_POINT_2F{bx - kk, by - kk}, D2D1_POINT_2F{bx + kk, by + kk}, w, 1.6f * s,
                       nullptr);
        u.rt->DrawLine(D2D1_POINT_2F{bx - kk, by + kk}, D2D1_POINT_2F{bx + kk, by - kk}, w, 1.6f * s,
                       nullptr);
    }
    if (jiggle) {
        D2D1_MATRIX_3X2_F id = Identity();
        u.rt->SetTransform(&id);
    }
}

void DrawPill(Ui& u, D2D1_RECT_F const& r, PCWSTR text, float e) {
    D2D1_ROUNDED_RECT rr{r, (r.bottom - r.top) / 2, (r.bottom - r.top) / 2};
    u.rt->FillRoundedRectangle(&rr, Brush(u, 1, 1, 1, 0.2f * e));
    u.rt->DrawText(text, (UINT32)wcslen(text), u.pillFmt.get(), &r, Brush(u, 1, 1, 1, e),
                   D2D1_DRAW_TEXT_OPTIONS_NONE, DWRITE_MEASURING_MODE_NATURAL);
}

void DrawSearch(Ui& u, float e, float g) {
    if (!g_lpShowSearch && u.query.empty()) return;
    float s = u.s, mx = u.W / 2.0f, my = u.H / 2.0f;
    float fx = mx + (u.fieldX - mx) * g, fy = my + (u.fieldY - my) * g;
    float fw = u.fieldW * g, fh = u.fieldH * g;
    D2D1_ROUNDED_RECT rr{{fx, fy, fx + fw, fy + fh}, fh / 2, fh / 2};
    u.rt->FillRoundedRectangle(&rr, Brush(u, 1, 1, 1, 0.16f * e));
    u.rt->DrawRoundedRectangle(&rr, Brush(u, 1, 1, 1, 0.28f * e), 1.0f, nullptr);

    float ix = fx + 17.0f * s * g, iy = fy + fh / 2 - 1.0f * s, r = 5.0f * s * g;
    ID2D1SolidColorBrush* b = Brush(u, 1, 1, 1, 0.75f * e);
    D2D1_ELLIPSE el{{ix, iy}, r, r};
    u.rt->DrawEllipse(&el, b, 1.6f * s, nullptr);
    u.rt->DrawLine(D2D1_POINT_2F{ix + r * 0.72f, iy + r * 0.72f},
                   D2D1_POINT_2F{ix + r * 0.72f + 4.0f * s, iy + r * 0.72f + 4.0f * s}, b,
                   1.6f * s, nullptr);

    D2D1_RECT_F tr{fx + 32.0f * s * g, fy, fx + fw - 12.0f * s * g, fy + fh};
    if (u.query.empty()) {
        u.rt->DrawText(L"Search", 6, u.fieldFmt.get(), &tr, Brush(u, 1, 1, 1, 0.55f * e),
                       D2D1_DRAW_TEXT_OPTIONS_NONE, DWRITE_MEASURING_MODE_NATURAL);
    } else {
        u.rt->DrawText(u.query.c_str(), (UINT32)u.query.size(), u.fieldFmt.get(), &tr,
                       Brush(u, 1, 1, 1, e), D2D1_DRAW_TEXT_OPTIONS_NONE,
                       DWRITE_MEASURING_MODE_NATURAL);
    }
    if (u.caret) {
        float cx = tr.left + TextWidth(u, u.fieldFmt.get(), u.query) + 1.0f * s;
        cx = std::min(cx, tr.right);
        u.rt->DrawLine(D2D1_POINT_2F{cx, fy + fh * 0.25f}, D2D1_POINT_2F{cx, fy + fh * 0.75f},
                       Brush(u, 1, 1, 1, 0.9f * e), 1.2f * s, nullptr);
    }
}

// The open folder: the grid dims, and a panel grows out of the folder's icon.
void DrawFolderOverlay(Ui& u, float e) {
    FolderView& f = u.fv;
    if (!f.app) return;
    float fe = Ease(f.t);
    if (fe <= 0.001f) return;
    float s = u.s, W = (float)u.W, H = (float)u.H;
    D2D1_RECT_F full{0, 0, W, H};
    // Replace the sharp Launchpad grid with the snapshot captured just before
    // the folder opened, then dim it slightly behind the folder panel.
    if (u.folderBlur) {
        u.rt->DrawBitmap(u.folderBlur.get(), &full, fe * e,
                         D2D1_BITMAP_INTERPOLATION_MODE_LINEAR, nullptr);
    }
    u.rt->FillRectangle(&full, Brush(u, 0, 0, 0, 0.32f * fe * e));

    // Everything below is drawn where it ends up, and this moves it: it starts small,
    // at the folder's icon.
    float pcx = (f.panel.left + f.panel.right) / 2, pcy = (f.panel.top + f.panel.bottom) / 2;
    float sc = 0.2f + 0.8f * fe;
    D2D1_MATRIX_3X2_F m = Identity();
    m._11 = sc;
    m._22 = sc;
    m._31 = pcx + (f.origin.x - pcx) * (1.0f - fe) - sc * pcx;
    m._32 = pcy + (f.origin.y - pcy) * (1.0f - fe) - sc * pcy;
    u.rt->SetTransform(&m);

    float a = fe * e;
    float rad = 34.0f * s * f.scale;
    D2D1_ROUNDED_RECT rr{f.panel, rad, rad};
    u.rt->FillRoundedRectangle(&rr, Brush(u, 0.10f, 0.11f, 0.14f, 0.55f * a));
    u.rt->FillRoundedRectangle(&rr, Brush(u, 1, 1, 1, 0.12f * a));
    u.rt->DrawRoundedRectangle(&rr, Brush(u, 1, 1, 1, 0.22f * a), 1.0f, nullptr);

    std::wstring const& name = f.renaming ? f.edit : f.app->name;
    float tcx = (f.title.left + f.title.right) / 2;
    if (f.renaming) {
        float tw = TextWidth(u, u.titleFmt.get(), name);
        float hw = std::max(tw / 2 + 18.0f * s, 60.0f * s);
        D2D1_ROUNDED_RECT fr{{tcx - hw, f.title.top + 2.0f * s, tcx + hw, f.title.bottom - 2.0f * s},
                             8.0f * s, 8.0f * s};
        u.rt->FillRoundedRectangle(&fr, Brush(u, 1, 1, 1, 0.14f * a));
    }
    u.rt->DrawText(name.c_str(), (UINT32)name.size(), u.titleFmt.get(), &f.title,
                   Brush(u, 1, 1, 1, a), D2D1_DRAW_TEXT_OPTIONS_NONE,
                   DWRITE_MEASURING_MODE_NATURAL);
    if (f.renaming && u.caret) {
        float cx = tcx + TextWidth(u, u.titleFmt.get(), name) / 2 + 2.0f * s;
        u.rt->DrawLine(D2D1_POINT_2F{cx, f.title.top + 9.0f * s},
                       D2D1_POINT_2F{cx, f.title.bottom - 9.0f * s}, Brush(u, 1, 1, 1, 0.9f * a),
                       1.4f * s, nullptr);
    }

    int n = (int)f.app->kids.size();
    // Draw magnified folder icons last so they appear above their neighbors.
    for (int pass = 0; pass < 2; pass++) {
        for (int i = 0; i < n; i++) {
            if (i == f.dragIdx) continue;
            App& kid = *f.app->kids[i];
            if ((kid.hover > 1.01f) != (pass == 1)) continue;
            float ka = a * ((u.down && !f.dragging && u.downInFolder && f.downItem == i)
                                ? 0.72f
                                : 1.0f);
            float lift = (kid.hover - 1.0f) * u.icon * f.scale * 0.6f;
            DrawItem(u, kid, -2, kid.x, kid.y, kid.hover, ka, 1.0f, false, f.scale, true, lift);
        }
    }
    if (f.dragging && f.dragIdx >= 0 && f.dragIdx < n) {
        DrawItem(u, *f.app->kids[f.dragIdx], -2, f.dragX, f.dragY, 1.1f, a, 1.0f, true, f.scale,
                 true);
    }
    D2D1_MATRIX_3X2_F id = Identity();
    u.rt->SetTransform(&id);
}

D2D1_RECT_F PowerButtonRect(Ui const& u) {
    float s=u.s,cx=(float)u.W-58.0f*s,cy=u.fieldY+u.fieldH*0.5f,r=17.0f*s;
    return {cx-r,cy-r,cx+r,cy+r};
}
bool HitPower(Ui const& u,float x,float y) {
    D2D1_RECT_F r=PowerButtonRect(u);
    return x>=r.left&&x<=r.right&&y>=r.top&&y<=r.bottom;
}
void DrawPowerButton(Ui& u,float e) {
    D2D1_RECT_F r=PowerButtonRect(u);
    float cx=(r.left+r.right)*0.5f,cy=(r.top+r.bottom)*0.5f,rad=8.0f*u.s;
    if(HitPower(u,u.ptrX,u.ptrY)&&u.ptrIn) {
        D2D1_ROUNDED_RECT h{{r.left-3*u.s,r.top-3*u.s,r.right+3*u.s,r.bottom+3*u.s},12*u.s,12*u.s};
        u.rt->FillRoundedRectangle(&h,Brush(u,1,1,1,0.14f*e));
    }
    ID2D1SolidColorBrush* b=Brush(u,1,1,1,0.92f*e);
    D2D1_ELLIPSE ring{{cx,cy+1.5f*u.s},rad,rad};
    u.rt->DrawEllipse(&ring,b,2.0f*u.s,nullptr);
    u.rt->DrawLine({cx,cy-10.0f*u.s},{cx,cy+1.5f*u.s},b,2.2f*u.s,nullptr);
}

void DrawContent(Ui& u, float e) {
    if (e <= 0.001f) return;
    float s = u.s, W = (float)u.W, H = (float)u.H;
    float g = 1.0f + 0.07f * (1.0f - e);  // grows into place as it opens

    DrawSearch(u, e, g);
    DrawPowerButton(u, e);
    if (u.picking) {
        DispatchVisiblePickIcons(u);
        PCWSTR title = u.pickApplying   ? L"Setting the Icon..."
                       : u.pickSetFailed ? L"Couldn't Set the Icon"
                                         : L"Choose an Icon";
        D2D1_RECT_F tr{40.0f * s, 8.0f * s, W - 40.0f * s, 8.0f * s + 30.0f * s};
        u.rt->DrawText(title, (UINT32)wcslen(title), u.titleFmt.get(), &tr,
                       Brush(u, 1, 1, 1, 0.95f * e), D2D1_DRAW_TEXT_OPTIONS_NONE,
                       DWRITE_MEASURING_MODE_NATURAL);
    }

    int n = (int)u.shown.size();
    // The icons that are magnified are drawn last, over their neighbors.
    for (int pass = 0; pass < 2; pass++) {
        for (int i = 0; i < n; i++) {
            if (i == u.dragIdx) continue;
            App& a = *u.shown[i];
            if ((a.hover > 1.01f) != (pass == 1)) continue;
            float grow = 1.0f;
            if (!u.mergeId.empty() && a.id == u.mergeId) {
                // The dragged icon is over this one: a plate shows that it would make
                // (or join) a folder, and gets stronger when holding it longer will do it.
                grow = u.mergeReady ? 1.16f : 1.06f;
                float hs = u.icon * 1.32f, hx = a.x - u.pageOffset * W, hy = a.y + u.icon / 2;
                D2D1_ROUNDED_RECT rr{{hx - hs / 2, hy - hs / 2, hx + hs / 2, hy + hs / 2},
                                     hs * 0.24f, hs * 0.24f};
                u.rt->FillRoundedRectangle(&rr,
                                           Brush(u, 1, 1, 1, (u.mergeReady ? 0.30f : 0.16f) * e));
            }
            float size = grow * a.hover * a.press;
            if (g_clickAnim && !u.launchedId.empty() && a.id == u.launchedId) {
                size *= 1.0f + 0.45f * (1.0f - e);  // the opened app zooms as everything fades
            }
            // A magnified icon grows mostly upward, so its name stays clear of it.
            DrawItem(u, a, i, a.x - u.pageOffset * W, a.y, size, e, g, false, 1.0f, false,
                     (a.hover - 1.0f) * u.icon * 0.6f);
        }
    }
    if (u.dragIdx >= 0 && u.dragIdx < n) {
        DrawItem(u, *u.shown[u.dragIdx], u.dragIdx, u.dragX, u.dragY, 1.1f, e, g, true);
    }

    if (n == 0) {
        PCWSTR msg;
        if (u.picking) {
            msg = u.pickFailed ? L"Couldn't load the icon catalog"
                               : (u.pickLoading || !u.pickReady) ? L"Loading icons..."
                                                                 : L"No Results";
        } else {
            msg = u.query.empty() ? (g_scanned ? L"No apps" : L"Loading apps...") : L"No Results";
        }
        D2D1_RECT_F r{0, H * 0.4f, W, H * 0.4f + 40.0f * s};
        u.rt->DrawText(msg, (UINT32)wcslen(msg), u.bigFmt.get(), &r, Brush(u, 1, 1, 1, 0.8f * e),
                       D2D1_DRAW_TEXT_OPTIONS_NONE, DWRITE_MEASURING_MODE_NATURAL);
    }

    if (u.pages > 1) {
        float spacing = 18.0f * s;
        for (int p = 0; p < u.pages; p++) {
            float cx = W / 2 + (p - (u.pages - 1) / 2.0f) * spacing;
            float closeness = 1.0f - std::min(1.0f, std::fabs((float)p - u.pageOffset));
            D2D1_ELLIPSE el{{cx, u.dotsY}, 4.0f * s, 4.0f * s};
            u.rt->FillEllipse(&el, Brush(u, 1, 1, 1, (0.35f + 0.6f * closeness) * e));
        }
    }

    if (u.edit) {
        u.addBtn = {24.0f * s, 24.0f * s, 24.0f * s + 96.0f * s, 24.0f * s + 30.0f * s};
        u.doneBtn = {W - 24.0f * s - 80.0f * s, 24.0f * s, W - 24.0f * s, 24.0f * s + 30.0f * s};
        DrawPill(u, u.addBtn, L"+ Add App", e);
        DrawPill(u, u.doneBtn, L"Done", e);
    }

    DrawFolderOverlay(u, e);  // last: over everything else
}

void Render(Ui& u) {
    if (!u.rt) return;
    float e = Ease(u.openT);
    u.needRender = false;
    u.rt->BeginDraw();
    D2D1_RECT_F full{0, 0, (float)u.W, (float)u.H};
    if (u.bgSharp) {
        u.rt->DrawBitmap(u.bgSharp.get(), &full, 1.0f, D2D1_BITMAP_INTERPOLATION_MODE_LINEAR,
                         nullptr);
    }
    if (u.bgBlur) {
        u.rt->DrawBitmap(u.bgBlur.get(), &full, e, D2D1_BITMAP_INTERPOLATION_MODE_LINEAR, nullptr);
    }
    DrawContent(u, e);
    if (u.rt->EndDraw() == kRecreateTarget) {
        u.rt = nullptr;  // the graphics device went away; Tick closes the window
    }
}

void Activate_(HWND hwnd);

// ---- Changing the layout ----

// Makes `order` match what's on screen now. Apps that aren't shown (hidden, or in a
// folder) keep their place at the end.
void BakeOrder(Ui& u) {
    std::vector<std::wstring> ids;
    std::unordered_set<std::wstring> seen;
    for (auto& a : u.shown) {
        ids.push_back(a->id);
        seen.insert(a->id);
    }
    for (auto& id : u.order) {
        if (!seen.count(id)) ids.push_back(id);
    }
    u.order = ids;
}

void PersistLayout(Ui& u) {
    SaveList(L"lp_order", u.order);
    SaveFolders(u.folders);
}

void SaveOrder(Ui& u) {
    BakeOrder(u);
    PersistLayout(u);
}

void SaveHidden(Ui& u) {
    SaveList(L"lp_hidden", std::vector<std::wstring>(u.hidden.begin(), u.hidden.end()));
}

// A folder with fewer than two apps goes away; the app left takes its place.
// `order` must be up to date (BakeOrder) when this is called.
void NormalizeFolders(Ui& u) {
    for (size_t i = 0; i < u.folders.size();) {
        if (u.folders[i].items.size() >= 2) {
            i++;
            continue;
        }
        std::wstring folderId = u.folders[i].id;
        std::wstring kid = u.folders[i].items.empty() ? std::wstring() : u.folders[i].items[0];
        if (!kid.empty()) u.order.erase(std::remove(u.order.begin(), u.order.end(), kid), u.order.end());
        auto it = std::find(u.order.begin(), u.order.end(), folderId);
        if (it != u.order.end()) {
            if (!kid.empty()) *it = kid;
            else u.order.erase(it);
        } else if (!kid.empty()) {
            u.order.push_back(kid);
        }
        u.folderApps.erase(folderId);
        u.folders.erase(u.folders.begin() + i);
    }
}

std::wstring NewFolderId(Ui& u) {
    for (ULONGLONG n = GetTickCount64();; n++) {
        std::wstring id = L"folder:" + std::to_wstring(n);
        if (!FindDef(u, id)) return id;
    }
}

void HideAppPtr(Ui& u, AppPtr a) {
    if (!a || a->folder) return;
    u.hidden.insert(a->id);
    SaveHidden(u);
    if (a->custom) {
        auto custom = LoadList(L"lp_custom");
        custom.erase(std::remove(custom.begin(), custom.end(), a->id), custom.end());
        SaveList(L"lp_custom", custom);
    }
    bool wasInFolder = false;
    for (auto& d : u.folders) {
        auto it = std::remove(d.items.begin(), d.items.end(), a->id);
        if (it != d.items.end()) {
            d.items.erase(it, d.items.end());
            wasInFolder = true;
        }
    }
    if (wasInFolder) {
        BakeOrder(u);
        NormalizeFolders(u);
        PersistLayout(u);
    }
    BuildShown(u);
    u.needRender = true;
}

void HideApp(Ui& u, int index) {
    if (index < 0 || index >= (int)u.shown.size()) return;
    AppPtr a = u.shown[index];
    HideAppPtr(u, a);
}

void ResetLayoutNow() {
    SaveList(L"lp_order", {});
    SaveList(L"lp_hidden", {});
    SaveList(L"lp_folders", {});
    if (g_ui) {
        g_ui->order.clear();
        g_ui->hidden.clear();
        g_ui->folders.clear();
        g_ui->folderApps.clear();
        g_ui->fv = FolderView{};
        g_ui->page = 0;
        BuildShown(*g_ui);
        g_ui->needRender = true;
    }
}

// ---- Folders ----

// Drops the app at `src` onto the item at `dst`: into that folder, or into a new
// folder made of the two.
void MergeInto(Ui& u, int src, int dst) {
    int n = (int)u.shown.size();
    if (src < 0 || dst < 0 || src >= n || dst >= n || src == dst) return;
    AppPtr a = u.shown[src], target = u.shown[dst];
    if (a->folder) return;
    BakeOrder(u);
    std::wstring folderId;
    if (target->folder) {
        FolderDef* d = FindDef(u, target->id);
        if (!d) return;
        d->items.push_back(a->id);
        folderId = d->id;
    } else {
        FolderDef d;
        d.id = NewFolderId(u);
        d.name = L"Folder";
        d.items = {target->id, a->id};
        folderId = d.id;
        u.folders.push_back(d);
        for (auto& id : u.order) {
            if (id == target->id) id = folderId;  // the folder takes its place
        }
    }
    u.order.erase(std::remove(u.order.begin(), u.order.end(), a->id), u.order.end());
    PersistLayout(u);
    float tx = target->x, ty = target->y;
    BuildShown(u);
    auto it = u.folderApps.find(folderId);
    if (it != u.folderApps.end() && !it->second->placed) {
        it->second->x = tx;  // a new folder appears where the icon was
        it->second->y = ty;
        it->second->placed = true;
    }
    u.needRender = true;
}

void OpenFolder(Ui& u, int index) {
    if (index < 0 || index >= (int)u.shown.size() || !u.shown[index]->folder) return;
    AppPtr fa = u.shown[index];
    // Capture before changing the folder state, while the normal Launchpad grid
    // is still what the user sees on screen.
    if (!BuildFolderBackdrop(u)) {
        u.folderBlur = nullptr;
        Wh_Log(L"[launchpad] folder background blur capture failed");
    }
    FolderView& f = u.fv;
    f = FolderView{};
    f.app = fa;
    f.origin = {fa->x - u.pageOffset * u.W, fa->y + u.icon / 2};
    LayoutFolder(u);
    for (int i = 0; i < (int)fa->kids.size(); i++) {
        App& k = *fa->kids[i];
        FolderCellPos(u, i, k.x, k.y);
        k.hover = 1.0f;
        k.press = 1.0f;
        k.pressV = 0.0f;
        k.placed = true;
    }
    u.sel = -1;
    u.needRender = true;
}

void StartRename(Ui& u) {
    FolderView& f = u.fv;
    if (!f.app || f.closing) return;
    f.renaming = true;
    f.edit = f.app->name;
    u.needRender = true;
}

void CommitRename(Ui& u) {
    FolderView& f = u.fv;
    if (!f.app || !f.renaming) return;
    f.renaming = false;
    std::wstring name = f.edit;
    while (!name.empty() && iswspace(name.back())) name.pop_back();
    while (!name.empty() && iswspace(name.front())) name.erase(name.begin());
    if (name.empty()) return;
    if (FolderDef* d = FindDef(u, f.app->id)) {
        d->name = name;
        f.app->name = name;
        f.app->lower = Lower(name);
        PersistLayout(u);
    }
    u.needRender = true;
}

void CloseFolder(Ui& u) {
    FolderView& f = u.fv;
    if (!f.app || f.closing) return;
    CommitRename(u);
    f.closing = true;
    f.dragging = false;
    f.dragIdx = -1;
    u.needRender = true;
}

// Writes the order of the apps in the open folder back to its definition.
void SyncFolder(Ui& u) {
    FolderView& f = u.fv;
    if (!f.app) return;
    if (FolderDef* d = FindDef(u, f.app->id)) {
        d->items.clear();
        for (auto& k : f.app->kids) d->items.push_back(k->id);
        PersistLayout(u);
    }
}

// Takes an app out of the open folder; it goes into the grid right after the folder
// (which closes, and goes away if that leaves it with one app).
void TakeOutOfFolder(Ui& u, AppPtr a, float dropX, float dropY) {
    FolderView& f = u.fv;
    if (!f.app || !a) return;
    FolderDef* d = FindDef(u, f.app->id);
    if (!d) return;
    std::wstring folderId = d->id;
    d->items.erase(std::remove(d->items.begin(), d->items.end(), a->id), d->items.end());
    BakeOrder(u);
    u.order.erase(std::remove(u.order.begin(), u.order.end(), a->id), u.order.end());
    auto it = std::find(u.order.begin(), u.order.end(), folderId);
    u.order.insert(it == u.order.end() ? u.order.end() : it + 1, a->id);
    NormalizeFolders(u);  // `d` may be gone after this
    PersistLayout(u);
    a->x = dropX + u.pageOffset * u.W;  // glides from where it was dropped
    a->y = dropY;
    a->placed = true;
    CloseFolder(u);
    BuildShown(u);
    u.needRender = true;
}

// Breaks a folder up: its apps go back into the grid, where the folder was.
void DisbandFolder(Ui& u, std::wstring folderId) {
    FolderDef* d = FindDef(u, folderId);
    if (!d) return;
    std::vector<std::wstring> items = d->items;
    BakeOrder(u);
    for (auto& id : items) u.order.erase(std::remove(u.order.begin(), u.order.end(), id), u.order.end());
    auto it = std::find(u.order.begin(), u.order.end(), folderId);
    size_t pos = it == u.order.end() ? u.order.size() : (size_t)(it - u.order.begin());
    if (it != u.order.end()) u.order.erase(it);
    u.order.insert(u.order.begin() + pos, items.begin(), items.end());
    u.folders.erase(std::remove_if(u.folders.begin(), u.folders.end(),
                                   [&](FolderDef const& x) { return x.id == folderId; }),
                    u.folders.end());
    u.folderApps.erase(folderId);
    if (u.fv.app && u.fv.app->id == folderId) u.fv = FolderView{};
    PersistLayout(u);
    BuildShown(u);
    u.needRender = true;
}

// Adds shortcuts to apps, files or folders.
void AddCustom(std::vector<std::wstring> const& paths) {
    auto custom = LoadList(L"lp_custom");
    auto hidden = LoadList(L"lp_hidden");
    for (auto& raw : paths) {
        std::wstring p = CleanPath(raw);
        if (p.empty()) continue;
        if (std::find(custom.begin(), custom.end(), p) == custom.end()) custom.push_back(p);
        hidden.erase(std::remove(hidden.begin(), hidden.end(), p), hidden.end());
    }
    SaveList(L"lp_custom", custom);
    SaveList(L"lp_hidden", hidden);
    if (g_ui) g_ui->hidden = std::unordered_set<std::wstring>(hidden.begin(), hidden.end());
    ScanSoon();
}

std::vector<std::wstring> PickApps(HWND owner) {
    std::vector<std::wstring> out;
    winrt::com_ptr<IFileOpenDialog> dlg;
    if (FAILED(CoCreateInstance(__uuidof(FileOpenDialog), nullptr, CLSCTX_INPROC_SERVER,
                                IID_PPV_ARGS(dlg.put())))) {
        return out;
    }
    DWORD opts = 0;
    dlg->GetOptions(&opts);
    dlg->SetOptions(opts | FOS_FORCEFILESYSTEM | FOS_ALLOWMULTISELECT | FOS_PATHMUSTEXIST |
                    FOS_FILEMUSTEXIST);
    COMDLG_FILTERSPEC filters[] = {
        {L"Apps and shortcuts", L"*.exe;*.lnk;*.url;*.bat;*.cmd;*.appref-ms"},
        {L"All files", L"*.*"}};
    dlg->SetFileTypes(ARRAYSIZE(filters), filters);
    dlg->SetTitle(L"Add to Launchpad");
    if (FAILED(dlg->Show(owner))) return out;
    winrt::com_ptr<IShellItemArray> results;
    DWORD count = 0;
    if (FAILED(dlg->GetResults(results.put())) || FAILED(results->GetCount(&count))) return out;
    for (DWORD i = 0; i < count; i++) {
        winrt::com_ptr<IShellItem> item;
        if (SUCCEEDED(results->GetItemAt(i, item.put()))) {
            std::wstring path = ItemString(item.get(), SIGDN_FILESYSPATH);
            if (!path.empty()) out.push_back(path);
        }
    }
    return out;
}

// The file dialog is shown on a thread of its own, not on the taskbar's (which would
// freeze the dock while it's open), and with Launchpad hidden: Launchpad is above
// everything, and would cover the dialog, and nothing could then be clicked.
PTP_WORK g_pickWork = nullptr;
std::atomic<bool> g_picking = false;
bool g_pickReopen = false;
[[clang::no_destroy]] std::vector<std::wstring> g_pickedPaths;  // under g_lock

void CALLBACK PickCallback(PTP_CALLBACK_INSTANCE, PVOID, PTP_WORK) {
    HRESULT co = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    std::vector<std::wstring> paths;
    try {
        // An invisible window that's on top owns the dialog, which puts it in front.
        HWND owner = CreateWindowExW(WS_EX_TOPMOST | WS_EX_TOOLWINDOW, L"STATIC", L"", WS_POPUP,
                                     0, 0, 0, 0, nullptr, nullptr, ModuleInstance(), nullptr);
        if (owner) {
            ShowWindow(owner, SW_SHOWNOACTIVATE);
            SetForegroundWindow(owner);
        }
        paths = PickApps(owner);
        if (owner) DestroyWindow(owner);
    } catch (...) {
        Wh_Log(L"[launchpad] the file dialog failed");
    }
    {
        std::lock_guard lock(g_lock);
        g_pickedPaths = std::move(paths);
    }
    if (SUCCEEDED(co)) CoUninitialize();
    g_picking = false;
    if (HWND w = g_modWindow) PostMessage(w, kAddDoneMessage, 0, 0);
}

void Close(bool immediate);  // below

void AddAppDialog() {
    if (!g_pickWork || g_unloading || g_picking.exchange(true)) return;
    g_pickReopen = g_ui && g_ui->visible;
    if (g_pickReopen) {
        g_ui->busy = false;
        Close(true);
    }
    SubmitThreadpoolWork(g_pickWork);
}

// ---- Icon picker: replacing an app's Launchpad icon from the online catalog ----
// "Change Icon..." turns the grid into the catalog's own grid, with the same
// search field (prefilled with the app's name), magnification, paging and
// keyboard controls. The catalog's icons load on worker threads as their page
// comes into view; clicking one saves it for the app and returns to the app
// grid with the new icon.

void SetQuery(Ui& u, std::wstring q);

void PrunePickIcons(Ui& u);

void ClearPickApps(Ui& u) {
    for (auto& a : u.pickApps) {
        if (a) {
            a->bitmap = nullptr;
            a->mini = nullptr;
        }
    }
    u.pickApps.clear();
}

// The picker's grid: the catalog entries matching the query, in WACOS's order.
void PickBuild(Ui& u) {
    std::vector<AppPtr> list;
    {
        std::lock_guard lock(g_pickLock);
        if (!g_catalog.icons.empty()) {
            if (u.pickApps.size() < g_catalog.icons.size()) {
                u.pickApps.resize(g_catalog.icons.size());
            }
            std::vector<int> matches = SearchCatalog(g_catalog, u.query);
            list.reserve(matches.size());
            for (int idx : matches) {
                size_t i = (size_t)idx;
                AppPtr& slot = u.pickApps[i];
                if (!slot) {
                    IconEntry const& e = g_catalog.icons[i];
                    slot = std::make_shared<App>();
                    slot->id = L"pick:" + e.id;
                    slot->name = e.name;
                    slot->lower = e.lowerName;
                    slot->custom = true;
                    slot->pickEntry = idx;
                }
                list.push_back(slot);
            }
        }
    }
    u.shown = std::move(list);
    u.pages = std::max(1, ((int)u.shown.size() + u.perPage - 1) / u.perPage);
    u.page = std::clamp(u.page, 0, u.pages - 1);
    if (u.sel >= (int)u.shown.size()) u.sel = (int)u.shown.size() - 1;
    for (int i = 0; i < (int)u.shown.size(); i++) {
        App& a = *u.shown[i];
        CellPos(u, i, a.x, a.y);
        a.placed = true;
    }
    PrunePickIcons(u);
}

// Lets go of the icons of pages far from the one on screen, so browsing the
// catalog doesn't keep hundreds of icons in memory. They stay in the disk
// cache and are read again when the user comes back to them.
void PrunePickIcons(Ui& u) {
    int n = (int)u.shown.size();
    int keepFrom = u.page * u.perPage, keepTo = std::min(n, (u.page + 2) * u.perPage);
    std::lock_guard lock(g_pickLock);
    for (size_t i = 0; i < u.pickApps.size(); i++) {
        AppPtr& slot = u.pickApps[i];
        if (!slot || slot->pickState == 0 || slot.use_count() > 1) continue;
        bool keep = false;
        for (int k = keepFrom; k < keepTo; k++) {
            if (u.shown[k]->pickEntry == (int)i) {
                keep = true;
                break;
            }
        }
        if (keep) continue;
        slot->bitmap = nullptr;
        slot->pixels.clear();
        slot->pixels.shrink_to_fit();
        slot->w = slot->h = 0;
        slot->pickState = 0;
    }
}

void EndIconPicker(Ui& u) {
    u.picking = false;
    u.pickAppId.clear();
    u.pickApplying = false;
    u.pickApplyEntry = -1;
    u.pickReady = false;
    u.pickLoading = false;
    u.pickFailed = false;
    u.pickSetFailed = false;
    u.pickGeneration++;
    g_pickGen = u.pickGeneration;
    ClearPickApps(u);
    u.needRender = true;
}

// Back to the app grid, with the search cleared.
void CancelIconPicker(Ui& u) {
    EndIconPicker(u);
    SetQuery(u, L"");
}

void BeginIconPicker(Ui& u, AppPtr app) {
    if (!u.visible || !app || app->folder) return;
    if (u.picking) ClearPickApps(u);
    u.picking = true;
    u.pickAppId = app->id;
    u.pickGeneration++;
    g_pickGen = u.pickGeneration;
    u.pickApplying = false;
    u.pickApplyEntry = -1;
    u.pickSetFailed = false;
    u.fv = FolderView{};
    u.edit = false;
    u.dragging = u.swiping = u.touching = false;
    u.mergeId.clear();
    u.mergeReady = false;
    u.page = 0;
    u.pageOffset = 0;
    u.pageVel = 0;
    {
        std::lock_guard lock(g_pickLock);
        u.pickReady = !g_catalog.icons.empty();
    }
    u.pickFailed = false;
    u.pickLoading = !u.pickReady;
    if (!u.pickReady) {
        bool expected = false;
        if (g_catalogLoading.compare_exchange_strong(expected, true)) {
            if (!TrySubmitThreadpoolCallback(CatalogLoadProc, nullptr, nullptr)) {
                g_catalogLoading = false;
            }
        }
    }
    SetQuery(u, app->name);  // fills the picker grid (empty until the catalog loads)
    u.needRender = true;
    WakeFrameLoop(u);
}

// Starts fetching the catalog icon for one entry, if nobody has yet.
void RequestPickIcon(Ui& u, int entry) {
    PickIconJob* job = nullptr;
    {
        std::lock_guard lock(g_pickLock);
        if (entry < 0 || entry >= (int)g_catalog.icons.size() ||
            entry >= (int)u.pickApps.size()) {
            return;
        }
        AppPtr a = u.pickApps[entry];
        if (!a || a->pickState != 0) return;
        a->pickState = 1;
        IconEntry const& e = g_catalog.icons[entry];
        job = new PickIconJob();
        job->entry = entry;
        job->generation = u.pickGeneration;
        job->key = e.id;
        job->url = e.iconUrl.empty() ? e.thumbUrl : e.iconUrl;
        job->app = a;
    }
    if (!TrySubmitThreadpoolCallback(PickIconJobProc, job, nullptr)) {
        std::lock_guard lock(g_pickLock);
        job->app->pickState = 0;
        delete job;
    }
}

// Asks for the icons of what's on screen (and of the next page, ready for
// swiping). Only these are downloaded and kept.
void DispatchVisiblePickIcons(Ui& u) {
    int n = (int)u.shown.size();
    if (n <= 0) return;
    int from = u.page * u.perPage;
    int to = std::min(n, (u.page + 2) * u.perPage);
    for (int i = from; i < to; i++) {
        int entry = u.shown[i]->pickEntry;
        if (entry >= 0) RequestPickIcon(u, entry);
    }
}

// The chosen entry's icon is fetched (or taken from the cache), saved for the
// app and set on it.
void ApplyPick(Ui& u, int index) {
    if (!u.picking || u.pickApplying || u.pickFailed) return;
    if (index < 0 || index >= (int)u.shown.size()) return;
    int entry = u.shown[index]->pickEntry;
    if (entry < 0) return;
    PickApplyJob* job = nullptr;
    {
        std::lock_guard lock(g_pickLock);
        if (entry >= (int)g_catalog.icons.size() || entry >= (int)u.pickApps.size() ||
            !u.pickApps[entry]) {
            return;
        }
        IconEntry const& e = g_catalog.icons[entry];
        job = new PickApplyJob();
        job->entry = entry;
        job->generation = u.pickGeneration;
        job->key = e.id;
        job->url = e.iconUrl.empty() ? e.thumbUrl : e.iconUrl;
        job->appId = u.pickAppId;
        job->source = u.pickApps[entry];
    }
    if (!TrySubmitThreadpoolCallback(PickApplyJobProc, job, nullptr)) {
        delete job;
        return;
    }
    u.pickApplying = true;
    u.pickApplyEntry = entry;
    u.pickSetFailed = false;
    u.needRender = true;
    WakeFrameLoop(u);
}

// On the taskbar's thread: the catalog has loaded (or failed to).
void CatalogDone(bool ok) {
    Ui* u = g_ui;
    if (!u || !u->visible || !u->picking) return;
    u->pickLoading = false;
    if (ok) {
        u->pickReady = true;
        u->pickFailed = false;
        PickBuild(*u);
    } else {
        u->pickReady = false;
        u->pickFailed = true;
        u->shown.clear();
        u->pages = 1;
        u->page = 0;
        u->sel = -1;
    }
    u->needRender = true;
    WakeFrameLoop(*u);
}

void PickIconReady(int entry, int gen) {
    Ui* u = g_ui;
    if (!u || !u->visible || !u->picking || gen != u->pickGeneration) return;
    if (entry < 0 || entry >= (int)u->pickApps.size() || !u->pickApps[entry]) return;
    if (u->rt) EnsureBitmap(*u, *u->pickApps[entry]);
    u->needRender = true;
    WakeFrameLoop(*u);
}

void ApplyPickDone(int entry, int gen) {
    Ui* u = g_ui;
    if (!u || !u->visible || !u->picking || gen != u->pickGeneration) return;
    u->pickApplying = false;
    u->pickApplyEntry = -1;
    std::wstring appId = u->pickAppId;
    std::vector<BYTE> px;
    int w = 0, h = 0;
    bool ok = false;
    {
        std::lock_guard lock(g_pickLock);
        if (entry >= 0 && entry < (int)u->pickApps.size() && u->pickApps[entry]) {
            AppPtr& src = u->pickApps[entry];
            if (src->pickApply == 1 && !src->pixels.empty()) {
                px = src->pixels;
                w = src->w;
                h = src->h;
                ok = true;
            }
        }
    }
    if (!ok) {
        Wh_Log(L"[launchpad] the chosen icon could not be set");
        u->pickSetFailed = true;
        u->needRender = true;
        WakeFrameLoop(*u);
        return;
    }
    {
        std::lock_guard lock(g_lock);
        for (auto& a : g_apps) {
            if (a->id != appId) continue;
            a->bitmap = nullptr;
            a->mini = nullptr;
            a->pixels = px;
            a->w = w;
            a->h = h;
            a->iconSource = 2;
            a->packPending = false;
        }
    }
    EndIconPicker(*u);
    ReapplyDockIcons();
    SetQuery(*u, L"");
    u->needRender = true;
    WakeFrameLoop(*u);
}

// Loads the icon `app` should show right now: the one the user picked, else
// its macOS icon from the pack (when the automatic icons are on and the app
// isn't set to keep its Windows icon), else Windows' own.
void RefreshAppIcon(AppPtr app) {
    if (!app || app->folder) return;
    std::vector<BYTE> px;
    int w = 0, h = 0, source = 0;
    bool pendingPack = false;
    auto iconMap = LoadIconMap();
    auto iconIt = iconMap.find(app->id);
    if (iconIt != iconMap.end()) {
        std::vector<BYTE> bytes;
        if (ReadFileBytes(iconIt->second, bytes, kMaxIconBytes) &&
            DecodeImageBytes(bytes.data(), bytes.size(), 512, px, w, h)) {
            source = 2;
        }
    }
    if (!source && g_lpAutoIcons && !IsPackOff(app->id)) {
        PackIcon packIcon;
        if (PackLookupLoaded(app->name, app->launch, packIcon)) {
            if (LoadPackIconPixels(packIcon, px, w, h, false)) {
                source = 1;
            } else {
                // Not on disk yet: fetched in the background, and swapped in
                // by RefreshPendingPackIcons when it arrives.
                DockIconQueue(&packIcon);
                pendingPack = true;
            }
        }
    }
    if (!source) {
        winrt::com_ptr<IShellItem> item;
        if (FAILED(SHCreateItemFromParsingName(app->launch.c_str(), nullptr,
                                               IID_PPV_ARGS(item.put())))) {
            return;
        }
        App fresh;
        if (!GrabIcon(item.get(), fresh)) return;
        px = std::move(fresh.pixels);
        w = fresh.w;
        h = fresh.h;
        source = 0;
    }
    {
        std::lock_guard lock(g_lock);
        for (auto& a : g_apps) {
            if (a->id != app->id) continue;
            a->bitmap = nullptr;
            a->mini = nullptr;
            a->pixels = px;
            a->w = w;
            a->h = h;
            a->iconSource = pendingPack ? 1 : source;
            a->packPending = pendingPack;
        }
    }
    ReapplyDockIcons();
}

// Forgets the icon the user picked: the app goes back to its automatic macOS
// icon from the pack, or to Windows' own when the pack has none.
void ResetAppIcon(AppPtr app) {
    if (!app || app->folder) return;
    ClearCustomIcon(app->id);
    RefreshAppIcon(app);
}

// The pack icons that were still being downloaded when the app list was made:
// the dock job has just finished fetching, so put the ones that arrived on
// their apps.
void RefreshPendingPackIcons() {
    if (!g_lpAutoIcons) return;
    bool changed = false;
    for (auto& a : Apps()) {
        if (!a || a->folder) continue;
        bool pending;
        std::wstring name, launch;
        {
            std::lock_guard lock(g_lock);  // packPending is rewritten under the lock
            pending = a->packPending;
            name = a->name;
            launch = a->launch;
        }
        if (!pending) continue;
        PackIcon pack;
        if (!PackLookupLoaded(name, launch, pack)) continue;
        std::vector<BYTE> px;
        int w = 0, h = 0;
        if (!LoadPackIconPixels(pack, px, w, h, false)) continue;
        {
            std::lock_guard lock(g_lock);
            if (!a->packPending) continue;  // changed meanwhile (a pick, a refresh)
            a->bitmap = nullptr;
            a->mini = nullptr;
            a->pixels = std::move(px);
            a->w = w;
            a->h = h;
            a->iconSource = 1;
            a->packPending = false;
        }
        changed = true;
    }
    if (changed) {
        if (Ui* u = g_ui) {
            u->needRender = true;
            WakeFrameLoop(*u);
        }
    }
}

// ---- Opening and closing ----

// Hides the window but keeps its render target; app textures are released below
// and only the first page is rebuilt before the next opening.
void Hide(Ui& u) {
    if (!u.visible) return;
    u.visible = false;  // first: hiding the window deactivates it
    u.closing = false;
    VSyncPause();
    u.frameLoop = false;
    KillTimer(u.hwnd, kFrameTimer);
    KillTimer(u.hwnd, kIdleTimer);
    if (u.down) {
        u.down = false;
        ReleaseCapture();
    }
    ShowWindow(u.hwnd, SW_HIDE);

    // Keep the CPU-side icon pixels for fast reconstruction, but release the
    // per-app Direct2D textures while Launchpad is closed. The next opening
    // recreates only the first page before showing it.
    auto apps = Apps();
    for (auto& app : apps) {
        app->bitmap = nullptr;
        app->mini = nullptr;
    }
    auto releaseFolderPreviews = [](AppPtr const& app) {
        if (!app || !app->folder) return;
        for (auto& kid : app->kids) {
            kid->bitmap = nullptr;
            kid->mini = nullptr;
        }
    };
    for (auto& app : u.shown) releaseFolderPreviews(app);
    for (auto& entry : u.folderApps) releaseFolderPreviews(entry.second);

    u.dragging = u.swiping = u.touching = u.downInFolder = u.downPower = false;
    u.dragIdx = u.downItem = u.downBadge = -1;
    u.mergeId.clear();
    u.mergeReady = false;
    u.hoverKey = kNoHover;
    u.ptrIn = false;
    u.launchedId.clear();
    u.edit = false;
    if (u.picking || !u.pickApps.empty()) {
        u.picking = false;
        u.pickAppId.clear();
        u.pickApplying = false;
        u.pickApplyEntry = -1;
        u.pickReady = false;
        u.pickLoading = false;
        u.pickFailed = false;
        u.pickSetFailed = false;
        u.pickGeneration++;
        g_pickGen = u.pickGeneration;
        ClearPickApps(u);
    }
    u.openT = 0;
    u.query.clear();
    u.sel = -1;
    u.fv = FolderView{};
    u.folderBlur = nullptr;
    u.bgSharp = nullptr;  // the screenshots are big; the next opening takes new ones
    u.bgBlur = nullptr;
}

void Close(bool immediate) {
    Ui* u = g_ui;
    if (!u || !u->visible || u->closing || u->busy) return;
    // Start revealing the dock alongside Launchpad's closing animation, not
    // after Hide() runs. This prevents two consecutive slide animations.
    // Match the remaining close time, including a close requested while
    // Launchpad is still partway through its opening animation.
    SetLaunchpadOpen(false, immediate ? 0.0f : u->openT * 0.8f);
    u->closing = true;
    u->needRender = true;
    WakeFrameLoop(*u);
    if (u->down) {
        u->down = false;
        ReleaseCapture();
    }
    if (immediate || g_lpAnimMs == 0) Hide(*u);
}

void LaunchApp(Ui& u, App const& app) {
    std::wstring cmd = app.launch;
    QueueShellJob([cmd] {
        ShellExecuteW(nullptr, L"open", cmd.c_str(), nullptr, nullptr, SW_SHOWNORMAL);
    });
    if (g_lpCloseOnLaunch) {
        if (g_clickAnim) u.launchedId = app.id;
        Close(false);
    }
}

void Launch(Ui& u, int index) {
    if (index < 0 || index >= (int)u.shown.size()) return;
    if (u.shown[index]->folder) {
        OpenFolder(u, index);
        return;
    }
    LaunchApp(u, *u.shown[index]);
}

void GoPage(Ui& u, int p) {
    p = std::clamp(p, 0, u.pages - 1);
    if (p != u.page) {
        u.page = p;
        u.needRender = true;
        if (u.picking) PrunePickIcons(u);
    }
}

// Moves the keyboard selection, and the page to follow it.
void MoveSel(Ui& u, int delta) {
    int n = (int)u.shown.size();
    if (!n) return;
    int next = u.sel < 0 ? u.page * u.perPage : u.sel + delta;
    u.sel = std::clamp(next, 0, n - 1);
    GoPage(u, u.sel / u.perPage);
    u.needRender = true;
}

void SetQuery(Ui& u, std::wstring q) {
    u.query = std::move(q);
    u.page = 0;
    u.sel = u.query.empty() ? -1 : 0;
    if (u.picking) PickBuild(u);
    else BuildShown(u);
    u.needRender = true;
}

// ---- Hit testing ----

int HitItem(Ui& u, float mx, float my) {
    float s = u.s;
    for (int i = (int)u.shown.size() - 1; i >= 0; --i) {
        if (i == u.dragIdx) continue;
        App& a = *u.shown[i];
        float cx = a.x - u.pageOffset * u.W;
        if (cx < -u.cellW || cx > u.W + u.cellW) continue;
        float hw = std::max(u.icon * 0.62f, 40.0f * s);
        float top = a.y - 6.0f * s;
        float bottom = a.y + u.icon + 8.0f * s + (g_lpShowNames ? u.labelH : 0) + 4.0f * s;
        if (mx >= cx - hw && mx <= cx + hw && my >= top && my <= bottom) return i;
    }
    return -1;
}

int HitBadge(Ui& u, float mx, float my) {
    if (!u.edit) return -1;
    for (int i = (int)u.shown.size() - 1; i >= 0; --i) {
        if (u.shown[i]->folder) continue;
        float bx, by;
        BadgeCenter(u, *u.shown[i], bx, by);
        if (std::hypot(mx - bx, my - by) <= 12.0f * u.s) return i;
    }
    return -1;
}

int HitDot(Ui& u, float mx, float my) {
    if (u.pages <= 1) return -1;
    float spacing = 18.0f * u.s;
    for (int p = 0; p < u.pages; p++) {
        float cx = u.W / 2.0f + (p - (u.pages - 1) / 2.0f) * spacing;
        if (std::fabs(mx - cx) <= 9.0f * u.s && std::fabs(my - u.dotsY) <= 12.0f * u.s) return p;
    }
    return -1;
}

bool InRect(D2D1_RECT_F const& r, float x, float y) {
    return x >= r.left && x <= r.right && y >= r.top && y <= r.bottom;
}

bool OnSearchField(Ui& u, float x, float y) {
    return x >= u.fieldX && x <= u.fieldX + u.fieldW && y >= u.fieldY &&
           y <= u.fieldY + u.fieldH;
}

enum : UINT { kPowerSleep=0x7101,kPowerHibernate,kPowerLock,kPowerSignOut,kPowerRestart,kPowerShutDown };
void EnableShutdownPrivilege() {
    HANDLE token=nullptr;
    if(!OpenProcessToken(GetCurrentProcess(),TOKEN_ADJUST_PRIVILEGES|TOKEN_QUERY,&token)) return;
    TOKEN_PRIVILEGES tp{}; tp.PrivilegeCount=1;
    LookupPrivilegeValueW(nullptr,SE_SHUTDOWN_NAME,&tp.Privileges[0].Luid);
    tp.Privileges[0].Attributes=SE_PRIVILEGE_ENABLED;
    AdjustTokenPrivileges(token,FALSE,&tp,sizeof(tp),nullptr,nullptr);
    CloseHandle(token);
}
void RunPowerCommand(UINT command) {
    QueueShellJob([command] {
        switch(command) {
            case kPowerSleep: SetSuspendState(FALSE,FALSE,FALSE); break;
            case kPowerHibernate: SetSuspendState(TRUE,FALSE,FALSE); break;
            case kPowerLock: LockWorkStation(); break;
            case kPowerSignOut: ExitWindowsEx(EWX_LOGOFF,SHTDN_REASON_MAJOR_OTHER); break;
            case kPowerRestart: EnableShutdownPrivilege(); ExitWindowsEx(EWX_REBOOT,SHTDN_REASON_MAJOR_OTHER); break;
            case kPowerShutDown: EnableShutdownPrivilege(); ExitWindowsEx(EWX_SHUTDOWN,SHTDN_REASON_MAJOR_OTHER); break;
        }
    });
}
void ShowPowerMenu(Ui& u) {
    HMENU m=CreatePopupMenu(); if(!m) return;
    AppendMenuW(m,MF_STRING,kPowerSleep,L"Sleep");
    AppendMenuW(m,MF_STRING,kPowerHibernate,L"Hibernate");
    AppendMenuW(m,MF_STRING,kPowerLock,L"Lock");
    AppendMenuW(m,MF_STRING,kPowerSignOut,L"Sign out");
    AppendMenuW(m,MF_SEPARATOR,0,nullptr);
    AppendMenuW(m,MF_STRING,kPowerRestart,L"Restart");
    AppendMenuW(m,MF_STRING,kPowerShutDown,L"Shut down");
    D2D1_RECT_F r=PowerButtonRect(u);
    POINT p{(LONG)((r.left+r.right)*0.5f),(LONG)((r.top+r.bottom)*0.5f)};
    ClientToScreen(u.hwnd,&p);
    u.busy = true;
    SetForegroundWindow(u.hwnd);
    UINT cmd=TrackPopupMenu(m,TPM_RETURNCMD|TPM_NONOTIFY|TPM_RIGHTBUTTON,p.x,p.y,0,u.hwnd,nullptr);
    DestroyMenu(m);
    u.busy = false;
    Close(true);
    if(cmd) RunPowerCommand(cmd);
}


// The app of the open folder at this point.
int FolderHit(Ui& u, float mx, float my) {
    FolderView& f = u.fv;
    if (!f.app) return -1;
    float s = u.s;
    for (int i = (int)f.app->kids.size() - 1; i >= 0; --i) {
        if (i == f.dragIdx) continue;
        App& a = *f.app->kids[i];
        float hw = std::max(u.icon * 0.62f, 40.0f * s) * f.scale;
        float top = a.y - 6.0f * s;
        float bottom = a.y + (u.icon + 8.0f * s + (g_lpShowNames ? u.labelH : 0)) * f.scale + 4.0f * s;
        if (mx >= a.x - hw && mx <= a.x + hw && my >= top && my <= bottom) return i;
    }
    return -1;
}

bool FolderOpen(Ui& u) {
    return u.fv.app && !u.fv.closing;
}

// ---- Mouse ----

constexpr float kSwipePageUnits = 700.0f;  // wheel units for a swipe across one page

void FolderDown(Ui& u, float x, float y) {
    SetCapture(u.hwnd);
    u.down = true;
    u.downInFolder = true;
    u.dragging = u.swiping = u.suppressClick = false;
    u.downPt = {(LONG)x, (LONG)y};
    u.downTime = GetTickCount64();
    u.downItem = -1;
    u.downBadge = -1;
    u.fv.downItem = FolderHit(u, x, y);
    u.needRender = true;
}

void FolderMove(Ui& u, float x, float y) {
    FolderView& f = u.fv;
    if (!f.app) return;
    float dist = (float)std::hypot(x - u.downPt.x, y - u.downPt.y);
    if (!f.dragging && f.downItem >= 0 && f.downItem < (int)f.app->kids.size() &&
        dist > 8.0f * u.s) {
        App& a = *f.app->kids[f.downItem];
        f.dragging = true;
        f.dragIdx = f.downItem;
        f.grabDx = a.x - x;
        f.grabDy = a.y - y;
    }
    if (!f.dragging) return;
    f.dragX = x + f.grabDx;
    f.dragY = y + f.grabDy;
    u.needRender = true;
    if (InRect(f.panel, x, y)) {  // rearranging inside the folder
        int n = (int)f.app->kids.size();
        int col = std::clamp((int)std::floor((x - f.gx) / f.cw), 0, f.cols - 1);
        int row = std::clamp((int)std::floor((y - f.gy) / f.ch), 0, f.rows - 1);
        int target = std::clamp(row * f.cols + col, 0, n - 1);
        if (target != f.dragIdx) {
            AppPtr a = f.app->kids[f.dragIdx];
            f.app->kids.erase(f.app->kids.begin() + f.dragIdx);
            f.app->kids.insert(f.app->kids.begin() + target, a);
            f.dragIdx = target;
        }
    }
}

void FolderUp(Ui& u, float x, float y) {
    FolderView& f = u.fv;
    if (!f.app) return;
    if (f.dragging) {
        int idx = f.dragIdx;
        f.dragging = false;
        f.dragIdx = -1;
        if (idx < 0 || idx >= (int)f.app->kids.size()) return;
        AppPtr a = f.app->kids[idx];
        if (!InRect(f.panel, x, y)) {
            TakeOutOfFolder(u, a, f.dragX, f.dragY);  // `f` may be reset by this
        } else {
            a->x = f.dragX;  // glides into its place
            a->y = f.dragY;
            SyncFolder(u);
        }
        return;
    }
    int item = FolderHit(u, x, y);
    int downItem = f.downItem;
    f.downItem = -1;
    if (downItem >= 0 && item == downItem && item < (int)f.app->kids.size()) {
        AppPtr a = f.app->kids[item];
        LaunchApp(u, *a);
        return;
    }
    if (InRect(f.title, x, y)) StartRename(u);
    else if (!InRect(f.panel, x, y)) CloseFolder(u);
    else if (f.renaming) CommitRename(u);
}

// While an icon is dragged: moves it to the cell the pointer is on after a moment,
// or, if the pointer rests on the middle of another icon, gets ready to make a folder.
void UpdateDragTarget(Ui& u, ULONGLONG now, bool force) {
    int n = (int)u.shown.size();
    if (!u.dragging || u.dragIdx < 0 || u.dragIdx >= n) return;
    int cur = (int)std::lround(u.pageOffset);
    if (std::fabs(u.pageOffset - cur) >= 0.05f) {
        u.mergeId.clear();
        u.mergeReady = false;
        u.hoverKey = kNoHover;
        return;
    }
    float x = u.dragPtX, y = u.dragPtY;
    int col = std::clamp((int)std::floor((x - u.gx) / u.cellW), 0, u.cols - 1);
    int row = std::clamp((int)std::floor((y - u.gy) / u.cellH), 0, u.rows - 1);
    int raw = cur * u.perPage + row * u.cols + col;
    int cell = std::clamp(raw, 0, n - 1);

    std::wstring over;
    if (raw >= 0 && raw < n && raw != u.dragIdx && !u.shown[u.dragIdx]->folder) {
        float cx, cy;
        CellPos(u, raw, cx, cy);
        cx -= cur * (float)u.W;
        if (std::fabs(x - cx) <= u.icon * 0.42f && std::fabs(y - (cy + u.icon / 2)) <= u.icon * 0.46f) {
            over = u.shown[raw]->id;
        }
    }
    int key = over.empty() ? cell : -2 - raw;
    if (key != u.hoverKey) {
        u.hoverKey = key;
        u.hoverSince = now;
        u.mergeId = over;
        u.mergeReady = false;
        u.needRender = true;
    }
    if (!over.empty()) {
        if (!u.mergeReady && now - u.hoverSince > 380) {
            u.mergeReady = true;
            u.needRender = true;
        }
    } else if (cell != u.dragIdx && (force || now - u.hoverSince > 90)) {
        AppPtr a = u.shown[u.dragIdx];
        u.shown.erase(u.shown.begin() + u.dragIdx);
        u.shown.insert(u.shown.begin() + cell, a);
        u.dragIdx = cell;
    }
}

void OnDown(Ui& u, float x, float y) {
    if (HitPower(u, x, y)) {
        SetCapture(u.hwnd);
        u.down = true;
        u.downInFolder = false;
        u.downPower = true;
        u.dragging = u.swiping = u.suppressClick = false;
        u.touching = false;
        u.downPt = {(LONG)x, (LONG)y};
        u.downTime = GetTickCount64();
        u.downItem = u.downBadge = -1;
        u.needRender = true;
        return;
    }
    if (FolderOpen(u)) {
        FolderDown(u, x, y);
        return;
    }
    SetCapture(u.hwnd);
    u.down = true;
    u.downInFolder = false;
    u.downPower = HitPower(u, x, y);
    u.dragging = u.swiping = u.suppressClick = false;
    u.touching = false;
    u.downPt = {(LONG)x, (LONG)y};
    u.downTime = GetTickCount64();
    u.downBadge = HitBadge(u, x, y);
    u.downItem = u.downBadge >= 0 ? -1 : HitItem(u, x, y);
    u.needRender = true;
}

void OnMove(Ui& u, float x, float y) {
    if (!u.down) return;
    if (u.downInFolder) {
        FolderMove(u, x, y);
        return;
    }
    float dist = (float)std::hypot(x - u.downPt.x, y - u.downPt.y);
    if (!u.dragging && !u.swiping && dist > 8.0f * u.s) {
        if (u.downItem >= 0 && u.query.empty() && !u.picking) {
            App& a = *u.shown[u.downItem];
            u.dragging = true;
            u.dragIdx = u.downItem;
            u.grabDx = (a.x - u.pageOffset * u.W) - x;
            u.grabDy = a.y - y;
            u.mergeId.clear();
            u.mergeReady = false;
            u.hoverKey = kNoHover;
        } else if (u.downBadge < 0 && u.pages > 1) {
            u.swiping = true;
            u.swipeBase = u.pageOffset;
        }
    }
    if (u.swiping) {
        u.pageOffset = std::clamp(u.swipeBase - (x - u.downPt.x) / u.W, -0.3f, u.pages - 0.7f);
        u.pageVel = 0;
        u.needRender = true;
    }
    if (u.dragging) {
        u.dragX = x + u.grabDx;
        u.dragY = y + u.grabDy;
        u.dragPtX = x;
        u.dragPtY = y;
        u.needRender = true;
        UpdateDragTarget(u, GetTickCount64(), false);
    }
}

void OnUp(Ui& u, float x, float y) {
    if (!u.down) return;
    u.down = false;
    ReleaseCapture();
    u.needRender = true;
    if (u.downInFolder) {
        u.downInFolder = false;
        FolderUp(u, x, y);
        return;
    }
    if (u.dragging) {
        UpdateDragTarget(u, GetTickCount64(), true);  // settle where it was let go
        int idx = u.dragIdx;
        int dst = -1;
        if (u.mergeReady && !u.mergeId.empty()) {
            for (int i = 0; i < (int)u.shown.size(); i++) {
                if (i != idx && u.shown[i]->id == u.mergeId) {
                    dst = i;
                    break;
                }
            }
        }
        u.dragging = false;
        u.dragIdx = -1;
        u.edgeSince = 0;
        u.mergeId.clear();
        u.mergeReady = false;
        u.hoverKey = kNoHover;
        if (idx >= 0 && idx < (int)u.shown.size()) {
            if (dst >= 0) {
                MergeInto(u, idx, dst);
                return;
            }
            App& a = *u.shown[idx];
            a.x = u.dragX + u.pageOffset * u.W;  // glides into its place from here
            a.y = u.dragY;
            SaveOrder(u);
        }
        return;
    }
    if (u.swiping) {
        u.swiping = false;
        float d = (x - u.downPt.x) / u.W;
        int p = u.page;
        if (d < -0.1f) p = u.page + 1;
        else if (d > 0.1f) p = u.page - 1;
        GoPage(u, p);
        return;
    }
    if (u.suppressClick) return;
    bool wasPower=u.downPower; u.downPower=false;
    if(wasPower&&HitPower(u,x,y)){ShowPowerMenu(u);return;}
    int badge = HitBadge(u, x, y);
    if (u.downBadge >= 0 && badge == u.downBadge) {
        HideApp(u, badge);
        return;
    }
    int item = HitItem(u, x, y);
    if (u.downItem >= 0 && item == u.downItem) {
        if (u.picking) {
            ApplyPick(u, item);
            return;
        }
        if (u.shown[item]->folder || !u.edit) Launch(u, item);
        return;
    }
    if (u.edit && InRect(u.addBtn, x, y)) {
        PostMessage(g_modWindow, kAddMessage, 0, 0);
        return;
    }
    if (u.edit && InRect(u.doneBtn, x, y)) {
        u.edit = false;
        return;
    }
    int dot = HitDot(u, x, y);
    if (dot >= 0) {
        GoPage(u, dot);
        return;
    }
    if (u.downItem < 0 && !OnSearchField(u, x, y)) {
        if (u.picking) {
            // A click beside the grid stays in the picker (Esc leaves it).
        } else if (u.edit) {
            u.edit = false;
        } else if (g_lpCloseOnClickOutside) {
            Close(false);
        }
    }
}

enum {
    kCmdOpen = 1,
    kCmdHide,
    kCmdAdd,
    kCmdEdit,
    kCmdReset,
    kCmdRename,
    kCmdDisband,
    kCmdTakeOut,
    kCmdChangeIcon,
    kCmdResetIcon,
    kCmdUseWindowsIcon,
    kCmdUseMacIcon
};

void OnContext(Ui& u, float x, float y) {
    if (u.picking) return;
    bool inFolder = FolderOpen(u);
    int item = inFolder ? FolderHit(u, x, y) : HitItem(u, x, y);
    AppPtr app;
    if (item >= 0) app = inFolder ? u.fv.app->kids[item] : u.shown[item];
    HMENU m = CreatePopupMenu();
    if (!m) return;
    if (inFolder) {
        if (app) {
            AppendMenuW(m, MF_STRING, kCmdOpen, L"Open");
            AppendMenuW(m, MF_STRING, kCmdTakeOut, L"Remove from Folder");
            AppendMenuW(m, MF_STRING, kCmdHide, L"Hide from Launchpad");
            AppendMenuW(m, MF_STRING, kCmdChangeIcon, L"Change Icon...");
            if (HasCustomIcon(app->id)) AppendMenuW(m, MF_STRING, kCmdResetIcon, L"Reset Icon");
            if (app->iconSource == 1) {
                AppendMenuW(m, MF_STRING, kCmdUseWindowsIcon, L"Use Windows Icon");
            }
            if (IsPackOff(app->id)) AppendMenuW(m, MF_STRING, kCmdUseMacIcon, L"Use macOS Icon");
            AppendMenuW(m, MF_SEPARATOR, 0, nullptr);
        }
        AppendMenuW(m, MF_STRING, kCmdRename, L"Rename Folder");
        AppendMenuW(m, MF_STRING, kCmdDisband, L"Disband Folder");
    } else {
        if (app) {
            AppendMenuW(m, MF_STRING, kCmdOpen, app->folder ? L"Open Folder" : L"Open");
            if (app->folder) {
                AppendMenuW(m, MF_STRING, kCmdRename, L"Rename Folder");
                AppendMenuW(m, MF_STRING, kCmdDisband, L"Disband Folder");
            } else {
                AppendMenuW(m, MF_STRING, kCmdHide,
                            app->custom ? L"Remove from Launchpad" : L"Hide from Launchpad");
                AppendMenuW(m, MF_STRING, kCmdChangeIcon, L"Change Icon...");
                if (HasCustomIcon(app->id)) AppendMenuW(m, MF_STRING, kCmdResetIcon, L"Reset Icon");
                if (app->iconSource == 1) {
                    AppendMenuW(m, MF_STRING, kCmdUseWindowsIcon, L"Use Windows Icon");
                }
                if (IsPackOff(app->id)) {
                    AppendMenuW(m, MF_STRING, kCmdUseMacIcon, L"Use macOS Icon");
                }
            }
            AppendMenuW(m, MF_SEPARATOR, 0, nullptr);
        }
        AppendMenuW(m, MF_STRING, kCmdAdd, L"Add App...");
        AppendMenuW(m, MF_STRING, kCmdEdit, u.edit ? L"Done Rearranging" : L"Rearrange Icons");
        AppendMenuW(m, MF_STRING, kCmdReset, L"Reset Layout");
    }
    POINT pt{(LONG)x, (LONG)y};
    ClientToScreen(u.hwnd, &pt);
    u.busy = true;
    int cmd = TrackPopupMenu(m, TPM_RETURNCMD | TPM_RIGHTBUTTON, pt.x, pt.y, 0, u.hwnd, nullptr);
    u.busy = false;
    DestroyMenu(m);
    switch (cmd) {
        case kCmdOpen:
            if (inFolder) {
                if (app) LaunchApp(u, *app);
            } else {
                Launch(u, item);
            }
            break;
        case kCmdHide:
            HideAppPtr(u, app);
            break;
        case kCmdTakeOut:
            if (app) TakeOutOfFolder(u, app, app->x, app->y);
            break;
        case kCmdRename:
            if (!inFolder) OpenFolder(u, item);
            StartRename(u);
            break;
        case kCmdDisband:
            if (app && !inFolder) DisbandFolder(u, app->id);
            else if (inFolder && u.fv.app) DisbandFolder(u, u.fv.app->id);
            break;
        case kCmdAdd: PostMessage(g_modWindow, kAddMessage, 0, 0); break;
        case kCmdEdit: u.edit = !u.edit; break;
        case kCmdReset: ResetLayoutNow(); break;
        case kCmdChangeIcon:
            if (app && !app->folder) BeginIconPicker(u, app);
            break;
        case kCmdResetIcon:
            if (app && !app->folder) ResetAppIcon(app);
            break;
        case kCmdUseWindowsIcon:
            if (app && !app->folder) {
                SetPackOff(app->id, true);
                RefreshAppIcon(app);
            }
            break;
        case kCmdUseMacIcon:
            if (app && !app->folder) {
                SetPackOff(app->id, false);
                RefreshAppIcon(app);
            }
            break;
    }
    u.needRender = true;
}

// Ends a sideways swipe: on to the next page (or the one before), or, at either end
// of the pages, back where it was.
void FinishSwipe(Ui& u) {
    u.touching = false;
    u.gestureDone = true;
    GoPage(u, u.gesturePage + (u.gestureAcc > 0 ? 1 : -1));
}

// A sideways two-finger swipe on a touchpad (or a tilting wheel). The pages follow
// the fingers; once they've gone far enough the swipe turns the page, and the
// rest of it (touchpads keep sending a little after the fingers lift) is ignored.
void Swipe(Ui& u, float delta, ULONGLONG now) {
    bool fresh = now - u.lastHWheel > 150;
    u.lastHWheel = now;
    if (u.pages <= 1 || u.dragging || u.swiping) return;
    if (fresh) {
        u.touching = true;
        u.gestureDone = false;
        u.gesturePage = u.page;
        u.gestureBase = u.pageOffset;
        u.gestureAcc = 0;
    }
    if (u.gestureDone) return;
    u.gestureAcc += delta / kSwipePageUnits;  // right = the next page
    float target = u.gestureBase + u.gestureAcc, last = (float)(u.pages - 1);
    if (target < 0) target *= 0.3f;  // it gives a little less at the ends
    else if (target > last) target = last + (target - last) * 0.3f;
    u.pageOffset = target;
    u.pageVel = 0;
    u.touching = true;
    u.needRender = true;
    if (std::fabs(u.gestureAcc) >= 0.16f) FinishSwipe(u);
}

void OnWheel(Ui& u, int delta, bool horizontal) {
    if (FolderOpen(u)) return;
    ULONGLONG now = GetTickCount64();
    if (horizontal) {
        Swipe(u, (float)delta, now);
        return;
    }
    if (now - u.lastHWheel < 250) return;  // the vertical bit of a sideways swipe
    u.wheelAcc += -(float)delta;  // down = next page
    if (std::fabs(u.wheelAcc) >= 90.0f && now - u.lastWheel > 220) {
        GoPage(u, u.page + (u.wheelAcc > 0 ? 1 : -1));
        u.wheelAcc = 0;
        u.lastWheel = now;
    } else if (now - u.lastWheel > 600) {
        u.wheelAcc = 0;
    }
}

void OnKey(Ui& u, WPARAM key) {
    u.needRender = true;
    if (u.picking) {
        switch (key) {
            case VK_ESCAPE: CancelIconPicker(u); break;
            case VK_RETURN: if (!u.pickApplying) ApplyPick(u, u.sel >= 0 ? u.sel : 0); break;
            case VK_BACK:
                if (!u.query.empty()) {
                    std::wstring q = u.query;
                    q.pop_back();
                    SetQuery(u, q);
                }
                break;
            case VK_LEFT: MoveSel(u, -1); break;
            case VK_RIGHT: MoveSel(u, 1); break;
            case VK_UP: MoveSel(u, u.sel < 0 ? 1 : -u.cols); break;
            case VK_DOWN: MoveSel(u, u.sel < 0 ? 1 : u.cols); break;
            case VK_PRIOR: GoPage(u, u.page - 1); break;
            case VK_NEXT: GoPage(u, u.page + 1); break;
            case VK_HOME: GoPage(u, 0); break;
            case VK_END: GoPage(u, u.pages - 1); break;
        }
        return;
    }
    if (FolderOpen(u)) {
        FolderView& f = u.fv;
        switch (key) {
            case VK_ESCAPE:
                if (f.renaming) f.renaming = false;
                else CloseFolder(u);
                break;
            case VK_RETURN:
                if (f.renaming) CommitRename(u);
                break;
            case VK_BACK:
                if (f.renaming && !f.edit.empty()) f.edit.pop_back();
                break;
        }
        return;
    }
    switch (key) {
        case VK_ESCAPE:
            if (!u.query.empty()) SetQuery(u, L"");
            else if (u.edit) u.edit = false;
            else Close(false);
            break;
        case VK_RETURN:
            if (u.sel >= 0) Launch(u, u.sel);
            else if (!u.query.empty()) Launch(u, 0);
            break;
        case VK_BACK:
            if (!u.query.empty()) {
                std::wstring q = u.query;
                q.pop_back();
                SetQuery(u, q);
            }
            break;
        case VK_LEFT:
            if (u.sel < 0) GoPage(u, u.page - 1);
            else MoveSel(u, -1);
            break;
        case VK_RIGHT:
            if (u.sel < 0) GoPage(u, u.page + 1);
            else MoveSel(u, 1);
            break;
        case VK_UP: MoveSel(u, u.sel < 0 ? 1 : -u.cols); break;
        case VK_DOWN: MoveSel(u, u.sel < 0 ? 1 : u.cols); break;
        case VK_TAB: MoveSel(u, GetKeyState(VK_SHIFT) < 0 ? -1 : 1); break;
        case VK_PRIOR: GoPage(u, u.page - 1); break;
        case VK_NEXT: GoPage(u, u.page + 1); break;
        case VK_HOME: GoPage(u, 0); break;
        case VK_END: GoPage(u, u.pages - 1); break;
    }
}

// ---- Once per frame ----

bool IsDockWindow(HWND h) {
    WCHAR cls[40];
    return GetClassNameW(h, cls, ARRAYSIZE(cls)) &&
           (!_wcsicmp(cls, L"Shell_TrayWnd") || !_wcsicmp(cls, L"Shell_SecondaryTrayWnd"));
}

// Looks at the windows above Launchpad: `covered` if a visible window of another
// program is among them, `dockAbove` if the dock is. The explorer's own windows
// (the dock's menus and thumbnails) are meant to be above, and don't count.
void CheckZ(Ui& u, bool& covered, bool& dockAbove) {
    covered = dockAbove = false;
    DWORD me = GetCurrentProcessId();
    int guard = 0;
    for (HWND h = GetWindow(u.hwnd, GW_HWNDPREV); h && guard < 600;
         h = GetWindow(h, GW_HWNDPREV), guard++) {
        if (h == u.taskbar) {
            dockAbove = true;
            continue;
        }
        if (covered || !IsWindowVisible(h)) continue;
        DWORD pid = 0;
        GetWindowThreadProcessId(h, &pid);
        if (pid == me) continue;
        int cloaked = 0;
        if (SUCCEEDED(DwmGetWindowAttribute(h, DWMWA_CLOAKED, &cloaked, sizeof(cloaked))) && cloaked) {
            continue;
        }
        RECT r, i;
        if (!GetWindowRect(h, &r) || !IntersectRect(&i, &r, &u.mon)) continue;
        if (i.right - i.left < 8 || i.bottom - i.top < 8) continue;
        covered = true;
    }
}

// Keeps Launchpad above every other window, with just the dock over it. Windows
// can put another window (one that's "always on top", say) over it, or the taskbar
// can end up under a full-screen window, so this looks every so often, and puts
// things back: Launchpad at the very top, then the dock above it.
void KeepZ(Ui& u) {
    if (!u.visible || !u.hwnd) return;
    bool covered, dockAbove;
    CheckZ(u, covered, dockAbove);
    bool haveDock = u.taskbar && IsWindow(u.taskbar);
    bool dockTop = haveDock && (GetWindowLongPtrW(u.taskbar, GWL_EXSTYLE) & WS_EX_TOPMOST) != 0;
    bool topmost = (GetWindowLongPtrW(u.hwnd, GWL_EXSTYLE) & WS_EX_TOPMOST) != 0;
    if (topmost && !covered && (!haveDock || (dockTop && dockAbove))) {
        u.zRetries = 0;
        return;
    }
    ULONGLONG now = GetTickCount64();
    if (u.zRetries >= 3 && now - u.lastRaise < 1500) return;  // can't get above that: don't fight it
    u.lastRaise = now;
    u.zRetries++;
    const UINT flags = SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE;
    if (covered || (haveDock && !dockTop)) {
        // Something is over them, or the dock isn't in the top band: both go to the top.
        SetWindowPos(u.hwnd, HWND_TOPMOST, 0, 0, 0, 0, flags);
        if (haveDock) SetWindowPos(u.taskbar, HWND_TOPMOST, 0, 0, 0, 0, flags);
    } else if (haveDock) {
        // Only the order is off: Launchpad goes right under the dock, which isn't touched
        // (the dock's glass reacts to being moved about).
        SetWindowPos(u.hwnd, u.taskbar, 0, 0, 0, 0, flags);
    } else {
        SetWindowPos(u.hwnd, HWND_TOPMOST, 0, 0, 0, 0, flags);
    }
}

// Run at the display refresh rate only while something is actually moving.
// When settled, retain only a light timer for z-order protection and caret blink.
void WakeFrameLoop(Ui& u) {
    if (!u.visible || !u.hwnd || u.frameLoop) return;
    u.frameLoop = true;
    KillTimer(u.hwnd, kIdleTimer);
    if (!VSyncStart(u.hwnd)) SetTimer(u.hwnd, kFrameTimer, 16, nullptr);
}

void PauseFrameLoop(Ui& u) {
    if (!u.visible || !u.hwnd) return;
    if (u.frameLoop) {
        u.frameLoop = false;
        VSyncPause();
        KillTimer(u.hwnd, kFrameTimer);
    }
    SetTimer(u.hwnd, kIdleTimer, 40, nullptr);
}

void IdleTick(Ui& u) {
    if (!u.visible || u.frameLoop) return;
    ULONGLONG now = GetTickCount64();
    if (now - u.lastZ >= 120) {
        u.lastZ = now;
        KeepZ(u);
    }
    bool caret = ((now - u.shownAt) / 530) % 2 == 0;
    if (caret != u.caret) {
        u.caret = caret;
        u.needRender = true;
    }
    if (u.needRender) Render(u);
}

void Tick(Ui& u) {
    double nowS = NowSec();
    float dt = u.lastT > 0 ? (float)std::min(0.05, nowS - u.lastT) : 1.0f / 60.0f;
    u.lastT = nowS;
    ULONGLONG now = GetTickCount64();
    if (!u.rt) {
        u.stale = true;
        VSyncPause();
        DestroyWindow(u.hwnd);  // u is gone after this
        return;
    }

    float dur = std::max(0.001f, g_lpAnimMs / 1000.0f);
    if (!u.closing) {
        if (u.openT < 1.0f) {
            u.openT = std::min(1.0f, u.openT + dt / dur);
            u.needRender = true;
        }
    } else {
        u.openT = std::max(0.0f, u.openT - dt / (dur * 0.8f));
        u.needRender = true;
        if (u.openT <= 0.0f) {
            Hide(u);
            return;
        }
    }

    if (now - u.lastZ > 120) {
        u.lastZ = now;
        KeepZ(u);
    }

    // Holding an icon starts rearranging.
    if (u.down && u.downItem >= 0 && !u.dragging && !u.edit && !u.picking &&
        now - u.downTime > 650) {
        u.edit = true;
        u.suppressClick = true;
    }

    // A sideways swipe whose fingers have lifted: go on if it went far enough.
    if (u.touching && now - u.lastHWheel > 110) {
        if (std::fabs(u.gestureAcc) >= 0.07f) {
            FinishSwipe(u);
        } else {
            u.touching = false;
            u.gestureDone = true;
        }
    }

    UpdateDragTarget(u, now, false);

    bool moving = false;
    float k = 1.0f - std::exp(-dt * 16.0f);
    int n = (int)u.shown.size();
    for (int i = 0; i < n; i++) {
        App& a = *u.shown[i];
        float tx, ty;
        CellPos(u, i, tx, ty);
        if (!a.placed) {
            a.x = tx;
            a.y = ty;
            a.placed = true;
            moving = true;
        } else if (i != u.dragIdx) {
            float dx = tx - a.x, dy = ty - a.y;
            if (std::fabs(dx) > 0.25f || std::fabs(dy) > 0.25f) {
                a.x += dx * k;
                a.y += dy * k;
                moving = true;
            } else {
                a.x = tx;
                a.y = ty;
            }
        }
    }

    // Pages settle with a spring: it takes over from wherever a swipe let go.
    if (!u.swiping && !u.touching) {
        float target = (float)u.page;
        float d = target - u.pageOffset;
        if (std::fabs(d) > 0.0004f || std::fabs(u.pageVel) > 0.004f) {
            const float stiffness = 220.0f, damping = 2.0f * std::sqrt(stiffness) * 0.95f;
            int steps = std::max(1, (int)std::ceil(dt / 0.008f));
            float h = dt / steps;
            for (int i = 0; i < steps; i++) {
                float acc = stiffness * (target - u.pageOffset) - damping * u.pageVel;
                u.pageVel += acc * h;
                u.pageOffset += u.pageVel * h;
            }
            moving = true;
        } else {
            u.pageOffset = target;
            u.pageVel = 0;
        }
    }

    // Icons grow near the pointer (the nearer, the more), and dip while pressed.
    {
        bool hoverOn = g_lpMagnify > 0 && u.ptrIn && !u.dragging && !u.swiping && !u.touching &&
                       !u.edit && !u.closing && !FolderOpen(u);
        float peak = 1.0f + g_lpMagnify * 0.008f;
        // Keep the response close to the pointer. Separate X/Y radii make the
        // influence follow the actual grid spacing instead of forming a wide circle.
        float sigmaX = std::max(18.0f * u.s, u.cellW * 0.30f);
        float sigmaY = std::max(18.0f * u.s, u.cellH * 0.30f);
        float kh = 1.0f - std::exp(-dt * 20.0f);
        const float stiffness = 420.0f, damping = 2.0f * std::sqrt(stiffness) * 0.5f;
        for (int i = 0; i < n; i++) {
            App& a = *u.shown[i];
            float target = 1.0f;
            if (hoverOn && i != u.dragIdx) {
                float dx = u.ptrX - (a.x - u.pageOffset * u.W);
                float dy = u.ptrY - (a.y + u.icon / 2);
                float nx = dx / sigmaX, ny = dy / sigmaY;
                target = 1.0f + (peak - 1.0f) * std::exp(-0.5f * (nx * nx + ny * ny));
            }
            float diff = target - a.hover;
            if (std::fabs(diff) > 0.002f) {
                a.hover += diff * kh;
                moving = true;
            } else {
                a.hover = target;
            }
            float pressTarget = (g_clickAnim && u.down && !u.downInFolder && !u.dragging &&
                                 !u.swiping && !u.edit && u.downItem == i)
                                    ? 0.86f
                                    : 1.0f;
            if (std::fabs(pressTarget - a.press) > 0.001f || std::fabs(a.pressV) > 0.01f) {
                int steps = std::max(1, (int)std::ceil(dt / 0.008f));
                float h = dt / steps;
                for (int j = 0; j < steps; j++) {
                    a.pressV += (stiffness * (pressTarget - a.press) - damping * a.pressV) * h;
                    a.press += a.pressV * h;
                }
                moving = true;
            } else {
                a.press = pressTarget;
                a.pressV = 0;
            }
        }
    }

    // The open folder grows out of its icon, and its apps glide into their places.
    if (u.fv.app) {
        FolderView& f = u.fv;
        float oldFolderT = f.t;
        if (!f.closing) {
            f.t = std::min(1.0f, f.t + dt / 0.24f);
        } else {
            f.t = std::max(0.0f, f.t - dt / 0.18f);
            if (f.t <= 0.0f) u.fv = FolderView{};
        }
        if (f.t != oldFolderT) moving = true;
        if (f.app) {
            // The folder panel is animated with a transform in DrawFolderOverlay.
            // Convert the pointer back into the panel's final layout coordinates
            // so hover magnification stays directly under the cursor while opening.
            float hoverX = u.ptrX, hoverY = u.ptrY;
            float fe = Ease(f.t);
            float panelScale = 0.2f + 0.8f * fe;
            float pcx = (f.panel.left + f.panel.right) * 0.5f;
            float pcy = (f.panel.top + f.panel.bottom) * 0.5f;
            float offsetX = (f.origin.x - pcx) * (1.0f - fe);
            float offsetY = (f.origin.y - pcy) * (1.0f - fe);
            hoverX = pcx + (hoverX - pcx - offsetX) / panelScale;
            hoverY = pcy + (hoverY - pcy - offsetY) / panelScale;

            bool overFolderGrid = hoverX >= f.gx && hoverX <= f.gx + f.cols * f.cw &&
                                  hoverY >= f.gy && hoverY <= f.gy + f.rows * f.ch;
            bool folderHoverOn = g_lpMagnify > 0 && u.ptrIn && !u.down && !u.dragging &&
                                 !u.swiping && !u.touching && !u.edit && !u.closing &&
                                 !f.closing && !f.renaming && !f.dragging && overFolderGrid;
            float sigmaX = std::max(18.0f * u.s, f.cw * 0.30f);
            float sigmaY = std::max(18.0f * u.s, f.ch * 0.30f);
            float peak = 1.0f + g_lpMagnify * 0.008f;
            float hoverK = 1.0f - std::exp(-dt * 20.0f);

            int count = (int)f.app->kids.size();
            for (int i = 0; i < count; i++) {
                App& a = *f.app->kids[i];
                float tx, ty;
                FolderCellPos(u, i, tx, ty);
                if (i != f.dragIdx) {
                    float dx = tx - a.x, dy = ty - a.y;
                    if (std::fabs(dx) > 0.25f || std::fabs(dy) > 0.25f) {
                        a.x += dx * k;
                        a.y += dy * k;
                        moving = true;
                    } else {
                        a.x = tx;
                        a.y = ty;
                    }
                }

                float target = 1.0f;
                if (folderHoverOn && i != f.dragIdx) {
                    float dx = hoverX - a.x;
                    float dy = hoverY - (a.y + u.icon * f.scale * 0.5f);
                    float nx = dx / sigmaX, ny = dy / sigmaY;
                    target = 1.0f + (peak - 1.0f) * std::exp(-0.5f * (nx * nx + ny * ny));
                }
                float diff = target - a.hover;
                if (std::fabs(diff) > 0.002f) {
                    a.hover += diff * hoverK;
                    moving = true;
                } else {
                    a.hover = target;
                }
            }
        }
    }

    // Holding a dragged icon at the edge of the screen turns the page.
    if (u.dragging) {
        float mx = u.dragX - u.grabDx;
        bool left = mx < 40.0f * u.s && u.page > 0;
        bool right = mx > u.W - 40.0f * u.s && u.page < u.pages - 1;
        if (left || right) {
            if (!u.edgeSince) u.edgeSince = now;
            if (now - u.edgeSince > 600) {
                GoPage(u, u.page + (right ? 1 : -1));
                u.edgeSince = now;
            }
        } else {
            u.edgeSince = 0;
        }
    }

    bool caret = ((now - u.shownAt) / 530) % 2 == 0;
    if (caret != u.caret) {
        u.caret = caret;
        u.needRender = true;
    }

    if (moving || u.edit || u.dragging || u.touching) u.needRender = true;
    if (u.needRender) Render(u);

    // Keep the refresh-driven worker asleep while the Launchpad is visually
    // settled. Input handlers wake it immediately, so hover and interaction
    // animations retain their original frame timing.
    bool keepAnimating = moving || u.dragging || u.touching || u.down ||
                         u.closing || u.openT < 1.0f;
    if (keepAnimating) {
        // The refresh loop is already active.
    } else {
        PauseFrameLoop(u);
    }
}

// ---- Showing the window ----

HWND TaskbarForMonitor(RECT const& mon) {
    struct Ctx {
        RECT mon;
        HWND found;
    } ctx{mon, nullptr};
    EnumWindows(
        [](HWND h, LPARAM l) -> BOOL {
            auto* c = (Ctx*)l;
            DWORD pid = 0;
            WCHAR cls[40];
            if (!GetWindowThreadProcessId(h, &pid) || pid != GetCurrentProcessId()) return TRUE;
            if (!GetClassNameW(h, cls, ARRAYSIZE(cls))) return TRUE;
            if (_wcsicmp(cls, L"Shell_TrayWnd") && _wcsicmp(cls, L"Shell_SecondaryTrayWnd")) {
                return TRUE;
            }
            RECT r, i;
            if (GetWindowRect(h, &r) && IntersectRect(&i, &r, &c->mon)) {
                c->found = h;
                return FALSE;
            }
            return TRUE;
        },
        (LPARAM)&ctx);
    return ctx.found;
}

void Activate_(HWND hwnd) {
    if (!SetForegroundWindow(hwnd)) {
        HWND fg = GetForegroundWindow();
        DWORD fgThread = fg ? GetWindowThreadProcessId(fg, nullptr) : 0;
        DWORD me = GetCurrentThreadId();
        if (fgThread && fgThread != me) {
            AttachThreadInput(me, fgThread, TRUE);
            SetForegroundWindow(hwnd);
            AttachThreadInput(me, fgThread, FALSE);
        }
    }
    SetFocus(hwnd);
}

LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    Ui* u = g_ui;
    if (!u || u->hwnd != hwnd) return DefWindowProcW(hwnd, msg, wParam, lParam);
    float x = (float)(short)LOWORD(lParam), y = (float)(short)HIWORD(lParam);
    switch (msg) {
        case WM_ERASEBKGND:
            return 1;
        case WM_PAINT: {
            PAINTSTRUCT ps;
            BeginPaint(hwnd, &ps);
            EndPaint(hwnd, &ps);
            if (u->visible) Render(*u);
            return 0;
        }
        case kFrameMessage:
            if (u->visible && u->frameLoop) Tick(*u);
            g_vsync.pending = false;  // after, so a slow frame can't queue up another right behind it
            return 0;
        case WM_TIMER:
            if (wParam == kFrameTimer) {  // only if there's no vsync thread
                if (u->visible && u->frameLoop) Tick(*u);
                return 0;
            }
            if (wParam == kIdleTimer) {
                IdleTick(*u);
                return 0;
            }
            break;
        case WM_ACTIVATE:
            if (!u->visible) return 0;
            if (LOWORD(wParam) != WA_INACTIVE) {
                KeepZ(*u);
            } else if (!u->busy && !u->closing && GetTickCount64() - u->shownAt > 300 &&
                       GetTickCount64() > g_lpGraceUntil) {
                HWND other = (HWND)lParam;
                if (!other || GetWindow(other, GW_OWNER) != hwnd) {
                    Wh_Log(L"[launchpad] closed because another window took focus");
                    g_lastDeactivateClose = GetTickCount64();
                    Close(false);
                }
            }
            return 0;
        case WM_LBUTTONDOWN: WakeFrameLoop(*u); OnDown(*u, x, y); return 0;
        case WM_MOUSEMOVE:
            WakeFrameLoop(*u);
            u->ptrX = x;
            u->ptrY = y;
            u->ptrIn = true;
            if (!u->trackLeave) {
                TRACKMOUSEEVENT track{sizeof(track), TME_LEAVE, hwnd, 0};
                if (TrackMouseEvent(&track)) u->trackLeave = true;
            }
            OnMove(*u, x, y);
            return 0;
        case WM_MOUSELEAVE:
            WakeFrameLoop(*u);
            u->ptrIn = false;
            u->trackLeave = false;
            u->needRender = true;
            return 0;
        case WM_LBUTTONUP: WakeFrameLoop(*u); OnUp(*u, x, y); return 0;
        case WM_RBUTTONUP: WakeFrameLoop(*u); OnContext(*u, x, y); return 0;
        case WM_CAPTURECHANGED:
            WakeFrameLoop(*u);
            if (u->down) {  // lost mid-drag
                u->down = false;
                u->downInFolder = false;
                u->downPower = false;
                if (u->dragging) {
                    u->dragging = false;
                    u->dragIdx = -1;
                    u->mergeId.clear();
                    u->mergeReady = false;
                }
                u->fv.dragging = false;
                u->fv.dragIdx = -1;
                u->swiping = false;
            }
            return 0;
        case WM_MOUSEWHEEL:
            WakeFrameLoop(*u);
            OnWheel(*u, GET_WHEEL_DELTA_WPARAM(wParam), false);
            return 0;
        case WM_MOUSEHWHEEL:
            WakeFrameLoop(*u);
            OnWheel(*u, GET_WHEEL_DELTA_WPARAM(wParam), true);
            return 0;
        case WM_KEYDOWN: WakeFrameLoop(*u); OnKey(*u, wParam); return 0;
        case WM_CHAR: {
            WakeFrameLoop(*u);
            wchar_t ch = (wchar_t)wParam;
            if (u->fv.app && !u->fv.closing) {  // typing names the open folder
                FolderView& f = u->fv;
                if (f.renaming && ch >= 32 && ch != 127 && f.edit.size() < 40) {
                    f.edit += ch;
                    u->needRender = true;
                }
                return 0;
            }
            if (ch >= 32 && ch != 127 && u->query.size() < 64 && !(ch == L' ' && u->query.empty())) {
                SetQuery(*u, u->query + ch);
            }
            return 0;
        }
        case WM_DROPFILES: {
            WakeFrameLoop(*u);
            HDROP drop = (HDROP)wParam;
            std::vector<std::wstring> paths;
            UINT count = DragQueryFileW(drop, 0xFFFFFFFF, nullptr, 0);
            for (UINT i = 0; i < count; i++) {
                WCHAR path[2048];
                if (DragQueryFileW(drop, i, path, ARRAYSIZE(path))) paths.push_back(path);
            }
            DragFinish(drop);
            AddCustom(paths);
            return 0;
        }
        case WM_DISPLAYCHANGE:
        case WM_DPICHANGED:
            u->stale = true;  // the next opening makes a new window
            Close(true);
            return 0;
        case WM_CLOSE:
            Close(false);
            return 0;
        case WM_NCDESTROY: {
            VSyncPause();
            u->frameLoop = false;
            KillTimer(hwnd, kFrameTimer);
            KillTimer(hwnd, kIdleTimer);
            // Nothing may use the bitmaps once their render target is gone.
            for (auto& a : u->shown) {
                a->bitmap = nullptr;
                a->mini = nullptr;
            }
            for (auto& a : u->pickApps) {
                if (a) {
                    a->bitmap = nullptr;
                    a->mini = nullptr;
                }
            }
            u->pickApps.clear();
            u->picking = false;
            u->pickGeneration++;
            g_pickGen = u->pickGeneration;
            {
                std::lock_guard lock(g_lock);
                for (auto& a : g_apps) {
                    a->bitmap = nullptr;
                    a->mini = nullptr;
                }
            }
            g_ui = nullptr;
            delete u;
            return DefWindowProcW(hwnd, msg, wParam, lParam);
        }
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

bool EnsureClass() {
    static bool ok = [] {
        WNDCLASSW wc{};
        wc.lpfnWndProc = WndProc;
        wc.hInstance = ModuleInstance();
        wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
        wc.lpszClassName = kClass;
        return RegisterClassW(&wc) != 0;
    }();
    return ok;
}

// Makes the window, hidden, with its graphics.
Ui* CreateUi(RECT const& mon) {
    Ui* u = new Ui();
    u->mon = mon;
    u->W = mon.right - mon.left;
    u->H = mon.bottom - mon.top;
    g_ui = u;
    HWND hwnd = CreateWindowExW(WS_EX_TOPMOST | WS_EX_TOOLWINDOW, kClass, L"Launchpad", WS_POPUP,
                                mon.left, mon.top, u->W, u->H, nullptr, nullptr,
                                ModuleInstance(), nullptr);
    if (!hwnd) {
        g_ui = nullptr;
        delete u;
        return nullptr;
    }
    u->hwnd = hwnd;
    UINT dpi = GetDpiForWindow(hwnd);
    u->s = (dpi ? dpi : 96) / 96.0f;
    if (!InitGraphics(*u)) {
        Wh_Log(L"[launchpad] graphics failed");
        DestroyWindow(hwnd);  // frees u
        return nullptr;
    }
    DragAcceptFiles(hwnd, TRUE);
    return u;
}

// Prepare the hidden window and its text/rendering resources in advance.
// App bitmaps stay lazy: only the current page and opened folders allocate them.
void Prewarm() {
    if (g_unloading || !g_lpEnabled || g_ui || !EnsureClass()) return;
    MONITORINFO mi{sizeof(mi)};
    if (!GetMonitorInfo(MonitorFromPoint(POINT{0, 0}, MONITOR_DEFAULTTOPRIMARY), &mi)) return;
    CreateUi(mi.rcMonitor);
}

void Show() {
    Wh_Log(L"[launchpad] Show() called");
    if (g_unloading || !g_lpEnabled) return;
    if (g_ui && g_ui->visible) return;
    if (GetTickCount64() - g_lastDeactivateClose < 300) return;  // that click closed it
    if (!EnsureClass()) return;

    POINT pt{};
    GetCursorPos(&pt);
    MONITORINFO mi{sizeof(mi)};
    if (!GetMonitorInfo(MonitorFromPoint(pt, MONITOR_DEFAULTTOPRIMARY), &mi)) return;

    // The window kept from last time is used again, unless the screen changed or
    // this is another one.
    Ui* u = g_ui;
    if (u && (u->stale || !u->rt || !EqualRect(&u->mon, &mi.rcMonitor))) {
        DestroyWindow(u->hwnd);  // frees it
        u = nullptr;
    }
    if (!u) u = CreateUi(mi.rcMonitor);
    if (!u) return;

    u->taskbar = TaskbarForMonitor(u->mon);
    int taskbarTop = u->H;
    RECT tr;
    if (u->taskbar && GetWindowRect(u->taskbar, &tr)) {
        taskbarTop = std::clamp((int)(tr.top - u->mon.top), u->H * 3 / 4, u->H);
    }
    u->dockReserve = (float)(u->H - taskbarTop);
    if (!CaptureScreen(*u) || !BuildBackdrop(*u, taskbarTop)) {
        Wh_Log(L"[launchpad] the backdrop failed");
        u->sharp.clear();
        return;
    }
    BuildDockPatch(*u);
    u->sharp.clear();
    u->sharp.shrink_to_fit();

    u->order = LoadList(L"lp_order");
    auto hidden = LoadList(L"lp_hidden");
    u->hidden = std::unordered_set<std::wstring>(hidden.begin(), hidden.end());
    u->folders = LoadFolders();
    u->folderApps.clear();
    u->fv = FolderView{};
    u->query.clear();
    u->sel = -1;
    u->page = 0;
    u->pageOffset = 0;
    u->pageVel = 0;
    u->closing = u->busy = u->edit = false;
    u->picking = false;
    u->pickApplying = false;
    u->pickApplyEntry = -1;
    u->pickSetFailed = false;
    u->pickGeneration++;
    g_pickGen = u->pickGeneration;
    if (!u->pickApps.empty()) ClearPickApps(*u);
    u->down = u->dragging = u->swiping = u->touching = u->downInFolder = false;
    u->dragIdx = u->downItem = u->downBadge = -1;
    u->mergeId.clear();
    u->mergeReady = false;
    u->hoverKey = kNoHover;
    Relayout(*u);
    BuildShown(*u);
    for (int i = 0; i < (int)u->shown.size(); i++) {
        App& a = *u->shown[i];
        CellPos(*u, i, a.x, a.y);
        a.placed = true;
        a.hover = a.press = 1.0f;
        a.pressV = 0;
    }
    // Make only the first page's icon resources before the window becomes
    // visible. Later pages and folder previews are generated when first drawn.
    for (int i = 0; i < std::min(u->perPage, (int)u->shown.size()); i++) {
        App& a = *u->shown[i];
        if (a.folder) {
            for (size_t k = 0; k < std::min<size_t>(9, a.kids.size()); ++k)
                EnsureMini(*u, *a.kids[k]);
        } else {
            EnsureBitmap(*u, a);
        }
    }
    u->ptrIn = false;
    u->launchedId.clear();
    u->openT = 0;
    u->lastT = 0;
    u->lastZ = 0;
    u->zRetries = 0;
    u->shownAt = GetTickCount64();
    u->needRender = true;
    u->visible = true;
    SetLaunchpadOpen(true);
    u->frameLoop = false;

    // Straight in under the dock, so it never shows over it, even for a frame.
    bool dockTop = u->taskbar && IsWindow(u->taskbar) &&
                   (GetWindowLongPtrW(u->taskbar, GWL_EXSTYLE) & WS_EX_TOPMOST);
    SetWindowPos(u->hwnd, dockTop ? u->taskbar : HWND_TOPMOST, u->mon.left, u->mon.top, u->W,
                 u->H, SWP_NOACTIVATE | SWP_SHOWWINDOW);
    KeepZ(*u);
    Activate_(u->hwnd);
    Render(*u);  // the sharp screenshot: it looks like nothing happened yet
    WakeFrameLoop(*u);

    if (!g_scanned || GetTickCount64() - g_scanTime > 60000) ScanSoon();
}

void Toggle() {
    if (g_ui && g_ui->visible) Close(false);
    else Show();
}

// The file dialog is done: add what was chosen, and bring Launchpad back if it was open.
void AddDone() {
    std::vector<std::wstring> paths;
    {
        std::lock_guard lock(g_lock);
        paths.swap(g_pickedPaths);
    }
    if (!paths.empty()) AddCustom(paths);
    if (g_pickReopen) {
        g_pickReopen = false;
        g_lastDeactivateClose = 0;
        Show();
    }
}

void AppsReady() {
    // The app list changed: look the dock's apps up again (names and icons).
    g_dockNames.clear();
    ReapplyDockIcons();
    Ui* u = g_ui;
    if (!u) {
        Prewarm();
        return;
    }
    auto hidden = LoadList(L"lp_hidden");
    u->hidden = std::unordered_set<std::wstring>(hidden.begin(), hidden.end());
    if (u->visible) {
        if (!u->picking) BuildShown(*u);
        u->needRender = true;
        WakeFrameLoop(*u);
    }
}

// A bare Win tap opens Launchpad. The Win key itself is NEVER swallowed, so
// Windows and every other keyboard hook (e.g. other Windhawk mods that handle
// Win+Q / Win+M) always see the real Win state. If any other key is pressed
// while Win is held, the tap is cancelled and Win behaves natively. On a real
// tap the physical Win-up is swallowed and Win is released by an injected
// sequence behind an unassigned "mask" key (0xE8), so Start doesn't open.
//
// Another hook may swallow the chord key before this hook sees it (for example
// a mod that takes over Win+Q). Such tools send the same 0xE8 mask key, and an
// injected 0xE8 while Win is held counts as "Win was used" here too.
HHOOK g_winKeyHook=nullptr;
std::atomic<bool> g_winKeyDown=false;
std::atomic<bool> g_winKeyUsed=false;
std::atomic<UINT> g_winKeyVk=VK_LWIN;
constexpr WORD kWinMaskVk=0xE8;

DWORD WINAPI WinReleaseThread(LPVOID param) {
    // Runs off the hook thread: SendInput from inside a low-level hook can
    // stall the hook. Mask key first, then release Win.
    INPUT in[3]{};
    in[0].type=in[1].type=in[2].type=INPUT_KEYBOARD;
    in[0].ki.wVk=in[1].ki.wVk=kWinMaskVk;
    in[1].ki.dwFlags=KEYEVENTF_KEYUP;
    in[2].ki.wVk=static_cast<WORD>(reinterpret_cast<UINT_PTR>(param));
    in[2].ki.dwFlags=KEYEVENTF_EXTENDEDKEY|KEYEVENTF_KEYUP;
    SendInput(3,in,sizeof(INPUT));
    return 0;
}

void ReleaseWinMasked(UINT vk) {
    HANDLE h=CreateThread(nullptr,0,WinReleaseThread,reinterpret_cast<LPVOID>(static_cast<UINT_PTR>(vk)),0,nullptr);
    if(h) CloseHandle(h);
}

void ResetWinKeyState() {
    g_winKeyDown=false;
    g_winKeyUsed=false;
    g_winKeyVk=VK_LWIN;
}

LRESULT CALLBACK WinKeyHook(int code,WPARAM wParam,LPARAM lParam) {
    if(code==HC_ACTION&&!g_unloading) {
        const auto* k=reinterpret_cast<KBDLLHOOKSTRUCT*>(lParam);
        const bool down=wParam==WM_KEYDOWN||wParam==WM_SYSKEYDOWN;
        const bool up=wParam==WM_KEYUP||wParam==WM_SYSKEYUP;

        if(k->flags&LLKHF_INJECTED) {
            // Mask key from another tool that consumed the chord key.
            if(down&&k->vkCode==kWinMaskVk&&g_winKeyDown) g_winKeyUsed=true;
        } else {
            const bool isWin=k->vkCode==VK_LWIN||k->vkCode==VK_RWIN;

            if(isWin&&down) {
                if(!g_winKeyDown) {
                    const bool modifierHeld=
                        (GetAsyncKeyState(VK_CONTROL)&0x8000)||
                        (GetAsyncKeyState(VK_MENU)&0x8000)||
                        (GetAsyncKeyState(VK_SHIFT)&0x8000);
                    g_winKeyDown=true;
                    g_winKeyVk=k->vkCode;
                    g_winKeyUsed=modifierHeld;
                }
                // Pass the real Win-down through (including auto-repeat).
            } else if(!isWin&&down&&g_winKeyDown) {
                g_winKeyUsed=true;   // chord: Win+<key>, never a bare tap
            } else if(isWin&&up&&g_winKeyDown&&k->vkCode==g_winKeyVk) {
                const bool tap=!g_winKeyUsed;
                const UINT vk=g_winKeyVk;
                g_winKeyDown=false;
                g_winKeyUsed=false;
                g_winKeyVk=VK_LWIN;
                if(tap) {
                    if(HWND w=g_modWindow) PostMessageW(w,kToggleMessage,0,0);
                    ReleaseWinMasked(vk);
                    return 1;   // the masked release above replaces this one
                }
            }
        }
    }
    return CallNextHookEx(g_winKeyHook,code,wParam,lParam);
}

// ---- Hot key, hot corner ----

void ApplySettings() {
    HWND w = EnsureModWindow();
    if (!w) return;
    UnregisterHotKey(w, kHotkeyId);
    KillTimer(w, kCornerTimer);
    if(g_winKeyHook){ResetWinKeyState();UnhookWindowsHookEx(g_winKeyHook);g_winKeyHook=nullptr;}
    else ResetWinKeyState();
    if (!g_lpEnabled) {
        if (g_ui && !g_ui->visible && g_ui->hwnd) DestroyWindow(g_ui->hwnd);  // frees the kept window
        return;
    }
    if(g_lpHotkey==5){g_winKeyHook=SetWindowsHookExW(WH_KEYBOARD_LL,WinKeyHook,ModuleInstance(),0);if(!g_winKeyHook)Wh_Log(L"[launchpad] Win hook failed (%u)",GetLastError());}
    UINT mods = MOD_NOREPEAT, vk = 0;
    switch (g_lpHotkey) {
        case 1: vk = VK_F4; break;
        case 2: mods |= MOD_CONTROL | MOD_ALT; vk = VK_SPACE; break;
        case 3: mods |= MOD_CONTROL | MOD_ALT; vk = 'L'; break;
        case 4: mods |= MOD_WIN | MOD_SHIFT; vk = 'W'; break;
    }
    if (vk && !RegisterHotKey(w, kHotkeyId, mods, vk)) {
        Wh_Log(L"[launchpad] can't register the hot key (%u)", GetLastError());
    }
    if (g_lpHotCorner) SetTimer(w, kCornerTimer, 100, nullptr);
}

void CornerTick() {
    static int dwell = 0;
    static bool armed = true;
    if (!g_lpHotCorner || !g_lpEnabled || g_unloading || (g_ui && g_ui->visible)) {
        dwell = 0;
        return;
    }
    POINT pt;
    MONITORINFO mi{sizeof(mi)};
    if (!GetCursorPos(&pt) || !GetMonitorInfo(MonitorFromPoint(pt, MONITOR_DEFAULTTONEAREST), &mi)) {
        return;
    }
    RECT r = mi.rcMonitor;
    bool right = g_lpHotCorner == 2 || g_lpHotCorner == 4;
    bool bottom = g_lpHotCorner == 3 || g_lpHotCorner == 4;
    int dx = pt.x - (right ? r.right - 1 : r.left);
    int dy = pt.y - (bottom ? r.bottom - 1 : r.top);
    int dist = std::max(std::abs(dx), std::abs(dy));
    if (dist > 60) {
        armed = true;
        dwell = 0;
    } else if (armed && dist <= 1 && !(GetAsyncKeyState(VK_LBUTTON) & 0x8000)) {
        if (++dwell >= 2) {
            armed = false;
            dwell = 0;
            Show();
        }
    } else {
        dwell = 0;
    }
}

// If the dock's click still got through to Windows' Start (it shouldn't), Start
// is closed again and Launchpad opened, so Start never shows.
ULONGLONG g_guardUntil = 0;
bool g_guardWantOpen = false;

void SendKey(WORD vk) {
    INPUT in[2]{};
    in[0].type = in[1].type = INPUT_KEYBOARD;
    in[0].ki.wVk = in[1].ki.wVk = vk;
    in[1].ki.dwFlags = KEYEVENTF_KEYUP;
    SendInput(2, in, sizeof(INPUT));
}

void GuardTick(HWND w) {
    if (GetTickCount64() > g_guardUntil) {
        KillTimer(w, kGuardTimer);
    } else if (IsStartMenuWindow(GetForegroundWindow())) {
        Wh_Log(L"[launchpad] real Start menu appeared; closing it");
        KillTimer(w, kGuardTimer);
        SendKey(VK_ESCAPE);
        if (g_ui && g_ui->visible) {
            Activate_(g_ui->hwnd);          // keep Launchpad, just regain focus
        } else if (g_guardWantOpen) {
            SetTimer(w, kReopenTimer, 350, nullptr);
        }
    }
}

}  // namespace Launchpad

// Pack icons (macOS art) fill the tile; Windows' own icons are drawn at 80%
// of it (kWinIconArt). Defined here because it reads g_dockIcons.
float TileArtSize(wux::FrameworkElement const& el) {
    if (auto img = el.try_as<wuxc::Image>()) {
        for (auto& d : *Launchpad::g_dockIcons) {
            if (d.applied && d.image.get() == img) return g_iconSize;
        }
    }
    return g_windowIconSize;
}

// ---- What the rest of the mod calls ----

void LaunchpadRequestToggle() {
    ULONGLONG now = GetTickCount64();
    if (now - g_lpLastToggleTick < 250) return;  // both click paths can fire
    g_lpLastToggleTick = now;
    if (HWND w = EnsureModWindow()) PostMessage(w, Launchpad::kToggleMessage, 0, 0);
}
void LaunchpadRequestAdd() {
    if (HWND w = EnsureModWindow()) PostMessage(w, Launchpad::kAddMessage, 0, 0);
}
void LaunchpadResetLayout() { Launchpad::ResetLayoutNow(); }
void LaunchpadApplySettings() { Launchpad::ApplySettings(); }
void LaunchpadScanSoon() { Launchpad::ScanSoon(); }

void LaunchpadInit() {
    Launchpad::g_scanWork = CreateThreadpoolWork(Launchpad::ScanCallback, nullptr, nullptr);
    Launchpad::g_pickWork = CreateThreadpoolWork(Launchpad::PickCallback, nullptr, nullptr);
    Launchpad::g_dockJob.work =
        CreateThreadpoolWork(Launchpad::DockIconWorkProc, nullptr, nullptr);
}

// On the taskbar's thread.
void LaunchpadDestroy() {
    Launchpad::VSyncPause();
    if (HWND w = g_modWindow) {
        UnregisterHotKey(w, Launchpad::kHotkeyId);
        if(Launchpad::g_winKeyHook){Launchpad::ResetWinKeyState();UnhookWindowsHookEx(Launchpad::g_winKeyHook);Launchpad::g_winKeyHook=nullptr;}
        KillTimer(w, Launchpad::kCornerTimer);
        KillTimer(w, Launchpad::kGuardTimer);
        KillTimer(w, Launchpad::kReopenTimer);
    }
    if (Launchpad::g_ui) {
        Launchpad::g_ui->busy = false;
        if (Launchpad::g_ui->hwnd) DestroyWindow(Launchpad::g_ui->hwnd);
        else {
            delete Launchpad::g_ui;
            Launchpad::g_ui = nullptr;
        }
    }
    UnregisterClass(Launchpad::kClass, ModuleInstance());
}

// Off the taskbar's thread.
void LaunchpadShutdownWork() {
    Launchpad::VSyncStop();
    if (Launchpad::g_pickWork) {
        WaitForThreadpoolWorkCallbacks(Launchpad::g_pickWork, FALSE);
        CloseThreadpoolWork(Launchpad::g_pickWork);
        Launchpad::g_pickWork = nullptr;
    }
    if (Launchpad::g_scanWork) {
        WaitForThreadpoolWorkCallbacks(Launchpad::g_scanWork, FALSE);
        CloseThreadpoolWork(Launchpad::g_scanWork);
        Launchpad::g_scanWork = nullptr;
    }
    if (Launchpad::g_dockJob.work) {
        WaitForThreadpoolWorkCallbacks(Launchpad::g_dockJob.work, FALSE);
        CloseThreadpoolWork(Launchpad::g_dockJob.work);
        Launchpad::g_dockJob.work = nullptr;
        std::lock_guard jobLock(Launchpad::g_dockJob.lock);
        Launchpad::g_dockJob.todo.clear();
        Launchpad::g_dockJob.again = false;
        Launchpad::g_dockJob.running = false;
    }
    std::lock_guard lock(Launchpad::g_lock);
    Launchpad::g_apps.clear();
}

bool LaunchpadModMessage(UINT msg, WPARAM wParam, LPARAM lParam) {
    using namespace Launchpad;
    HWND w = g_modWindow;
    switch (msg) {
        case WM_HOTKEY:
            if (wParam != kHotkeyId) return false;
            Toggle();
            return true;
        case kToggleMessage:
            g_guardWantOpen = !(g_ui && g_ui->visible);
            g_guardUntil = GetTickCount64() + 900;
            g_lpGraceUntil = GetTickCount64() + 1500;
            if (w) SetTimer(w, kGuardTimer, 40, nullptr);
            Toggle();
            return true;
        case kPinchMessage:
            g_lpGraceUntil = GetTickCount64() + 1500;
            Show();
            return true;
        case kAddMessage:
            AddAppDialog();
            return true;
        case kAddDoneMessage:
            AddDone();
            return true;
        case kAppsReadyMessage:
            AppsReady();
            return true;
        case kCatalogMessage:
            CatalogDone(wParam != 0);
            return true;
        case kPickIconMessage:
            PickIconReady((int)wParam, (int)lParam);
            return true;
        case kPickApplyMessage:
            ApplyPickDone((int)wParam, (int)lParam);
            return true;
        case kDockIconsMessage:
            ReapplyDockIcons();
            RefreshPendingPackIcons();
            return true;
        case WM_TIMER:
            if (wParam == kCornerTimer) {
                CornerTick();
                return true;
            }
            if (wParam == kGuardTimer) {
                GuardTick(w);
                return true;
            }
            if (wParam == kReopenTimer) {
                KillTimer(w, kReopenTimer);
                g_lastDeactivateClose = 0;
                Show();
                return true;
            }
            return false;
    }
    return false;
}

LRESULT CALLBACK ModWindowProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    if (LaunchpadModMessage(msg, wParam, lParam)) return 0;
    if (msg == SharedRaw::Msg()) return 0;  // the bar took the mouse over (SharedRaw)
    switch (msg) {
        case kAppBarMessage:
            if (wParam == ABN_POSCHANGED) ScheduleOverWindows(false);
            return 0;
        case WM_DISPLAYCHANGE:
            ScheduleOverWindows(false);
            break;
        case kUpdateOverWindowsMessage:
            UpdateOverWindows();
            return 0;
        case WM_TIMER:
            if (wParam == kGlassTimer) {
                try { GlassTick(); } catch (...) {}
                return 0;
            }
            if (wParam == kHealTimer) {
                // Hide taskbar buttons parked far outside the active row.
                try {
                    if (!g_unloading && g_buttons) {
                        for (auto& b : *g_buttons) {
                            auto btn = b.element.get();
                            if (!btn) continue;
                            auto slot = wuxc::Primitives::LayoutInformation::GetLayoutSlot(btn);
                            bool parked = slot.Y < -1000;
                            auto visual = wuxh::ElementCompositionPreview::GetElementVisual(btn);
                            if (visual.IsVisible() == parked) visual.IsVisible(!parked);
                        }
                    }
                } catch (...) {}

                // Original heal behavior remains unchanged below.
                try {
                    // A missed PointerExited (a window opening under the
                    // pointer, the taskbar being rebuilt) would leave the
                    // hover set for good, keeping icons magnified or shifted
                    // and skipping the reset below. Trust the cursor instead.
                    if (!g_unloading && g_pointerOver && !g_launchpadOpen &&
                        !PointerOverAnyTaskbar()) {
                        g_pointerOver = false;
                        StartFrames();
                    }
                    if (!g_unloading && !g_pointerOver && !g_launchpadOpen) {
                        // Nothing is hovered, so everything should be at rest.
                        bool staleMagnification = false;
                        for (auto const& item : g_row) {
                            if (item.scale != 1.0f || item.shift != 0) {
                                staleMagnification = true;
                                break;
                            }
                        }
                        if (staleMagnification) {
                            // BuildRow normally puts these back when icons
                            // leave the row; clearing it skips that, so reset
                            // the Recycle Bin and the dividers here too.
                            if (Plate* p = GetRowPlate(g_rowParent.get())) {
                                try {
                                    SetTrashScale(*p, 1.0f, 0, 0);
                                } catch (...) {
                                }
                                try {
                                    SetAppsDividerShift(*p, 0);
                                } catch (...) {
                                }
                            }
                            g_row.clear();
                            g_rowParent = nullptr;
                            g_maxGrowth = g_lastGrowth = 0;
                        }
                        MarkPlatesDirty();
                        NudgeIndicators(10);
                    }
                } catch (...) {}
                return 0;
            }
            if (wParam == kThumbTimer) {
                try { SweepThumbnails(); } catch (...) {}
                return 0;
            }
            if (wParam == kAutoHideTimer) {
                try { AutoHideTick(); } catch (...) {}
                return 0;
            }
            break;
        case WM_INPUT:
            try { OnRawMouse(hWnd, lParam); } catch (...) {}
            break;  // DefWindowProc cleans up the raw input
        case kTrashChangedMessage:
            CheckRecycleBinSoon();
            return 0;
        case kTrashCheckedMessage:
            if (!g_unloading) {
                try { UpdateTrashIcons(); } catch (...) {}
            }
            return 0;
    }
    return DefWindowProc(hWnd, msg, wParam, lParam);
}

// ---------------------------------------------------------------------------
// Per-app volume: scroll over an app's icon to change its volume, Ctrl+click
// it to mute or unmute. Based on m417z's "Taskbar Volume Control Per-App"
// mod (GPL-3.0).
// ---------------------------------------------------------------------------

namespace AppVolume {

struct Config {
    bool enabled = true;
    int step = 10;
    bool terse = false;
    bool noAutoMute = false;
    bool touchpadScroll = true;
} g_cfg;

void LoadSettings() {
    g_cfg.enabled = Wh_GetIntSetting(L"volume.enabled");
    g_cfg.step = std::clamp(Wh_GetIntSetting(L"volume.step"), 1, 100);
    g_cfg.terse = Wh_GetIntSetting(L"volume.terseFormat");
    g_cfg.noAutoMute = Wh_GetIntSetting(L"volume.noAutoMute");
    g_cfg.touchpadScroll = Wh_GetIntSetting(L"volume.touchpadScroll");
}

// ---- Audio sessions ----

IMMDeviceEnumerator* g_enumerator = nullptr;

const GUID kIID_IMMDeviceEnumerator = {
    0xA95664D2, 0x9614, 0x4F35, {0xA7, 0x46, 0xDE, 0x8D, 0xB6, 0x36, 0x17, 0xE6}};
const GUID kCLSID_MMDeviceEnumerator = {
    0xBCDE0395, 0xE52F, 0x467C, {0x8E, 0x3D, 0xC4, 0x57, 0x92, 0x91, 0x69, 0x2E}};
const GUID kIID_IAudioSessionManager2 = {
    0x77AA99A0, 0x1BD6, 0x484F, {0x8B, 0xC7, 0x2C, 0x65, 0x4C, 0x9A, 0x9B, 0x6F}};

void InitAudio() {
    if (FAILED(CoCreateInstance(kCLSID_MMDeviceEnumerator, nullptr, CLSCTX_INPROC_SERVER,
                                kIID_IMMDeviceEnumerator, (LPVOID*)&g_enumerator))) {
        g_enumerator = nullptr;
    }
}

// Calls back for each audio session (system sounds excluded) with its process
// ID. The callback returns false to stop. Returns true if any session was seen.
using SessionCallback = std::function<bool(DWORD pid, IAudioSessionControl2* control)>;

bool ForEachAudioSession(const SessionCallback& callback) {
    if (!g_enumerator) {
        InitAudio();
        if (!g_enumerator) return false;
    }

    winrt::com_ptr<IMMDevice> device;
    if (FAILED(g_enumerator->GetDefaultAudioEndpoint(eRender, eConsole, device.put()))) {
        return false;
    }
    winrt::com_ptr<IAudioSessionManager2> manager;
    if (FAILED(device->Activate(kIID_IAudioSessionManager2, CLSCTX_ALL, nullptr,
                                manager.put_void()))) {
        return false;
    }
    winrt::com_ptr<IAudioSessionEnumerator> sessions;
    if (FAILED(manager->GetSessionEnumerator(sessions.put()))) return false;
    int count = 0;
    if (FAILED(sessions->GetCount(&count))) return false;

    bool found = false;
    for (int i = 0; i < count; i++) {
        winrt::com_ptr<IAudioSessionControl> control;
        if (FAILED(sessions->GetSession(i, control.put()))) continue;
        winrt::com_ptr<IAudioSessionControl2> control2;
        if (FAILED(control->QueryInterface(__uuidof(IAudioSessionControl2), control2.put_void()))) {
            continue;
        }
        if (control2->IsSystemSoundsSession() == S_OK) continue;
        DWORD pid = 0;
        if (FAILED(control2->GetProcessId(&pid))) continue;
        found = true;
        if (!callback(pid, control2.get())) break;
    }
    return found;
}

// ---- Chromium keeps its audio in a separate process ----

std::wstring GetProcessCommandLine(HANDLE process) {
    PROCESS_BASIC_INFORMATION pbi;
    ULONG returned;
    if (!NT_SUCCESS(NtQueryInformationProcess(process, ProcessBasicInformation, &pbi, sizeof(pbi),
                                              &returned)) ||
        !pbi.PebBaseAddress) {
        return {};
    }
    PEB peb;
    if (!ReadProcessMemory(process, pbi.PebBaseAddress, &peb, sizeof(peb), nullptr)) return {};
    RTL_USER_PROCESS_PARAMETERS params;
    if (!ReadProcessMemory(process, peb.ProcessParameters, &params, sizeof(params), nullptr)) {
        return {};
    }
    std::wstring cmd(params.CommandLine.Length / sizeof(WCHAR), L'\0');
    if (!ReadProcessMemory(process, params.CommandLine.Buffer, cmd.data(),
                           params.CommandLine.Length, nullptr)) {
        return {};
    }
    return cmd;
}

DWORD FindChromiumAudioSubprocessUncached(DWORD rootPID) {
    HANDLE snapshot = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    if (snapshot == INVALID_HANDLE_VALUE) return 0;

    // Build a parent -> children map for the whole process list.
    std::unordered_map<DWORD, std::vector<DWORD>> children;
    PROCESSENTRY32 pe{};
    pe.dwSize = sizeof(pe);
    if (Process32First(snapshot, &pe)) {
        do {
            if (pe.th32ProcessID != pe.th32ParentProcessID) {
                children[pe.th32ParentProcessID].push_back(pe.th32ProcessID);
            }
        } while (Process32Next(snapshot, &pe));
    }
    CloseHandle(snapshot);

    // Collect every descendant (children, grandchildren, etc.).
    std::vector<DWORD> descendants;
    std::unordered_set<DWORD> visited{rootPID};
    std::vector<DWORD> queue{rootPID};
    for (size_t i = 0; i < queue.size() && descendants.size() < 512; i++) {
        auto it = children.find(queue[i]);
        if (it == children.end()) continue;
        for (DWORD child : it->second) {
            if (visited.insert(child).second) {
                descendants.push_back(child);
                queue.push_back(child);
            }
        }
    }
    if (descendants.empty()) return 0;

    // Prefer Chromium's dedicated audio-service utility process.
    for (DWORD pid : descendants) {
        HANDLE process = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION | PROCESS_VM_READ,
                                     FALSE, pid);
        if (!process) continue;
        std::wstring cmd = GetProcessCommandLine(process);
        CloseHandle(process);
        if (cmd.empty()) continue;

        int argc = 0;
        LPWSTR* argv = CommandLineToArgvW(cmd.c_str(), &argc);
        if (!argv) continue;
        bool isUtility = false;
        bool isAudioService = false;
        for (int j = 0; j < argc; j++) {
            if (wcscmp(argv[j], L"--type=utility") == 0) {
                isUtility = true;
            } else if (wcscmp(argv[j],
                              L"--utility-sub-type=audio.mojom.AudioService") == 0) {
                isAudioService = true;
            }
        }
        LocalFree(argv);
        if (isUtility && isAudioService) return pid;
    }

    // Fallback for WebView2, CEF, and other embedded-browser process layouts:
    // use any descendant that actually owns an audio session.
    std::unordered_set<DWORD> descendantSet(descendants.begin(), descendants.end());
    DWORD found = 0;
    ForEachAudioSession([&](DWORD sessionPID, IAudioSessionControl2*) {
        if (descendantSet.count(sessionPID)) {
            found = sessionPID;
            return false;
        }
        return true;
    });
    return found;
}
struct SubprocessCacheEntry {
    DWORD pid;
    ULONGLONG time;
};
std::unordered_map<DWORD, SubprocessCacheEntry> g_subprocessCache;
constexpr ULONGLONG kSubprocessCacheMs = 5000;

DWORD FindChromiumAudioSubprocess(DWORD parentPID) {
    ULONGLONG now = GetTickCount64();
    auto it = g_subprocessCache.find(parentPID);
    if (it != g_subprocessCache.end()) {
        // Keep successful lookups for the normal TTL, but retry misses quickly:
        // audio may start just after the pointer first reaches the taskbar icon.
        ULONGLONG ttl = it->second.pid ? kSubprocessCacheMs : 500;
        if (now - it->second.time < ttl) return it->second.pid;
    }

    DWORD pid = FindChromiumAudioSubprocessUncached(parentPID);
    for (auto i = g_subprocessCache.begin(); i != g_subprocessCache.end();) {
        i = (now - i->second.time >= kSubprocessCacheMs)
                ? g_subprocessCache.erase(i)
                : std::next(i);
    }
    g_subprocessCache[parentPID] = {pid, now};
    return pid;
}

// ---- Changing the volume and the mute state ----

struct Result {
    int volume;  // 0-100
    bool muted;
};

std::optional<Result> AdjustForPID(DWORD targetPID, float add) {
    std::optional<Result> result;
    ForEachAudioSession([&](DWORD pid, IAudioSessionControl2* control) {
        if (pid != targetPID) return true;
        winrt::com_ptr<ISimpleAudioVolume> vol;
        if (FAILED(control->QueryInterface(__uuidof(ISimpleAudioVolume), vol.put_void()))) {
            return true;
        }
        float current = 0.0f;
        if (FAILED(vol->GetMasterVolume(&current))) return true;
        float next = std::clamp(current + add, 0.0f, 1.0f);
        if (FAILED(vol->SetMasterVolume(next, nullptr))) return true;

        Result r;
        r.volume = (int)(next * 100.0f + 0.5f);
        if (!g_cfg.noAutoMute) {
            // Muted once the volume reaches zero, unmuted on any other change.
            r.muted = next < 0.005f;
            vol->SetMute(r.muted, nullptr);
        } else {
            BOOL muted = FALSE;
            r.muted = SUCCEEDED(vol->GetMute(&muted)) && muted;
        }
        result = r;
        return true;
    });
    return result;
}

std::optional<Result> ToggleMuteForPID(DWORD targetPID) {
    std::optional<Result> result;
    ForEachAudioSession([&](DWORD pid, IAudioSessionControl2* control) {
        if (pid != targetPID) return true;
        winrt::com_ptr<ISimpleAudioVolume> vol;
        if (FAILED(control->QueryInterface(__uuidof(ISimpleAudioVolume), vol.put_void()))) {
            return true;
        }
        BOOL muted = FALSE;
        if (FAILED(vol->GetMute(&muted))) return true;
        if (FAILED(vol->SetMute(!muted, nullptr))) return true;

        Result r;
        r.muted = !muted;
        float current = 0.0f;
        r.volume = SUCCEEDED(vol->GetMasterVolume(&current)) ? (int)(current * 100.0f + 0.5f) : 0;
        result = r;
        return true;
    });
    return result;
}

std::optional<Result> AdjustVolume(DWORD pid, float add) {
    auto result = AdjustForPID(pid, add);
    if (result) return result;
    if (DWORD sub = FindChromiumAudioSubprocess(pid)) result = AdjustForPID(sub, add);
    return result;
}

std::optional<Result> ToggleMute(DWORD pid) {
    auto result = ToggleMuteForPID(pid);
    if (result) return result;
    if (DWORD sub = FindChromiumAudioSubprocess(pid)) result = ToggleMuteForPID(sub);
    return result;
}

// ---- Finding the app behind a taskbar button ----
// The button's view model gives a WindowsUdk task item or group. Clicking it
// with a sentinel (see CTaskListWnd_HandleClick_Hook) hands back the native
// object, whose window gives the process.

thread_local bool g_captureTaskGroup;
thread_local void* g_capturedTaskGroup;

WCHAR g_clickSentinel[] = L"click-sentinel";
void* g_sentinelTaskGroup = nullptr;
void* g_sentinelTaskItem = nullptr;

void* QueryViaVtable(void* object, void* vtable) {
    void* ptr = object;
    while (*(void**)ptr != vtable) ptr = (void**)ptr + 1;
    return ptr;
}

using CWindowTaskItem_GetWindow_t = HWND(WINAPI*)(void* pThis);
CWindowTaskItem_GetWindow_t CWindowTaskItem_GetWindow;

using CImmersiveTaskItem_GetAppWindow_t = HWND(WINAPI*)(void* pThis);
CImmersiveTaskItem_GetAppWindow_t CImmersiveTaskItem_GetAppWindow;

void* CImmersiveTaskItem_vftable;
void* CImmersiveTaskItem_vftable_ITaskItem;

using TryGetItemFromContainer_t = void*(WINAPI*)(void** output, wux::UIElement* container);
TryGetItemFromContainer_t TryGetItemFromContainer_Window_Original;
TryGetItemFromContainer_t TryGetItemFromContainer_Group_Original;

using TaskListWindowViewModel_get_TaskItem_t = int(WINAPI*)(void* pThis, void** taskItem);
TaskListWindowViewModel_get_TaskItem_t TaskListWindowViewModel_get_TaskItem_Original;

using TaskListGroupViewModel_IsMultiWindow_t = bool(WINAPI*)(void* pThis);
TaskListGroupViewModel_IsMultiWindow_t TaskListGroupViewModel_IsMultiWindow_Original;

using ITaskGroup_IsRunning_t = bool(WINAPI*)(void* pThis);
ITaskGroup_IsRunning_t ITaskGroup_IsRunning_Original;
bool WINAPI ITaskGroup_IsRunning_Hook(void* pThis) {
    if (g_captureTaskGroup) {
        g_capturedTaskGroup = *(void**)pThis;
        return false;
    }
    return ITaskGroup_IsRunning_Original(pThis);
}

using CTaskGroup_GetNumItems_t = int(WINAPI*)(void* pThis);
CTaskGroup_GetNumItems_t CTaskGroup_GetNumItems;

HDPA GetTaskItemsArray(void* taskGroup) {
    // CTaskGroup::GetNumItems is just DPA_GetPtrCount(this->items), i.e.
    // *(int*)this[offset]. Called on an array of pointers to ints, it returns
    // the offset of the array member.
    static size_t offset = []() {
        constexpr int kSize = 256;
        int ints[kSize];
        int* intPtrs[kSize];
        for (int i = 0; i < kSize; i++) {
            ints[i] = i;
            intPtrs[i] = &ints[i];
        }
        return CTaskGroup_GetNumItems(intPtrs);
    }();
    return (HDPA)((void**)taskGroup)[offset];
}

using CTaskListWnd_HandleClick_t = HRESULT(WINAPI*)(void* pThis, void* taskGroup, void* taskItem,
                                                    void** launcherOptions);
CTaskListWnd_HandleClick_t CTaskListWnd_HandleClick_Original;
HRESULT WINAPI CTaskListWnd_HandleClick_Hook(void* pThis, void* taskGroup, void* taskItem,
                                             void** launcherOptions) {
    if (launcherOptions && *launcherOptions == &g_clickSentinel) {
        g_sentinelTaskGroup = taskGroup;
        g_sentinelTaskItem = taskItem;
        return S_OK;
    }
    return CTaskListWnd_HandleClick_Original(pThis, taskGroup, taskItem, launcherOptions);
}

using ReportClicked_t = int(WINAPI*)(void* pThis, void* param);
ReportClicked_t TaskItem_ReportClicked_Original;
ReportClicked_t TaskGroup_ReportClicked_Original;

void* GetNativeTaskItem(void* udkTaskItem) {
    g_sentinelTaskItem = nullptr;
    TaskItem_ReportClicked_Original(udkTaskItem, &g_clickSentinel);
    return g_sentinelTaskItem;
}

void* GetNativeTaskGroup(void* udkTaskGroup) {
    g_sentinelTaskGroup = nullptr;
    TaskGroup_ReportClicked_Original(udkTaskGroup, &g_clickSentinel);
    return g_sentinelTaskGroup;
}

// Everything above must have been found, or the lookups would misbehave (a
// sentinel click that isn't caught is a real click).
bool Ready() {
    return CWindowTaskItem_GetWindow && CImmersiveTaskItem_GetAppWindow &&
           CImmersiveTaskItem_vftable && CImmersiveTaskItem_vftable_ITaskItem &&
           TryGetItemFromContainer_Window_Original && TryGetItemFromContainer_Group_Original &&
           TaskListWindowViewModel_get_TaskItem_Original &&
           TaskListGroupViewModel_IsMultiWindow_Original && ITaskGroup_IsRunning_Original &&
           CTaskGroup_GetNumItems && CTaskListWnd_HandleClick_Original &&
           TaskItem_ReportClicked_Original && TaskGroup_ReportClicked_Original;
}

winrt::com_ptr<::IUnknown> GetUdkTaskItem(wux::UIElement element) {
    winrt::com_ptr<::IUnknown> viewModel;
    TryGetItemFromContainer_Window_Original(viewModel.put_void(), &element);
    if (!viewModel) return nullptr;
    winrt::com_ptr<::IUnknown> taskItem;
    TaskListWindowViewModel_get_TaskItem_Original(viewModel.get(), taskItem.put_void());
    return taskItem;
}

void* GetUdkTaskGroup(wux::UIElement element) {
    winrt::com_ptr<::IUnknown> viewModel;
    TryGetItemFromContainer_Group_Original(viewModel.put_void(), &element);
    if (!viewModel) return nullptr;
    g_capturedTaskGroup = nullptr;
    g_captureTaskGroup = true;
    TaskListGroupViewModel_IsMultiWindow_Original((void**)viewModel.get() - 1);
    g_captureTaskGroup = false;
    return g_capturedTaskGroup;
}

HWND GetWindowFromTaskItem(void* taskItem) {
    if (!taskItem) return nullptr;
    if (*(void**)taskItem == CImmersiveTaskItem_vftable_ITaskItem) {
        return CImmersiveTaskItem_GetAppWindow(QueryViaVtable(taskItem, CImmersiveTaskItem_vftable));
    }
    return CWindowTaskItem_GetWindow(taskItem);
}

// Returns true when the process currently owns an audio session on the
// default output device. This lets grouped taskbar buttons select the window
// that is actually producing sound instead of blindly using the first item.
bool HasAudioSessionForPID(DWORD targetPID) {
    if (!targetPID) return false;
    bool found = false;
    ForEachAudioSession([&](DWORD pid, IAudioSessionControl2*) {
        if (pid == targetPID) {
            found = true;
            return false;
        }
        return true;
    });
    return found;
}

DWORD ProcessIdFromTaskItem(void* taskItem) {
    if (!taskItem) return 0;
    HWND hWnd = GetWindowFromTaskItem(taskItem);
    if (!hWnd || !IsWindow(hWnd)) return 0;
    DWORD pid = 0;
    GetWindowThreadProcessId(hWnd, &pid);
    return pid;
}

DWORD GetProcessIdFromButton(wux::UIElement element) {
    // Normal, ungrouped taskbar button.
    if (auto udkItem = GetUdkTaskItem(element)) {
        if (DWORD pid = ProcessIdFromTaskItem(GetNativeTaskItem(udkItem.get()))) {
            return pid;
        }
    }

    // A grouped button can contain multiple windows. The first item isn't
    // necessarily the one producing audio (and can occasionally be stale),
    // so inspect every item and prefer the one with an active audio session.
    if (void* udkGroup = GetUdkTaskGroup(element)) {
        if (void* group = AppVolume::GetNativeTaskGroup(udkGroup)) {
            HDPA items = GetTaskItemsArray(group);
            if (items) {
                const int count = DPA_GetPtrCount(items);
                DWORD fallbackPID = 0;
                for (int i = 0; i < count; ++i) {
                    DWORD pid = ProcessIdFromTaskItem(DPA_GetPtr(items, i));
                    if (!pid) continue;
                    if (!fallbackPID) fallbackPID = pid;
                    if (HasAudioSessionForPID(pid)) return pid;
                }
                if (fallbackPID) return fallbackPID;
            }
        }
    }

    return 0;
}

// ---- The tooltip showing the volume ----

struct {
    wuxc::Primitives::Popup popup{nullptr};
    double cursorX = 0.0;
    double cursorY = 0.0;
    UINT_PTR hideTimer = 0;
} g_tip;

constexpr int kTooltipOffset = 12;

struct FrameAncestor {
    wux::FrameworkElement element{nullptr};
    bool isOverflow = false;
};

FrameAncestor FindFrameAncestor(wux::UIElement element) {
    auto parent = wuxm::VisualTreeHelper::GetParent(element);
    while (parent) {
        auto className = winrt::get_class_name(parent);
        if (className == L"Taskbar.TaskbarFrame") return {parent.try_as<wux::FrameworkElement>(), false};
        if (className == L"Taskbar.FlyoutFrame") return {parent.try_as<wux::FrameworkElement>(), true};
        parent = wuxm::VisualTreeHelper::GetParent(parent);
    }
    return {};
}

void CALLBACK HideTooltipTimerProc(HWND, UINT, UINT_PTR idTimer, DWORD) {
    KillTimer(nullptr, idTimer);
    g_tip.hideTimer = 0;
    try {
        if (g_tip.popup) g_tip.popup.IsOpen(false);
    } catch (...) {}
}

void HideTooltip() {
    if (g_tip.hideTimer) {
        KillTimer(nullptr, g_tip.hideTimer);
        g_tip.hideTimer = 0;
    }
    try {
        if (g_tip.popup) g_tip.popup.IsOpen(false);
    } catch (...) {}
    // Released so it isn't tied to a XamlRoot; the next one is made when needed.
    g_tip.popup = nullptr;
}

// The tooltip sits beside the pointer, inside the dock (the taskbar window is
// cut down to the dock, so anything above it wouldn't be drawn).
void UpdateTooltipPosition() {
    if (!g_tip.popup) return;
    auto border = g_tip.popup.Child().try_as<wux::FrameworkElement>();
    double height = border ? border.ActualHeight() : 0;
    g_tip.popup.HorizontalOffset(g_tip.cursorX + kTooltipOffset);
    g_tip.popup.VerticalOffset(g_tip.cursorY - height / 2);
}

void ShowTooltip(wux::FrameworkElement frame, bool isOverflow, double x, double y, PCWSTR text) {
    g_lastOwnPopupTick = GetTickCount64();
    if (!frame) return;

    if (!g_tip.popup) {
        wuxc::Border border;
        border.IsHitTestVisible(false);
        border.Padding(wux::ThicknessHelper::FromLengths(12, 6, 12, 6));
        border.CornerRadius(wux::CornerRadiusHelper::FromUniformRadius(4));

        wuxc::TextBlock textBlock;
        textBlock.FontSize(12);
        border.Child(textBlock);

        wuxc::Primitives::Popup popup;
        popup.IsHitTestVisible(false);
        if (isOverflow) popup.ShouldConstrainToRootBounds(false);
        popup.Child(border);
        border.SizeChanged([](auto&&, auto&&) { UpdateTooltipPosition(); });
        g_tip.popup = popup;
    }

    g_tip.cursorX = x;
    g_tip.cursorY = y;

    auto popup = g_tip.popup;
    auto border = popup.Child().try_as<wuxc::Border>();
    if (auto textBlock = border.Child().try_as<wuxc::TextBlock>()) {
        textBlock.Text(text);
        textBlock.Foreground(wuxm::SolidColorBrush(winrt::Windows::UI::Colors::White()));
    }
    winrt::Windows::UI::ViewManagement::UISettings ui;
    border.Background(wuxm::SolidColorBrush(
        ui.GetColorValue(winrt::Windows::UI::ViewManagement::UIColorType::Accent)));

    popup.XamlRoot(frame.XamlRoot());
    UpdateTooltipPosition();
    popup.IsOpen(true);

    if (g_tip.hideTimer) KillTimer(nullptr, g_tip.hideTimer);
    g_tip.hideTimer = SetTimer(nullptr, 0, 1000, HideTooltipTimerProc);
}

// Where the pointer is, in the coordinates the popup uses.
bool PointerInRoot(wux::FrameworkElement frame, wuxi::PointerRoutedEventArgs const& args,
                   double& x, double& y) {
    if (!frame) return false;
    auto point = args.GetCurrentPoint(frame).Position();
    auto root = frame.TransformToVisual(nullptr)
                    .TransformPoint({(float)point.X, (float)point.Y});
    x = root.X;
    y = root.Y;
    return true;
}

void ShowResultTooltip(wux::UIElement element, wuxi::PointerRoutedEventArgs const& args,
                       std::optional<Result> result) {
    auto ancestor = FindFrameAncestor(element);
    double x, y;
    if (!PointerInRoot(ancestor.element, args, x, y)) return;

    WCHAR text[64];
    if (!result) {
        wcscpy_s(text, g_cfg.terse ? L"ðŸ”•" : L"No audio session");
    } else if (result->muted) {
        wcscpy_s(text, g_cfg.terse ? L"ðŸ”‡" : L"Muted");
    } else {
        swprintf_s(text, g_cfg.terse ? L"ðŸ”Š %d%%" : L"Volume: %d%%", result->volume);
    }
    ShowTooltip(ancestor.element, ancestor.isOverflow, x, y, text);
}
// ---- Precision touchpad scrolling ----
// Some Precision Touchpads don't send a normal wheel event when scrolling over
// the taskbar. Read the two-finger HID reports directly while the pointer is
// over an app button, then apply the volume change on the taskbar/XAML thread.

constexpr USAGE kHidUsageTouchPad = 0x05;
constexpr USAGE kHidUsageContactId = 0x51;
constexpr USAGE kHidUsageContactCount = 0x54;
constexpr double kTouchpadStepHeight = 1.0 / 16.0;
constexpr ULONGLONG kTouchpadWheelSuppressMs = 150;
constexpr WCHAR kTouchpadWndClassName[] = L"Windhawk_TouchpadScrollWnd_" WH_MOD_ID;
constexpr UINT kTouchpadMsgHover = WM_APP + 1;
constexpr UINT kTouchpadMsgScroll = WM_APP + 2;
constexpr UINT kTouchpadMsgMouseWheel = WM_APP + 3;

bool g_touchpadWndClassRegistered = false;
HANDLE g_touchpadThread = nullptr;
std::atomic<HWND> g_touchpadWnd = nullptr;      // Dedicated raw-HID input thread.
std::atomic<HWND> g_touchpadUiWnd = nullptr;   // Created on the taskbar thread.
std::atomic<ULONGLONG> g_touchpadTwoFingersTick = 0;

// Accessed only on the taskbar/XAML thread.
struct TouchpadHoverState {
    winrt::weak_ref<wux::UIElement> element;
    HWND touchpadWnd = nullptr;
    RECT rect{};
    double originX = 0.0;
    double originY = 0.0;
    double scale = 1.0;
};
TouchpadHoverState g_touchpadHover;

// Published separately because WH_MOUSE_LL can run outside the XAML callback.
std::atomic<LONG> g_volumeHoverLeft{0};
std::atomic<LONG> g_volumeHoverTop{0};
std::atomic<LONG> g_volumeHoverRight{0};
std::atomic<LONG> g_volumeHoverBottom{0};
HHOOK g_mouseWheelHook = nullptr;  // written only on the hook thread
HANDLE g_mouseHookThread = nullptr;
DWORD g_mouseHookThreadId = 0;

void PublishVolumeHoverRect(const RECT& rect) {
    g_volumeHoverLeft.store(rect.left, std::memory_order_relaxed);
    g_volumeHoverTop.store(rect.top, std::memory_order_relaxed);
    g_volumeHoverRight.store(rect.right, std::memory_order_relaxed);
    g_volumeHoverBottom.store(rect.bottom, std::memory_order_relaxed);
}

void TouchpadHoverClear() {
    HWND hTouchpadWnd = g_touchpadHover.touchpadWnd;
    g_touchpadHover.element = nullptr;
    g_touchpadHover.touchpadWnd = nullptr;
    g_touchpadHover.rect = {};
    PublishVolumeHoverRect({});
    if (hTouchpadWnd && hTouchpadWnd == g_touchpadWnd) {
        PostMessageW(hTouchpadWnd, kTouchpadMsgHover, FALSE, 0);
    }
}

void ApplyTouchpadScroll(int steps) {
    if (g_unloading || !g_cfg.enabled || !Ready() || steps == 0) {
        return;
    }

    auto element = g_touchpadHover.element.get();
    if (!element) {
        return;
    }

    // Make sure the pointer is still over the same taskbar button. The hover
    // rectangle is refreshed by OnPointerMoved and includes the current DPI.
    POINT pt{};
    if (!GetCursorPos(&pt) || !PtInRect(&g_touchpadHover.rect, pt)) {
        TouchpadHoverClear();
        return;
    }

    DWORD pid = GetProcessIdFromButton(element);
    if (!pid) {
        Wh_Log(L"Touchpad volume: unable to resolve PID for taskbar button");
        return;
    }

    const float wheelDelta = (float)steps * (float)WHEEL_DELTA;
    const float add = wheelDelta * (float)g_cfg.step * (0.01f / (float)WHEEL_DELTA);
    const auto result = AdjustVolume(pid, add);
    if (result) {
        Wh_Log(L"Touchpad volume: PID=%u changed to %d%% (steps=%d)", pid, result->volume, steps);
    } else {
        Wh_Log(L"Touchpad volume: no audio session found for PID=%u", pid);
    }

    // Translate screen coordinates back to the XAML root used by the tooltip.
    const wf::Point rootPoint{
        (float)((pt.x - g_touchpadHover.originX) / g_touchpadHover.scale),
        (float)((pt.y - g_touchpadHover.originY) / g_touchpadHover.scale),
    };

    auto ancestor = FindFrameAncestor(element);
    if (!ancestor.element) {
        return;
    }

    WCHAR text[64];
    if (!result) {
        wcscpy_s(text, g_cfg.terse ? L"ðŸ”•" : L"No audio session");
    } else if (result->muted) {
        wcscpy_s(text, g_cfg.terse ? L"ðŸ”‡" : L"Muted");
    } else {
        swprintf_s(text, g_cfg.terse ? L"ðŸ”Š %d%%" : L"Volume: %d%%", result->volume);
    }
    ShowTooltip(ancestor.element, ancestor.isOverflow, rootPoint.X, rootPoint.Y, text);
}

// Convert high-resolution wheel deltas into full notches and reuse the same
// volume/tooltip path as the direct Precision Touchpad handler.
void ApplyMouseWheelDelta(int delta) {
    static int remainder = 0;  // Called only on the taskbar/XAML thread.
    if (g_unloading || !g_cfg.enabled || delta == 0) {
        return;
    }

    remainder += delta;
    const int steps = remainder / WHEEL_DELTA;
    if (!steps) {
        return;
    }
    remainder -= steps * WHEEL_DELTA;
    ApplyTouchpadScroll(steps);
}

// Some taskbar builds do not deliver physical mouse-wheel input to the
// TaskListButton XAML override. Catch it before XAML and forward it to the
// existing taskbar-thread volume handler. This does not consume wheel events
// outside the currently hovered app button.
LRESULT CALLBACK MouseWheelLowLevelHook(int code, WPARAM wParam, LPARAM lParam) {
    // Runs on the dedicated hook thread: g_cfg must not be read here (it is
    // owned by the taskbar thread). The hook only exists while the feature is
    // enabled - MouseWheelHookUpdate installs and removes it.
    if (code == HC_ACTION && wParam == WM_MOUSEWHEEL && !g_unloading) {
        const auto* info = reinterpret_cast<const MSLLHOOKSTRUCT*>(lParam);
        if (info) {
            const LONG left = g_volumeHoverLeft.load(std::memory_order_relaxed);
            const LONG top = g_volumeHoverTop.load(std::memory_order_relaxed);
            const LONG right = g_volumeHoverRight.load(std::memory_order_relaxed);
            const LONG bottom = g_volumeHoverBottom.load(std::memory_order_relaxed);
            const bool overAppButton = right > left && bottom > top &&
                info->pt.x >= left && info->pt.x < right &&
                info->pt.y >= top && info->pt.y < bottom;

            const ULONGLONG now = GetTickCount64();
            const ULONGLONG lastTouchpad =
                g_touchpadTwoFingersTick.load(std::memory_order_relaxed);
            const bool isRecentTouchpadGesture =
                lastTouchpad && now - lastTouchpad < kTouchpadWheelSuppressMs;

            if (overAppButton && !isRecentTouchpadGesture) {
                const SHORT delta = (SHORT)HIWORD(info->mouseData);
                HWND hUiWnd = g_touchpadUiWnd.load(std::memory_order_relaxed);
                if (delta && hUiWnd &&
                    PostMessageW(hUiWnd, kTouchpadMsgMouseWheel, (WPARAM)(USHORT)delta, 0)) {
                    Wh_Log(L"Mouse wheel routed to per-app volume: delta=%d", (int)delta);
                    return 1;  // Prevent a second XAML wheel event for the same notch.
                }
            }
        }
    }

    return CallNextHookEx(g_mouseWheelHook, code, wParam, lParam);
}

DWORD WINAPI MouseWheelHookThreadProc(void*) {
    MSG msg{};
    PeekMessageW(&msg, nullptr, WM_USER, WM_USER, PM_NOREMOVE);  // create the queue
    HHOOK hook = SetWindowsHookExW(WH_MOUSE_LL, MouseWheelLowLevelHook,
                                  ModuleInstance(), 0);
    g_mouseWheelHook = hook;
    if (!hook) {
        Wh_Log(L"Mouse wheel hook installation failed: %u", GetLastError());
        return 0;
    }
    Wh_Log(L"Mouse wheel low-level hook installed");
    while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }
    UnhookWindowsHookEx(hook);
    g_mouseWheelHook = nullptr;
    return 0;
}

void MouseWheelHookUpdate() {
    // The hook needs a thread that pumps messages, but it must not depend on
    // the taskbar window: at explorer startup the taskbar doesn't exist yet,
    // and the hook used to be skipped until the mod was restarted.
    if (g_cfg.enabled && !g_mouseHookThread) {
        g_mouseHookThread = CreateThread(nullptr, 0, MouseWheelHookThreadProc,
                                         nullptr, 0, &g_mouseHookThreadId);
        if (!g_mouseHookThread) {
            Wh_Log(L"Mouse wheel hook thread creation failed: %u", GetLastError());
        }
    } else if (!g_cfg.enabled && g_mouseHookThread) {
        PostThreadMessageW(g_mouseHookThreadId, WM_QUIT, 0, 0);
        WaitForSingleObject(g_mouseHookThread, 2000);
        CloseHandle(g_mouseHookThread);
        g_mouseHookThread = nullptr;
        g_mouseHookThreadId = 0;
    }
}

void MouseWheelHookUninit() {
    if (g_mouseHookThread) {
        PostThreadMessageW(g_mouseHookThreadId, WM_QUIT, 0, 0);
        WaitForSingleObject(g_mouseHookThread, 2000);
        CloseHandle(g_mouseHookThread);
        g_mouseHookThread = nullptr;
        g_mouseHookThreadId = 0;
    }
}

// The remaining HID state and functions run only on the dedicated touchpad
// input thread.
struct TouchpadDevice {
    std::vector<BYTE> preparsed;
    std::vector<USHORT> fingerCollections;
    USHORT contactCountCollection = 0;
    double rangeY = 0.0;
};

struct TouchpadContact {
    ULONG id;
    ULONG y;
    ULONG x;
};

struct TouchpadInputState {
    bool registered = false;
    std::vector<BYTE> inputBuffer;
    std::vector<TouchpadContact> frame;
    ULONG frameExpected = 0;
    ULONG frameReceived = 0;
    bool tracking = false;
    ULONG trackedIds[2]{};
    double lastY = 0.0;
    double accumulatedY = 0.0;
};
TouchpadInputState g_touchpadState;
std::unordered_map<HANDLE, std::optional<TouchpadDevice>> g_touchpadDevices;

const TouchpadDevice* GetTouchpadDevice(HANDLE hDevice) {
    auto [it, inserted] = g_touchpadDevices.try_emplace(hDevice);
    if (!inserted) {
        return it->second ? &*it->second : nullptr;
    }

    TouchpadDevice dev{};
    UINT size = 0;
    if (GetRawInputDeviceInfoW(hDevice, RIDI_PREPARSEDDATA, nullptr, &size) != 0 || !size) {
        return nullptr;
    }

    dev.preparsed.resize(size);
    if (GetRawInputDeviceInfoW(hDevice, RIDI_PREPARSEDDATA, dev.preparsed.data(), &size) == (UINT)-1) {
        return nullptr;
    }

    auto preparsed = (PHIDP_PREPARSED_DATA)dev.preparsed.data();
    HIDP_CAPS caps{};
    if (HidP_GetCaps(preparsed, &caps) != HIDP_STATUS_SUCCESS) {
        return nullptr;
    }

    USHORT valueCapsCount = caps.NumberInputValueCaps;
    std::vector<HIDP_VALUE_CAPS> valueCaps(valueCapsCount);
    if (!valueCapsCount ||
        HidP_GetValueCaps(HidP_Input, valueCaps.data(), &valueCapsCount, preparsed) != HIDP_STATUS_SUCCESS) {
        return nullptr;
    }

    bool hasContactCount = false;
    for (USHORT i = 0; i < valueCapsCount; ++i) {
        const HIDP_VALUE_CAPS& vc = valueCaps[i];
        if (vc.IsRange) {
            continue;
        }

        if (vc.UsagePage == HID_USAGE_PAGE_DIGITIZER && vc.NotRange.Usage == kHidUsageContactCount) {
            hasContactCount = true;
            dev.contactCountCollection = vc.LinkCollection;
        } else if (vc.UsagePage == HID_USAGE_PAGE_GENERIC && vc.NotRange.Usage == HID_USAGE_GENERIC_Y) {
            dev.fingerCollections.push_back(vc.LinkCollection);
            if (!dev.rangeY) {
                LONGLONG range = (LONGLONG)vc.LogicalMax - vc.LogicalMin;
                if (range <= 0 && vc.BitSize > 0 && vc.BitSize <= 32) {
                    range = (1LL << vc.BitSize) - 1;
                }
                dev.rangeY = (double)range;
            }
        }
    }

    const bool valid = hasContactCount && !dev.fingerCollections.empty() && dev.rangeY > 0;
    Wh_Log(L"Touchpad %p: valid=%d, slots=%u, range=%.0f", hDevice, valid,
           (UINT)dev.fingerCollections.size(), dev.rangeY);
    if (!valid) {
        return nullptr;
    }

    it->second = std::move(dev);
    return &*it->second;
}

void DetectPinch(const std::vector<TouchpadContact>& f) {
    static size_t fingers = 0;
    static double startSpread = 0;
    static bool fired = false;

    if (f.size() < 2) fired = false;  // fingers lifted: ready again
    if (f.size() < 4) {
        fingers = 0;
        return;
    }

    double cx = 0, cy = 0, spread = 0;
    for (auto& c : f) { cx += c.x; cy += c.y; }
    cx /= f.size();
    cy /= f.size();
    for (auto& c : f) spread += std::hypot(c.x - cx, c.y - cy);
    spread /= f.size();

    if (f.size() != fingers) {  // new gesture or finger count changed
        fingers = f.size();
        startSpread = spread;
    } else if (!fired && spread < startSpread * 0.75) {
        fired = true;
        if (HWND w = g_modWindow) PostMessageW(w, Launchpad::kPinchMessage, 0, 0);
    }
}

void OnTouchpadFrame(const TouchpadDevice& dev) {
    auto& state = g_touchpadState;
    if (g_lpPinch && g_lpEnabled) DetectPinch(state.frame);
    if (state.frame.size() != 2) {
        state.tracking = false;
        return;
    }

    const TouchpadContact& a = state.frame[0];
    const TouchpadContact& b = state.frame[1];
    const double y = ((double)a.y + b.y) / 2.0;

    if (!state.tracking ||
        !((a.id == state.trackedIds[0] && b.id == state.trackedIds[1]) ||
          (a.id == state.trackedIds[1] && b.id == state.trackedIds[0]))) {
        state.tracking = true;
        state.trackedIds[0] = a.id;
        state.trackedIds[1] = b.id;
        state.lastY = y;
        state.accumulatedY = 0.0;
        return;
    }

    // HID Y grows downwards, so upward two-finger movement increases volume.
    state.accumulatedY += state.lastY - y;
    state.lastY = y;

    const double stepHeight = dev.rangeY * kTouchpadStepHeight;
    const int steps = (int)(state.accumulatedY / stepHeight);
    if (!steps) {
        return;
    }
    state.accumulatedY -= steps * stepHeight;

    // Suppress only the synthetic wheel event associated with an actual
    // two-finger scroll. Do not suppress a mouse wheel just because two
    // fingers are resting on the touchpad.
    g_touchpadTwoFingersTick.store(GetTickCount64(), std::memory_order_relaxed);

    if (HWND hUiWnd = g_touchpadUiWnd.load(std::memory_order_relaxed)) {
        PostMessageW(hUiWnd, kTouchpadMsgScroll, (WPARAM)steps, 0);
    }
}

void OnTouchpadReport(const TouchpadDevice& dev, PCHAR report, ULONG length) {
    auto& state = g_touchpadState;
    auto preparsed = (PHIDP_PREPARSED_DATA)dev.preparsed.data();

    ULONG count = 0;
    if (HidP_GetUsageValue(HidP_Input, HID_USAGE_PAGE_DIGITIZER,
                           dev.contactCountCollection, kHidUsageContactCount,
                           &count, preparsed, report, length) == HIDP_STATUS_SUCCESS && count > 0) {
        state.frame.clear();
        state.frameExpected = count;
        state.frameReceived = 0;
    }

    // The reports for one frame can arrive separately, one contact per report.
    if (!state.frameExpected) {
        return;
    }

    for (USHORT collection : dev.fingerCollections) {
        if (state.frameReceived == state.frameExpected) {
            break;
        }

        ULONG y = 0;
        if (HidP_GetUsageValue(HidP_Input, HID_USAGE_PAGE_GENERIC, collection,
                               HID_USAGE_GENERIC_Y, &y, preparsed, report, length) != HIDP_STATUS_SUCCESS) {
            continue;
        }
        state.frameReceived++;

        USAGE usages[16];
        ULONG usageCount = ARRAYSIZE(usages);
        if (HidP_GetUsages(HidP_Input, HID_USAGE_PAGE_DIGITIZER, collection,
                           usages, &usageCount, preparsed, report, length) != HIDP_STATUS_SUCCESS ||
            std::find(usages, usages + usageCount, HID_USAGE_DIGITIZER_TIP_SWITCH) == usages + usageCount) {
            continue;
        }

        ULONG id = collection;
        HidP_GetUsageValue(HidP_Input, HID_USAGE_PAGE_DIGITIZER, collection,
                           kHidUsageContactId, &id, preparsed, report, length);
        ULONG x = 0;
        HidP_GetUsageValue(HidP_Input, HID_USAGE_PAGE_GENERIC, collection,
                           HID_USAGE_GENERIC_X, &x, preparsed, report, length);
        state.frame.push_back({id, y, x});
    }

    if (state.frameReceived == state.frameExpected) {
        OnTouchpadFrame(dev);
        state.frameExpected = 0;
    }
}

void OnTouchpadRawInput(HRAWINPUT hRawInput) {
    auto& state = g_touchpadState;
    if (!state.registered) {
        return;
    }

    UINT size = 0;
    if (GetRawInputData(hRawInput, RID_INPUT, nullptr, &size, sizeof(RAWINPUTHEADER)) != 0 || !size) {
        return;
    }

    state.inputBuffer.resize(size);
    if (GetRawInputData(hRawInput, RID_INPUT, state.inputBuffer.data(), &size,
                        sizeof(RAWINPUTHEADER)) == (UINT)-1) {
        return;
    }

    const RAWINPUT* raw = (const RAWINPUT*)state.inputBuffer.data();
    if (raw->header.dwType != RIM_TYPEHID) {
        return;
    }

    const TouchpadDevice* dev = GetTouchpadDevice(raw->header.hDevice);
    if (!dev) {
        return;
    }

    const RAWHID& hid = raw->data.hid;
    for (DWORD i = 0; i < hid.dwCount; ++i) {
        OnTouchpadReport(*dev, (PCHAR)hid.bRawData + i * hid.dwSizeHid, hid.dwSizeHid);
    }
}

bool GetTouchpadRawInputTarget(HWND* hTargetWnd) {
    UINT count = 0;
    GetRegisteredRawInputDevices(nullptr, &count, sizeof(RAWINPUTDEVICE));
    if (!count) {
        return false;
    }

    std::vector<RAWINPUTDEVICE> devices(count);
    if (GetRegisteredRawInputDevices(devices.data(), &count, sizeof(RAWINPUTDEVICE)) == (UINT)-1) {
        return false;
    }

    for (const auto& device : devices) {
        if (device.usUsagePage == HID_USAGE_PAGE_DIGITIZER && device.usUsage == kHidUsageTouchPad) {
            *hTargetWnd = device.hwndTarget;
            return true;
        }
    }
    return false;
}

void SetTouchpadHovered(HWND hWnd, bool hovered) {
    auto& state = g_touchpadState;
    if (hovered == state.registered) {
        return;
    }

    HWND hTargetWnd = nullptr;
    const bool hasTarget = GetTouchpadRawInputTarget(&hTargetWnd);
    if (hovered) {
        // Raw HID registration is process-wide per device usage. Don't replace
        // another mod or application's existing touchpad registration.
        if (hasTarget) {
            Wh_Log(L"Touchpad raw input is already registered to %p", hTargetWnd);
            return;
        }

        RAWINPUTDEVICE rid{};
        rid.usUsagePage = HID_USAGE_PAGE_DIGITIZER;
        rid.usUsage = kHidUsageTouchPad;
        rid.dwFlags = RIDEV_INPUTSINK;
        rid.hwndTarget = hWnd;
        if (!RegisterRawInputDevices(&rid, 1, sizeof(rid))) {
            Wh_Log(L"Touchpad RegisterRawInputDevices failed: %u", GetLastError());
            return;
        }
    } else {
        if (hasTarget && hTargetWnd == hWnd) {
            RAWINPUTDEVICE rid{};
            rid.usUsagePage = HID_USAGE_PAGE_DIGITIZER;
            rid.usUsage = kHidUsageTouchPad;
            rid.dwFlags = RIDEV_REMOVE;
            RegisterRawInputDevices(&rid, 1, sizeof(rid));
        }
        g_touchpadDevices.clear();
        state.frameExpected = 0;
        state.tracking = false;
    }

    state.registered = hovered;
}

LRESULT CALLBACK TouchpadWndProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    switch (uMsg) {
        case WM_INPUT:
            OnTouchpadRawInput((HRAWINPUT)lParam);
            return 0;
        case kTouchpadMsgHover:
            SetTouchpadHovered(hWnd, wParam != FALSE || (g_lpPinch && g_lpEnabled));
            return 0;
        case kTouchpadMsgScroll:
            ApplyTouchpadScroll((int)wParam);
            return 0;
        case kTouchpadMsgMouseWheel:
            ApplyMouseWheelDelta((SHORT)LOWORD(wParam));
            return 0;
    }
    return DefWindowProcW(hWnd, uMsg, wParam, lParam);
}

HINSTANCE GetTouchpadWndInstance() {
    HINSTANCE hInstance = nullptr;
    GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                           GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                       (LPCWSTR)&TouchpadWndProc, &hInstance);
    return hInstance;
}

HWND CreateTouchpadWnd() {
    return CreateWindowExW(0, kTouchpadWndClassName, L"", 0, 0, 0, 0, 0,
                           HWND_MESSAGE, nullptr, GetTouchpadWndInstance(), nullptr);
}

// This is called on the taskbar thread from TaskListButton::OnPointerMoved.
void TouchpadHoverUpdate(wux::UIElement element, wuxi::PointerRoutedEventArgs const& args) {
    HWND hTouchpadWnd = g_touchpadWnd.load(std::memory_order_relaxed);
    if (!hTouchpadWnd) {
        return;
    }

    auto frameworkElement = element.try_as<wux::FrameworkElement>();
    auto xamlRoot = element.XamlRoot();
    if (!frameworkElement || !xamlRoot) {
        return;
    }

    if (g_touchpadHover.element.get() != element || g_touchpadHover.touchpadWnd != hTouchpadWnd) {
        HWND hUiWnd = g_touchpadUiWnd.load(std::memory_order_relaxed);
        if (!hUiWnd) {
            hUiWnd = CreateTouchpadWnd();
            g_touchpadUiWnd.store(hUiWnd, std::memory_order_relaxed);
        }
        if (!hUiWnd || GetWindowThreadProcessId(hUiWnd, nullptr) != GetCurrentThreadId()) {
            return;
        }

        g_touchpadHover.element = winrt::make_weak(element);
        g_touchpadHover.touchpadWnd = hTouchpadWnd;
        PostMessageW(hTouchpadWnd, kTouchpadMsgHover, TRUE, 0);
    }

    // Recalculate geometry on each pointer move; the event's coordinates can
    // precede the cursor's final screen position.
    POINT pt{};
    if (!GetCursorPos(&pt)) {
        return;
    }

    auto transform = element.TransformToVisual(nullptr);
    auto rootPoint = transform.TransformPoint(args.GetCurrentPoint(element).Position());
    auto bounds = transform.TransformBounds(wf::Rect{
        0.0f, 0.0f, (float)frameworkElement.ActualWidth(), (float)frameworkElement.ActualHeight()});

    const double scale = xamlRoot.RasterizationScale();
    if (scale <= 0.0) {
        return;
    }

    const double originX = pt.x - rootPoint.X * scale;
    const double originY = pt.y - rootPoint.Y * scale;
    g_touchpadHover.rect = {
        (LONG)std::lround(originX + bounds.X * scale),
        (LONG)std::lround(originY + bounds.Y * scale),
        (LONG)std::lround(originX + (bounds.X + bounds.Width) * scale),
        (LONG)std::lround(originY + (bounds.Y + bounds.Height) * scale),
    };
    PublishVolumeHoverRect(g_touchpadHover.rect);
    g_touchpadHover.originX = originX;
    g_touchpadHover.originY = originY;
    g_touchpadHover.scale = scale;
}

// A touchpad gesture can temporarily produce PointerExited while the cursor
// remains over the button. Keep tracking in that case.
void TouchpadHoverEnd(wux::UIElement element, wuxi::PointerRoutedEventArgs const& args) {
    if (g_touchpadHover.element.get() != element) {
        return;
    }

    auto frameworkElement = element.try_as<wux::FrameworkElement>();
    auto position = args.GetCurrentPoint(element).Position();
    if (frameworkElement && position.X >= 0 && position.Y >= 0 &&
        position.X < frameworkElement.ActualWidth() && position.Y < frameworkElement.ActualHeight()) {
        return;
    }

    TouchpadHoverClear();
}

DWORD WINAPI TouchpadThread(LPVOID lpParameter) {
    HANDLE hReadyEvent = (HANDLE)lpParameter;
    HWND hWnd = CreateTouchpadWnd();
    g_touchpadWnd.store(hWnd, std::memory_order_relaxed);
    if (hWnd && g_lpPinch && g_lpEnabled) SetTouchpadHovered(hWnd, true);
    SetEvent(hReadyEvent);

    if (!hWnd) {
        return 1;
    }

    MSG msg{};
    BOOL bRet = 0;
    while ((bRet = GetMessageW(&msg, nullptr, 0, 0)) != 0) {
        if (bRet == -1) {
            break;
        }
        if (msg.hwnd == nullptr && msg.message == WM_APP) {
            PostQuitMessage(0);
            continue;
        }
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }

    SetTouchpadHovered(hWnd, false);
    DestroyWindow(hWnd);
    return 0;
}

void TouchpadThreadInit() {
    if (g_touchpadThread) {
        return;
    }

    if (!g_touchpadWndClassRegistered) {
        WNDCLASSW wc{};
        wc.lpfnWndProc = TouchpadWndProc;
        wc.hInstance = GetTouchpadWndInstance();
        wc.lpszClassName = kTouchpadWndClassName;
        if (!RegisterClassW(&wc)) {
            Wh_Log(L"Touchpad RegisterClass failed: %u", GetLastError());
            return;
        }
        g_touchpadWndClassRegistered = true;
    }

    HANDLE hReadyEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!hReadyEvent) {
        Wh_Log(L"Touchpad CreateEvent failed: %u", GetLastError());
        return;
    }

    g_touchpadThread = CreateThread(nullptr, 0, TouchpadThread, hReadyEvent, 0, nullptr);
    if (g_touchpadThread) {
        WaitForSingleObject(hReadyEvent, INFINITE);
    } else {
        Wh_Log(L"Touchpad CreateThread failed: %u", GetLastError());
    }
    CloseHandle(hReadyEvent);
}

void TouchpadThreadUninit() {
    if (!g_touchpadThread) {
        return;
    }

    g_touchpadWnd.store(nullptr, std::memory_order_relaxed);
    PostThreadMessageW(GetThreadId(g_touchpadThread), WM_APP, 0, 0);
    WaitForSingleObject(g_touchpadThread, INFINITE);
    CloseHandle(g_touchpadThread);
    g_touchpadThread = nullptr;
}

void TouchpadThreadUpdate() {
    TouchpadThreadUninit();  // restart so setting changes apply
    if (g_cfg.touchpadScroll || (g_lpPinch && g_lpEnabled)) {
        TouchpadThreadInit();
    }
}

// ---- The hooks on the taskbar's app buttons ----

using OnPointer_t = int(WINAPI*)(void* pThis, void* pArgs);

// The TaskListButton a hook was called for, or null for any other class.
wux::UIElement ButtonFromThis(void* pThis) {
    wux::UIElement element{nullptr};
    ((::IUnknown*)pThis)->QueryInterface(winrt::guid_of<wux::UIElement>(), winrt::put_abi(element));
    if (!element || winrt::get_class_name(element) != L"Taskbar.TaskListButton") return nullptr;
    return element;
}

wuxi::PointerRoutedEventArgs ArgsFrom(void* pArgs) {
    wuxi::PointerRoutedEventArgs args{nullptr};
    ((::IUnknown*)pArgs)->QueryInterface(winrt::guid_of<wuxi::PointerRoutedEventArgs>(),
                                         winrt::put_abi(args));
    return args;
}

// Scroll: change the volume.
OnPointer_t TaskListButton_OnPointerWheelChanged_Original;
int WINAPI TaskListButton_OnPointerWheelChanged_Hook(void* pThis, void* pArgs) {
    if (g_unloading || !g_cfg.enabled) {
        return TaskListButton_OnPointerWheelChanged_Original(pThis, pArgs);
    }

    try {
        auto element = ButtonFromThis(pThis);
        auto args = ArgsFrom(pArgs);
        if (!element || !args) {
            return TaskListButton_OnPointerWheelChanged_Original(pThis, pArgs);
        }

        if (g_cfg.touchpadScroll &&
            GetTickCount64() - g_touchpadTwoFingersTick.load(std::memory_order_relaxed) <
                kTouchpadWheelSuppressMs) {
            return TaskListButton_OnPointerWheelChanged_Original(pThis, pArgs);
        }

        const int delta = args.GetCurrentPoint(element).Properties().MouseWheelDelta();
        if (!delta) {
            Wh_Log(L"Volume: wheel event received with zero delta");
            return TaskListButton_OnPointerWheelChanged_Original(pThis, pArgs);
        }

        if (!Ready()) {
            Wh_Log(L"Volume: taskbar PID lookup hooks are not ready");
            return TaskListButton_OnPointerWheelChanged_Original(pThis, pArgs);
        }

        const DWORD pid = GetProcessIdFromButton(element);
        if (!pid) {
            Wh_Log(L"Volume: unable to resolve PID for taskbar button");
            return TaskListButton_OnPointerWheelChanged_Original(pThis, pArgs);
        }

        const float add = (float)delta * (float)g_cfg.step * (0.01f / (float)WHEEL_DELTA);
        const auto result = AdjustVolume(pid, add);
        if (result) {
            Wh_Log(L"Volume: PID=%u changed to %d%%", pid, result->volume);
        } else {
            Wh_Log(L"Volume: no audio session found for PID=%u", pid);
        }

        ShowResultTooltip(element, args, result);
        args.Handled(true);
        return 0;
    } catch (...) {
        Wh_Log(L"Volume change failed: 0x%08X", winrt::to_hresult());
    }

    return TaskListButton_OnPointerWheelChanged_Original(pThis, pArgs);
}

// Ctrl + click: mute or unmute.
OnPointer_t TaskListButton_OnPointerPressed_Original;
int WINAPI TaskListButton_OnPointerPressed_Hook(void* pThis, void* pArgs) {
    if (g_unloading || !g_cfg.enabled || GetKeyState(VK_CONTROL) >= 0 || !Ready()) {
        return TaskListButton_OnPointerPressed_Original(pThis, pArgs);
    }
    try {
        auto element = ButtonFromThis(pThis);
        auto args = ArgsFrom(pArgs);
        if (element && args && args.GetCurrentPoint(element).Properties().IsLeftButtonPressed()) {
            if (DWORD pid = GetProcessIdFromButton(element)) {
                ShowResultTooltip(element, args, ToggleMute(pid));
                args.Handled(true);
                return 0;
            }
        }
    } catch (...) {
        Wh_Log(L"Mute toggle failed: 0x%08X", winrt::to_hresult());
    }
    return TaskListButton_OnPointerPressed_Original(pThis, pArgs);
}

// Keep the tooltip beside the pointer while it's shown.
OnPointer_t TaskListButton_OnPointerMoved_Original;
int WINAPI TaskListButton_OnPointerMoved_Hook(void* pThis, void* pArgs) {
    if (!g_unloading && (g_tip.popup || g_touchpadWnd.load(std::memory_order_relaxed))) {
        try {
            auto element = ButtonFromThis(pThis);
            auto args = ArgsFrom(pArgs);
            if (element && args) {
                if (g_touchpadWnd.load(std::memory_order_relaxed)) {
                    TouchpadHoverUpdate(element, args);
                }

                if (g_tip.popup && g_tip.popup.IsOpen()) {
                    double x, y;
                    if (PointerInRoot(FindFrameAncestor(element).element, args, x, y)) {
                        g_tip.cursorX = x;
                        g_tip.cursorY = y;
                        UpdateTooltipPosition();
                    }
                }
            }
        } catch (...) {
            Wh_Log(L"Touchpad hover update failed: 0x%08X", winrt::to_hresult());
        }
    }
    return TaskListButton_OnPointerMoved_Original(pThis, pArgs);
}

OnPointer_t TaskListButton_OnPointerExited_Original;
int WINAPI TaskListButton_OnPointerExited_Hook(void* pThis, void* pArgs) {
    if (!g_unloading) {
        try {
            auto element = ButtonFromThis(pThis);
            auto args = ArgsFrom(pArgs);
            if (element && args) {
                if (g_touchpadWnd.load(std::memory_order_relaxed)) {
                    TouchpadHoverEnd(element, args);
                }
                if (g_tip.popup && g_tip.popup.IsOpen()) {
                    HideTooltip();
                }
            }
        } catch (...) {}
    }
    return TaskListButton_OnPointerExited_Original(pThis, pArgs);
}

// Runs on the taskbar's thread, before the hooks are removed.
void Uninit() {
    MouseWheelHookUninit();
    HideTooltip();
    g_touchpadHover.element = nullptr;
    g_touchpadHover.touchpadWnd = nullptr;
    g_touchpadHover.rect = {};
    PublishVolumeHoverRect({});
    if (g_enumerator) {
        g_enumerator->Release();
        g_enumerator = nullptr;
    }
}

}  // namespace AppVolume

// ---------------------------------------------------------------------------
// Genie minimize integration (MacOS Minimize Animation mod)
// ---------------------------------------------------------------------------
// The MacOS Minimize Animation mod ("genie") discovers a dock by the window
// properties and messages of WinMac Dock's protocol, so this mod speaks the
// same protocol on each taskbar window:
//
//   WinMac.Dock.GenieEdge.v2        1 = bottom edge (2 = left, 3 = right, 4 = top)
//   WinMac.Dock.GenieCenter.v2      packed screen pixel x/y of the dock's center
//   WinMac.Dock.GenieIconPixels.v2  resting icon size in pixels (neck width)
//   WinMac.Dock.GenieLookup.v3      "ask me where an app's icon is" flag
//   WinMac.Dock.GenieMaterial.v3    the taskbar window itself: the animation is
//                                   placed behind it (GenieMaterial.v3)
//   WinMac.Dock.GenieReveal.v1      message posted by the genie mod (wParam =
//                                   hold time in ms) to show the dock while it
//                                   animates to/from a hidden dock
//   WinMac.Dock.GenieLookup.v3      message (wParam = app window HWND) answered
//                                   with the packed screen pixel x/y of that
//                                   app's icon, or 0 if it isn't on the dock
//
// Selecting "Windows default" in the Dock's Minimize animation setting creates
// the WinMac.Dock.UseDefaultMinimize.v1 event, which keeps the genie mod from
// animating minimize/restore (its launch and close animations still use the
// dock geometry). With "Genie" the event is not present.
//
// Everything here that touches XAML runs on the taskbar's thread.

constexpr WCHAR kGenieDefaultEventName[] = L"Local\\WinMac.Dock.UseDefaultMinimize.v1";
constexpr WCHAR kGenieEdgeProp[] = L"WinMac.Dock.GenieEdge.v2";
constexpr WCHAR kGenieCenterProp[] = L"WinMac.Dock.GenieCenter.v2";
constexpr WCHAR kGenieIconProp[] = L"WinMac.Dock.GenieIconPixels.v2";
constexpr WCHAR kGenieLookupProp[] = L"WinMac.Dock.GenieLookup.v3";
constexpr WCHAR kGenieMaterialProp[] = L"WinMac.Dock.GenieMaterial.v3";
constexpr UINT_PTR kGenieSubclassId = 0x47454E31;  // "GEN1"

std::atomic<bool> g_genieMinimize{true};  // Genie selected (vs. Windows default)
std::atomic<HANDLE> g_genieDefaultEvent{nullptr};
std::vector<HWND> g_genieSubclassed;

// Creates or closes the event the genie mod looks for to leave minimize and
// restore alone when Windows' own animation is selected.
void GenieSetEnabled(bool enabled) {
    g_genieMinimize = enabled;
    if (enabled) {
        if (HANDLE h = g_genieDefaultEvent.exchange(nullptr)) CloseHandle(h);
    } else if (!g_genieDefaultEvent.load()) {
        HANDLE h = OpenEventW(EVENT_MODIFY_STATE | SYNCHRONIZE, FALSE, kGenieDefaultEventName);
        if (h) {
            SetEvent(h);
        } else {
            h = CreateEventW(nullptr, TRUE, TRUE, kGenieDefaultEventName);
        }
        if (h) g_genieDefaultEvent.store(h);
    }
}

DWORD GeniePackPoint(long x, long y) {
    if (x < -32768 || x > 32767 || y < -32768 || y > 32767) return 0;
    return (DWORD)(USHORT)(SHORT)x | ((DWORD)(USHORT)(SHORT)y << 16);
}

double GenieScaleFor(Plate const& p, HWND tb) {
    if (auto panel = p.panel.get()) {
        if (auto root = panel.XamlRoot()) {
            double scale = root.RasterizationScale();
            if (scale > 0) return scale;
        }
    }
    UINT dpi = tb ? GetDpiForWindow(tb) : 96;
    return dpi ? dpi / 96.0 : 1.0;
}

bool GenieWindowMatches(HWND w, HWND target) {
    if (!w || !target || !IsWindow(w)) return false;
    if (w == target) return true;
    HWND wr = GetAncestor(w, GA_ROOTOWNER);
    HWND tr = GetAncestor(target, GA_ROOTOWNER);
    if (wr && tr && wr == tr) return true;
    HWND wt = GetAncestor(w, GA_ROOT);
    HWND tt = GetAncestor(target, GA_ROOT);
    return wt && tt && wt == tt;
}

bool GenieTaskItemMatches(void* taskItem, HWND target) {
    return taskItem && GenieWindowMatches(AppVolume::GetWindowFromTaskItem(taskItem), target);
}

// Finds the dock button of an app window: its own task, or one of the windows
// in a grouped button. Falls back to the first button of the same process if
// the task item's window differs (UWP hosts and the like).
wux::UIElement GenieFindButton(HWND target) {
    if (!target || !g_buttons || !AppVolume::Ready()) return nullptr;
    DWORD targetPid = 0;
    GetWindowThreadProcessId(target, &targetPid);
    for (auto& b : *g_buttons) {
        auto el = b.element.get();
        if (!el || el.Visibility() != wux::Visibility::Visible) continue;
        auto ui = el.as<wux::UIElement>();
        bool matched = false;
        if (auto udkItem = AppVolume::GetUdkTaskItem(ui)) {
            matched = GenieTaskItemMatches(AppVolume::GetNativeTaskItem(udkItem.get()), target);
        }
        if (!matched) {
            if (void* udkGroup = AppVolume::GetUdkTaskGroup(ui)) {
                if (void* group = AppVolume::GetNativeTaskGroup(udkGroup)) {
                    if (HDPA items = AppVolume::GetTaskItemsArray(group)) {
                        const int count = DPA_GetPtrCount(items);
                        for (int i = 0; i < count && !matched; i++) {
                            matched = GenieTaskItemMatches(DPA_GetPtr(items, i), target);
                        }
                    }
                }
            }
        }
        if (matched) return ui;
    }
    if (targetPid) {
        for (auto& b : *g_buttons) {
            auto el = b.element.get();
            if (!el || el.Visibility() != wux::Visibility::Visible) continue;
            if (AppVolume::GetProcessIdFromButton(el.as<wux::UIElement>()) == targetPid) {
                return el.as<wux::UIElement>();
            }
        }
    }
    return nullptr;
}

// Screen pixel center of the icon `button` is drawn at on taskbar `tb`,
// packed as WinMac Dock's GeniePoint, or 0 if it can't be determined.
DWORD GenieButtonPoint(HWND tb, wux::UIElement button) {
    auto fe = button.try_as<wux::FrameworkElement>();
    if (!fe) return 0;
    auto row = wuxm::VisualTreeHelper::GetParent(fe).try_as<wux::FrameworkElement>();
    Plate* plate = GetRowPlate(row);
    auto panel = plate ? plate->panel.get() : nullptr;
    if (!plate || !panel) return 0;
    RECT wr{};
    if (!GetWindowRect(tb, &wr)) return 0;
    const double scale = GenieScaleFor(*plate, tb);
    auto origin = row.TransformToVisual(panel).TransformPoint({0, 0});
    const float centerY = plate->top + g_dockHeight / 2;
    float cx = 0, cy = centerY;
    bool placed = false;
    // If this is the row being magnified, aim where the icon is actually drawn
    // (the composition scale/shift isn't in TransformToVisual).
    if (g_rowParent.get() == row) {
        for (auto& item : g_row) {
            if (item.trash || item.element.get() != fe) continue;
            cx = origin.X + item.center + item.shift;
            cy = centerY + g_iconSize / 2 - item.scale * g_iconSize / 2;
            placed = true;
            break;
        }
    }
    if (!placed) {
        auto pt = fe.TransformToVisual(panel).TransformPoint(
            {(float)fe.ActualWidth() / 2, (float)fe.ActualHeight() / 2});
        cx = pt.X;
        cy = centerY;  // icons are moved down onto the plate's center (MeasurePlate)
    }
    long sx = std::lround(wr.left + cx * scale);
    long sy = std::lround(wr.top + cy * scale);
    return GeniePackPoint(sx, sy);
}

// Handles WinMac.Dock.GenieLookup.v3, sent on the taskbar window's thread.
DWORD GenieLookup(HWND tb, HWND target) {
    if (!target || g_unloading || !g_plates) return 0;
    try {
        wux::UIElement button = GenieFindButton(target);
        if (!button) return 0;
        return GenieButtonPoint(tb, button);
    } catch (...) {
        Wh_Log(L"[genie] lookup failed: 0x%08X", winrt::to_hresult());
        return 0;
    }
}

// Handles WinMac.Dock.GenieReveal.v1: show the dock and keep it up for `hold`
// ms (the length of the genie animation).
void GenieReveal(ULONGLONG hold) {
    if (g_unloading) return;
    if (hold > 10000) hold = 10000;
    ULONGLONG until = GetTickCount64() + hold + 100;
    if (until > g_genieRevealUntil) g_genieRevealUntil = until;
    if (g_autoHide) {
        SetDockHidden(false, true);
        StartFrames();
    }
}

LRESULT CALLBACK GenieTaskbarProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam,
                                  UINT_PTR idSubclass, DWORD_PTR refData) {
    if (!g_unloading && msg) {
        static const UINT lookupMsg = RegisterWindowMessageW(L"WinMac.Dock.GenieLookup.v3");
        static const UINT revealMsg = RegisterWindowMessageW(L"WinMac.Dock.GenieReveal.v1");
        if (msg == lookupMsg) return (LRESULT)GenieLookup(hWnd, (HWND)wParam);
        if (msg == revealMsg) {
            try { GenieReveal((ULONGLONG)wParam); } catch (...) {}
            return 0;
        }
    }
    return DefSubclassProc(hWnd, msg, wParam, lParam);
}

void GenieEnsureSubclass(HWND tb) {
    for (HWND h : g_genieSubclassed) {
        if (h == tb) return;
    }
    if (SetWindowSubclass(tb, GenieTaskbarProc, kGenieSubclassId, 0)) {
        g_genieSubclassed.push_back(tb);
    }
}

// Publishes the protocol properties on every taskbar window, from the dock's
// actual resting geometry (not the taskbar window's size). Called on the XAML
// thread whenever the plates were measured or moved.
void GeniePublishProps() {
    if (g_unloading || !g_plates) return;
    ForEachTaskbarWindow([](HWND tb) {
        GenieEnsureSubclass(tb);
        RECT wr{};
        if (!GetWindowRect(tb, &wr)) return;
        const int winW = wr.right - wr.left;
        Plate* plate = nullptr;
        double scale = 1.0;
        for (auto& p : *g_plates) {
            auto panel = p.panel.get();
            if (!panel || !p.root || p.root.Visibility() != wux::Visibility::Visible) continue;
            double sc = GenieScaleFor(p, tb);
            if (std::fabs(panel.ActualWidth() * sc - winW) > 3) continue;  // another taskbar
            plate = &p;
            scale = sc;
            break;
        }
        if (!plate || plate->baseWidth <= 0 || scale <= 0) return;
        long cx = std::lround(wr.left + (plate->baseLeft + plate->baseWidth / 2.0) * scale);
        long cy = std::lround(wr.top + (plate->top + g_dockHeight / 2.0) * scale);
        DWORD center = GeniePackPoint(cx, cy);
        if (center) SetPropW(tb, kGenieCenterProp, (HANDLE)(ULONG_PTR)center);
        int iconPx = std::clamp((int)std::lround(g_iconSize * scale), 1, 256);
        SetPropW(tb, kGenieIconProp, (HANDLE)(ULONG_PTR)iconPx);
        SetPropW(tb, kGenieEdgeProp, (HANDLE)1);  // bottom
        SetPropW(tb, kGenieLookupProp, (HANDLE)1);
        // The taskbar window is opaque where the dock is drawn; the genie is
        // inserted right behind it, so it comes out from behind the dock.
        SetPropW(tb, kGenieMaterialProp, (HANDLE)tb);
    });
}

// Removes the subclass and protocol properties on unload.
void GenieCleanup() {
    g_genieRevealUntil = 0;
    for (HWND tb : g_genieSubclassed) {
        if (!IsWindow(tb)) continue;
        RemoveWindowSubclass(tb, GenieTaskbarProc, kGenieSubclassId);
        RemovePropW(tb, kGenieEdgeProp);
        RemovePropW(tb, kGenieCenterProp);
        RemovePropW(tb, kGenieIconProp);
        RemovePropW(tb, kGenieLookupProp);
        RemovePropW(tb, kGenieMaterialProp);
    }
    g_genieSubclassed.clear();
    if (HANDLE h = g_genieDefaultEvent.exchange(nullptr)) CloseHandle(h);
}

// ---- Installing the hooks ----

bool HookTaskbarDllSymbols() {
    HMODULE module = LoadLibraryEx(L"taskbar.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!module) return false;

    WindhawkUtils::SYMBOL_HOOK taskbarDllHooks[] = {
        {
            {LR"(public: void __cdecl TrayUI::_StuckTrayChange(void))"},
            &TrayUI__StuckTrayChange_Original,
        },
        {
            {LR"(public: void __cdecl TrayUI::_HandleSettingChange(struct HWND__ *,unsigned int,unsigned __int64,__int64))"},
            &TrayUI__HandleSettingChange_Original,
            TrayUI__HandleSettingChange_Hook,
        },
        // Magnify over windows: the taskbar doesn't auto-hide
        {
            {LR"(public: void __cdecl TrayUI::_Hide(void))"},
            &TrayUI__Hide_Original,
            TrayUI__Hide_Hook,
            true,
        },
        {
            {LR"(private: void __cdecl CSecondaryTray::_AutoHide(bool))"},
            &CSecondaryTray__AutoHide_Original,
            CSecondaryTray__AutoHide_Hook,
            true,
        },
        // Where a button's right-click menu opens
        {
            {LR"(protected: long __cdecl CTaskListWnd::_ComputeJumpViewPosition(struct ITaskBtnGroup *,int,struct Windows::Foundation::Point &,enum Windows::UI::Xaml::HorizontalAlignment &,enum Windows::UI::Xaml::VerticalAlignment &)const )"},
            &CTaskListWnd_ComputeJumpViewPosition_Original,
            CTaskListWnd_ComputeJumpViewPosition_Hook,
            true,
        },
        {
            {LR"(struct tagRECT __cdecl ToRawPixelsInDesktopCoordinates(struct winrt::Windows::Foundation::Rect const &,unsigned int,struct HWND__ *))"},
            &ToRawPixelsInDesktopCoordinates_Original,
            ToRawPixelsInDesktopCoordinates_Hook,
            true,
        },

        // Per-app volume: finding the app behind a button
        {
            {LR"(public: virtual int __cdecl CTaskGroup::GetNumItems(void))"},
            &AppVolume::CTaskGroup_GetNumItems,
            nullptr,
            true,
        },
        {
            {LR"(public: virtual struct HWND__ * __cdecl CWindowTaskItem::GetWindow(void))"},
            &AppVolume::CWindowTaskItem_GetWindow,
            nullptr,
            true,
        },
        {
            {LR"(public: virtual struct HWND__ * __cdecl CImmersiveTaskItem::GetAppWindow(void))"},
            &AppVolume::CImmersiveTaskItem_GetAppWindow,
            nullptr,
            true,
        },
        {
            {LR"(const CImmersiveTaskItem::`vftable')"},
            &AppVolume::CImmersiveTaskItem_vftable,
            nullptr,
            true,
        },
        {
            {LR"(const CImmersiveTaskItem::`vftable'{for `ITaskItem'})"},
            &AppVolume::CImmersiveTaskItem_vftable_ITaskItem,
            nullptr,
            true,
        },
        {
            {LR"(public: virtual long __cdecl CTaskListWnd::HandleClick(struct ITaskGroup *,struct ITaskItem *,struct winrt::Windows::System::LauncherOptions const &))"},
            &AppVolume::CTaskListWnd_HandleClick_Original,
            AppVolume::CTaskListWnd_HandleClick_Hook,
            true,
        },
        {
            {LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::WindowsUdk::UI::Shell::implementation::TaskItem,struct winrt::WindowsUdk::UI::Shell::ITaskItem>::ReportClicked(void *))"},
            &AppVolume::TaskItem_ReportClicked_Original,
            nullptr,
            true,
        },
        {
            {LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::WindowsUdk::UI::Shell::implementation::TaskGroup,struct winrt::WindowsUdk::UI::Shell::ITaskGroup>::ReportClicked(void *))"},
            &AppVolume::TaskGroup_ReportClicked_Original,
            nullptr,
            true,
        },
    };
    return WindhawkUtils::HookSymbols(module, taskbarDllHooks, ARRAYSIZE(taskbarDllHooks));
}

// The name the symbol extraction script expects for a list of hooks that
// isn't one of the hook arrays itself.
using COMBINED_SH = WindhawkUtils::SYMBOL_HOOK;

// The system tray's hooks. Newer builds keep the tray in SystemTray.dll,
// older ones in Taskbar.View.dll (see TaskbarViewHasTray).
std::vector<COMBINED_SH> GetTrayHooks() {
    // SystemTray.dll, Taskbar.View.dll
    WindhawkUtils::SYMBOL_HOOK trayHooks[] = {
        {
            {LR"(private: double __cdecl winrt::SystemTray::implementation::SystemTrayController::GetFrameSize(enum winrt::WindowsUdk::UI::Shell::TaskbarSize))"},
            &SystemTrayController_GetFrameSize_Original,
            SystemTrayController_GetFrameSize_Hook,
            true,
        },
        {
            {LR"(private: double __cdecl winrt::SystemTray::implementation::SystemTraySecondaryController::GetFrameSize(enum winrt::WindowsUdk::UI::Shell::TaskbarSize))"},
            &SystemTraySecondaryController_GetFrameSize_Original,
            SystemTraySecondaryController_GetFrameSize_Hook,
            true,
        },
        {
            {LR"(private: void __cdecl winrt::SystemTray::implementation::SystemTrayController::UpdateFrameSize(void))"},
            &SystemTrayController_UpdateFrameSize_Original,
            SystemTrayController_UpdateFrameSize_Hook,
            true,
        },
        {
            {LR"(private: void __cdecl winrt::SystemTray::implementation::SystemTraySecondaryController::UpdateFrameSize(void))"},
            &SystemTraySecondaryController_UpdateFrameSize_Original,
            SystemTraySecondaryController_UpdateFrameSize_Hook,
            true,
        },
        {
            {LR"(public: __cdecl winrt::impl::consume_Windows_UI_Xaml_IFrameworkElement<struct winrt::SystemTray::SystemTrayFrame>::Height(double)const )"},
            &SystemTrayFrame_Height_Original,
            SystemTrayFrame_Height_Hook,
            true,
        },
    };
    return {std::make_move_iterator(std::begin(trayHooks)),
            std::make_move_iterator(std::end(trayHooks))};
}

// ---- Modern Windows 11 taskbar thumbnail flyout suppression ----
// On newer Windows 11 builds, thumbnail previews are created by Taskbar.View.dll
// as XAML hover flyouts. They don't necessarily use TaskListThumbnailWnd, so
// the HWND/WinEvent fallback above cannot reliably catch them. Intercept the
// ShowWindow/EnableWindow calls made while the taskbar creates the hover flyout,
// matching the approach used by the current Disable Taskbar Thumbnails mod.

std::atomic<DWORD> g_showTaskListButtonHoverFlyoutThreadId{0};
bool g_inTransitionToFlyoutVisibleStickyState = false;

struct HoverFlyoutWindowState {
    HWND hWnd = nullptr;
    int pendingCmdShow = SW_HIDE;
    BOOL pendingEnable = FALSE;
};

HoverFlyoutWindowState g_hoverFlyoutWindow;

using ShowWindow_t = decltype(&ShowWindow);
ShowWindow_t ShowWindow_Original = nullptr;
BOOL WINAPI ShowWindow_Hook(HWND hWnd, int nCmdShow) {
    if (g_showTaskListButtonHoverFlyoutThreadId == GetCurrentThreadId() &&
        !g_inTransitionToFlyoutVisibleStickyState) {
        Wh_Log(L"[thumbnail-hook] ShowWindow hwnd=%p cmd=%d", hWnd, nCmdShow);

        if (nCmdShow != SW_HIDE) {
            if (hWnd != g_hoverFlyoutWindow.hWnd) {
                g_hoverFlyoutWindow = {.hWnd = hWnd};
            }
            g_hoverFlyoutWindow.pendingCmdShow = nCmdShow;
            return TRUE;
        }

        if (hWnd == g_hoverFlyoutWindow.hWnd) {
            g_hoverFlyoutWindow.pendingCmdShow = SW_HIDE;
        }
    }

    return ShowWindow_Original(hWnd, nCmdShow);
}

using EnableWindow_t = decltype(&EnableWindow);
EnableWindow_t EnableWindow_Original = nullptr;
BOOL WINAPI EnableWindow_Hook(HWND hWnd, BOOL bEnable) {
    if (g_showTaskListButtonHoverFlyoutThreadId == GetCurrentThreadId() &&
        !g_inTransitionToFlyoutVisibleStickyState) {
        Wh_Log(L"[thumbnail-hook] EnableWindow hwnd=%p enable=%d", hWnd, bEnable);

        if (bEnable) {
            if (hWnd != g_hoverFlyoutWindow.hWnd) {
                g_hoverFlyoutWindow = {.hWnd = hWnd};
            }
            g_hoverFlyoutWindow.pendingEnable = bEnable;
            return TRUE;
        }

        if (hWnd == g_hoverFlyoutWindow.hWnd) {
            g_hoverFlyoutWindow.pendingEnable = FALSE;
        }
    }

    return EnableWindow_Original(hWnd, bEnable);
}

using HoverFlyoutModel_TransitionToFlyoutVisibleStickyState_t =
    void(WINAPI*)(void* pThis, void* param1);
HoverFlyoutModel_TransitionToFlyoutVisibleStickyState_t
    HoverFlyoutModel_TransitionToFlyoutVisibleStickyState_Original = nullptr;
void WINAPI HoverFlyoutModel_TransitionToFlyoutVisibleStickyState_Hook(
    void* pThis, void* param1) {
    Wh_Log(L"[thumbnail-hook] TransitionToFlyoutVisibleStickyState");
    if (!g_hideThumbnails) {
        HoverFlyoutModel_TransitionToFlyoutVisibleStickyState_Original(pThis, param1);
        return;
    }

    g_inTransitionToFlyoutVisibleStickyState = true;
    HoverFlyoutModel_TransitionToFlyoutVisibleStickyState_Original(pThis, param1);
    g_inTransitionToFlyoutVisibleStickyState = false;

    // A sticky flyout is the deliberate click-to-open state. Restore only the
    // final state requested by the taskbar after suppressing its hover phase.
    HWND hFlyoutWnd = g_hoverFlyoutWindow.hWnd;
    if (hFlyoutWnd) {
        if (int pendingCmdShow = g_hoverFlyoutWindow.pendingCmdShow) {
            ShowWindow_Original(hFlyoutWnd, pendingCmdShow);
        }
        if (BOOL pendingEnable = g_hoverFlyoutWindow.pendingEnable) {
            EnableWindow_Original(hFlyoutWnd, pendingEnable);
        }
    }

    g_hoverFlyoutWindow = {};
}

using HoverFlyoutController_ShowTaskListButtonHoverFlyout_t =
    void(WINAPI*)(void* pThis, void* param1, void* param2, int param3, int param4,
                  bool param5);
HoverFlyoutController_ShowTaskListButtonHoverFlyout_t
    HoverFlyoutController_ShowTaskListButtonHoverFlyout_Original = nullptr;
void WINAPI HoverFlyoutController_ShowTaskListButtonHoverFlyout_Hook(
    void* pThis, void* param1, void* param2, int param3, int param4, bool param5) {
    Wh_Log(L"[thumbnail-hook] ShowTaskListButtonHoverFlyout (current signature)");
    if (!g_hideThumbnails) {
        HoverFlyoutController_ShowTaskListButtonHoverFlyout_Original(
            pThis, param1, param2, param3, param4, param5);
        return;
    }

    g_showTaskListButtonHoverFlyoutThreadId = GetCurrentThreadId();
    HoverFlyoutController_ShowTaskListButtonHoverFlyout_Original(
        pThis, param1, param2, param3, param4, param5);
    g_showTaskListButtonHoverFlyoutThreadId = 0;
}

// Older Windows 11 builds used overloads with fewer parameters.
using HoverFlyoutController_ShowTaskListButtonHoverFlyout_Old1_t =
    void(WINAPI*)(void* pThis, void* param1, void* param2, int param3, int param4);
HoverFlyoutController_ShowTaskListButtonHoverFlyout_Old1_t
    HoverFlyoutController_ShowTaskListButtonHoverFlyout_Old1_Original = nullptr;
void WINAPI HoverFlyoutController_ShowTaskListButtonHoverFlyout_Old1_Hook(
    void* pThis, void* param1, void* param2, int param3, int param4) {
    Wh_Log(L"[thumbnail-hook] ShowTaskListButtonHoverFlyout (older signature 1)");
    if (!g_hideThumbnails) {
        HoverFlyoutController_ShowTaskListButtonHoverFlyout_Old1_Original(
            pThis, param1, param2, param3, param4);
        return;
    }

    g_showTaskListButtonHoverFlyoutThreadId = GetCurrentThreadId();
    HoverFlyoutController_ShowTaskListButtonHoverFlyout_Old1_Original(
        pThis, param1, param2, param3, param4);
    g_showTaskListButtonHoverFlyoutThreadId = 0;
}

using HoverFlyoutController_ShowTaskListButtonHoverFlyout_Old2_t =
    void(WINAPI*)(void* pThis, void* param1, void* param2, int param3);
HoverFlyoutController_ShowTaskListButtonHoverFlyout_Old2_t
    HoverFlyoutController_ShowTaskListButtonHoverFlyout_Old2_Original = nullptr;
void WINAPI HoverFlyoutController_ShowTaskListButtonHoverFlyout_Old2_Hook(
    void* pThis, void* param1, void* param2, int param3) {
    Wh_Log(L"[thumbnail-hook] ShowTaskListButtonHoverFlyout (older signature 2)");
    if (!g_hideThumbnails) {
        HoverFlyoutController_ShowTaskListButtonHoverFlyout_Old2_Original(
            pThis, param1, param2, param3);
        return;
    }

    g_showTaskListButtonHoverFlyoutThreadId = GetCurrentThreadId();
    HoverFlyoutController_ShowTaskListButtonHoverFlyout_Old2_Original(
        pThis, param1, param2, param3);
    g_showTaskListButtonHoverFlyoutThreadId = 0;
}

bool HookTaskbarViewSymbols(HMODULE module, bool withTray) {
    // Taskbar.View.dll
    WindhawkUtils::SYMBOL_HOOK taskbarViewHooks[] = {
        // Modern Windows 11 thumbnail flyouts (late 24H2 and newer).
        {
            {LR"(private: void __cdecl winrt::Taskbar::implementation::HoverFlyoutModel::TransitionToFlyoutVisibleStickyState(struct winrt::hstring))"},
            &HoverFlyoutModel_TransitionToFlyoutVisibleStickyState_Original,
            HoverFlyoutModel_TransitionToFlyoutVisibleStickyState_Hook,
            true,
        },
        {
            {LR"(private: void __cdecl winrt::Taskbar::implementation::HoverFlyoutController::ShowTaskListButtonHoverFlyout(class std::vector<struct winrt::weak_ref<struct winrt::Windows::UI::Xaml::FrameworkElement>,class std::allocator<struct winrt::weak_ref<struct winrt::Windows::UI::Xaml::FrameworkElement> > >,struct winrt::Windows::Foundation::Collections::IVector<struct winrt::Windows::Foundation::IInspectable> const &,enum winrt::WindowsUdk::UI::Shell::InputDeviceKind,enum winrt::WindowsUdk::UI::Shell::TaskbarFlyoutKind,bool))"},
            &HoverFlyoutController_ShowTaskListButtonHoverFlyout_Original,
            HoverFlyoutController_ShowTaskListButtonHoverFlyout_Hook,
            true,
        },
        {
            // Before KB5132057.
            {LR"(private: void __cdecl winrt::Taskbar::implementation::HoverFlyoutController::ShowTaskListButtonHoverFlyout(class std::vector<struct winrt::weak_ref<struct winrt::Windows::UI::Xaml::FrameworkElement>,class std::allocator<struct winrt::weak_ref<struct winrt::Windows::UI::Xaml::FrameworkElement> > >,struct winrt::Windows::Foundation::Collections::IVector<struct winrt::Windows::Foundation::IInspectable> const &,enum winrt::WindowsUdk::UI::Shell::InputDeviceKind,enum winrt::WindowsUdk::UI::Shell::TaskbarFlyoutKind))"},
            &HoverFlyoutController_ShowTaskListButtonHoverFlyout_Old1_Original,
            HoverFlyoutController_ShowTaskListButtonHoverFlyout_Old1_Hook,
            true,
        },
        {
            // Before the March 27, 2025 update.
            {LR"(private: void __cdecl winrt::Taskbar::implementation::HoverFlyoutController::ShowTaskListButtonHoverFlyout(class std::vector<struct winrt::weak_ref<struct winrt::Windows::UI::Xaml::FrameworkElement>,class std::allocator<struct winrt::weak_ref<struct winrt::Windows::UI::Xaml::FrameworkElement> > >,struct winrt::Windows::Foundation::Collections::IVector<struct winrt::Windows::Foundation::IInspectable> const &,enum winrt::WindowsUdk::UI::Shell::InputDeviceKind))"},
            &HoverFlyoutController_ShowTaskListButtonHoverFlyout_Old2_Original,
            HoverFlyoutController_ShowTaskListButtonHoverFlyout_Old2_Hook,
            true,
        },
        {
            {LR"(public: static double __cdecl winrt::Taskbar::implementation::TaskbarConfiguration::GetFrameSize(enum winrt::WindowsUdk::UI::Shell::TaskbarSize))"},
            &TaskbarConfiguration_GetFrameSize_Original,
            TaskbarConfiguration_GetFrameSize_Hook,
            true,
        },
        {
            {LR"(public: __cdecl winrt::impl::consume_Windows_UI_Xaml_IFrameworkElement<struct winrt::Taskbar::implementation::TaskbarFrame>::MaxHeight(double)const )"},
            &TaskbarFrame_MaxHeight_Original,
            nullptr,
            true,
        },
        {
            {LR"(public: __cdecl winrt::impl::consume_Windows_UI_Xaml_IFrameworkElement<struct winrt::Taskbar::implementation::TaskbarFrame>::Height(double)const )"},
            &TaskbarFrame_Height_Original,
            TaskbarFrame_Height_Hook,
            true,  // Gone in 24H2.
        },
        {
            {LR"(private: void __cdecl winrt::Taskbar::implementation::TaskbarController::OnGroupingModeChanged(void))"},
            &TaskbarController_OnGroupingModeChanged_Address,
            nullptr,
            true,
        },
        {
            {LR"(private: void __cdecl winrt::Taskbar::implementation::TaskbarController::UpdateFrameHeight(void))"},
            &TaskbarController_UpdateFrameHeight_Original,
            TaskbarController_UpdateFrameHeight_Hook,
            true,
        },
        {
            {LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::Taskbar::implementation::TaskbarFrame,struct winrt::Windows::UI::Xaml::Controls::IControlOverrides>::OnPointerMoved(void *))"},
            &TaskbarFrame_OnPointerMoved_Original,
            TaskbarFrame_OnPointerMoved_Hook,
            true,
        },
        {
            {LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::Taskbar::implementation::TaskbarFrame,struct winrt::Windows::UI::Xaml::Controls::IControlOverrides>::OnPointerExited(void *))"},
            &TaskbarFrame_OnPointerExited_Original,
            TaskbarFrame_OnPointerExited_Hook,
            true,
        },

        // Where a button's right-click menu opens
        {
            {LR"(public: void __cdecl winrt::Taskbar::implementation::TaskbarResources::OnTaskListButtonContextRequested(struct winrt::Windows::UI::Xaml::UIElement const &,struct winrt::Windows::UI::Xaml::Input::ContextRequestedEventArgs const &))"},
            &TaskbarResources_OnTaskListButtonContextRequested_Original,
            TaskbarResources_OnTaskListButtonContextRequested_Hook,
            true,
        },
        {
            {LR"(public: static void __cdecl winrt::Taskbar::implementation::TaskListButtonHandlers::HandleContextRequested(struct winrt::Windows::UI::Xaml::UIElement const &,struct winrt::Windows::UI::Xaml::Input::ContextRequestedEventArgs const &))"},
            &TaskListButtonHandlers_HandleContextRequested_Original,
            TaskListButtonHandlers_HandleContextRequested_Hook,
            true,
        },

        // Dragging apps to a new spot
        {
            {LR"(private: void __cdecl winrt::Taskbar::implementation::TaskListButton::OnDragStartedGesture(struct winrt::Windows::Foundation::Point))"},
            &TaskListButton_OnDragStartedGesture_Original,
            TaskListButton_OnDragStartedGesture_Hook,
            true,
        },
        {
            {LR"(private: void __cdecl winrt::Taskbar::implementation::TaskListButton::UpdateDrag(struct winrt::Windows::Foundation::Point))"},
            &TaskListButton_UpdateDrag_Original,
            TaskListButton_UpdateDrag_Hook,
            true,
        },
        {
            {LR"(private: void __cdecl winrt::Taskbar::implementation::TaskListButton::OnDragCompletedGesture(void))"},
            &TaskListButton_OnDragCompletedGesture_Original,
            TaskListButton_OnDragCompletedGesture_Hook,
            true,
        },

        // Icon resolution
        {
            {LR"(public: double __cdecl winrt::Taskbar::implementation::TaskbarConfiguration::GetIconHeightInViewPixels(void))"},
            &TaskbarConfiguration_GetIconHeightInViewPixels_Original,
            TaskbarConfiguration_GetIconHeightInViewPixels_Hook,
            true,
        },
        {
            {LR"(public: struct winrt::Taskbar::implementation::TaskbarFrameMetrics __cdecl winrt::Taskbar::implementation::TaskbarFrame::GetMetrics(void)const )"},
            &TaskbarFrame_GetMetrics_Original,
            TaskbarFrame_GetMetrics_Hook,
            true,
        },
        {
            {LR"(public: void __cdecl winrt::Taskbar::implementation::TaskListButton::IconHeight(double))"},
            &TaskListButton_IconHeight_Address,
            nullptr,
            true,
        },
        {
            {LR"(private: void __cdecl winrt::Taskbar::implementation::TaskListButton::UpdateButtonPadding(void))"},
            &TaskListButton_UpdateButtonPadding_Original,
            TaskListButton_UpdateButtonPadding_Hook,
            true,
        },
        {
            {LR"(private: void __cdecl winrt::Taskbar::implementation::TaskListButton::UpdateVisualStates(void))"},
            &TaskListButton_UpdateVisualStates_Original,
            TaskListButton_UpdateVisualStates_Hook,
            true,
        },
        {
            {LR"(private: void __cdecl winrt::Taskbar::implementation::TaskListButton::UpdateIconColumnDefinition(void))"},
            &TaskListButton_UpdateIconColumnDefinition_Original,
            TaskListButton_UpdateIconColumnDefinition_Hook,
            true,
        },
        {
            {LR"(private: void __cdecl winrt::Taskbar::implementation::TaskListButton::UpdateMultiWindowClip(void))"},
            &TaskListButton_UpdateMultiWindowClip_Original,
            TaskListButton_UpdateMultiWindowClip_Hook,
            true,
        },
        {
            {LR"(private: void __cdecl winrt::Taskbar::implementation::TaskListButton::CreateMultiWindowClip(void))"},
            &TaskListButton_CreateMultiWindowClip_Original,
            TaskListButton_CreateMultiWindowClip_Hook,
            true,
        },
        {
            {LR"(private: void __cdecl winrt::Taskbar::implementation::TaskListButton::UpdateBadge(void))"},
            &TaskListButton_UpdateBadge_Original,
            TaskListButton_UpdateBadge_Hook,
            true,
        },
        {
            {LR"(public: void __cdecl winrt::Taskbar::implementation::TaskListButton::OverlayIcon(struct winrt::Windows::Storage::Streams::IRandomAccessStream const &))"},
            &TaskListButton_OverlayIcon_Original,
            TaskListButton_OverlayIcon_Hook,
            true,
        },
        {
            {LR"(public: double __cdecl winrt::Taskbar::implementation::ExperienceToggleButton::IconHeight(void)const )"},
            &ExperienceToggleButton_IconHeight_get,
            nullptr,
            true,
        },
        {
            {LR"(public: void __cdecl winrt::Taskbar::implementation::ExperienceToggleButton::IconHeight(double))"},
            &ExperienceToggleButton_IconHeight_Original,
            ExperienceToggleButton_IconHeight_Hook,
            true,
        },
        {
            {LR"(protected: virtual void __cdecl winrt::Taskbar::implementation::ExperienceToggleButton::UpdateButtonPadding(void))"},
            &ExperienceToggleButton_UpdateButtonPadding_Original,
            ExperienceToggleButton_UpdateButtonPadding_Hook,
            true,
        },
        {
            {LR"(public: void __cdecl winrt::Microsoft::Windows::Taskbar::implementation::TaskbarComponentHost::IconHeight(double))"},
            &TaskbarComponentHost_IconHeight_Original,
            TaskbarComponentHost_IconHeight_Hook,
            true,
        },

        // Per-app volume
        {
            {LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::Taskbar::implementation::TaskListButton,struct winrt::Windows::UI::Xaml::Controls::IControlOverrides>::OnPointerWheelChanged(void *))"},
            &AppVolume::TaskListButton_OnPointerWheelChanged_Original,
            AppVolume::TaskListButton_OnPointerWheelChanged_Hook,
            true,
        },
        {
            {LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::Taskbar::implementation::TaskListButton,struct winrt::Windows::UI::Xaml::Controls::IControlOverrides>::OnPointerExited(void *))"},
            &AppVolume::TaskListButton_OnPointerExited_Original,
            AppVolume::TaskListButton_OnPointerExited_Hook,
            true,
        },
        {
            {LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::Taskbar::implementation::TaskListButton,struct winrt::Windows::UI::Xaml::Controls::IControlOverrides>::OnPointerMoved(void *))"},
            &AppVolume::TaskListButton_OnPointerMoved_Original,
            AppVolume::TaskListButton_OnPointerMoved_Hook,
            true,
        },
        {
            {LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::Taskbar::implementation::TaskListButton,struct winrt::Windows::UI::Xaml::Controls::IControlOverrides>::OnPointerPressed(void *))"},
            &AppVolume::TaskListButton_OnPointerPressed_Original,
            AppVolume::TaskListButton_OnPointerPressed_Hook,
            true,
        },
        {
            {LR"(struct winrt::Taskbar::TaskListWindowViewModel __cdecl TryGetItemFromContainer<struct winrt::Taskbar::TaskListWindowViewModel>(struct winrt::Windows::UI::Xaml::UIElement const &))"},
            &AppVolume::TryGetItemFromContainer_Window_Original,
            nullptr,
            true,
        },
        {
            {LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::Taskbar::implementation::TaskListWindowViewModel,struct winrt::Taskbar::ITaskListWindowViewModel>::get_TaskItem(void * *))"},
            &AppVolume::TaskListWindowViewModel_get_TaskItem_Original,
            nullptr,
            true,
        },
        {
            {LR"(struct winrt::Taskbar::TaskListGroupViewModel __cdecl TryGetItemFromContainer<struct winrt::Taskbar::TaskListGroupViewModel>(struct winrt::Windows::UI::Xaml::UIElement const &))"},
            &AppVolume::TryGetItemFromContainer_Group_Original,
            nullptr,
            true,
        },
        {
            {LR"(public: bool __cdecl winrt::Taskbar::implementation::TaskListGroupViewModel::IsMultiWindow(void)const )"},
            &AppVolume::TaskListGroupViewModel_IsMultiWindow_Original,
            nullptr,
            true,
        },
        {
            {LR"(public: __cdecl winrt::impl::consume_WindowsUdk_UI_Shell_ITaskGroup<struct winrt::WindowsUdk::UI::Shell::ITaskGroup>::IsRunning(void)const )"},
            &AppVolume::ITaskGroup_IsRunning_Original,
            AppVolume::ITaskGroup_IsRunning_Hook,
            true,
        },
    };
    // On builds where the tray is in Taskbar.View.dll too, its hooks go in the
    // same call, so the module's symbols are only looked up once.
    std::vector<COMBINED_SH> allHooks(std::make_move_iterator(std::begin(taskbarViewHooks)),
                                      std::make_move_iterator(std::end(taskbarViewHooks)));
    if (withTray) {
        for (auto& hook : GetTrayHooks()) allHooks.push_back(std::move(hook));
    }
    if (!WindhawkUtils::HookSymbols(module, allHooks.data(), allHooks.size())) return false;
    if (TaskListButton_IconHeight_Address) GetIconHeightOffset();  // find it up front
    return true;
}

bool HookTraySymbols(HMODULE module) {
    auto systemTrayHooks = GetTrayHooks();
    return WindhawkUtils::HookSymbols(module, systemTrayHooks.data(), systemTrayHooks.size());
}

// Taskbar.View.dll before version 2604 contains the system tray too; newer
// builds moved it into SystemTray.dll.
bool TaskbarViewHasTray(HMODULE module) {
    HRSRC res = FindResource(module, MAKEINTRESOURCE(VS_VERSION_INFO), RT_VERSION);
    HGLOBAL global = res ? LoadResource(module, res) : nullptr;
    void* data = global ? LockResource(global) : nullptr;
    VS_FIXEDFILEINFO* info = nullptr;
    UINT size = 0;
    if (!data || !VerQueryValue(data, L"\\", (void**)&info, &size) || !size) return false;
    return HIWORD(info->dwFileVersionMS) < 2604;
}

std::atomic<bool> g_taskbarViewHooked = false;
std::atomic<bool> g_trayHooked = false;

// Hooks whichever of the taskbar's DLLs are loaded and not hooked yet.
// Returns true if anything new was hooked.
HMODULE GetTaskbarViewModuleHandle() {
    HMODULE module = GetModuleHandle(L"Taskbar.View.dll");
    if (!module) module = GetModuleHandle(L"ExplorerExtensions.dll");
    return module;
}

bool HookTaskbarModules() {
    bool hooked = false;
    if (HMODULE view = GetTaskbarViewModuleHandle();
        view && !g_taskbarViewHooked.exchange(true)) {
        bool withTray = !GetModuleHandle(L"SystemTray.dll") && TaskbarViewHasTray(view) &&
                        !g_trayHooked.exchange(true);
        bool symbolsOk = HookTaskbarViewSymbols(view, withTray);
        Wh_Log(L"[thumbnail-hook] Taskbar view symbols: %s",
               symbolsOk ? L"installed" : L"FAILED");
        hooked = true;
    }
    if (HMODULE tray = GetModuleHandle(L"SystemTray.dll");
        tray && !g_trayHooked.exchange(true)) {
        HookTraySymbols(tray);
        hooked = true;
    }
    return hooked;
}

// The taskbar's DLLs load late when Explorer starts after the mod.
using LoadLibraryExW_t = decltype(&LoadLibraryExW);
LoadLibraryExW_t LoadLibraryExW_Original;
HMODULE WINAPI LoadLibraryExW_Hook(LPCWSTR name, HANDLE file, DWORD flags) {
    HMODULE module = LoadLibraryExW_Original(name, file, flags);
    if (module && (!g_taskbarViewHooked || !g_trayHooked) && HookTaskbarModules()) {
        Wh_ApplyHookOperations();
    }
    return module;
}

// ---------------------------------------------------------------------------
// Windhawk entry points
// ---------------------------------------------------------------------------

void LoadSettings() {
    g_dockSize = std::clamp(Wh_GetIntSetting(L"dock.size"), 0, 100);
    auto color = WindhawkUtils::StringSetting::make(L"dock.color");
    g_dockTheme = wcscmp(color, L"dark") == 0 ? 1 : wcscmp(color, L"light") == 0 ? 2 : 0;
    g_dockTint = std::clamp(Wh_GetIntSetting(L"dock.tint"), 0, 100);
    g_dockBlur = std::clamp(Wh_GetIntSetting(L"dock.blur"), 0, 100);
    g_dockGoldenGate = Wh_GetIntSetting(L"dock.goldenGate") != 0;
    // Amount 0-100 -> the icon grows to 1.0x-2.0x.
    g_scale = 1.0f + std::clamp(Wh_GetIntSetting(L"magnification.amount"), 0, 100) / 100.0f;
    g_magnificationRange = std::clamp(Wh_GetIntSetting(L"magnification.range"), 0, 100);
    g_animationMs = std::clamp(Wh_GetIntSetting(L"magnification.smoothing"), 0, 1000);
    g_magnifyOverWindows = Wh_GetIntSetting(L"magnification.overWindows");
    g_autoHide = Wh_GetIntSetting(L"behavior.autoHide");
    g_showTray = Wh_GetIntSetting(L"items.systemTray");
    g_hideOnlyMaximized = Wh_GetIntSetting(L"behavior.onlyWhenMaximized");
    g_hideNames = Wh_GetIntSetting(L"behavior.hideNames");
    g_thumbnailsOnDock = Wh_GetIntSetting(L"behavior.thumbnailsOnDock");
    g_hideThumbnails = Wh_GetIntSetting(L"behavior.hideThumbnailsV2");
    g_thumbnailAdjust = std::clamp(Wh_GetIntSetting(L"behavior.thumbnailAdjust"), -100, 100);
    {
        auto anim = WindhawkUtils::StringSetting::make(L"behavior.minimizeAnimation");
        GenieSetEnabled(wcscmp(anim, L"default") != 0);
    }
    if (!g_autoHide) g_dockHidden = false;
    g_appsDivider = Wh_GetIntSetting(L"items.appsDivider");
    g_showTrash = Wh_GetIntSetting(L"items.recycleBin");

    g_lpEnabled = Wh_GetIntSetting(L"launchpad.enabled");
    g_lpPinch = Wh_GetIntSetting(L"launchpad.pinch");
    g_lpColumns = std::clamp(Wh_GetIntSetting(L"launchpad.columns"), 3, 12);
    g_lpRows = std::clamp(Wh_GetIntSetting(L"launchpad.rows"), 2, 8);
    g_lpIconSize = std::clamp(Wh_GetIntSetting(L"launchpad.iconSize"), 40, 130);
    g_lpShowNames = Wh_GetIntSetting(L"launchpad.showNames");
    g_lpShowSearch = Wh_GetIntSetting(L"launchpad.showSearch");
    g_lpBlur = std::clamp(Wh_GetIntSetting(L"launchpad.blur"), 0, 100);
    g_lpDim = std::clamp(Wh_GetIntSetting(L"launchpad.dim"), 0, 100);
    g_lpAnimMs = std::clamp(Wh_GetIntSetting(L"launchpad.animation"), 0, 2000);
    g_lpMagnify = std::clamp(Wh_GetIntSetting(L"launchpad.magnification"), 0, 100);
    g_clickAnim = Wh_GetIntSetting(L"behavior.clickAnimation");
    g_lpCloseOnLaunch = Wh_GetIntSetting(L"launchpad.closeOnLaunch");
    g_lpCloseOnClickOutside = Wh_GetIntSetting(L"launchpad.closeOnClickOutside");
    g_lpAllApps = Wh_GetIntSetting(L"launchpad.allApps");
    g_lpAutoIcons = Wh_GetIntSetting(L"launchpad.autoIcons");
    {
        auto hotkey = WindhawkUtils::StringSetting::make(L"launchpad.hotkey");
        g_lpHotkey = wcscmp(hotkey, L"f4") == 0 ? 1
                     : wcscmp(hotkey, L"ctrlAltSpace") == 0 ? 2
                     : wcscmp(hotkey, L"ctrlAltL") == 0 ? 3
                     : wcscmp(hotkey, L"winShiftW") == 0 ? 4
                     : wcscmp(hotkey, L"win") == 0 ? 5 : 0;
        auto corner = WindhawkUtils::StringSetting::make(L"launchpad.hotCorner");
        g_lpHotCorner = wcscmp(corner, L"topLeft") == 0 ? 1
                        : wcscmp(corner, L"topRight") == 0 ? 2
                        : wcscmp(corner, L"bottomLeft") == 0 ? 3
                        : wcscmp(corner, L"bottomRight") == 0 ? 4 : 0;
        std::vector<std::wstring> paths;
        for (int i = 0, empty = 0; i < 200 && empty < 4; i++) {
            PCWSTR value = Wh_GetStringSetting(L"launchpad.shortcuts[%d]", i);
            if (value && *value) {
                paths.push_back(value);
                empty = 0;
            } else {
                empty++;
            }
            if (value) Wh_FreeStringSetting(value);
        }
        std::lock_guard lock(Launchpad::g_lock);
        Launchpad::g_settingPaths = std::move(paths);
    }

    AppVolume::LoadSettings();

    ComputeSizes();
    Wh_Log(L"Sizes: icon %.0f (loaded at %.0f), dock %.0f, taskbar %d, button margin %.1f",
           g_iconSize, g_iconLoadSize, g_dockHeight, g_taskbarHeight, g_buttonMargin);
}

BOOL Wh_ModInit() {
    LoadSettings();
    AppVolume::TouchpadThreadUpdate();
    g_managingAutoHide = Wh_GetIntValue(UserValueName(L"managingAutoHide").c_str(), 0);
    g_autoHideBefore = Wh_GetIntValue(UserValueName(L"autoHideBefore").c_str(), 0);
    g_shellJobWork = CreateThreadpoolWork(RunShellJob, nullptr, nullptr);
    LaunchpadInit();

    if (!HookTaskbarDllSymbols()) Wh_Log(L"taskbar.dll hooks failed; height won't change");
    HookTaskbarModules();

    // The modern XAML taskbar creates its hover flyout through Win32u.
    // Intercept these calls only while ShowTaskListButtonHoverFlyout is running.
    if (HMODULE win32u = GetModuleHandle(L"win32u.dll")) {
        if (auto p = GetProcAddress(win32u, "NtUserShowWindow")) {
            WindhawkUtils::SetFunctionHook((ShowWindow_t)p, ShowWindow_Hook,
                                           &ShowWindow_Original);
        } else {
            Wh_Log(L"NtUserShowWindow not found; modern thumbnail suppression unavailable");
        }
        if (auto p = GetProcAddress(win32u, "NtUserEnableWindow")) {
            WindhawkUtils::SetFunctionHook((EnableWindow_t)p, EnableWindow_Hook,
                                           &EnableWindow_Original);
        } else {
            Wh_Log(L"NtUserEnableWindow not found; modern thumbnail suppression may be incomplete");
        }
    } else {
        Wh_Log(L"win32u.dll not found; modern thumbnail suppression unavailable");
    }

    if (HMODULE kb = GetModuleHandle(L"kernelbase.dll")) {
        if (auto p = GetProcAddress(kb, "LoadLibraryExW")) {
            WindhawkUtils::SetFunctionHook((LoadLibraryExW_t)p, LoadLibraryExW_Hook,
                                           &LoadLibraryExW_Original);
        }
    }
    return TRUE;
}

void Wh_ModAfterInit() {
    // Besides the height, this makes the taskbar update all its buttons, which
    // runs the hooks that find them (and the taskbars they're in).
    if (g_taskbarHeight > 0) ApplyTaskbarHeight();
    ApplyMagnifyOverWindows();
    InstallThumbnailHook();
    // Independent of the taskbar window: it may not exist yet this early in
    // explorer startup, and the hook must still be installed.
    AppVolume::MouseWheelHookUpdate();
    if (HWND tb = FindTaskbar()) {
        RunFromWindowThread(tb, [](void*) {
            LaunchpadApplySettings();
        }, nullptr);
    }
    LaunchpadScanSoon();
}

// Runs before the hooks are removed, which the taskbar needs to go back to its
// normal height and icon size.
void Wh_ModBeforeUninit() {
    // The hooks stay in place until after this; stop them from applying the
    // dock's changes again.
    g_unloading = true;

    // Must run even if the taskbar window is already gone: the hook thread
    // executes mod code, so it can't outlive the unload.
    AppVolume::MouseWheelHookUninit();
    AppVolume::TouchpadThreadUninit();
    if (HWND hTouchpadUiWnd = AppVolume::g_touchpadUiWnd.exchange(nullptr)) {
        SendMessageW(hTouchpadUiWnd, WM_CLOSE, 0, 0);
    }
    if (AppVolume::g_touchpadWndClassRegistered) {
        UnregisterClassW(AppVolume::kTouchpadWndClassName, AppVolume::GetTouchpadWndInstance());
        AppVolume::g_touchpadWndClassRegistered = false;
    }

    if (HWND tb = FindTaskbar()) {
        RunFromWindowThread(tb, [](void*) { AppVolume::Uninit(); }, nullptr);
    }

    // Undo the changes to the taskbar's elements first, so that when it goes
    // back to its normal size below, it sizes its icons itself, with nothing
    // of ours left to override that.
    if (HWND tb = FindTaskbar()) {
        RunFromWindowThread(tb, [](void*) { ResetAll(); }, nullptr);
    }
    ApplyAutoHide();  // back off, if the mod turned it on
    UnregisterClass(kWindowClass, ModuleInstance());
    // Shell jobs first: they end by checking the Recycle Bin.
    for (PTP_WORK* work : {&g_shellJobWork, &g_trashWork}) {
        if (!*work) continue;
        WaitForThreadpoolWorkCallbacks(*work, FALSE);
        CloseThreadpoolWork(*work);
        *work = nullptr;
    }

    LaunchpadShutdownWork();

    if (g_taskbarHeight > 0) {
        g_taskbarHeight = 0;
        g_iconLoadSize = 0;
        ApplyTaskbarHeight();
    }
}

void Wh_ModSettingsChanged() {
    int oldTaskbarHeight = g_taskbarHeight;
    float oldIconLoadSize = g_iconLoadSize;
    // The frame loop and the hooks read the settings on the taskbar thread, so
    // they're loaded there too. Scale settings are read every frame; the
    // plates (with the Recycle Bin) are made again on the next frame, and the
    // spacing and icon sizes need a refresh.
    HWND tb = FindTaskbar();
    bool ran = tb && RunFromWindowThread(tb, [](void*) {
            LoadSettings();
            AppVolume::MouseWheelHookUpdate();
            if (g_showTray) RestoreHiddenTray();
            if (!g_lpEnabled) ReleaseLaunchpadButtons();
            else UpdateLaunchpadButtons();
            LaunchpadApplySettings();
            LaunchpadScanSoon();
            try { RemovePlates(); } catch (...) {}
            try { StopTrash(); } catch (...) {}
            for (auto& b : *g_buttons) {
                if (auto el = b.element.get()) {
                    try {
                        ApplySpacing(el);
                        ApplyButtonWidth(b, el);
                        ApplyIconColumn(b);
                        ApplyToolTip(b, el);
                    } catch (...) {}
                }
            }
            for (auto& i : *g_iconImages) {
                if (auto el = i.element.get()) {
                    try { ApplyIconSize(el); } catch (...) {}
                }
            }
            Launchpad::ReapplyDockIcons();
            g_row.clear();  // rebuilt with the new spacing on next hover
            g_rowParent = nullptr;
            MarkPlatesDirty();
        }, nullptr);
    if (!ran) {
        LoadSettings();
        AppVolume::MouseWheelHookUpdate();
    }
    AppVolume::TouchpadThreadUpdate();
    if (g_taskbarHeight != oldTaskbarHeight || g_iconLoadSize != oldIconLoadSize) {
        ApplyTaskbarHeight();
    }
    ApplyMagnifyOverWindows();  // the dock's height may have changed too
}