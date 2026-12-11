# Tasks

The work runs on `feature/option-values-once`, started with `git flow feature start option-values-once`:
one commit for 2.1 and 2.2 together, as the shared table needs `OptionToggle`, one for 3.1, one for 4.1.
No task needs the device: nothing a user sees changes. Each step is `design.md`'s.
Clean means `mise run build`, `mise exec -- ufbt lint` and `mise run clang-tidy` exit 0.

## 1. Start

- [x] 1.1 Start the branch; save `mise run test | grep '^ok '` in a `mktemp -d` folder. Check: 256 `ok` lines, 3 of them `option_list_builtin_test.c`'s.

## 2. One table of options

- [x] 2.1 Add `test_both_lists_share_one_table_of_options` to `test/option_list_builtin_test.c`; see `mise run test` fail at its assert. Check: the suite stops there, every test before it `ok`.
- [x] 2.2 Add `src/core/option_toggle.h`; point `OptionList.options` at a table, give `option_list_builtin.c` its one, and the suites' six lists theirs; the built-in suite's opening values read the enumerators. Check: 257 `ok` lines, 1.1's and the new one; `git grep -n -E 'true|false' -- src/core/option_list_builtin.c` prints nothing.
  - 257 `ok`: 1.1's 256 and `test_both_lists_share_one_table_of_options`; 2.1 failed at its assert after 245 `ok`.
  - `option_list.h` gains a comment on `options`: the pointer drops the `[OptionMAX]` the array carried.

## 3. The word tables

- [x] 3.1 Size and fill the options board's and `options.txt`'s two-valued word tables by `OptionToggle`. Check: clean; `git grep -n -E 'words\[\] =' -- src` prints nothing; `options-state`'s greps of `The platform follows` and `By its name alone` print eight lines of `app.c` and nothing.

## 4. The docs

- [x] 4.1 Add `option_toggle.h`'s row to `docs/internals/architecture.md`; read `README.md` and `docs/` against the tree for statements the change makes false and fix each. Check: the findings in this task's notes; `architecture.md` names every file of `src/` once; `mise run docs-build` exits 0.
  - No finding: `README.md` and `docs/` state nothing of an option's values, the lists' tables or the word tables.

## 5. Close

- [x] 5.1 Check: clean; 257 `ok` lines; `mise exec -- prek run --all-files` and `mise exec -- openspec validate option-values-once --strict` exit 0;
  `git diff --name-only develop` lists the proposal's Impact and this change's files alone; `wc -w` holds the budgets.

## Workflow follow-up

- In the branch's last commit: `mise exec -- openspec archive option-values-once -y`; `git status --short -- openspec/specs` then shows nothing, as the change sets `skip_specs: true`.
- On the owner's word, `git flow feature finish option-values-once --squash-message "refactor(options): define an option's values once"`.
