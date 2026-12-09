# Design

## Context

See `proposal.md`, Why.
A mark is read in the core and drawn in the UI; both already serve any picture size,
so the change adds names and pictures and no rule.

| Fact | Where |
|---|---|
| 1. `LayoutMark` holds seven marks after `LayoutMarkNone` | `src/core/layout.h:15-24` |
| 2. The reader matches a `mark` against a table of pairs, `LAYOUT_READER_MARKS` long, in either case | `src/core/layout_reader.c:68-84`, `:182-190` |
| 3. `view_main_mark_icon` answers one picture per mark, a `switch` with no `default:` | `src/ui/view_main.c:151-171` |
| 4. A lone mark centers in its half by its own height and width; OK's in its middle; a mark on a line, `Sent:`'s too, drops a shorter picture by `(7 − h + 1) / 2` | `src/ui/view_main.c:253-268`, `src/ui/view_plate.c:34-37`, `view_main.c:395-410`, `src/ui/view_line.c:5-10` |
| 5. `I_pgup` and `I_pgdn` are 7×6: a bar, a blank row, the arrow of `I_up` or `I_down` | `Icons` at `1796817502-56bb`; `canvas-check/icons.txt`, beside the repository |

By fact 4, `I_pgup` alone in Left's hold of `D_share_marks` stands at (19, 35), `I_pgdn` in Down's tap at (58, 54), as drawn;
after `Sent:` either stands in rows 3 to 8, its bar on the capitals' row, its base on the text's.

## Goals / Non-Goals

**Goals:** the specs'.

**Non-Goals:** a mark for any other key; `Sent:` boards for the page marks, which the canvas does not draw; a narrow picture, which `noteShare` forbids.

## Decisions

- **`LayoutMarkPageUp` and `LayoutMarkPageDown` follow `LayoutMarkArrowRight`,**
  named by meaning as the others are; the reader's table takes their rows at the same place and `LAYOUT_READER_MARKS` 9.
- **The pictures are `asset/image/page_up.png` and `page_down.png`, so `I_page_up` and `I_page_down`,**
  not the canvas's `pgup` and `pgdn`: an identifier is spelled in full (`openspec/config.yaml`, Engineering),
  as `recess-from-the-case` named `I_recess` apart from the canvas's `I_recess_settings`.
  Each is 1-bit grayscale, as `up.png`, its rows fact 5's.
- **`docs/guide/layouts.md:107` reads "one of nine", and its table a row `PageUp`, `PageDown` | An arrow to a bar;**
  `:139`'s mistake reads "none of the nine".

| File | Its one task |
|---|---|
| `layout.h` | Declares a layout of the buttons |
| `layout_reader.c` | Reads a layout from a file |
| `view_main.c` | Draws the main screen from the state it is handed |

**Tests.** The reader's suite pins the names: `test_every_mark_by_its_name` takes `PageUp`, `PageDown` and `pageup`,
`test_a_bad_label` drops `PgUp`; both are rows in tests that stand, so the count stays.
The pictures have no host test: the UI only renders.
Their seam is the frame read off the device over USB RPC by `layout-probe/walk.py`, beside the repository,
whose oracle draws `D_share_marks` from `share_boards.py`'s rule and its marks.

## Risks / Trade-offs

- `walk.py` maps a file's mark to a picture by lowercasing it, which gives `pageup`, not `share_boards.py`'s `pgup` → its `MARK_ICONS` and `share_cell` name both page marks, and its `-check` rebuilds `D_share_marks` 0 cells apart first.
- The device's layout folder and `options.txt` are the owner's → each walk sets them aside and puts them back (`owner_aside`).
