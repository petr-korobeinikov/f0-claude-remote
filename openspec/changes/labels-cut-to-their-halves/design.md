# Design

## Context

See `proposal.md`, Why.
The cut lands in the UI: a width in pixels is a font's
(`openspec/changes/archive/2026-12-07-layout-name-in-the-status-row/design.md:7`),
and which half has room for a text is `D_Main`'s geometry.
No rule of the core moves, and no platform-specific code changes.

| File | Its one task |
|---|---|
| `src/ui/view_main.c` | Draws what only the main board shows |
| `src/ui/view_line.h`, `.c` | Places a picture or a text on a line of the small font |

| Fact | Where |
|---|---|
| 1. `view_fit_draw_str` hands the firmware's cut a text's first bytes, as many as the width has pixels, and draws nothing under the width of `...`; the cut keeps the longest start within the width less `...`, which follow | `src/ui/view_fit.c:9-18`; `elements.c:634-647`, 1.5.1 |
| 2. In the small font every inked glyph starts at its origin and advances 1 px past its ink, `...` measures 5 px, and a string measures to its last glyph's ink: a cut text ends at most 1 px past its width | the font in `.ufbt/current/firmware.elf`, read by `canvas-check/raster.py`, beside the repository; `u8g2_font.c:1016-1051` |
| 3. The built-in holds' texts measure 42, 43, 20 and 14 px, and each half is its label and 5 px | `raster.py width`; `src/core/layout_builtin.c:22`, `:33`, `:44`, `:56`; `asset/image/slash.png`, 3 px; `view_main.c:30`, `:40`, `:50`, `:60` |
| 4. `Sent:` follows a press, which ends the legend, so the battery stands beside it, from x 99 | `src/core/keymap.c:148-156`; `view_main.c:115`, `:207-211` |

## Goals / Non-Goals

**Goals:** the specs', every frame of the built-in layout as `develop` draws it.

**Non-Goals:** a plate fitted to its label, an unassigned half's fill, and which mark a half takes (`proposal.md`).

## Decisions

- **`view_main_draw_label` takes the width its text may take from the label's start,** not the point alone:
  each caller knows its room, and the label what its mark takes of it.
- **It draws a text only where the mark took less than that width, and hands on the rest,**
  not the difference unguarded: a `size_t` wraps under zero, and `view_fit.c` would draw the text whole (fact 1).
- **The text goes through `view_line_draw_fit_str`, new in `view_line.h`,**
  not through `view_fit_draw_str` called by `view_main.c`,
  which would write the line's 7 rows a second time (`src/ui/view_line.c:3`).
- **A hold's width follows from its half, less `view_main_label_inset` and `view_main_text_margin`,**
  not a number in each half, which would hold fact 3 twice.
- **A tap's half and OK's hand `view_main_mark_alone`, a width of none,** not a second function for a mark with no text:
  one function draws every label, and a width of none draws no text.
- **The row's label runs from `view_main_sent_x` to `view_main_sent_end`,**
  not 56 px beside the literal 41 (`view_main.c:205`): each column is then written once.
- **`view_fit.c` stays, drawing no text under the 5 px of `...`,** not a text that fits whole there:
  only Right's hold leaves so little, 4 px after a mark of 9, Enter's or voice's (`asset/image/`), room for `il` at most.

The parts, in `view_main.c`:

- `view_main_text_margin`, 3, and `view_main_mark_alone`, 0, each a `static const size_t`;
  `view_main_sent_x`, 41, and `view_main_sent_end`, 97, each a `static const int32_t`.
  A comment gives the margin its source, the canvas's note, and the end its own: 2 px before the battery (fact 4).
- `view_main_draw_label(canvas, x, y, width, label, color)`, `width` a `size_t` as `view_fit.h` takes it:
  the mark at the point, as now; the text 1 px past it, or at the point with none, in what is left of `width`.
- Its four calls: `view_main_draw_plate`'s, with a hold's width or a tap's none, told by the gesture, as the color is (`:145-147`);
  `view_main_draw_ok_button`'s two, with none (`:180-183`);
  `view_main_draw`'s, with `view_main_sent_end - view_main_sent_x`, from `view_main_sent_x` (`:205`).

`view_line.h` gains `void view_line_draw_fit_str(Canvas* canvas, int32_t x, int32_t top, size_t width, const char* str)`:
`view_fit_draw_str` on the line's baseline, in the canvas's font and color.
`view_line_draw_str` stays for `view.c`'s hints.
No page changes: `docs/internals/architecture.md:49-50` gives both units' tasks, which stand.

No suite changes, as the core is untouched; the UI only renders, and frames hold it.
`layout-probe/walk.py`, beside the repository, gains `labels`, which goes as its `name` does:
files planted over the console, frames over RPC, Back's taps its only presses.
Each file is the built-in ten blocks changed as its scenarios say:

| File | Scenarios |
|---|---|
| `10-long` | `Long labels` |
| `10-marks` | `A mark takes its room`, `A mark alone` |
| `10-filled` | `A label that fills its file`, the second tap timed |
| `10-sent` | `status-row`'s two |

`labels` launches with no folder, then under the first three.
A half a file changes is drawn by `canvas-check/raster.py` from this design's calls, which first give `D_Main`, 0 cells apart.
`10-sent`'s frames, and `D_sent_high`'s row with no folder, come from a temporary line in `screen_draw_callback`
(`src/platform/screen.c:17-21`), before `view_draw`:
the state's copy gets no legend, and Up's hold, then Up's tap, for `sent`.

Test seams: the frames; the build, which types the calls; task 1.1's grep, which counts the firmware's cut once.

## Risks / Trade-offs

- A firmware bump widens the small font or moves the cut (facts 1-2, read from sources) → the built-in four stand at their widths to the pixel, so the walk's first frame meets it.
