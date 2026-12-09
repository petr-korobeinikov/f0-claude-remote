# Design

## Context

See `proposal.md`, Why; it lands in the UI, on the types and functions `geometry-shapes`' `design.md` gives.
Lines cite `develop` at `8f878fb`, where `geometry-shapes` leaves them.

| Fact | Where |
|---|---|
| 1. Every rounded call takes radius 2 | `src/ui/view.c:110-130`, `view_notice.c:72`, `view_options.c:28`, `:127`, `view_plate.c:25`, `view_main.c:427` |
| 2. A plate stands 11 rows | `view_plate.c:23-25`, `view.c:110-130`, `view_notice.c:72` |
| 3. The screen is 128 by 64 | `view.c:72`, `view_notice.c:45` |
| 4. The SDK gives the screen's size only by calls, `canvas_width` and `canvas_height` | SDK `canvas.h:121-129`, firmware 1.5.1 |
| 5. The specs' greps over `src/ui` | `app-screen`, `host-tests`, `options-scroll`, `source-layers` |

Of fact 5, only `app-screen`'s `canvas_draw_box` count moves, the battery's bar turned a rectangle;
`internals-guide`'s `Files` takes the new rows.

## Goals / Non-Goals

**Goals:** every board as before. **Non-Goals:** anything the trace would see. No new type: `view_screen()` returns a `ViewRectangle`.

## Decisions

```c
ViewPoint view_point_moved(const ViewPoint* point, ViewPoint by);
void view_point_draw_icon(Canvas* canvas, const ViewPoint* point, const Icon* icon);
void view_point_draw_str(Canvas* canvas, const ViewPoint* point, const char* str);
void view_point_draw_str_centered(Canvas* canvas, const ViewPoint* point, const char* str);
void view_rectangle_draw_rframe(Canvas* canvas, const ViewRectangle* rectangle);
void view_rectangle_draw_rbox(Canvas* canvas, const ViewRectangle* rectangle);
const ViewRectangle* view_screen(void);
void view_plate_draw_frame(Canvas* canvas, const ViewPoint* point, size_t width);
void view_plate_draw_solid(Canvas* canvas, const ViewPoint* point, size_t width);
```

`view_point.h`, `.c` moves a point, or draws a picture or a text at it, `centered` as `AlignCenter`, `AlignBottom` place it;
`view_screen.h`, `.c` names the display's rectangle.
Every `view_plate_*` takes `const ViewPoint* point` for its `x, y`.
Below, a plate is `<prefix>_plate`, with `_plate_width` and, under a fill, `_hold_width`; an item is `<prefix>_<item>`.

| Prefix | Becomes |
|---|---|
| `view_title` | `_mark` {2, 1}; the title `_gap` 3 past it, on `_baseline` 9; `_rule` {0, 12}–{127, 12} |
| `view_voice` | `view_screen()` filled; `_microphone` {13, 27}; `_title` {39, 37}, the hint at its x; `_arrow_x` 73 |
| `view_no_link`, `view_voice_cut` | `_message` {64, 28}, centered; hint x's `view_no_link_hint_x` 28, `view_voice_cut_ok_hint_x` 11, `_hint_x` 13, `_arrow_x` 107 |
| `view_switch` | solid plate {32, 47}, 64; `_arrow` {35, 49}, `_text` {42, 56}, `_mark` {86, 48} |
| `view_hold_legend` | solid plate {97, 0}, 30; `_text` {100, 9} |
| `view_stopped` | `_title` {17, 28}, `_hint` {28, 41}; framed plate {48, 47}, 33; `_mark` {51, 49}, `_text` {62, 56} |
| `view_main_legend` | plate {74, 0}, 53, hold 30; `_hold_text` {77, 9}, `_tap_text` {106, 9} |
| `view_main_battery` | itself {99, 2}; `_bar` {101, 4, 20, 4}, full; `_lightning` {107, 1} |
| `view_main_back` | plate {78, 46}, 45, hold 33; `_hold_mark` {81, 48}, `_hold_text` {92, 55}, `_tap_mark` {113, 48} |
| `view_main` | `_recess` {38, 15}; `_mark_gap` 1, before a mark's text |
| `view_options_legend` | plate {63, 0}, 64, hold 36; `_hold_mark` {66, 2}, `_hold_text` {77, 9}, `_tap_text` {101, 9} |
| `view_options` | per row, `moved` by its origin, which the row functions take for their top: `_row_name` {5, 9}; `_word` {102, 9} and `_layout_name` {81, 9}, centered; `_cursor` {1, 0, 125, 13}; `_right_arrow` {120, 2}; a kind's `left_arrow` {80, 2} or {38, 2} |
| `view_notice` | `_title_baseline` 26, `_file_baseline` 37, `_reason_baseline` 46, centered in `view_screen()`'s width; framed plate {38, 50}, 52; `_mark` {41, 52}, `_text` {51, 59} |
| `view_plate`, `view_rectangle` | `_height` 11; `_radius` 2 |

`view_main_battery_cells`, `view_options_name_center` and `view_options_preview_radius` go;
`view_options_name_width` becomes `view_options_layout_name_width`.

- **Every SDK call keeps its arguments and place, queries included,** none merged: the trace equals `develop.txt` whatever it prints.
- **The radius lives in `view_rectangle.c`, off the call,** not beside each caller: eight calls bend alike.
- **The plate's height lives in `view_plate.c`, `frame` and `solid` drawing the four plates with no outline,**
  not a rectangle each, writing 11 again.
- **`view_screen()` returns the display's rectangle,** not `canvas_width`, a call `develop.txt` lacks, nor 128 twice,
  nor an `extern` object: a header keeps raw data behind functions (`openspec/config.yaml`, Engineering).
- **`view_title_rule` and `view_no_link_message` keep 127 and 64,** not built from `view_screen` per draw: a `static const` takes literals alone.
- **Each item is an absolute point,** not an offset from its plate: a reader holds it against the board.
- **`view_line_*` and `view_fit_draw_str` keep `x` and a top or baseline,** not a point:
  a line's items share its top, each caller computing its x, as `geometry-shapes` keeps the hint tops.
- **A computed spot calls the canvas with its scalars** (OK's mark, the title, the notice's lines), not a point built to be unpacked.
- **The bar is full, `charge_cells(charge, (uint8_t)view_main_battery_bar.width)` sizing a copy,**
  not `view_main_battery_cells`, writing 20 twice.
- **Left bare, with why:** `view_main_place_halves`' and `view_main_draw_plate`'s `1`, `2`, `3` count the one-pixel columns `view_main.c:310` names;
  `/ 2` and `(… + 1) / 2` halve, `2 *` and `% 2` count both sides and every second row; `0` opens a loop or means none.

**Test seam.** `geometry-shapes`' trace, its driver drawing voice and voice cut for OK and an arrow,
a charge of 0 and above, charging and not, a notice with a line and without, loaded and not.

## Risks / Trade-offs

- A name takes a wrong value → the trace differs from `develop.txt`.
- The driver misses a group → task 1.1 finds each group in `develop.txt` first.
