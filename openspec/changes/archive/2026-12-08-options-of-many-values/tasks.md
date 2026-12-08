# Tasks

Task 1.1's suite closes `options-list`'s `The built-in list`; 1.2's test its `Another list`, and 1.2's grep its `The platform hands it over`;
2.1's tests close its `To the right` and `To the left`;
3.1's tests close its `Its list answered` and `The row's option`, with `options-rows`' `Down and up`,
and 3.1's greps `options-state`'s `The platform follows` and `By its name alone`.
`options-state`'s `Opened` and `Taken from the card` stand on the keymap's suite, on the list 1.2 hands it,
and its `Handed once` on a line this change leaves.
Standing as closed, each seen again in 3.2's frames: `app-screen`'s `Vibration` and `Backlight`,
and `options`' `The cursor` and `A value`.
Each step is `design.md`'s. Clean means `mise run build`, `mise exec -- ufbt lint` and `mise run clang-tidy` exit 0; docs-build is `mise run docs-build`.
A new file goes under `git add -N`, for `git grep` and `git ls-files`.
Task 3.2 takes the device, unlocked on the cable, the paired Mac in range, no `layout` folder on the card,
and the card's `options.txt` moved aside before the launch, put back after;
its taps send no key and do not buzz (`openspec/specs/options/spec.md:9-11`, `:58-63`).
`usb-probe/` and `canvas-check/` lie beside the repository, under one `README.md`;
each board is `canvas-check/1796452723-5070/`'s copy, by sha256 the canvas's.

## 1. The list

- [x] 1.1 Note `mise run test`'s `ok` lines, 218 expected. Add `test/option_list_builtin_test.c`; then `option_list.h`, `option_list_builtin.h` and `.c`, with their rows in `docs/internals/architecture.md` after `option.h`'s. Check: `mise run test` fails at the missing `src/core/option_list_builtin.c`, then prints 220 `ok` lines, expected; clean; docs-build exits 0; the page names every file of `git ls-files src` once.
  218 `ok` lines before, 220 after; red at the missing `option_list_builtin.c`, as planned.
- [x] 1.2 Give `test/keymap_test.c` its two lists and `Another list`'s test; then `keymap_alloc` its third argument, each option a `size_t` opened as its list has it, `ViewState`'s too, and `app.c` its opening, named in the architecture page's. Check: `mise run test` fails at `keymap_alloc`'s arguments, then prints 221 `ok` lines, expected; clean; docs-build exits 0; `options-list`'s grep prints two lines.
  221 `ok` lines; red one step before `keymap_alloc`'s arguments, at `OptionList`, which `keymap.h` did not include yet.

## 2. The value

- [x] 2.1 Add the tests of `To the right` and `To the left`; then `keymap_steps`, and the step round an option's values. Check: `mise run test` fails at the third value, then prints 223 `ok` lines, expected; clean; `host-tests`' grep of `KeymapKeyOk` prints its one line.
  223 `ok` lines; red at the third value, as planned. Up and Down keep `keymap_other_options` until 3.1.

## 3. The rows

- [x] 3.1 Add the tests of `Its list answered`, `Down and up` and `The row's option`; then `keymap_option_list` and the cursor as a row, through `ViewState`, `app_follow_keymap`, `view_options.c` and the architecture page's `ViewState`. Check: `mise run test` fails at `keymap_option_list`, undeclared, then prints 226 `ok` lines, expected, 116 the keymap's; clean; docs-build exits 0; `options-state`'s two greps print as their scenarios say.
  226 `ok` lines, 116 the keymap's; red at `keymap_option_list`, undeclared, as planned. The greps print eight lines and nothing.
- [x] 3.2 Write `options-probe/walk.py` beside them, with its line in that `README.md`; `mise run launch`, then run the walk. Check: each of the eight frames 0 cells from its board.
  Eight frames 0 cells apart, the main screen before them too; the four boards' sha256 the canvas's at `1796452723-5070`, live. `options.txt` back as it was.

## 4. Close

- [x] 4.1 Check: clean; `mise run test`, docs-build, `mise exec -- prek run --all-files` and `mise exec -- openspec validate options-of-many-values --strict` exit 0; `git diff --name-only develop` lists the proposal's Impact and this change's files alone; `wc -w` holds the budgets.
  226 `ok` lines; words: proposal 659, design 846, specs 509, 154 and 301.

## Workflow follow-up

- After `mise exec -- openspec archive options-of-many-values -y`,
  `git status --short -- openspec/specs` shows one spec changed and two added,
  and `mise exec -- openspec validate --specs --strict` totals 51 passed, 0 failed, each expected.
