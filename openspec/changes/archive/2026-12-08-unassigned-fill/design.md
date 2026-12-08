# Design

## Context

See `proposal.md`, Why.
Which tap or hold is unassigned is a rule, so it lands in the core, with a suite of its own;
the UI draws the dots from the layout it is handed, and no platform-specific code changes.

| File | Its one task |
|---|---|
| `src/core/layout_cell.h`, `.c` | Says whether a layout assigns a tap or a hold |
| `src/ui/view_unassigned.h`, `.c` | Draws what an unassigned half shows |
| `src/ui/view_plate.h`, `.c` | Draws the parts of a plate |
| `src/ui/view_main.c` | Draws what only the main board shows |

| Fact | Where |
|---|---|
| 1. A cell no block names, or whose block is broken, holds no action, mark or text; `next layout` leaves its label and no action | `src/core/layout_reader.c:314`, `:246`, `:261-264`, `:214-216` |
| 2. Dots: `(width - 3) / 4 + 1` columns 4 px apart, `(height - 1) / 2 + 1` rows 2 px apart, odd rows 2 px right, centered, the spare pixel after | `canvas-check/fills.py:15-18`, `:65-74`, beside the repository |
| 3. OK's inside, x 47..74 of rows 29..47, parts along x + y = 101, a line the hold's half holds | `src/ui/view_main.c:176-181`, `:188` |
| 4. OK's dots take the box 1 px inside it, x + y up to 98 for the hold, from 104 for the tap; the diagonal is the line (72, 29) to (54, 47) | `fills.py:98-99`; `D_layout_fill_dots`, row 24 |

## Goals / Non-Goals

**Goals:** the specs', every frame of the built-in layout as `develop` draws it.

**Non-Goals:** the option and its other two pictures; a plate fitted to its label.

## Decisions

- **The core answers `layout_cell_assigned(cell)`, in a unit of its own: an action, a mark or a text,**
  not the UI reading the label, which would dot a hold that sends keys,
  nor the action, which it may not name (`openspec/specs/app-screen/spec.md:313-315`);
  `layout.h` holds types alone.
- **A half's cells are a box and the least and greatest x + y it holds,** not a box and a callback:
  OK's diagonal is the one edge no box has.
- **The unit keeps its dots 1 px inside the cells it is handed,** not each caller:
  a plate hands its fill's rows, OK its inside.
- **A plate's unassigned half is a part of `view_plate`,** not built in `view_main.c`:
  a plate's rows stay in one file (`src/ui/view_plate.c:24-26`).
- **A hold's fill is drawn where its cell is assigned, and the pass over the halves gains the dots,**
  not the fill moved into that pass: the lines that label and flash stay, in their order.
- **OK's inside and diagonal are named once (fact 3),** not written again as 72, 54, 98 and 104, kept in step by hand.
- **The diagonal's line is drawn whatever the hold,** not under a condition:
  an assigned hold's rows end on its cells (`view_main.c:178`).

The parts:

- `layout_cell.h`: `bool layout_cell_assigned(const LayoutCell* cell)`.
- `view_unassigned.h`: `ViewUnassignedHalf`, of `x`, `y`, `sum_min` and `sum_max`, each an `int32_t`,
  and `width` and `height`, each a `size_t`;
  `void view_unassigned_draw(Canvas* canvas, const ViewUnassignedHalf* half)`:
  fact 2's dots in the box 1 px inside, each where its x + y lies within the sums,
  none for cells under 5 px wide or 3 rows high.
- `view_plate.h`: `void view_plate_draw_unassigned(Canvas* canvas, int32_t x, int32_t y, size_t width)`:
  the cells `view_plate_draw_fill` paints, their rows named once for both, the sums `INT32_MIN` and `INT32_MAX`.
- `view_main.c`:
  - `view_main_ok_left`, 47, `_right`, 74, `_top`, 29, `_bottom`, 47, `_diagonal`, 101, and `_dots_gap`, 3,
    each a `static const int32_t`, read by the frame (`:188`), `view_main_draw_ok_half` (`:176-180`), the line and the dots.
  - `view_main_draw_ok_unassigned(canvas, gesture)`: OK's inside,
    the hold's `sum_max` or the tap's `sum_min` the gap short of the diagonal, 2 px clear of its line,
    told by an `if`, as the half's rows are (`:177`).
  - `view_main_draw_plate` and `view_main_draw_ok_button`: the hold's fill (`:148`) and OK's hold's rows (`:189`),
    each under its cell being assigned, the line after OK's frame,
    and in each pass over the halves (`:149`, `:204`) the dots of an unassigned one.

`test/layout_cell_test.c`: `test_a_cell_of_nothing_is_unassigned`;
`test_a_cell_with_an_action_is_assigned`, keys sent and voice started, with no label;
`test_a_cell_with_a_label_alone_is_assigned`, a mark and a text, with no action.

`layout-probe/walk.py` gains `unassigned`, which presses nothing: files planted over the console, frames over RPC,
with no folder, under `main-screen`'s two files, and under `layout-fields`' `Comments and line ends`' and `A field with no value`'s.
`canvas-check/raster.py` draws each expected frame from `D_Main`'s calls, `fills.py`'s dots for each unassigned half,
once those calls give `D_Main`, 0 cells apart.
OK's tap flashes by a temporary line in `screen_draw_callback` (`src/platform/screen.c:17-21`):
the state's copy gets no legend, and that cell for `flash` and `sent`.

`docs/internals/architecture.md` gains a row for `layout_cell` and one for `view_unassigned`.

Test seams:

- `layout_cell.c`: its suite, red at the missing source.
- The UI, which only renders: the walk's frames and the temporary line's;
  the build types the calls, and the specs' greps count them.

## Risks / Trade-offs

- `view_main_draw_ok_half` reads names for numbers → the built-in frame holds the hold's rows, the temporary line's the tap's.
- A firmware bump steps a diagonal line or places a dot otherwise (u8g2, read from sources) → the walk's frames meet it.
