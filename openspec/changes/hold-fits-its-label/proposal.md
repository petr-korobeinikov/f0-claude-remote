# Proposal

## Why

This change covers the first part of the layouts queue's last item of step 3, plates fitted to their labels
(`openspec/changes/archive/2026-12-05-layout-from-a-file/proposal.md:44`),
which `labels-cut-to-their-halves` left out (`openspec/changes/archive/2026-12-07-labels-cut-to-their-halves/proposal.md:32`).
A hold's plate stands at `D_Main`'s width whatever its label (`src/ui/view_main.c:52-95`, `:170`),
and `main-screen` says so: "No label SHALL move or resize a plate" (`openspec/specs/main-screen/spec.md:59`).
Under `layout-switch`'s `Next and round`, Up's `next` takes 18 px of a 51 px black plate;
a hold with no label, as `layout-folder`'s `10-first` gives Up, is all black.
The canvas at `1796752014-f08c` fits them: `noteLayoutLabels`, `D_layout_fit_openspec` and `D_layout_long`.
It comes now that `Unassigned` landed (`539bdf0`), the last item before it.

Decisions:

- **The plates go in two changes, this one first,** not one:
  carried whole, `main-screen`'s three requirements the fit falsifies run to 772 words against 550
  (`A hold's text is cut to its half` 311, `A long text does not slow the screen` 102, `An unassigned half shows dots` 359).
  This change fits an assigned hold; the next, `unassigned-hold-at-its-least`, shrinks an unassigned one,
  with `An unassigned half shows dots`, `unassigned-look`'s two, `layout-fields`' again
  and this change's `An unassigned hold keeps its half`, which holds it at `D_Main`'s half until then.
- **A hold is as wide as its label and 5 px, at least its button's least and at most `D_Main`'s, the label centered,**
  not grown past `D_Main`: `noteLayoutLabels`' rule, under which the built-in layout keeps every pixel.
- **Right's hold is 9, 17 or 19 px wide alone,** the least of them its label fits:
  any other right edge meets the recess's diagonal (`noteLayoutLabels`, `D_layout_fit_openspec`'s text).
- **A label with no mark and no text fits as 0 px,** the least: `canvas-check/layout_boards.py:145-150`, beside the repository.
- **The text is cut as now, to `D_Main`'s half less 5 px,** then measured: the budgets stay 46, 47, 24 and 14.
- **The fit is a rule of the core, a unit of its own,** as the scrollbar's thumb is (`src/core/scrollbar.c`):
  the least width that holds, the step past a range and the centering need a suite.
- **The mark a half takes stays as it is:** voice's small microphone and `PageUp`'s and `PageDown`'s marks
  are the marks' change (`openspec/changes/archive/2026-12-08-keys-the-transport-lacks/proposal.md:44-45`),
  so no scenario puts voice in a plate.
- **Relatively simple, so implemented on `develop`:** one core unit, and `view_main.c` drawing a hold's half from it.
- **It builds on `develop` alone:** `openspec list` shows no queued plan.
- **It lands as `feat(view): fit a hold's plate to its label`.**

## What Changes

- On the main screen an assigned hold of Up, Down, Left and Right is as wide as its label needs, within its button's limits, the label centered.
- Its outline, black and flash follow the half; its tap stays.
- The built-in layout and an unassigned hold stand as they are.

## Capabilities

### New Capabilities

- `plate-fit`: how wide a hold's plate stands, decided in the core.

### Modified Capabilities

- `main-screen`: a label no longer keeps its plate at `D_Main`'s width, and the cut labels' scenarios stand in fitted plates.
- `layout-folder`: `On the card`'s Up's hold, with no label, stands at its least.
- `layout-fields`: `A field with no value`'s Up's hold stands as `On the card` gives it.
- `layout-switch`: `Next and round`'s `next` stands in a fitted plate.

## Impact

New: `src/core/plate_fit.h`, `plate_fit.c`; `test/plate_fit_test.c`.
Changed: `src/ui/view_main.c`, `view_line.h`, `view_line.c`; `docs/internals/architecture.md`, `docs/guide/layouts.md`.
The platform, `view_plate`, `view_unassigned`, the other suites, `README.md` and `asset/` stay as they are.
