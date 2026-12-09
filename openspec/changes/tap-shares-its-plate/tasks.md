# Tasks

Task 1.1 closes `host-tests`' `The core shares a plate between its halves` and its grep, and `By that answer alone` of `layout_cell_assigned`;
2.1 the frames of `plate-fit`, `main-screen` and `status-row`'s deltas.
Every other scenario stands as it did on `develop`.
Each step is `design.md`'s. Clean means `mise run build`, `mise exec -- ufbt lint` and `mise run clang-tidy` exit 0.

## 1. The plate

- [ ] 1.1 Rewrite `test/plate_fit_test.c`, its five tests; then `plate_fit.h` and `.c`, `view_plate`'s lone mark, and `view_main.c`'s plates. Check: `mise run test` fails to build at the new types, then prints 252 `ok` lines (expected); clean; `git grep -n 'plate_fit(' -- src/ui` prints one line and `git grep -n 'layout_cell_assigned' -- src/ui src/platform` four, of `view_main.c`.

## 2. On the device

- [ ] 2.1 Give `layout-probe/walk.py`'s oracle `share_boards.py`'s split and a `share` walk; run its `-check`s against `1796817502-56bb` and `1796811664-d426`, then, after `mise run launch`, `walk.py labels`, `plates`, `share`, `unassigned`, `switch`, `kept`, `row` and `marks`. Observe: every `-check` and frame 0 cells apart; the folder and `options.txt` restored.

## 3. The docs

- [ ] 3.1 Rewrite `docs/guide/layouts.md:117-121` and `docs/internals/architecture.md:50` as `design.md` gives. Check: `mise run docs-build` exits 0.

## 4. Close

- [ ] 4.1 Check: clean; `mise run test`, `mise run docs-build`, `mise exec -- prek run --all-files` and `mise exec -- openspec validate tap-shares-its-plate --strict` exit 0; `git diff --name-only develop` lists the proposal's Impact and this change's files alone; `wc -w` holds the budgets.

## Workflow follow-up

- After `mise exec -- openspec archive tap-shares-its-plate -y`,
  `plate-fit`'s Purpose reads "Says how wide the two halves of a plate stand on the main screen: as their labels need, within what the recess leaves.",
  `git status --short -- openspec/specs` shows `plate-fit`, `main-screen`, `host-tests` and `status-row` changed,
  and `mise exec -- openspec validate --specs --strict` totals 58 passed, 0 failed, each expected.
