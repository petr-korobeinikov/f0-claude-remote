# Design

## Context

See `proposal.md`, Why.
The width stays the core's: `plate_fit` (`src/core/plate_fit.c`) already answers a button's least for a label 0 px wide,
as `plate-fit`'s `Raised to the least` pins for Up.
The UI, `view_main.c`, now asks it for every hold; no core or platform code changes.

| Fact | Where |
|---|---|
| 1. An unassigned hold skips the fit and keeps `D_Main`'s half, its fit's offset `view_main_label_inset` | `src/ui/view_main.c:254-262` |
| 2. A cell is assigned where it holds an action, a mark or a text, so an unassigned one's cut label is 0 px | `src/core/layout_cell.c:3-6`; `view_main.c:159-174` |
| 3. The look is drawn on `halves[gesture]`, the fitted half once the fit sets it | `view_main.c:270-275` |
| 4. An unassigned hold on the canvas: `hold_width`'s `low` where nothing is used | `layout_boards.py:145-150`, beside the repository |

With the hold fitted, fact 3 draws the look on the half at its least, and the outline (`view_main.c:266`) follows it.
`walk.py`'s calls with fact 4 rebuild `D_layout_fill_dots`, `_tread` and `_cross` 0 cells apart in the four areas `Halves on the board` names.

## Goals / Non-Goals

**Goals:** the specs'.

**Non-Goals:** a tap's or OK's place; the marks; an assigned hold, `hold-fits-its-label`'s.

No new file, type or function.

## Decisions

- **`view_main_draw_plate` calls `plate_fit` for every hold, and `fit`'s default goes,**
  not `plate_fit(hold_assigned ? hold_label.width : 0, …)`:
  fact 2 already gives 0 px, and a second read of the cell would say it twice.
- **`hold_assigned` stays, for the black alone:**
  `host-tests`' `By that answer alone` keeps its four lines of `view_main.c`, and `plate-fit`'s its one `plate_fit(`.
- **No new test:** the core does not change, `Raised to the least` pins its answer for 0 px,
  and the UI only renders; the walk below checks the frames.

`walk.py`'s `plate_calls`, beside the repository, sizes an unassigned hold by fact 4,
so `unassigned`, `unassigned-option`, `switch`, `kept` and `row` expect the specs' frames,
`Next and round`'s second among them, which `layout-across-launches` and `options-layout-row` name.

`docs/guide/layouts.md:120` says an unassigned hold narrows to its least.

## Risks / Trade-offs

- `walk.py` is both the oracle and the probe → its unassigned halves match the three boards 0 cells, checked before the plan landed.
- The device's `options.txt` may read `Unassigned: Tread` (`hold-fits-its-label`'s 3.1 note), and `unassigned` and `switch` keep it → they run with it set aside and put back.
