# Design

## Context

See `proposal.md`, Why.
Where a label stands is rendering inside a box the UI already holds:
a tap's half is `view_main.c`'s, a hold's is `plate_fit`'s answer, OK's halves are `view_main.c`'s triangles.
So the change lands in the UI, `view_main.c` and `view_plate.c`, and in `asset/image/`; no core or platform code changes.

| Fact | Where |
|---|---|
| 1. Each half carries its own `label_y`, Up's 15 where its plate's `y` is 14, Down's tap 53 | `src/ui/view_main.c:86-123` |
| 2. A mark stands on the line's rows, a shorter one with its spare row above, at the label's x | `src/ui/view_line.c:5-10`; `view_main.c:176-191` |
| 3. A tap's label starts 2 px into its half, OK's at (64, 39) and (49, 30) | `view_main.c:277-283`, `:357-370` |
| 4. A plate's fill is 9 rows from 1 under the plate's top | `src/ui/view_plate.c:5-6` |
| 5. OK's crosses stand at (68, 42) and (53, 36), its halves' middles | `view_main.c:35-39` |
| 6. `noteShare`: a lone mark at `x + (width − w) / 2`, `y + 1 + (9 − h) / 2`; OK's at `cx − w / 2`, `cy − h / 2` | `share_boards.py:86-96`, `:126-130`, beside the repository |

Facts 1 and 3 reproduce fact 6 for `D_Main`'s marks, so the rule moves no built-in mark;
only Up's hold text, on its own `label_y`, moves.

## Goals / Non-Goals

**Goals:** the specs'.

**Non-Goals:** a hold's width, `plate-fit`'s; a tap's width; text in a tap; `Sent:`'s line, which keeps a mark on the text's line (`D_sent_up`'s `I_up` at (41, 4)).

## Decisions

- **`ViewMainHalf.label_y` goes; a text's line starts `view_main_line_top`, 2, under its plate's `y`,**
  not a corrected 16 in Up's row: one rule cannot drift per plate again.
- **`view_plate_draw_lone_mark(canvas, x, y, width, mark)` in `view_plate.c` centers a mark in a half's fill,**
  as fact 6 for plates, the spare pixel right and below,
  not in `view_main.c`: the fill's rows, fact 4, are `view_plate.c`'s constants, and it draws every other part of a plate.
- **`view_main_draw_label` draws a cut label with a mark and no text by `view_plate_draw_lone_mark` on its half,**
  a tap's and a hold's alike; a text keeps `view_line.c`'s line.
  For a hold this equals `plate_fit`'s offset, whose spare pixel also falls after the label.
- **OK's marks stand by fact 6's `cx − w / 2`, `cy − h / 2` on `view_main_ok_crosses`' points, renamed `view_main_ok_middles`,**
  not a second table of the same two points; its comment says both the cross and the mark stand there.
- **`view_main_mark_icon` answers `I_microphone_small` for `LayoutMarkVoice`, and OK's hold alone swaps in `I_microphone_9x13`,**
  each named once, as `app-screen`'s `Named by the layout alone` counts,
  not a picture per place for every mark: voice is the only mark with two pictures.
- **`asset/image/microphone_small.png` is 5×7, 1-bit grayscale as `microphone_9x13.png`,**
  its rows `Icons`' `I_microphone_small`, kept as `icons.txt` in `canvas-check/` beside the repository.

| File | Its one task |
|---|---|
| `view_main.c` | Draws the main screen from the state it is handed |
| `view_plate.c` | Draws a plate's parts in the box it is given |

**Tests.** No host test: the core does not change, and the UI only renders.
The seam is the frame read off the device over USB RPC:
`layout-probe/walk.py`, beside the repository, draws the expected frames from these rules
and compares them cell by cell, as for `hold-fits-its-label`.
Its oracle's `HALVES` and `MARK_ICONS` take this change's rules,
and its `-check`s rebuild the boards at `1796814424-ff34` 0 cells apart before any walk.

## Risks / Trade-offs

- `walk.py` is both oracle and probe → its `-check`s against the redrawn boards come first, 0 cells each.
- The device's layout folder and `options.txt` are the owner's → each walk sets them aside and puts them back (`owner_aside`).
