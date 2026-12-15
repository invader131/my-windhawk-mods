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

1. Open Windhawk -> MacOS Style Dock - Fork + Launchpad -> Source / Code tab.
2. Replace the source with `macos-style-dock-fork.wh.cpp` and save
   (Windhawk recompiles and reloads it).
   (The installed copy in `C:\ProgramData\Windhawk\ModsSource` needs
   administrator rights, so it could not be written directly.)

The patched file was syntax-checked with Windhawk's own compiler toolchain
(clang 20, `--target=x86_64-w64-mingw32`, C++23, `-fsyntax-only`): clean.
