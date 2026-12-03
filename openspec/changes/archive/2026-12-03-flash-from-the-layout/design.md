# Design

## Context

See `proposal.md`, Why.
The change lands in the UI, in `src/ui/view_main.c` alone, which draws what only the main board shows
(`docs/internals/architecture.md:42`).
No rule moves: which cell flashes, and for how long, stay the core's and the platform's
(`src/core/feedback.c:27-49`, `src/platform/screen.c:102-109`).

| Fact | Where |
|---|---|
| 1. A hold's box is its fill less a column at each end, a tap's the rest of the outline's inside | `view_main.c:134-160` against `:84-85`, `:90-91`, `:111-112`, `:117-118` |
| 2. Each of the eight labels starts 2 px past its half's first column | `:86-95`, `:113-122` against the boxes |
| 3. OK's hold ends each row at `101 - y`, and Enter's flash starts a column on | `:101-103`, `:146-148` |
| 4. No two of the four plates, OK and Back's plate share a cell | their frames: `:84`, `:90`, `:100`, `:111`, `:117`, `:123` |
| 5. The start of voice, OK's hold, has no flash time | `feedback.c:41`, `src/core/layout_builtin.c:62-63` |

## Goals / Non-Goals

**Goals:** the spec's, every frame as `develop` draws it.

**Non-Goals:** the buzz, the flash's time and the deed, still read off the action;
voice ended by the button whose hold started it;
a board for the flash of OK's hold, which fact 5 keeps from every frame.

## Decisions

- **Each element inverts its own half as it is drawn, told by the cell's address,**
  not in a pass after the board (`:186-188`), which would walk the elements again for the cell:
  by fact 4 the two give one frame.
- **A half is its columns inside the plate's lines and its label's row;
  the outline, the fill, the label's place and the flash follow,**
  not the outline and the fill as written, with each box worked out of them (fact 1):
  a cell's part is read as written, and only the outline asks which half stands left.
- **A label stands `view_main_label_inset`, 2 px, inside its half,** not at an `x` of its own (fact 2):
  a frame with no flash then shows where each flash falls.
- **The four plates are four objects, each naming its button,**
  not a table by `KeymapKey`, two of whose six rows would stand empty,
  nor one sized by its rows (`app-build`'s `No table sized by its rows`).
- **One function paints either half of OK's diagonal,**
  not the hold's in the button and the tap's in the flash (fact 3).
- **A plate's flash is `view_plate_draw_fill` over the half's columns in `ColorXOR`,**
  not a fifth part of `view_plate.h` for the main board alone:
  the fill holds a plate's 9 rows (`src/ui/view_plate.c:24-26`).
- **A cell is told from its button's two by `==`,**
  not by a pointer's difference, undefined across two rows (C11 6.5.6p9).

The parts, in `view_main.c`:

- `ViewMainHalf`: `x` and `width`, its columns, typed as `view_plate.h:11` takes them, and `label_y`.
  `ViewMainPlate`: `key`, the button its name gives, `y` and `halves[LayoutGestureMAX]`.

| Plate | `y` | Tap's `x`, `width`, `label_y` | Hold's `x`, `width`, `label_y` |
|---|---|---|---|
| `view_main_up_plate` | 14 | 56, 11, 15 | 4, 51, 15 |
| `view_main_down_plate` | 52 | 56, 11, 53 | 3, 52, 54 |
| `view_main_left_plate` | 33 | 34, 8, 35 | 4, 29, 35 |
| `view_main_right_plate` | 33 | 81, 8, 35 | 90, 19, 35 |

- `view_main_draw_plate(canvas, plate, layout, flash)`, over its `key`'s two cells:
  the outline from a column before the left half, as wide as both and three lines;
  the fill from a column before the hold's half, 2 wider;
  each label at its half's `x` plus the inset and its `label_y`, the hold's white, the tap's black;
  then, in `ColorXOR` with black set after, the fill's call over the half whose cell is `flash`.
  A comment names the three upright lines its 1, 2 and 3 count.
- `view_main_draw_ok_half(canvas, gesture, color)`, under the comment of `:98`:
  rows 29 to 47 in that color, black left set;
  the hold's from 47 to `101 - y`, the tap's from the column after to 74,
  told by an `if`, as an enum with a `…MAX` takes no `switch` (`openspec/config.yaml:75-79`).
- `view_main_draw_ok_button(canvas, layout, flash)`: the frame (`:100`), the hold's half in black,
  the labels at their points (`:104-107`), then the half whose cell is `flash` in `ColorXOR`.
- `view_main_draw_ring` and `view_main_draw_side_actions` take `flash` too, each plate one call;
  the recess and Back's plate stand (`:82-83`, `:123-127`).
- `view_main_draw` hands the three `state->layout` and `state->flash`;
  `view_main_draw_flash` goes, with its `NULL` check (`:186-188`): `NULL` is no cell's address.

Test seams:

- The UI, which only renders: `sent-probe/walk.py`, beside the repository.
  `walk`'s two frames show every half's columns, by its fill or outline and by its label;
  `log`'s four presses show the inversion once a shape, the spec's `A label and a flash of each shape`.
  The other five flashes are those columns under that one function.
- The build types the calls, and the spec's greps count what is left.

## Risks / Trade-offs

- A half's columns land a pixel off, or a plate's halves apart → its fill, its outline or its label moves in `walk`'s frames.
- An element drawn later paints over a flash → fact 4, and `log`'s frames, each held against its board.
