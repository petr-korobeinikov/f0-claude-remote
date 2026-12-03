# Tasks

Task 1.1's suite closes `host-tests`' `An arrow alone`, `Any other keys` and `Any other action`, and its grep `Handed the cell's keys`;
2.1's suite `Left's hold alone`;
3.1's suite `A clear`, `A dictation` and `The rest`, and its grep `Handed the cell's word`.
Standing as closed: on the five tests 1.1 leaves, `host-tests`' `Named` and `Not named`, and `options-state`'s `The buzz`;
on the line 1.1 rewrites, their greps run again there, `host-tests`' `By that answer alone` and `app-screen`'s `The platform hands them over`;
on 4.2's presses, and for the other six actions on 1.1's suite, `app-screen`'s `The long flash` and `The short flash`;
on 2.1's and 3.1's suites, `dolphin-deeds`' `Dictation`, `Clear` and `Every other action`.
Build, lint and clang-tidy are `mise run build`, `mise exec -- ufbt lint` and `mise run clang-tidy`.
Group 4 takes the device, unlocked on the cable, with the paired Mac in range:
`sent-probe/walk.py`, beside the repository, reads frames over RPC
and holds each against its board outside the battery's box, x 99..124 of rows 1..10.
4.1's only presses are Back's taps.
4.2's presses are the owner's, on a scratch Claude Code session, and buzz, so it waits for the owner's word.

## 1. The flash's time

- [x] 1.1 Note `mise run test`'s `ok` lines, 134 expected. Give `test/feedback_test.c` the design's three tests; then `feedback.h` and `feedback.c` their keys, and `app.c` its call, per the design. Check: `mise run test` fails at `KeySequence`, undeclared until `feedback.h` includes `key_sequence.h`, then prints 134 `ok` lines, expected; build, lint and clang-tidy exit 0; the spec's grep and the two standing ones hold.
  Red at `test/feedback_test.c:25`, `KeySequence` unknown; then 134 `ok`.
  `ufbt format` wraps `app.c`'s `screen_confirm` call over two lines, `screen_confirm(` and the arguments: each grep still prints one line, two for `keymap_layout|screen_confirm`.
  The loop over the nine sits in `assert_sent_flash_ms`, so no loop header wraps at 99 columns.

## 2. The cell's word

- [x] 2.1 Give `test/layout_builtin_test.c` `test_left_hold_alone_clears`; then `layout.h` its `clears`, and `layout_builtin.c` Left's hold, per the design. Check: `mise run test` fails at `clears`, no member of `LayoutCell`, then prints 135 `ok` lines, expected; build, lint and clang-tidy exit 0.
  First red at a local `bool` of the test's, undeclared before `clears`: the test compares inline instead, and fails at `clears`, no member of `LayoutCell`; then 135 `ok`.

## 3. The deed

- [x] 3.1 Rewrite `test/deed_test.c` as the design lists; then give `deed_earned` its `clears`, and `app.c` its call, per the design. Check: `mise run test` fails at `true`, undeclared until `deed.h` includes `<stdbool.h>`, then prints 136 `ok` lines, expected; build, lint and clang-tidy exit 0; the spec's grep holds.
  Red at `test/deed_test.c:25`, `true` undeclared; then 136 `ok`.

## 4. On the device

- [x] 4.1 Run `mise run launch`, then `walk.py walk`. Observe: a frame 0 cells from `D_Main`, and after Back's two taps one 0 cells from `D_main_battery`.
  `launched` 0 cells from `D_Main`, recounted from `frames/launched.txt` as the printed line scrolled past; `main-battery` 0 cells from `D_main_battery`.
- [x] 4.2 With frames logged by `walk.py log feedback up enter clear`, the owner taps Up, taps OK and holds Left. Observe: per press its `D_sent_*`, then the same with its flash gone, 100 ms after Up's and 400 ms after the others', each within 50 ms; no frame logged `UNKNOWN`; `D_main_battery` last.
  Flash gone 83 ms after Up, 374 ms after OK, 379 ms after Left's hold; no `UNKNOWN`; `D_main_battery` 2601 ms after the last.

## 5. Close

- [x] 5.1 Check: `mise run test`, build, lint, clang-tidy, `mise exec -- prek run --all-files` and `mise exec -- openspec validate feedback-from-the-layout --strict` exit 0; `git diff --name-only develop` lists the proposal's Impact and this change's files alone; `wc -w` holds the budgets.
  136 `ok`; the diff lists the Impact's ten files and `tasks.md`; proposal 649, design 876, spec 519 words.

## Workflow follow-up

- After `mise exec -- openspec archive feedback-from-the-layout -y`, `git diff --numstat -- openspec/specs` prints `57 0` for `host-tests`,
  and `mise exec -- openspec validate --specs --strict` prints `Totals: 32 passed, 0 failed (32 items)`, each expected.
