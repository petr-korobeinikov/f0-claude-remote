# Tasks

Tasks 1.1-1.2 close `options-scroll`'s thumb scenarios and `options-list`'s `The built-in list`;
2.1 `The rows shown follow the cursor`' first three; 3.1 `The platform follows` and `By that answer alone`.
Every other scenario of the deltas stands on its suite or on a grep of `options-layout-row`'s.
Each step is `design.md`'s. Counts stand on `options-layout-row`'s, expected.
Clean means `mise run build`, `mise exec -- ufbt lint` and `mise run clang-tidy` exit 0.

## 1. The core

- [x] 1.1 Write `test/scrollbar_test.c`, its three tests; then `src/core/scrollbar.h` and `.c`. Check: `mise run test` fails to build at `scrollbar.h`, then prints 244 `ok` lines, expected; clean.
  Red: `clang: error: no such file or directory: 'src/core/scrollbar.c'`, the task script naming the unit's `.c` before the compiler reaches the header. 244 `ok`; clean.
- [x] 1.2 Have each rows test of `option_list_builtin_test.c` read `shown_row_count`; then the field and both lists' 3. Check: `mise run test` fails to build at the field, then prints 244 `ok` lines, expected; clean.

## 2. The keymap

- [x] 2.1 Give the keymap suite's lists `.shown_row_count = 3`, then add `test_the_rows_shown_follow_the_cursor` and `test_the_rows_shown_outlast_the_options`; then `keymap_first_shown_row`, answering 0, then `keymap_move_cursor`. Check: `mise run test` fails to build at `keymap_first_shown_row`, then at Down's third tap, then prints 246 `ok` lines, expected, 120 of them the keymap's; clean.

## 3. The screen

- [x] 3.1 Give `ViewState` `first_shown_row`, `app.c` its line, and `view_options.c` the slots and the scrollbar; add `scrollbar.h` and `.c` to `docs/internals/architecture.md`'s table and the first row shown to what `app.c` writes. Check: clean; 246 `ok` lines; both greps print as their scenarios say; `mise run docs-build` exits 0.

## 4. On the device

- [x] 4.1 `mise run launch`, then run `layout-probe/walk.py row`. Observe: each frame 0 cells from its board at `1796752014-f08c`, `E_options_vibration_on` among them.
  22 frames, each 0 cells apart; `options.txt` restored. Log: `layout-probe/log-row-scroll-4.1.txt`.

## 5. Close

- [x] 5.1 Check: clean; `mise run test`, `mise run docs-build`, `mise exec -- prek run --all-files` and `mise exec -- openspec validate options-scroll --strict` exit 0; `git diff --name-only develop` lists the proposal's Impact and this change's files alone; `wc -w` holds the budgets.

## Workflow follow-up

- After `mise exec -- openspec archive options-scroll -y`,
  `git status --short -- openspec/specs` shows one spec changed and one added,
  and `mise exec -- openspec validate --specs --strict` totals 56 passed, 0 failed, each expected.
