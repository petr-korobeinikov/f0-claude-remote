# Design

## Context

See `proposal.md`, Why.
The name is the core's data: `layout.h` carries it, and the built-in layout of the buttons and the reader fill it in.
The UI draws and cuts it, a width in pixels being a font's.
No platform-specific code changes: the layout already crosses to the screen (`src/platform/app.c:76`, `src/ui/view_state.h:19`).

| File | Its one task |
|---|---|
| `src/ui/view_fit.h`, `.c` | Draws a text cut to a width |
| `src/core/layout.h` | Names what a layout holds |

| Fact | Where |
|---|---|
| 1. The firmware cuts a string wider than a width to its longest start within the width less `...`, which then follow | `elements.c:634-647`, 1.5.1; `gui/elements.h:228-234` documents a trim alone |
| 2. That loop measures the whole string once for each byte it drops, and its subtraction wraps under the width of `...` | `elements.c:640-644` |
| 3. A string measures as its glyphs' advances, the last glyph by its ink | `u8g2_font.c:1016-1051` |
| 4. Primary and Secondary hold all 95 glyphs of printable ASCII, the narrowest advancing 3 px and 2, `...` measuring 8 and 5; in Primary no glyph's gap is wider than `1`'s 2 px, and none starts over 1 px left of its origin | `canvas.c:159-162`; the fonts in `.ufbt/current/firmware.elf`, read by `canvas-check/raster.py`, beside the repository |
| 5. `furi_string_set_strn` takes a string's first `n` bytes, or a shorter one whole | documented: `furi/core/string.h:208-214`; mlib's `m-string.h:371-382`, at `62c8ac3` |
| 6. Both links' marks are 7 px wide, so a title starts at x 12 | `view.c:49`; `asset/image/bluetooth.png`, `usb.png` |

## Goals / Non-Goals

**Goals:** the specs'.

**Non-Goals:** a switch of layout; the options' Layout row; a label cut to its half.

## Decisions

- **`Layout` carries `const char* name`,** not a field of `ViewState`:
  the layout already reaches the view, so another brings its name with no line of `app.c`.
- **The reader keeps the name in `texts`, ahead of every cell's text,** not in an array of its own:
  a file's line is longer than what its text takes there, so 4096 bytes hold the name with every text of a file within the cap
  (`layout_reader.c:10`, `:251`).
  It is taken as a cell's text is (`:173-182`), kept at once, where a cell's waits for its whole cell (`:231-233`),
  and past the room rejects the file.
- **The cut is the firmware's,** not a loop of the UI's holding the width to the pixel:
  the canvas draws its boards by it, `D_layout_long`'s `openspec...` 44 px wide in Down's 43 (`noteLayoutLabels`).
  By facts 1, 3, 4 and 6 a cut title runs up to 2 px past its 60, to x 73, beside the legend's 74,
  its ink starting at x 11 or later.
- **`view_fit.c` hands that cut the text's first bytes, as many as the width has pixels,** not the text whole:
  by fact 2 a name of 4047 bytes would have each frame measure some 8 million glyphs, on the GUI's thread.
  By fact 4 that many bytes never fit, so the cut comes out as the whole text's would.
- **Under the width of `...` it draws nothing,** not the text the wrapped subtraction leaves past its width (fact 2):
  a half that narrow is the label cut's to decide.
- **Every title is drawn through the cut, at 60 px,** not the name alone:
  one row, one path, and `Sent:`, `Options` and `No link`, 25, 38 and 35 px wide, stay whole.
- **The cut is a unit of the UI, `view_fit`,** not a function of `view.c`:
  the queue cuts a label to its half later (`openspec/changes/archive/2026-12-05-layout-from-a-file/proposal.md:41`),
  and both guards are then written once.

A layout the core answers always names itself, so the UI draws the name unchecked.
`view_fit.h` holds `void view_fit_draw_str(Canvas* canvas, int32_t x, int32_t y, size_t width, const char* str)`,
which draws in the canvas's font and color.
`view.c` holds `view_title_width`, 60, a `static const size_t`, for its title row's call;
`ModeMain`'s title is `state->layout->name` in `Connected`'s place, and the voice board is handed that name.
The comments at `screen.c:101` and `transport_hid.c:75` lose the word.

The tests, each named for its scenario, the core by its suites and the UI, which only renders, by frames:

- `test/layout_builtin_test.c` gains `test_the_built_in_name`.
- `test/layout_reader_test.c` gains `test_the_name_kept`, `test_the_longest_name` and `test_a_name_past_the_room`, in that order.
- `layout-probe/walk.py` gains this change's walk:
  files planted over the console, frames over RPC, Back's taps as `sent-probe/walk.py` sends them, the last one timed,
  each title drawn by `canvas-check/raster.py`.
  `A name that fills its file` meets `view_fit.c`'s first guard; no frame meets its second.
- Two frames come from temporary first lines in `view_draw`, as `voice-names-its-button` read its twelve
  (`openspec/changes/archive/2026-12-03-voice-names-its-button/tasks.md:26`):
  one draws the voice board for OK and returns, the other gives a copy of the state Up's tap for `sent`.

The pages, where they say `Connected`: `docs/guide/using-the-remote.md:44` names `Default`, the buttons' layout's name;
`docs/guide/usb.md:23` and `:30`, the main screen;
`docs/internals/usb.md:90` and `:104`, a link's report and a link read as up.
`docs/internals/architecture.md` takes this design's two tasks, `view_fit`'s row after `view_line`'s.

## Risks / Trade-offs

- A firmware bump moves the cut or a font (facts 1-4, read from sources) → the walk's `The widest cut` and `A name that fills its file` meet both.
