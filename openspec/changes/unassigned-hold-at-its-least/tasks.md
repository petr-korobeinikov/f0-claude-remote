# Tasks

Task 1.1 closes `plate-fit`'s `By that answer alone` and `host-tests`'; 2.1 the frames of `plate-fit`, `main-screen`, `unassigned-look`, `layout-fields`,
and `Next and round`'s second as `layout-switch`, `layout-across-launches` and `options-layout-row` read it.
Every other scenario of the deltas stands as it did on `develop`.
Each step is `design.md`'s. Clean means `mise run build`, `mise exec -- ufbt lint` and `mise run clang-tidy` exit 0.

## 1. The screen

- [ ] 1.1 Have `view_main_draw_plate` fit every hold, its fit's default gone. Check: clean; `mise run test` prints 251 `ok` lines; `git grep -n 'plate_fit(' -- src/ui` prints one line and `git grep -n 'layout_cell_assigned' -- src/ui src/platform` four, of `view_main.c`.

## 2. On the device

- [ ] 2.1 Have `layout-probe/walk.py`'s `plate_calls` size an unassigned hold by `hold_width`; `mise run launch`, then run `walk.py unassigned`, `unassigned-option`, `switch`, `kept` and `row`, `options.txt` set aside and put back for `unassigned` and `switch`. Observe: each frame 0 cells from its scenario's; the folder and `options.txt` restored.

## 3. The docs

- [ ] 3.1 Add to `docs/guide/layouts.md:120` that an unassigned hold narrows to its least. Check: `mise run docs-build` exits 0.

## 4. Close

- [ ] 4.1 Check: clean; `mise run test`, `mise run docs-build`, `mise exec -- prek run --all-files` and `mise exec -- openspec validate unassigned-hold-at-its-least --strict` exit 0; `git diff --name-only develop` lists the proposal's Impact and this change's files alone; `wc -w` holds the budgets.

## Workflow follow-up

- After `mise exec -- openspec archive unassigned-hold-at-its-least -y`,
  `git status --short -- openspec/specs` shows four specs changed,
  and `mise exec -- openspec validate --specs --strict` totals 58 passed, 0 failed, each expected.
