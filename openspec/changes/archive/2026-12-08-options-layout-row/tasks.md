# Tasks

Tasks 1.1-1.2 close `layout-choice-previous`' four scenarios, `layout-choice`'s `Any other action` and `Listings ended`,
`host-tests`' `Every scenario pinned` and the no-next-layout time's;
2.1-2.2 `options-list`'s `The built-in list`, `options-layout-row`'s `The keymap's answers` and `options-state`'s `Changed`;
3.1 `options-list`'s `The platform hands it over` and `host-tests`' `The platform follows`; 3.2 `user-guide`'s `Content`;
4.1's walk `options-layout-row`'s four device scenarios, and with them `options`', `layout-folder`'s, `layout-across-launches`' and `status-row`'s.
Every other scenario of the deltas stands on its suite or on a walk of `develop`'s.
Each step is `design.md`'s. Clean means `mise run build`, `mise exec -- ufbt lint` and `mise run clang-tidy` exit 0; docs-build is `mise run docs-build`.

## 1. The layout before

- [x] 1.1 Note `mise run test`'s `ok` lines, 234 expected. Add `ActionPreviousLayout`, named in every `switch`, its no-next-layout time none, and in the tests of `feedback_test.c`, `deed_test.c` and `actions_test.c` that name the next layout's; then that time as the design says. Check: the feedback suite fails at it, 0, then 234 `ok` lines; clean.
- [x] 1.2 Add `layout-choice-previous`' four tests, `test_the_one_before_by_name` first, and the new action out of `Any other action`'s; then the order handed to the walk. Check: `mise run test` fails at the first, answered none, then prints 238 `ok` lines, expected, 24 of them the choice's; clean.
  The walk returns at once from the fallback, whose empty name a descending end never stops at.

## 2. The options' rows

- [x] 2.1 Write the lists as `OptionListRow`s and `option_list_builtin_test.c`'s three tests; then `option_list_builtin_for` and its two lists, `app.c` handing `""` and `view_options.c` reading a row's option. Check: `mise run test` fails to build at `option_list_builtin_for`, then prints 239 `ok` lines, expected; clean.
- [x] 2.2 Add `keymap_test_layout_option_list` and its two tests; then `keymap_row_taps` and `keymap_layout_steps`. Check: `mise run test` fails at Right's answer, `ActionNone`, then prints 241 `ok` lines, expected, 118 of them the keymap's; clean.

## 3. The screen and the page

- [x] 3.1 Give `view_options.c` its kinds, and `app.c` the core's list for the file in use. Check: clean; 241 `ok` lines; the greps of `options-list`'s `The platform hands it over` and `host-tests`' `The platform follows` print as their scenarios say.
- [x] 3.2 In `docs/guide/layouts.md`, name the options' `Layout` row, Left the one before, Right the next, and a launch opening what either moved to; in `using-the-remote.md`, the cursor's next row and the one before, and the row's link to that page; in `docs/internals/architecture.md`, the design's files and the row's move. Check: docs-build exits 0; `user-guide`'s `Content` holds.

## 4. On the device

- [x] 4.1 Give `layout-probe/walk.py` the design's walk `row`; `mise run launch`, then run it. Observe: each frame 0 cells from what its scenario gives; `options.txt` reads `Layout: 30-spec` after `Right and Left`, and equals the one saved after the walk.
  22 frames, each 0 cells apart (`layout-probe/log-row-4.1b.txt`); `No next layout` 122 ms after Back.
  `A long name` compared x 127 too, where `E_options_layout_long` dots its scrollbar: the scenario now reads x 0..126.

## 5. Close

- [x] 5.1 Check: clean; `mise run test`, docs-build, `mise exec -- prek run --all-files` and `mise exec -- openspec validate options-layout-row --strict` exit 0; `git diff --name-only develop` lists the proposal's Impact and this change's files alone; `wc -w` holds the budgets.

## Workflow follow-up

- After `mise exec -- openspec archive options-layout-row -y`,
  `git status --short -- openspec/specs` shows nine specs changed and two added,
  and `mise exec -- openspec validate --specs --strict` totals 55 passed, 0 failed, each expected.
