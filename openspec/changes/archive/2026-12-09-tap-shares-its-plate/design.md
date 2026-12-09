# Design

## Context

See `proposal.md`, Why.
The rule lands in the core, `plate_fit.c`; the UI measures and cuts labels, which needs the font, and draws what the core answers.
No platform-specific code changes.

| Fact | Where |
|---|---|
| 1. `D_Main`'s halves, each a fixed x and width | `src/ui/view_main.c:82-128` |
| 2. Outer edges x 67, 67, 42 and 80; the other edge's columns 3..43, 2..43, 3..23, and Right's 99 and 107..117 by 2; least widths: taps `D_Main`'s, holds 11, 11, 9, 9 | canvas `1796811664-d426`, `noteShare`; `share_boards.py:31-35`, beside the repository |
| 3. Need: label and 2 + 3, or 2 + 2 for a mark alone, raised to the least; split: fitting needs each kept, Right's sum stepped up to an edge, the spare to the hold; else the narrower whole if the wider keeps its least, a tie the tap's; else halves, the odd pixel to the hold | `share_boards.py:39-73` |
| 4. Cut to width − 5, the mark and 1 px off; a mark's text cut to `...` dropped; a label at `2 + (width − 5 − label) / 2`, a lone mark at `(width − mark) / 2` | `share_boards.py:76-96` |
| 5. A text is cut after at most as many bytes as the width has pixels | `src/ui/view_fit.c:5-15` |

Facts 2-4 rebuild `D_Main`, `D_share_text`, `D_share_long` and `D_layout_long` at `1796817502-56bb` 0 cells apart.

## Goals / Non-Goals

**Goals:** the specs'.

**Non-Goals:** OK's halves; `Sent:`; `PageUp` and `PageDown` marks, `page-marks`'; `D_layout_fit_openspec`'s Right microphone, which `Fitted` replaces.

`PlateFitLabel` and `PlateFitPlate` are the core's data, as `ScrollbarThumb` is; no new type plays an SDK role.

## Decisions

- **`plate_fit.h` declares `PlateFitLabel { size_t before; size_t width; size_t after; }`,
  `PlateFitPlate { const PlateFitRange* widths; size_t width_count; size_t least[LayoutGestureMAX]; }`,
  `void plate_fit(const PlateFitPlate* plate, const PlateFitLabel labels[LayoutGestureMAX], size_t widths[LayoutGestureMAX])`
  and `size_t plate_fit_offset(size_t width, const PlateFitLabel* label)`,**
  `PlateFitRange` kept for the widths of both halves together, `PlateFit` gone;
  not one call for both: an offset needs the label the UI cuts to the width answered.
  It includes `layout.h` for `LayoutGesture`, by which the view indexes its halves.
- **The view hands each label's `before` and `after`:** 2 and 3 with a text, 2 and 2 for a mark alone, 0 and 0 with neither,
  as the margins are `D_Main`'s pixels; an unassigned cell has no label (`src/core/layout_cell.c:3-6`), so it measures 0.
- **`plate_fit_offset` answers `before + (width − before − label − after) / 2`, `before` where the label overflows,**
  fact 4 for a text and for a lone mark alike.
- **`ViewMainPlate` becomes `{ KeymapKey key; int32_t y; int32_t edge; bool edge_left; PlateFitPlate fit; }`:**
  `edge` the outline's column fact 2 fixes, the tap beside it, the joint, then the hold;
  widths Up {22..62}, Down {22..63}, Left {17..37}, Right {17}, {25}, {27} … {35}, from fact 2;
  `view_main_place_halves(plate, widths, halves)` replaces `view_main_fit_hold` and fact 1's table, as both halves move.
- **`view_main_label_measure(canvas, label, most, measured)` measures a label whole, its text cut to the plate's widest in bytes:**
  a half wider than the widest is never kept whole, so the cap changes no answer (fact 5),
  and a 4 KB text is not measured.
- **`view_main_label_cut` drops a mark's text cut to `...`;** `Sent:`'s 56 px never cut a text that far.
- **`view_plate_draw_lone_mark(canvas, x, y, mark)` loses its width, the mark at `x`,** centered down the fill as now:
  the core's one rule places it across.
- **`hold_assigned` and the loop's unassigned check stay:** `host-tests`' `By that answer alone` keeps its four lines.

| File | Its one task |
|---|---|
| `src/core/plate_fit.h`, `.c` | Shares a plate between its two labels |
| `src/ui/view_main.c` | Draws the main screen from the state it is handed |
| `src/ui/view_plate.h`, `.c` | Draws a plate's parts in the box it is given |

`view_main_draw_plate`: measure both labels; `plate_fit`; place the halves; cut each label;
the outline, the hold's black, each label at `plate_fit_offset`, the unassigned fill and the flash, as now.

The tests, each a seam:

- `test/plate_fit_test.c`, rewritten: `host-tests`' five core scenarios, a test each; red at the build, the new types missing; 251 tests become 252.
- The UI, which only renders: `host-tests`' two greps and the walk below.

`layout-probe/walk.py`, beside the repository: its oracle fits halves by fact 3 through `share_boards.py`,
its `-check`s rebuild the four boards above 0 cells apart,
and a `share` walk runs `Text in a tap`, `Both long` and `A tap's text`.

`docs/guide/layouts.md:117-121` reads:
"OK shows the mark alone, and the text only after `Sent:` in the top row.
A tap or a hold shows the mark, then the text, and the two share their plate, each as wide as it needs.
When both do not fit, the narrower stays whole and the wider is cut with `...`, or each is cut in half the plate.
A half no block names narrows to its least."
`docs/internals/architecture.md:50` gives `plate_fit`'s task as the table has it.

## Risks / Trade-offs

- `walk.py`'s oracle is `share_boards.py`, which drew the boards → its `-check`s against the canvas come first, 0 cells each.
- The device's layout folder and `options.txt` are the owner's → each walk sets them aside and puts them back (`owner_aside`).
