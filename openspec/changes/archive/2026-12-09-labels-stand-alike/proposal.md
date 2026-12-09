# Proposal

## Why

The accepted `noteShare` at `1796811664-d426` sets where a label stands in every plate,
and the code still draws three things apart from it.
Up's hold text starts in row 15 (`src/ui/view_main.c:87`), 1 px under its plate's top, where Down's, Left's and Right's start 2 rows under theirs.
A lone mark stands on a text's line or at a fixed inset, not centered:
a 4-row arrow on Right's hold falls in rows 37..40, not 36..39, and OK's tap starts any mark at (64, 39) (`view_main.c:366-367`), so an up arrow misses (68, 42).
And `Voice` draws `I_microphone_9x13` everywhere (`view_main.c:151`), 13 rows in a plate whose fill has 9,
where `noteShare` and `D_layout_fit_openspec` draw `I_microphone_small`, 5×7, from the canvas's `Icons`.
It comes now as the first of `noteShare`'s rest, which `unassigned-hold-at-its-least` left once it landed (`62b17d5`).

Decisions:

- **This change covers `noteShare`'s line, its centered lone mark and its one picture a mark,** not the rule whole,
  as one change would carry `plate-fit`'s and `main-screen`'s rewrites past the budgets:
  `tap-shares-its-plate` follows (a tap that grows, text in a tap, the overflow, Right's edges to x 117, a lone mark's 2 + 2),
  then `page-marks` (`PageUp` and `PageDown`, `I_pgup` and `I_pgdn`, which `D_share_marks` draws), each once the one before lands.
- **The boards were redrawn in place,** not copied under new names, as 44 scenarios name `D_Main` for the built-in layout:
  at `1796814424-ff34` Up's hold slash and text moved 1 px down on `D_Main`, `D_usb_main`, `D_main_battery`, the ten `D_sent_*`,
  `D_layout_default`, `D_layout_long` and `D_layout_fit_openspec`,
  each 0 cells from the version before outside x 3..55 of rows 15..24,
  and `share_boards.py`, beside the repository, rebuilds the new `D_Main` 0 cells apart.
- **Voice's picture follows its place:** `I_microphone_small` in a plate and on OK's tap, `I_microphone_9x13` on OK's hold,
  as `noteShare` gives, not one picture for both: the large one overflows a plate.
- **A hold's width stays `plate-fit`'s,** its 5 px around a lone mark too;
  this change's scenarios name only holds where `noteShare`'s 2 + 2 gives the same width.
- **Relatively simple, so implemented on `develop`:** `view_main.c` and one picture, no core change.
- **It builds on `develop` alone:** `openspec list` shows no queued plan.
- **It lands as `feat(view): center lone marks and line up texts`.**

## What Changes

- Up's hold label stands 1 px lower, on the line of every other plate.
- A lone mark stands centered in its half, OK's on its half's point, the spare pixel right and below.
- `Voice` shows the small microphone in a plate and on OK's tap.

## Capabilities

### New Capabilities

None.

### Modified Capabilities

- `main-screen`: a requirement for where a label stands; `A tap and OK show the mark alone` places its mark by it.
- `app-screen`: `The main screen draws the cells it is handed` names voice's two pictures once each.

## Impact

Changed: `src/ui/view_main.c`, `src/ui/view_plate.c` and `src/ui/view_plate.h`. Added: `asset/image/microphone_small.png`.
The core, its suites, the platform, `README.md` and `docs/` stay as they are.
