# Design

## Context

See `proposal.md`, Why. The change lands in the UI and in one core function.
Lines cite `4d4e333`; constants are named as `constants-grouped-by-element` leaves them; the later two plans move lines, changing none below.

| Fact | Where |
|---|---|
| 1. The canvas takes `int32_t` positions and `size_t` sizes; an icon's size and a text's width come as `uint16_t` | SDK `canvas.h:195-447`, `:224`; `icon.h:23`, `:31` |
| 2. `uint16_t` promotes to `int`, so a difference with it stays signed; `size_t` does not | C11 §6.3.1.1, §6.3.1.8 |
| 3. An implicit `size_t` to `int32_t` fails `bugprone-narrowing-conversions` | `.clang-tidy:16`; [its docs](https://clang.llvm.org/extra/clang-tidy/checks/bugprone/narrowing-conversions.html) |
| 4. The core counts pixels in `size_t`, `charge_cells` alone in `uint8_t` | `src/core/plate_fit.h:7-16`, `scrollbar.h:6-9`, `charge.h:5` |
| 5. `ViewRectangle` keeps `x`, `y` flat in the canvas's types, and so does `ViewPlate` | `geometry-shapes`' and `constants-grouped-by-element`'s `design.md` |
| 6. `ViewMainHalf` is `x` and `width`; the queue builds a `ViewPlate` from it and `plate->y` for the fill and the flash | `src/ui/view_main.c:56-59`, `:387-402`; `constants-grouped-by-element`'s `design.md` |
| 7. The specs' greps over `src/ui` count calls, pictures and draws of a `ViewState` | `app-screen`, `host-tests`, `options-scroll`, `source-layers` |

No count of fact 7 moves: `charge_cells`, `plate_fit(`, `scrollbar_thumb` and the boxes keep their one call each.

## Goals / Non-Goals

**Goals:** every board as before. **Non-Goals:** `src/platform/` (`proposal.md`); `view_line_*`'s scalars; the charge's percent, the firmware's `uint8_t`;
a mark's width with its gap, a label's fact written thrice (`view_main.c:231`, `:248`, `:277`), deferred to a plan of its own.

## Decisions

```c
ViewPoint view_rectangle_point(const ViewRectangle* rectangle, size_t column, size_t row);
ViewRectangle view_rectangle_rows(const ViewRectangle* rectangle, size_t first, size_t count);
size_t charge_cells(uint8_t charge, size_t cells);
```

`point` is `column` right and `row` down of the corner; `rows` is the rectangle's rows `first` on, `count` of them, its corner through `point`;
`middle` is `point` at `(width - 1) / 2`, `(height - 1) / 2`, its expression as now.

| Cast at `4d4e333` | Verdict |
|---|---|
| `view_main.c:314`, the bar's width | Goes: `charge_cells` takes `size_t` (fact 4) |
| `view_rectangle.c:34-35`, `middle` | Goes into `point` |
| `view_unassigned.c:103`, `:107`, a stroke's place | Goes: `point` of the area at the lattice's offsets |
| `view_options.c:164`, the thumb | Goes: `rows` of the track |
| `view_notice.c:58`, the text's width | Goes: promoted (fact 2) |
| `view_notice.c:58`, the screen's width | Stays: a text wider than the screen centers left of 0, which a `size_t` difference wraps |
| `view_plate.c:68`, the fill's height | Stays: a mark taller than the fill, likewise |
| `view_rectangle.c:40`, `:44` | Stay: the shape holding both types turns its size into a column or row |
| `view_main.c:295`, `:341`, `:343`, `:344` | Stay: `plate_fit`'s sizes laid out from the plate's edge, as the core knows no position |

| Silent mix at `4d4e333` | Becomes |
|---|---|
| `view_line.c:3`, `:7`: rows `uint8_t`, an icon's height cut to it | Rows `int32_t`, the height `uint16_t` |
| `view_main_label_spacing.mark_gap`, `int32_t`, added to sizes at `view_main.c:231`, `:248` | `size_t`, after `before`; `:277`'s advance casts the mark's width with it |

Counted by cast, `git grep -o -E '\((int32_t|size_t|uint8_t)\)' -- src/ui | cut -d: -f1 | uniq -c` prints 15 at `4d4e333`;
done, `view_main.c` 5, `view_notice.c` 1, `view_plate.c` 1, `view_rectangle.c` 4.

- **A value is typed by use:** `size_t` where the canvas takes it as a size or the core as a width, `int32_t` where it only moves a position,
  not by what it measures, as `view_plate_rows.fill_top` and `view_title.gap` are typed now.
- **A cast moves into a shape's function where that function builds the shape a caller built field by field;**
  a scalar column for `view_line_*` keeps its cast at the line, as `drawn-coordinates-named` keeps `view_line_*` on scalars.
- **`rows` and `middle` place through `point`,** not a cast each: the rectangle's casts stay four.
- **`charge_cells` takes `size_t`,** not `drawn-coordinates-named`'s `(uint8_t)` at the caller: a width narrowed for one core function is a type chosen wrong (fact 4).
- **`ViewMainHalf` gives way to `ViewPlate`,** against `geometry-shapes`' "stays local":
  its reason, a rectangle copying the plate's rows, fails for `ViewPlate`, which holds none, and the queue builds one from each half twice (fact 6).
  `view_main_draw_label` drops `plate_y` for the half's `y`.
- **The rule stays in this design,** not `config.yaml`: the owner directed the casts' order, not a rule's text.

**Test seams.** `geometry-shapes`' trace in `canvas-check/trace/`; `charge_cells`' suite, whose new test fails first:
`charge_cells(50, 300)` and `(100, 300)`, 150 and 300, where `uint8_t` cells stop the build at 300.

## Risks / Trade-offs

- A retype moves a value → the trace differs.
- `point` takes an offset past `INT32_MAX` → none exists: every offset lies inside a 128 by 64 screen.
