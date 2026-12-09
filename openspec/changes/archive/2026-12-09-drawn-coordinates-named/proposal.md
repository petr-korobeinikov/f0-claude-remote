# Proposal

## Why

One screen is written in two styles: `geometry-shapes` names OK's face, the preview, the track and `Sent:` as shapes,
while 49 draw calls under `src/ui/` still take bare numbers
(`grep -n -E '(canvas_draw_[a-z_]+|view_[a-z_]+)\(\s*canvas,\s*[0-9]+' src/ui/*.c` on `develop` at `8f878fb`):
the title row (`src/ui/view.c:54-57`), the voice, no-link and stopped boards (`:72-132`),
the legend, the battery, the recess and Back's plate (`src/ui/view_main.c:145-148`, `:278-288`, `:364`, `:457-461`),
the options' rows and plate (`src/ui/view_options.c:33`, `:86-129`), the notice (`src/ui/view_notice.c:45-74`).
Some facts are written several times: a radius of 2 in all eight rounded calls, a plate's 11 rows in six, the screen's 128 columns in two files,
a mark's 1 px before its text three times (`view_main.c:212`, `:225`, `:249`).
It comes now, in the owner's cleanup of the C code before new work, on the types `geometry-shapes` adds.

Decisions:

- **This change covers the second half of the owner's item 1 whole:**
  every bare coordinate or size in a draw call becomes a named shape or constant, grouped by what it is on the screen;
  `geometry-shapes` made the first half, the types.
- **No pixel moves, and `geometry-shapes`' host trace proves it:**
  every SDK call keeps its arguments and its place, so the trace on each commit equals `develop.txt`, taken at `8f878fb`.
- **The one radius and the plate's height are each named once,** in `view_rectangle.c` and `view_plate.c`,
  as the plates, OK's frame, the cursor and the preview bend and stand alike (`design.md`).
- **`app-screen`'s `No box of the flash's own` counts the battery's bar through `view_rectangle_draw_box` too:**
  its grep counts `canvas_draw_box` alone, which the bar, now a rectangle, no longer calls; the requirement is carried whole.
- **Complex:** nine files of `src/ui/` change, `view_plate.h` and `view_rectangle.h` among them, and three are new;
  implemented on `feature/drawn-coordinates-named`, as the owner's call of 2026-12-09 puts every plan of this cleanup on its own branch.
- **It builds on `geometry-shapes`,** queued before it; `blank-line-paragraphs`, applied after it, adds or removes empty lines only.
- **It lands as `refactor(view): name every drawn coordinate`.**

## What Changes

- Every board's places become `ViewPoint`s, `ViewRectangle`s and `ViewSegment`s named for what they hold,
  or a named scalar where a line's top, a baseline or a computed x stands beside them.
- `view_point.c` moves a point and draws a picture or a text at it; `view_screen.h` names the display's rectangle.
- `view_rectangle_draw_rframe` loses its radius argument, and `view_rectangle_draw_rbox` joins it.
- `view_plate.h`'s functions take a point; `view_plate_draw_frame` and `view_plate_draw_solid` draw the plates of the no-link, stopped and notice boards.
- Every board stays as it is, pixel for pixel.

## Capabilities

### New Capabilities

None.

### Modified Capabilities

- `app-screen`: `The main screen draws the cells it is handed`, its `No box of the flash's own` grep.

## Impact

New: `src/ui/view_point.c`, `src/ui/view_screen.h`, `src/ui/view_screen.c`.
Changed: `src/ui/view.c`, `view_main.c`, `view_options.c`, `view_notice.c`, `view_plate.h`, `view_plate.c`,
`view_point.h`, `view_rectangle.h`, `view_rectangle.c`;
`docs/internals/architecture.md`.
The core, the platform, the tests and `README.md` stay as they are.
