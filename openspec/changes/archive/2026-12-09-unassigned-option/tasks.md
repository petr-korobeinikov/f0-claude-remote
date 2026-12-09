# Tasks

Task 1.1 closes `options-list`'s `The built-in list` with 2.2; 1.2 `options-state`'s `A value past two`;
1.3 `options-file`'s scenarios; 3.1 the frames of `options`, `options-layout-row`, `main-screen` and `unassigned-look`.
Every other scenario of the deltas stands on its suite or its grep.
Each step is `design.md`'s. Clean means `mise run build`, `mise exec -- ufbt lint` and `mise run clang-tidy` exit 0.
Work on `feature/unassigned-option`, a commit per task group, each running on the device.

## 1. The option

- [x] 1.1 Have the values' test of `option_list_builtin_test.c` read Unassigned; then `unassigned_look.h`, `OptionUnassigned`, both lists' entry, and `keymap_test_option_list`'s. Check: `mise run test` fails to build at `OptionUnassigned`, then prints 246 `ok` lines; `mise run build` exits 0.
  Red at `OptionUnassigned`, then 246 `ok`. The values' test is renamed `test_each_option_holds_its_values_and_opening`.
  Slip fixed in place: `test_every_option_outlasts_the_options` walks the list's rows, not `OptionMAX`, as Unassigned has no row there.
- [x] 1.2 Add `test_keymap_takes_a_saved_value_past_two`; then `keymap_set_option`'s `size_t` and `app.c`'s fallback. Check: `mise run test` fails at the test's assert, answering 1, then prints 247 `ok` lines, 121 the keymap's.
  Red at the assert, answering 1, then 247 `ok`, 121 the keymap's; build exits 0.
- [x] 1.3 Give `options_file` the words, `size_t` values and the string read. Check: clean; `options-state`'s greps print as their scenarios say; `options.txt`, read over the console, reads as `options-file`'s `Written` and `Another file` say.
  Clean; the greps print one and two lines of `app.c`. `walk.py words`: `Written` and `Another file`'s three, 0 lines apart;
  beyond them, `Unassigned: Cross` read and written back, 0 apart; options.txt and the folder restored.

## 2. The screen

- [x] 2.1 Give `view_unassigned` `view_unassigned_half`, the lattice and the three looks, `view_plate` and `view_main` the look from the state, and OK its crosses. Check: clean; 247 `ok` lines; `host-tests`' and `app-screen`'s greps of `src/ui` print as their scenarios say.
  Clean; 247 `ok`; the greps as their scenarios say, but `app-screen`'s `No action read`,
  which prints `view_notice.c:1` on `develop` too (`LayoutRejectionReasonAction`, `:30`).
- [x] 2.2 Have the file's rows' test read Unassigned second; then the row, and `view_options.c`'s `draw_value` and preview. Check: `mise run test` fails at the row count, then prints 247 `ok` lines; clean; `source-layers`' `Drawn from one state` prints its three lines.
  Red at the row count, then 247 `ok`; clean; `Drawn from one state` prints three lines.
  The file's rows' test is renamed `test_a_file_rows_are_layout_unassigned_vibration_then_backlight`.

## 3. On the device

- [x] 3.1 `mise run launch`, then run `layout-probe/walk.py unassigned-option`, written as `design.md` says. Observe: each frame 0 cells from its board at `1796752014-f08c`, or from `raster.py`'s for `unassigned-look`; `options.txt` as `Unassigned's line` and `The layout's line` say, then restored.
  `walk.py unassigned-option`: 47 frames and file reads, each 0 apart; the folder and options.txt restored.
  The offline check gives every count and point `unassigned-look`'s scenarios name.

## 4. The docs

- [x] 4.1 Add `unassigned_look.h` to `docs/internals/architecture.md`, Unassigned to `docs/guide/layouts.md`'s From the options and its `:45`, and the step to `using-the-remote.md:71`. Check: `mise run docs-build` exits 0; both pages hold what `user-guide`'s `Content` scenarios read.
  `docs-build` exits 0; both pages hold the `Content` scenarios' words.
  Beyond the plan: `layouts.md:145`'s "shows dots" for a block not loaded now reads as an unassigned half, false otherwise under Tread or Cross.

## 5. Close

- [x] 5.1 Check: clean; `mise run test`, `mise run docs-build`, `mise exec -- prek run --all-files` and `mise exec -- openspec validate unassigned-option --strict` exit 0; `git diff --name-only develop` lists the proposal's Impact and this change's files alone; `wc -w` holds the budgets.
  Every command exits 0, 247 `ok`; the diff lists the Impact and `tasks.md` alone.
  Words: proposal 631, design 879, specs 220 to 516, within a tenth over.

## Workflow follow-up

- After `mise exec -- openspec archive unassigned-option -y`,
  `git status --short -- openspec/specs` shows seven specs changed and one added,
  and `mise exec -- openspec validate --specs --strict` totals 57 passed, 0 failed, each expected.
