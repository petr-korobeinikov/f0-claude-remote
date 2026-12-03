# Tasks

Task 1.1's suite closes `app-screen`'s `The built-in labels`;
2.1 `The layout the keymap holds` and `host-tests`' seven scenarios, the suites five and the greps two;
3.1's greps `Named by the layout alone`, `An action read for the flash alone` and `The platform hands them over`;
4.1 `The ring`, and 4.2 `A label of each shape`.
Standing as closed: `app-screen`'s `The board`, on 4.1;
`The long flash`, `The short flash` and `Three seconds`, on 4.2's four presses,
and for the other five on the flash's cases, which the change leaves as written (`design.md`).
Build, lint, clang-tidy and docs-build are `mise run build`, `mise exec -- ufbt lint`, `mise run clang-tidy` and `mise run docs-build`.
Group 4 takes the device, unlocked on the cable, with the paired Mac in range:
`sent-probe/walk.py`, beside the repository, reads frames over RPC
and holds each against its board outside the battery's box, x 99..124 of rows 1..10.
4.1's only presses are Back's taps.
4.2's presses are the owner's, on a scratch Claude Code session, and buzz, so it waits for the owner's word.

## 1. The label

- [x] 1.1 Note `mise run test`'s `ok` lines, 130 expected. Give `test/layout_builtin_test.c` the design's two tests and Back's labels; then `layout.h` its mark and label, and `layout_builtin.c` its ten labels, per the design. Check: `mise run test` fails at `label`, no member of `LayoutCell`, then prints 132 `ok` lines, expected; build, lint and clang-tidy exit 0.
  130 `ok` before, red at `label`, 132 after; build, lint, clang-tidy 0.
  Labels positional, `{LayoutMarkCommand, "clear"}`: designated, clang-format 18.1.8 reindents the whole initializer.

## 2. The keymap's answers

- [x] 2.1 Give `test/keymap_test.c` the design's two tests and its `assert_keys`; then `keymap.h` and `keymap.c` their `keymap_layout` and `keymap_action_cell`, with `app.c`'s read of the cell, per the design. Check: `mise run test` fails at undeclared `keymap_action_cell`, then prints 134 `ok` lines, expected; build, lint and clang-tidy exit 0; `host-tests`' two greps hold.
  Red at undeclared `keymap_layout`, then `keymap_action_cell`; 134 `ok`; build, lint, clang-tidy 0.
  Greps: nothing, and `app.c:42-43`.
- [x] 2.2 Write the architecture page's steps 4 and 5, per the design. Check: docs-build exits 0; `internals-guide`'s `Path` holds.
  docs-build 0; the path's seven files and two queues stand.

## 3. The view

- [x] 3.1 Give `view_state.h` its `layout` and its two cells, `view.c` its title, `view_main.c` its two components and its reads of the cells, `screen` its `screen_confirm` and `app.c` its hand-overs, with the architecture page's two lines, per the design. Check: `mise run test` prints 134 `ok` lines; build, lint, clang-tidy and docs-build exit 0; `app-screen`'s four greps hold.
  134 `ok`; build, lint, clang-tidy, docs-build 0; greps: nothing, `:7`, `:15`, `app.c:51` and `:72`.
  `view_main_draw_label` takes the color as well, white for a hold on its fill, black elsewhere.

## 4. On the device

- [x] 4.1 Run `mise run launch`, then `walk.py walk`. Observe: a frame 0 cells from `D_Main`, and after Back's two taps one 0 cells from `D_main_battery`.
  `launched` and `main-battery`: 0 cells apart each.
- [x] 4.2 With frames logged by `walk.py log labels up enter max esc`, the owner taps Up, taps OK, holds Down and holds Right. Observe: per press its `D_sent_*`, then the same with its flash gone, each 0 cells apart; no frame logged `UNKNOWN`; `D_main_battery` last.
  Each `D_sent_*` and its flash gone matched exactly, Down's twice, as held twice; no `UNKNOWN`.
  Flashes 82, 382, 380 and 368 ms; `Sent:` gone 2.6 s after each.

## 5. Close

- [x] 5.1 Check: `mise run test`, build, lint, clang-tidy, docs-build, `mise exec -- prek run --all-files` and `mise exec -- openspec validate labels-from-the-layout --strict` exit 0; `git diff --name-only develop` lists the proposal's Impact and this change's files alone; `wc -w` holds the budgets.
  All exit 0, 134 `ok`; the diff lists Impact's 13 files and `tasks.md`.
  Words: proposal 659, design 880, specs 471 and 474, tasks 561 as planned.

## Workflow follow-up

- After `mise exec -- openspec archive labels-from-the-layout -y`, `git diff --numstat -- openspec/specs` prints `46 0` for `app-screen` and `7 6` for `host-tests`,
  and `mise exec -- openspec validate --specs --strict` prints `Totals: 32 passed, 0 failed (32 items)`, each expected.
