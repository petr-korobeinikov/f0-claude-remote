# Design

## Context

See `proposal.md`, Why; it lands in the UI.

| Fact | Where |
|---|---|
| 1. The canvas takes loose `int32_t` positions and `size_t` sizes; the SDK names no point or rectangle | SDK `canvas.h:331-447`, firmware 1.5.1 |
| 2. OK's face is x 47..74, y 29..47, its frame drawn 1 px around it; the diagonal is `x + y = 101` | `src/ui/view_main.c:22-29`, `:370-397`, `:421-434` |
| 3. The preview's frame is 25×9 at (90, row's top + 2); the half fills it 1 px inside | `src/ui/view_options.c:23-53` |
| 4. The track is x 127, y 16..58, where the rows start; the thumb a box on it | `view_options.c:68-78`, `:132-170` |
| 5. `Sent:` is drawn at (41, 2) in 56 px | `view_main.c:19-21`, `:466-471` |
| 6. A plate's fill and an unassigned half build one rectangle, rows 1..9 of the plate's 11 | `src/ui/view_plate.c:5-6`, `:21-48` |
| 7. The specs' greps over `src/ui` count `view_main.c`'s boxes and pictures, core calls, draws of a `ViewState` | `app-screen`, `host-tests`, `options-scroll`, `source-layers` |
| 8. `architecture.md` names every file under `src/` once | `internals-guide`, `Files` |

No new function takes a `ViewState`, and `view_main.c`'s one box stays the battery's: no count of fact 7 moves. Fact 8 takes the new files' rows.

## Goals / Non-Goals

**Goals:** every board as before. **Non-Goals:** the bare literals, `drawn-coordinates-named`'s.

## Decisions

| File | Its one task | Holds |
|---|---|---|
| `src/ui/view_point.h` | Names a position on the screen | `ViewPoint {int32_t x, y}` |
| `src/ui/view_rectangle.h`, `.c` | Draws a rectangle, or places a shape by it | `ViewRectangle {int32_t x, y; size_t width, height}` |
| `src/ui/view_segment.h`, `.c` | Draws a line segment | `ViewSegment {ViewPoint start, end}` |

```c
ViewRectangle view_rectangle_moved(const ViewRectangle* rectangle, ViewPoint by);
ViewRectangle view_rectangle_inside(const ViewRectangle* frame);
ViewRectangle view_rectangle_around(const ViewRectangle* rectangle);
ViewPoint view_rectangle_middle(const ViewRectangle* rectangle);
int32_t view_rectangle_last_column(const ViewRectangle* rectangle);
int32_t view_rectangle_last_row(const ViewRectangle* rectangle);
void view_rectangle_draw_box(Canvas* canvas, const ViewRectangle* rectangle);
void view_rectangle_draw_rframe(Canvas* canvas, const ViewRectangle* rectangle, size_t radius);
ViewSegment view_segment_moved(const ViewSegment* segment, ViewPoint by);
void view_segment_draw(Canvas* canvas, const ViewSegment* segment);
```

`inside` and `around` move every side 1 px; `middle` rounds as the cross does.

| Group | Becomes |
|---|---|
| OK | `view_main_ok_face` `{47, 29, 28, 19}`, framed `around`; rows to `last_row`, the tap's to `last_column`; the diagonal a `ViewSegment`, the middles `ViewPoint`s |
| Preview | `view_options_preview` `{90, 2, 25, 9}`, `moved` by the row's top, the half `inside` it |
| Track | `view_options_track` `{127, 16, 1, 43}`: rows start at its `y`, dots end at its `last_row`, the thumb a rectangle on it, `scrollbar_thumb` takes its `height` |
| `Sent:` | `view_main_sent`, `ViewPoint {41, 2}`, and `view_main_sent_width`, 56 |
| Plate | a static `view_plate_fill(x, y, width)` builds the rectangle the fill and an unassigned half take; the outline builds one for its box and frame |
| Unassigned | `view_unassigned_half(const ViewRectangle* area)`; `ViewUnassignedHalf` holds `ViewRectangle area` and `ViewPoint cross`; a stroke is a `ViewSegment`, `moved`, held and drawn whole |

- **A header per type,** not one `view_shape.h` of `ViewShapeRectangle`s: a file's name prefixes its content.
- **`ViewRectangle`'s `x` and `y` are flat, in the canvas's types,** not a `ViewPoint` origin: each field passes to the canvas uncast.
- **`ViewSegment`, not `ViewLine`:** `view_line.h` names a text's line.
- **The radius stays an argument,** as the canvas's; naming the one every rounded shape uses is the next plan's.
- **OK keeps its face, the preview its frame,** as their boards give them, not both frames: neither number changes.
- **The rows start at the track's top,** not at a `view_options_first_top` beside it, which writes y 16 twice.
- **`Sent:` is a point and a width,** not a rectangle: its height is `view_line.c`'s.
- **The fill's rows stay two scalars,** not a constant rectangle, which cannot hold a caller's x and width.
- **`ViewMainHalf` stays local:** as a rectangle it would copy the plate's rows into `view_main.c`.
- **The hint tops stay scalars** (`view.c:39-41`): each pairs with an x a caller or a word gives.
- **`view_line_*` keeps its `x, y`,** not a shape: a text is no rectangle or line; `view_plate_*`'s are `drawn-coordinates-named`'s.

`drawn-coordinates-named` can rely on these types and functions as written,
on a shape being a `static const` of literals, as C takes no `const` object in an initializer,
and on adding a wrapper, such as `rbox`'s, beside these.

**Test seams.** The seam is `view_draw`.
`canvas-check/trace/`, beside the repository, builds a tree's `src/ui/` and the core it calls with the system `cc`
against stubs of its SDK calls, each printing itself with its arguments.
A driver hands it every mode on both links; three layouts (built-in, all unassigned, cut texts with lone marks) with each flash and `Sent:` cell;
each look, charge and legend; both option lists at every cursor and first row; each notice.
Equal traces draw equal pixels; the stub's string widths serve both trees.

## Risks / Trade-offs

- A rewrite moves a pixel → the trace differs from `develop`'s at `8f878fb`.
- The trace misses a slip → task 1.2 shows it catches OK's face 1 px right.
- A slip only a real font reaches → no rewritten line reads a text's width.
