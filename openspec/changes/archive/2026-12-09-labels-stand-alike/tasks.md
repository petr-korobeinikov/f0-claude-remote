# Tasks

Task 1.1 closes `app-build`'s `Images` for the new picture; 1.2 `app-screen`'s `Named by the layout alone`; 2.1 the frames of `main-screen`'s `One line`, `Marks alone` and `A mark alone`,
and every scenario naming a board redrawn at `1796814424-ff34`.
Each step is `design.md`'s. Clean means `mise run build`, `mise exec -- ufbt lint` and `mise run clang-tidy` exit 0.

## 1. The screen

- [x] 1.1 Add `asset/image/microphone_small.png` from `icons.txt`'s `microphone_small`. Check: clean; the build's `f0_claude_remote_icons.h` declares `I_microphone_small`; `raster.py`'s `png_rows` reads the file as `icons.txt`'s rows.
  Written by a stdlib script from `icons.txt`'s rows; `png_rows` reads them back equal; `f0_claude_remote_icons.h:16` declares `I_microphone_small`.
- [x] 1.2 Add `view_plate_draw_lone_mark`; drop `label_y` for `view_main_line_top`; draw a lone mark by it; place OK's marks on `view_main_ok_middles`; give `Voice` its two pictures. Check: clean; `mise run test` prints 251 `ok` lines; `Named by the layout alone`'s greps print as it says; `plate-fit`'s `By that answer alone` and `host-tests`' `layout_cell_assigned` grep stand.
  251 `ok`; the greps print nothing and `view_main.c:8`; `plate_fit(` one line, `layout_cell_assigned` four.
  `view_main_draw_cell_label` went: a plate's half, OK's middle and `Sent:`'s line each place a cut label their own way; `Sent:` now shows the small microphone too.

## 2. On the device

- [x] 2.1 Give `layout-probe/walk.py`'s `HALVES`, `MARK_ICONS` and OK's marks this change's rules, and a `marks` walk of `Marks alone`; run its `-check`s against `1796814424-ff34`, then, after `mise run launch`, `walk.py labels`, `plates`, `unassigned`, `switch`, `kept`, `row` and `marks`. Observe: every `-check` and frame 0 cells apart; the folder and `options.txt` restored.
  - 0 cells: every `-check` against `1796814424-ff34`; `marks-alone` (its five marks at `Marks alone`'s cells), `labels`, `plates`, `switch` whole, `unassigned`'s two halves' scenarios, `row`'s and `kept`'s main frames.
  - Apart, outside this change, as `unassigned-hold-at-its-least` left them: `unassigned`'s built-in and `A field with no value`, `row`'s options screens 346, `options.txt`'s `Unassigned:`; `kept`'s `back` because Left lands on `Layout`, the options' first row, not a link drop.
  - `walk.py`'s `launch` and `await_frame` wait for the link with no deadline, by the owner's yes; no drop came.

## 3. Close

- [x] 3.1 Check: clean; `mise run test`, `mise run docs-build`, `mise exec -- prek run --all-files` and `mise exec -- openspec validate labels-stand-alike --strict` exit 0; `git diff --name-only develop` lists the proposal's Impact and this change's files alone; `wc -w` holds the budgets.
  The proposal's Impact named `view_main.c` alone; `view_plate.c` and `.h`, where the design puts `view_plate_draw_lone_mark`, added to it.

## Workflow follow-up

- After `mise exec -- openspec archive labels-stand-alike -y`,
  `git status --short -- openspec/specs` shows `main-screen` and `app-screen` changed,
  and `mise exec -- openspec validate --specs --strict` totals 58 passed, 0 failed, each expected.
