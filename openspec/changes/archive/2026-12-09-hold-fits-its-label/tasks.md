# Tasks

Task 1.1 closes `plate-fit`'s core scenarios; 2.1 `By that answer alone` of `plate-fit` and of `host-tests`;
3.1 the frames of `plate-fit`, its unassigned hold's among them, `main-screen`, `layout-folder`, `layout-fields` and `layout-switch`.
Every other scenario of the deltas stands as it did on `develop`.
Each step is `design.md`'s. Clean means `mise run build`, `mise exec -- ufbt lint` and `mise run clang-tidy` exit 0.

## 1. The core

- [x] 1.1 Write `test/plate_fit_test.c`, its four tests; then `src/core/plate_fit.h` and `.c`. Check: `mise run test` fails to build at the unit, then prints 251 `ok` lines; clean.

## 2. The screen

- [x] 2.1 Give `view_main.c` the four width tables, `view_main_fit_hold`, `ViewMainLabel` with `view_main_label_cut`, and the plate drawn from the fit; drop `view_line_draw_fit_str`. Check: clean; 251 `ok` lines; `git grep -n 'plate_fit(' -- src/ui` prints one line and `git grep -n 'layout_cell_assigned' -- src/ui src/platform` four, of `view_main.c`.
  - Beside the design: `view_main_draw_cell_label` cuts, draws and frees for the taps, OK and `Sent:`; `view_main.c`'s comments drop the board names, at the owner's word.

## 3. On the device

- [x] 3.1 Have `layout-probe/walk.py`'s `redraw_half` fit a hold, and add `plates`; `mise run launch`, then run `walk.py labels`, `walk`, `switch`, `unassigned` and `plates`. Observe: each frame 0 cells from its scenario's, `D_layout_long` and `D_layout_fit_openspec` among them; the folder restored.
  - `labels`, `plates`, `on-the-card`, `switch`: 0 cells; `walk` is stale (`Connected`, no notice tap), so `On the card` ran as `on-the-card` and `A field with no value` as `block`'s `text`, 0 cells.
  - The device's `options.txt` reads `Unassigned: Tread`, left as is: `switch`'s and `unassigned`'s dotted frames, rebuilt in Tread from the frames read, 0 cells; `unassigned`'s built-in 0 named `Built-in`.
  - A BLE drop after `launch` gave `Reconnecting` frames on first runs; rerun with the link up.

## 4. The docs

- [x] 4.1 Add `plate_fit.h` and `.c` to `docs/internals/architecture.md`, and to `docs/guide/layouts.md:118-119` that a hold's black narrows to its label. Check: `mise run docs-build` exits 0.

## 5. Close

- [x] 5.1 Check: clean; `mise run test`, `mise run docs-build`, `mise exec -- prek run --all-files` and `mise exec -- openspec validate hold-fits-its-label --strict` exit 0; `git diff --name-only develop` lists the proposal's Impact and this change's files alone; `wc -w` holds the budgets.

## Workflow follow-up

- After `mise exec -- openspec archive hold-fits-its-label -y`,
  `git status --short -- openspec/specs` shows four specs changed and one added,
  and `mise exec -- openspec validate --specs --strict` totals 58 passed, 0 failed, each expected.
