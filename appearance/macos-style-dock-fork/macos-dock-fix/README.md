# MacOS Style Dock fork - frozen icon layout fix

Patched source: `macos-style-dock-fork.wh.cpp` (based on the installed
`local@macos-style-dock-fork` 1.7 source).
Patch: `macos-dock-fix.patch`.

## What was wrong

The dock positions icons with composition transforms (scale + translation)
on top of the taskbar's own layout, and keeps a per-frame loop running while
those transforms animate. Several paths could leave that state frozen
half-way, which is what makes icons stay at the wrong position:

1. **Grow/spread math could hold the dock shifted with zero magnification.**
   `g_maxGrowth` is only allowed to shrink after the pointer leaves the
   dock. While the pointer is still over it (a gap, the dock's padding, or a
   row that momentarily measured empty), `growLeft` stayed at half the old
   maximum even when the magnified total had fallen to zero. Every icon was
   then left translated by +/- maxGrowth/2 and the frame loop stopped
   ("frozen"). Now `growLeft` is clamped into the dock's real extent
   (`[0, total]`) and `g_maxGrowth` resets once nothing is magnified, so zero
   magnification always means zero shift.

2. **A missed `PointerExited` kept the hover state forever.** If a window
   opens under the pointer or the taskbar tree is rebuilt, no exit event may
   arrive. `g_pointerOver` then stayed true, the icon under the last known
   pointer stayed magnified/shifted, and the 1-second heal timer was skipped
   exactly because `g_pointerOver` was set. The heal now checks the real
   cursor position against the taskbar window rects and clears the hover
   state when the pointer is not there.

3. **The heal reset skipped the Recycle Bin and dividers.** It cleared
   `g_row` directly, unlike `BuildRow`, so the trash scale and divider
   translations stayed applied. They are now reset explicitly.

4. **The frame loop could stop with work still queued.** `settled` was
   snapshotted before the spread step, but `PlaceIndicator` can call
   `NudgeIndicators()` (60 more frames) during it. `StopFrames()` then killed
   those frames, leaving indicators misplaced. The check now re-reads
   `g_platesDirtyFrames`/`g_indicatorFrames` before stopping.

5. **One exception froze every icon.** `MeasurePlate`, `BuildRow`,
   `SetScale`, `SetTrashScale`, `SetAppsDividerShift` and `ApplyPlate` ran
   unguarded inside `OnFrame`; a single recycled/disposed button threw, the
   frame handler caught it and called `StopFrames()`, freezing the whole row
   mid-animation. They are now guarded per plate/per icon so one bad element
   cannot stop the rest.

6. **NaN measurements could poison the layout.** `ActualWidth() <= 0` is
   false for NaN, so a button measured mid-layout could enter `GetIcons` and
   make centers/plate geometry (and `g_maxGrowth`, which then never recovers)
   NaN. Non-finite sizes/slots are now skipped, and non-finite transforms are
   ignored instead of applied.

## Applying it

Applied on 2026-12-15: the patched source was written to
`C:\ProgramData\Windhawk\ModsSource\local@macos-style-dock-fork.wh.cpp` and
recompiled with `windhawk-cli mod compile local@macos-style-dock-fork`
(elevated). Windhawk hot-reloaded it into the running explorer.exe
(`local@macos-style-dock-fork_1.7_382510.dll`), without restarting it.

To redo it by hand: open Windhawk -> MacOS Style Dock - Fork + Launchpad ->
Source / Code tab, paste `macos-style-dock-fork.wh.cpp` and save.

The patched file was syntax-checked with Windhawk's own compiler toolchain
(clang 20, `--target=x86_64-w64-mingw32`, C++23, `-fsyntax-only`): clean.

---

# Running-indicator dot missing while an app reports taskbar progress (2026-12-22)

Source updated: `macos-style-dock-fork.wh.cpp` (SHA256 `F7725E3F...`, 506574
bytes). Patch vs. the previous source: `progress-indicator-fix.patch`.

## What was wrong

OpenCode Infinite (Rune) kept showing no running-indicator pill in the dock
(and the user reported apps "sometimes" missing it). The app reports taskbar
progress (indeterminate), so Windows 11 26H2:

- sets the button's `RunningIndicatorStates` visual state to
  `NoRunningIndicator`,
- does **not** create a `RunningIndicator` element for that button,
- shows a WinUI3 `Microsoft.UI.Xaml.Controls.ProgressBar` named
  `ProgressIndicator` inside the button's `IconPanel` instead (24x3, visible,
  indeterminate animation). The stock taskbar draws that as a short pink
  animated dash in the pill's place.

The fork only tracked elements named `RunningIndicator` (in `ProcessButton`),
so the progress bar was never moved with the dock: it stayed at the stock
taskbar height (hidden behind the plate / off the dock) and the dock showed
nothing under that icon. Other apps (no active taskbar progress) had a
`RunningIndicator` and their dots worked.

Diagnostics (probe build, kept in scratch `macos-dock-dots/probe/`): live XAML
tree dumps showed OpenCode's `IconPanel` had `RunningIndicatorStates=
NoRunningIndicator`, no `RunningIndicator` descendant, and a visible
`ProgressIndicator` (`trackOp=0.00`, `indetW=9.5`), the only button in the
tree with one; with the mod disabled the stock taskbar showed the pink dash.

## Fix

- `ProcessButton`: also track elements named `ProgressIndicator`
  (`TrackIndicator` + `NudgeIndicators`), same as `RunningIndicator`.
- `PlaceIndicator`: split its body into `PlaceIndicatorEl(el, button, s)` and
  call it for **every** tracked element of the button (a button can have both
  a pill and a progress bar while Windows swaps between them), each guarded
  with try/catch.
- `PlaceIndicatorEl`: skip elements that are not `Visible` (resets their
  transform) so a collapsed progress bar left in the tree cannot keep
  `NudgeIndicators()` requesting frames forever.

`RestoreIndicators()` already resets scale/translation for everything in
`g_indicators`, so the progress bar is restored on unload too. Upstream 2.x
handles this with the same math (`TrackProgress` / `PlaceStockIndicator`).

## Verification

- Compiled with `windhawk-cli mod compile local@macos-style-dock-fork`
  (elevated), output `Compiled: local@macos-style-dock-fork 1.7`; Windhawk
  hot-reloaded into the running explorer.exe (pid 18860, no restart, no
  Application Error events after 15:06).
- Dock screenshots after the fix (`macos-dock-dots/evidence/fix1-a.png`,
  `fix2-a.png`): OpenCode now shows the pink dash under its icon, Zephium /
  Photo Viewer show dots and the active app shows the wide pink pill — every
  running app has an indicator again. Before (`dock-push-a.png`): OpenCode had
  none.
- User confirmed: "now appeared and works as needed".
