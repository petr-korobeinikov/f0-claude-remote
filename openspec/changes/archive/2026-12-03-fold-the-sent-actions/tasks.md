# Tasks

Task 1.1 closes `host-tests`' `Named`, on the feedback's suite; 2.1 `The built-in layout`, on the layout's;
3.1 `Each button's own cell`, on the keymap's, and `Named by the layout alone`, by its grep.
Standing as closed, each on a suite the change rewrites around `ActionSend`:
`host-tests`' `Another layout`, `Back`, `Answered with the action`, `Sent as handed`, `An arrow alone`, `Any other keys` and `A clear`,
and `options-state`'s `The buzz`;
on lines the change leaves, the delta's `Not named`, `By that answer alone` and `The platform hands it over`,
and every scenario read off the device, as no line of `src/platform/` or `src/ui/` changes.
Build, lint and clang-tidy are `mise run build`, `mise exec -- ufbt lint` and `mise run clang-tidy`.
No task takes the device (`proposal.md`, Why).

## 1. The one action

- [x] 1.1 Note `mise run test`'s `ok` lines, 136 expected. Name `ActionSend` beside the nine in `test/actions_test.c`, `test/feedback_test.c` and `test/deed_test.c`; then give `action.h` the enumerator and each of the four switches its case, per the design. Check: `mise run test` fails at `ActionSend`, undeclared, then at each switch lacking it, then prints 136 `ok` lines; build, lint and clang-tidy exit 0.
  Before: 136 `ok`. Red: `actions_test.c:6` undeclared; then `-Wswitch` at `actions.c:18`, `deed.c:4`, `feedback.c:4` and `:28`. After: 136.

## 2. The built-in layout

- [x] 2.1 Give `test/layout_builtin_test.c` the design's two tests; then `layout_builtin.c`'s nine cells `ActionSend`. Check: `mise run test` fails at `test_taps_are_sent_actions`' first assert, then prints 136 `ok` lines; build, lint and clang-tidy exit 0.
  Red: `layout_builtin_test.c:24`, as planned. After: 136.

## 3. The keymap's suite

- [x] 3.1 Rewrite `test/keymap_test.c`'s two layouts and 17 asserts around `ActionSend`, and widen `test_tap_and_hold_answer_their_own_cell`, per the design. Check: `mise run test` prints 136 `ok` lines, 99 of them the keymap's; `git grep -c -E 'Action(Enter|Arrow|Esc|Effort|Clear)' -- test/keymap_test.c` and `git grep -n 'ActionSend' -- src/core/keymap.c` print nothing; lint exits 0.
  17 asserts rewritten, as planned; 136, the keymap's 99.

## 4. The nine go

- [x] 4.1 Have the three rules' suites ask of `ActionSend` alone, their tests named per the design; then take the nine out of the four switches and `action.h`. Check: `mise run test` prints 136 `ok` lines, each suite's count as the design's fact 6; `git grep -n -E 'Action(Enter|Arrow|Esc|Effort|Clear)' -- . ':!openspec/changes/archive'` prints nothing; build, lint and clang-tidy exit 0.
  No red: the nine went as a refactor under green. 136; 8, 3, 3, 4, 3, 8, 99 and 8.

## 5. Close

- [x] 5.1 Check: `mise run test`, build, lint, clang-tidy, `mise exec -- prek run --all-files` and `mise exec -- openspec validate fold-the-sent-actions --strict` exit 0; the delta's three greps print as their scenarios say; `git status --short` lists the proposal's Impact and this change's files alone; `wc -w` holds the budgets.
  `wc -w`: proposal 650, design 831, spec 492, tasks 503 before these notes.

## Workflow follow-up

- After `mise exec -- openspec archive fold-the-sent-actions -y`, `git diff --numstat -- openspec/specs` prints `10 4` for `host-tests`,
  and `mise exec -- openspec validate --specs --strict` prints `Totals: 32 passed, 0 failed (32 items)`, each expected.
