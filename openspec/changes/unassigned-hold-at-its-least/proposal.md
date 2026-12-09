# Proposal

## Why

This change covers the second and last part of the layouts queue's plates fitted to their labels,
which `hold-fits-its-label` left to it (`openspec/changes/archive/2026-12-09-hold-fits-its-label/proposal.md:20-22`).
An unassigned hold of Up, Down, Left and Right still stands at `D_Main`'s width, 51, 52, 29 and 19 px
(`src/ui/view_main.c:254-262`), so `plate-fit`'s `An unassigned hold keeps its half` holds it there,
and `main-screen`'s `Halves on the board` dots Up's from x 6 to 52.
The canvas at `1796752014-f08c` shrinks it: `noteLayoutLabels` reads "Пустая половина «держать» сжата до минимума",
and `D_layout_fill_dots`, `_tread` and `_cross` draw Up's and Right's holds 11 and 9 px wide,
their fills as `layout_boards.py:147` sizes them, beside the repository.
The accepted `noteShare` at `1796811664-d426` keeps that least for a hold, 11 px on Up and Down and 9 on Left and Right,
beside a tap that grows with its content.
It comes now that `hold-fits-its-label` landed (`5930665`), the step before it.

Decisions:

- **This change covers `noteShare`'s unassigned hold alone,** not the rule whole:
  with a tap at `D_Main`'s width, its plates stand as `noteShare` draws them;
  a tap that grows, text in a tap, the overflow, Right's edges to x 117, the labels 1 px lower and one picture a mark
  are planned once this lands.
- **An unassigned hold is fitted as a label 0 px wide,** by the core's `plate_fit`, not by a width of its own:
  an unassigned cell has no mark and no text (`src/core/layout_cell.c:3-6`),
  so it is cut to 0 px, and `plate-fit`'s `Raised to the least` already gives 11 px from 0 for Up, as for any button's least.
- **`A hold's plate fits its label` covers every hold, and `An unassigned hold keeps its half` goes,**
  not a second requirement for the least: one rule sizes every hold, and `plate-fit`'s spec says it once.
- **Every scenario that draws an unassigned hold of the four is rewritten from the canvas's rule:**
  `main-screen`'s two, `unassigned-look`'s four and `layout-fields`' `A field with no value`;
  a plate the boards draw is named by its board, and `Halves on the board`'s three plates and OK's element are 0 cells from `D_layout_fill_dots`'s
  (`walk.py`'s calls with the hold at its least, beside the repository).
- **`layout-switch`'s `Next and round` stays as written:** its Down's hold is "as `The other halves` dots it", which this change moves with it.
- **Relatively simple, so implemented on `develop`:** one condition dropped in `view_main.c`, no core change.
- **It builds on `develop` alone:** `openspec list` shows no queued plan.
- **It lands as `feat(view): shrink an unassigned hold to its least`.**

## What Changes

- On the main screen an unassigned hold of Up, Down, Left and Right stands at its button's least, 11, 11, 9 and 9 px, its edge beside its tap; the look `Unassigned` picks fills it.
- An assigned hold, every tap and OK stand as they are.

## Capabilities

### New Capabilities

None.

### Modified Capabilities

- `plate-fit`: every hold fits its label, an unassigned one's 0 px wide; `An unassigned hold keeps its half` goes.
- `main-screen`: `An unassigned half shows dots`' scenarios stand in holds at their least.
- `unassigned-look`: Tread's and Cross's scenarios likewise.
- `layout-fields`: `A field with no value`'s Left's hold likewise.

## Impact

Changed: `src/ui/view_main.c`; `docs/guide/layouts.md`.
The core, its suites, the platform, `README.md` and `asset/` stay as they are.
