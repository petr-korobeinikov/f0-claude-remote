# Tasks

Task 1.1's suite closes `host-tests`' `Its button's release` and `Any other event`;
1.2's suite `After a link lost during voice`, and its grep `OK named nowhere in the keymap`.
Standing as closed, on the suite's 99 tests, left as written, which cross the changed lines with voice on OK's hold:
`button-actions`' `Voice lasts as long as OK is held` and `A lost link stops voice`,
`voice-control`'s `OK released after the drop` and `host-tests`' `Left as it is`;
and every scenario read off the device, as no line of `src/platform/` or `src/ui/` changes.
Build, lint and clang-tidy are `mise run build`, `mise exec -- ufbt lint` and `mise run clang-tidy`.
No task takes the device (`proposal.md`, Why).

## 1. Voice's button

- [x] 1.1 Note `mise run test`'s `ok` lines, 136 expected. Give `test/keymap_test.c` the design's layout of the buttons and its first two tests; then `keymap.c` its `keymap_no_voice_key` and `voice_key`, read in `ModeVoice`'s case, per the design. Check: `mise run test` fails at `test_voice_ends_on_its_buttons_release`' assert of the stop, then prints 138 `ok` lines, expected; build, lint and clang-tidy exit 0.
  - 136 `ok` before; red at `keymap_test.c:336`, Up's release; then 138 `ok`.
- [x] 1.2 Give the suite `test_voice_cut_ends_on_its_buttons_release`; then have `ModeVoiceCut`'s case read `voice_key_released`, and take `ok_released` out. Check: `mise run test` fails at that test's assert of the mode, then prints 139 `ok` lines, 102 of them the keymap's, expected; the spec's grep prints nothing; build, lint and clang-tidy exit 0.
  - Red at `keymap_test.c:662`, OK's release; then 139 `ok`, 102 the keymap's.

## 2. Close

- [x] 2.1 Check: `mise run test`, build, lint, clang-tidy, `mise exec -- prek run --all-files` and `mise exec -- openspec validate voice-follows-its-button --strict` exit 0; `git status --short` lists `src/core/keymap.c`, `test/keymap_test.c` and this change's files alone; `wc -w` holds the budgets.
  - Design 877 words, within 880.

## Workflow follow-up

- After `mise exec -- openspec archive voice-follows-its-button -y`,
  `git diff --numstat -- openspec/specs` prints `31 0` for `host-tests`,
  and `mise exec -- openspec validate --specs --strict` prints `Totals: 32 passed, 0 failed (32 items)`, each expected.
