# Tasks

The work runs on `feature/keymap-options-cursor`, started with `git flow feature start keymap-options-cursor`:
one commit for 2.1 and 2.2 together, as the device build needs both, one for 3.1.
No task needs the device: nothing a user sees changes. Each step is `design.md`'s.
Clean means `mise run build`, `mise exec -- ufbt lint` and `mise run clang-tidy` exit 0.

## 1. Start

- [x] 1.1 Start the branch; save `mise run test | grep '^ok '` in a `mktemp -d` folder. Check: 255 `ok` lines, 122 of them `keymap_test.c`'s, expected, as the plans before it in the queue add no test; `.mise/tasks/test` links every `.c` under `src/core/`, by `layout-reader-vocabulary`.
  - 255 `ok`, 122 test functions in `keymap_test.c`; the runner links every `src/core/*.c`.

## 2. The options' choice

- [x] 2.1 Add `test/option_choice_test.c` with `design.md`'s 12 tests, drop the 11 from `keymap_test.c`, and open a choice for every keymap; see `mise run test` stop at `option_choice.h` not found. Move the code into `option_choice.c`, the keymap borrowing it. Check: 256 `ok` lines, expected, 1.1's with `keymap` read `choice` in the moved names; `options-state`'s `Apart from the keymap` grep prints nothing.
  - Red at `option_choice.h` not found; then 256 `ok`: the 11 under `choice` names, plus `test_side_tap_on_the_layout_row_answers_its_step`; the grep prints nothing.
  - `option_choice_test.c` includes `<stdbool.h>`: the moved lists spell values `true`, which `keymap.h` brought before.
  - `keymap.c`: 270 non-blank lines; `option_choice.c`: 88.
- [x] 2.2 Make `app.c` own and read the choice. Check: clean; the greps of `options-state`'s `The platform follows`, `options-file`'s `Handed once`, `options-list`'s `The platform hands it over` and `options-scroll`'s `The platform follows` print what each scenario says.
  - Clean; the four greps print 8, 1, 2 and 1 lines of `app.c`, as their scenarios say.
  - The card's values go to the choice before `keymap_alloc`, which then takes the choice.

## 3. The docs

- [x] 3.1 Edit `docs/internals/architecture.md` by `design.md`; read `README.md` and `docs/` against the tree for statements the change makes false and fix each. Check: the findings in this task's notes; `architecture.md` names every file of `src/` once, `keymap.c` and `option_choice.c` each with a task stated with no "and"; `mise run docs-build` exits 0.
  - Findings: `README.md` and `docs/` name the options' state only in `architecture.md`; `usb.md:29`, `:115` speak of the link and stay true.
  - Every file of `src/` named once; `mise run docs-build` exits 0.

## 4. Close

- [x] 4.1 Check: clean; 256 `ok` lines; `host-tests`' greps of `src/core/keymap.c` print what their scenarios say;
  `mise exec -- prek run --all-files` and `mise exec -- openspec validate keymap-options-cursor --strict` exit 0;
  `git diff --name-only develop` lists the proposal's Impact and this change's files alone; `wc -w` holds the budgets.
  - Clean; 256 `ok`; `host-tests`' greps print nothing, nothing, `keymap.c:32` and `keymap.c`, `link.h`.
  - prek and validate exit 0; the diff lists the Impact's files and `tasks.md`; the largest artifact, `design.md`, has 803 words of 800.

## Workflow follow-up

- In the branch's last commit: `mise exec -- openspec archive keymap-options-cursor -y`,
  then `options-list`'s Purpose reads "a list the options' choice is handed" for "a list the keymap is handed";
  `git status --short -- openspec/specs` then shows the six specs of the proposal's Capabilities.
- On the owner's word, `git flow feature finish keymap-options-cursor --squash-message "refactor(keymap): split off the options' choice"`.
