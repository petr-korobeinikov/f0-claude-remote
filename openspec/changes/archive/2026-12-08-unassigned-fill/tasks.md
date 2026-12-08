# Tasks

Task 1.1's suite closes `host-tests`' `Unassigned`, `Assigned by its action` and `Assigned by its label`,
and 2.2's grep its `By that answer alone`;
3.1's walk closes `main-screen`'s four new scenarios and `layout-fields`' `A field with no value`.
Standing as closed, each seen again in 3.1: `main-screen`'s `The built-in labels`,
and `layout-fields`' `Comments and line ends`, with `layout-folder`'s `On the card`, whose frame it gives.
`app-screen`'s `The long flash` and `The short flash` stand too:
a plate's flash is `view_plate_draw_fill`, which 3.1's frames show under every hold, called on lines this change leaves,
and OK's is 3.2's frame.
Clean means `mise run build`, `mise exec -- ufbt lint` and `mise run clang-tidy` exit 0; docs-build is `mise run docs-build`.
A new file goes under `git add -N`, for `git grep` and `git ls-files`.
Group 3 takes the device, unlocked on the cable, the paired Mac in range,
opening and ending with no `layout` folder on the card, on the tree's build; it presses nothing.
`layout-probe/` and `canvas-check/` lie beside the repository;
each board is `canvas-check/`'s copy, by sha256 the canvas's at `1796452723-5070`,
and each frame is held outside the battery's box, x 99..124 of rows 1..10.

## 1. The rule

- [x] 1.1 Note `mise run test`'s `ok` lines, 196 expected. Add `test/layout_cell_test.c` with the design's three tests; then `layout_cell.h` and `layout_cell.c`. Check: `mise run test` fails at the missing `src/core/layout_cell.c`, then prints 199 `ok` lines, expected; clean.
  196 before; red at `clang: error: no such file or directory: 'src/core/layout_cell.c'`; 199 after.
- [x] 1.2 In `docs/internals/architecture.md`, add `layout_cell`'s row after `layout_builtin`'s, with the design's task. Check: docs-build exits 0; the page names every file of `git ls-files src` once.

## 2. The dots

- [x] 2.1 Add `view_unassigned.h` and `view_unassigned.c`, with their row on the architecture page after `view_plate`'s, and give `view_plate` its `view_plate_draw_unassigned`, per the design. Check: clean; docs-build exits 0; the page names every file of `git ls-files src` once.
- [x] 2.2 Give `view_main.c` OK's six names, `view_main_draw_ok_unassigned`, the line, and the dots and the conditions of both elements, per the design. Check: clean; 199 `ok` lines; `host-tests`' `By that answer alone` holds, with `app-screen`'s `Named by the layout alone`, `No action read` and `No box of the flash's own`, and `source-layers`' `The UI` and `Drawn from one state`.

## 3. On the device

- [x] 3.1 Give `layout-probe/walk.py` the design's `unassigned`, and its `walk` the new frame of `A field with no value`; `mise run launch`, then run `unassigned`. Observe: `D_Main` redrawn by the walk's calls 0 cells apart, then each of the five launches' frames 0 cells from what its scenarios give.
  `D_Main` redrawn 0 cells apart, `D_layout_fill_dots`' Left plate and OK 0 each; the five launches 0 cells each.
- [x] 3.2 With the design's temporary line naming OK's tap, `mise run launch` and read the frame. Check: 0 cells from `D_sent_enter`; then `git diff -- src/platform/screen.c` prints nothing, and `mise run launch` leaves the tree's build on the device.
  0 cells, 5.7 s from `loader open`; the temporary line guarded by `state.layout != NULL`.
  A first launch showed `No link` until the owner turned the Mac's Bluetooth off and on.

## 4. Close

- [x] 4.1 Check: clean; `mise run test`, docs-build, `mise exec -- prek run --all-files` and `mise exec -- openspec validate unassigned-fill --strict` exit 0; `git status --short` lists the proposal's Impact and this change's files alone; `wc -w` holds the budgets.

## Workflow follow-up

- After `mise exec -- openspec archive unassigned-fill -y`,
  `git diff --numstat -- openspec/specs` prints `25 0` for `host-tests`, `3 1` for `layout-fields` and `39 0` for `main-screen`,
  and `mise exec -- openspec validate --specs --strict` totals 45 passed, 0 failed, each expected.
