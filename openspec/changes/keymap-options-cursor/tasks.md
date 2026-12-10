# Tasks

The work runs on `feature/keymap-options-cursor`, started with `git flow feature start keymap-options-cursor`:
one commit for 2.1 and 2.2 together, as the device build needs both, one for 3.1.
No task needs the device: nothing a user sees changes. Each step is `design.md`'s.
Clean means `mise run build`, `mise exec -- ufbt lint` and `mise run clang-tidy` exit 0.

## 1. Start

- [ ] 1.1 Start the branch; save `mise run test | grep '^ok '` in a `mktemp -d` folder. Check: 255 `ok` lines, 122 of them `keymap_test.c`'s, expected, as the plans before it in the queue add no test; `.mise/tasks/test` links every `.c` under `src/core/`, by `layout-reader-vocabulary`.

## 2. The options' choice

- [ ] 2.1 Add `test/option_choice_test.c` with `design.md`'s 12 tests, drop the 11 from `keymap_test.c`, and open a choice for every keymap; see `mise run test` stop at `option_choice.h` not found. Move the code into `option_choice.c`, the keymap borrowing it. Check: 256 `ok` lines, expected, 1.1's with `keymap` read `choice` in the moved names; `options-state`'s `Apart from the keymap` grep prints nothing.
- [ ] 2.2 Make `app.c` own and read the choice. Check: clean; the greps of `options-state`'s `The platform follows`, `options-file`'s `Handed once`, `options-list`'s `The platform hands it over` and `options-scroll`'s `The platform follows` print what each scenario says.

## 3. The docs

- [ ] 3.1 Edit `docs/internals/architecture.md` by `design.md`; read `README.md` and `docs/` against the tree for statements the change makes false and fix each. Check: the findings in this task's notes; `architecture.md` names every file of `src/` once, `keymap.c` and `option_choice.c` each with a task stated with no "and"; `mise run docs-build` exits 0.

## 4. Close

- [ ] 4.1 Check: clean; 256 `ok` lines; `host-tests`' greps of `src/core/keymap.c` print what their scenarios say;
  `mise exec -- prek run --all-files` and `mise exec -- openspec validate keymap-options-cursor --strict` exit 0;
  `git diff --name-only develop` lists the proposal's Impact and this change's files alone; `wc -w` holds the budgets.

## Workflow follow-up

- In the branch's last commit: `mise exec -- openspec archive keymap-options-cursor -y`,
  then `options-list`'s Purpose reads "a list the options' choice is handed" for "a list the keymap is handed";
  `git status --short -- openspec/specs` then shows the six specs of the proposal's Capabilities.
- On the owner's word, `git flow feature finish keymap-options-cursor --squash-message "refactor(keymap): split off the options' choice"`.
