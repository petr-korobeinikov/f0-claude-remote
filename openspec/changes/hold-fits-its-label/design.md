# Design

## Context

See `proposal.md`, Why.
The rule lands in the core: `plate_fit.c` answers a hold's width and its label's offset.
The UI measures the label and draws the half the core answers; no platform-specific code changes.

| File | Its one task |
|---|---|
| `src/core/plate_fit.h`, `src/core/plate_fit.c` | Fits a plate's half to its label |
| `src/ui/view_main.c` | Draws the main screen |
| `src/ui/view_line.h`, `src/ui/view_line.c` | Places a picture or a text on a line of the small font |

| Fact | Where |
|---|---|
| 1. A hold's half on `D_Main`: Up x 4, 51 wide; Down x 3, 52; Left x 4, 29; Right x 90, 19; each but Right's left of its tap | `src/ui/view_main.c:52-95` |
| 2. Least widths: Up and Down 11, Left 9; Right 9, 17 or 19 alone | canvas `1796752014-f08c`, `noteLayoutLabels`; `canvas-check/layout_boards.py:28-33`, beside the repository |
| 3. Width: the label and 5 px, raised to the least, held to `D_Main`'s, stepped past a width Right forbids; the label at `(width − label) / 2` | `layout_boards.py:145-165` |
| 4. The text is cut to `D_Main`'s half less 2 and 3 px, by `view_fit_str` | `src/ui/view_main.c:180-185`; `src/ui/view_fit.c:8-15` |
| 5. The scrollbar's thumb: a rule of the core, the view handing it pixels | `src/core/scrollbar.c`; `openspec/changes/archive/2026-12-09-options-scroll/design.md` |

Fact 3 rebuilds `D_layout_long` and `D_layout_fit_openspec` 0 cells apart from the canvas's, and `D_Main` with them.

## Goals / Non-Goals

**Goals:** the specs'.

**Non-Goals:** an unassigned hold's width, `unassigned-hold-at-its-least`'s; the marks; a tap's or OK's place.

`PlateFit` and `PlateFitRange` are the core's data, as `ScrollbarThumb` is; no new type plays an SDK role.

## Decisions

- **`plate_fit.h` declares `PlateFitRange { size_t least; size_t most; }`, `PlateFit { size_t width; size_t offset; }`
  and `PlateFit plate_fit(size_t label_width, size_t margin, const PlateFitRange* ranges, size_t range_count)`, the ranges ascending,**
  not a list of the widths Right forbids walked up from, as fact 3's script does:
  Right allows three widths and forbids eight, and a button allowing all from 11 to 51 forbids none,
  so the ranges name what each button allows.
- **The view hands the margin, 5 px,** not a constant of the core:
  `D_Main`'s 2 px before a label and 3 after are the board's pixels.
- **`ViewMainPlate` gains `const PlateFitRange* hold_widths` and `size_t hold_width_count`,** four `static const` tables from fact 2;
  its hold's `ViewMainHalf` stays `D_Main`'s, the widest.
- **`view_main_fit_hold(plate, width)` answers the half keeping its edge beside the tap:**
  `x` moved by the width given up where the hold stands left of its tap, kept where it stands right of it.
- **A label is cut once, then measured and drawn:** `ViewMainLabel { const Icon* mark; FuriString* text; size_t width; }`,
  filled by `view_main_label_cut(canvas, label, room, cut)`, and `view_main_draw_label(canvas, x, y, cut, color)` draws it,
  for every caller, the taps, OK and `Sent:` among them;
  not a measure followed by a draw that cuts again: `view_fit_str` measures the whole string for each byte it drops (`view_fit.c:5-7`).
  Its width is the mark's, and 1 px and the cut text's `canvas_string_width` where a text is drawn.
- **`view_line_draw_fit_str` goes:** its one caller (`view_main.c:136`) now draws a text already cut, by `view_line_draw_str`.
- **A tap keeps its mark at `view_main_label_inset`,** not centered: an Enter on a tap would move 1 px, which no spec asks.
- **`view_main_draw_plate` reads `layout_cell_assigned` of the hold once, into `hold_assigned`,** for the fit and the black:
  `host-tests`' `By that answer alone` keeps its four lines.

`view_main_draw_plate`:
cut the hold's label to `half.width − view_main_label_inset − view_main_text_margin` of fact 1;
where the hold is assigned, `plate_fit(cut.width, view_main_label_inset + view_main_text_margin, …)`, and the half from it,
else fact 1's half and a fit of offset `view_main_label_inset`;
the outline from the left half's `x − 1`, as wide as both halves and 3;
the black, the label at `half.x + fit.offset`, the unassigned fill and the flash, each on that half.

`plate_fit.c`: `wanted = label_width + margin`;
the first range whose `most` reaches it gives `max(least, wanted)`, none the last range's `most`;
`offset = (width − label_width) / 2`, or 0 where the label is wider.

The tests, each a seam:

- `test/plate_fit_test.c`: `plate-fit`'s four core scenarios, a test each; red at the build, the unit missing; 247 tests become 251.
- The UI, which only renders: the build's types, `plate-fit`'s grep and `host-tests`' `By that answer alone`, and the walk below.

`layout-probe/walk.py`, beside the repository: `redraw_half` fits a hold by fact 3 and draws its label at the offset,
so `labels`, `walk` and `switch` expect the specs' new frames;
`plates` gives `Fitted` against `D_layout_fit_openspec` with Right's hold redrawn;
`labels` holds `Long labels` against `D_layout_long` whole.

`docs/internals/architecture.md` gains `plate_fit.h` and `.c`;
`docs/guide/layouts.md:118-119` says a hold's black narrows to its label.

## Risks / Trade-offs

- A cut text ends 1 px past its width (`labels-cut-to-their-halves`' design, fact 2) → the fit measures the cut text, so its plate holds that pixel; `D_layout_long`'s Right fits 15 px in 19.
- Fact 3's script is both the rule's source and the walk's oracle → `plate_fit_test.c` pins the specs' numbers.
