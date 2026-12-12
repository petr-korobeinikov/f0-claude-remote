# Tasks

The work runs on `feature/test-files-by-seam`, started with `git flow feature start test-files-by-seam`:
one commit for group 2, one for group 3. Each step is `design.md`'s, by its tables.
No task opens with a failing test: no behavior changes (`design.md`, Test seams).
Clean means `mise exec -- ufbt lint` exits 0; `mise run build` and `mise run clang-tidy` read nothing under `test/`.
The counts are the 258 `ok` lines at `74b35ae`, `notice-from-the-app`'s two more and `plate-fit-sums-once`'s one:
261 expected, 112 of them `keymap_test.c`'s and 12 `option_choice_test.c`'s. This change leaves every count as it is.

## 1. Start

- [x] 1.1 Start the branch; run `mise run test`. Check: 261 `ok` lines, 112 of them `keymap_test.c`'s, 12 `option_choice_test.c`'s, expected.
  261 `ok` lines; the runner names no suite, so 112 and 12 count `test_run(` in each file.

## 2. The choice's lists from a double

- [x] 2.1 Add `test/option_list_fake.h` and `.c`; point `option_choice_test.c` at them, dropping its three lists; add the double's bullet to `docs/development/host-tests.md`. Check: clean; `mise run test` prints 261 `ok` lines, 12 the choice's, and the sanitizers nothing; `mise run docs:build` exits 0.

## 3. The keymap's lists from the double

- [x] 3.1 Point `keymap_test.c` at the double, dropping its three lists. Check: clean; 261 `ok` lines, 112 the keymap's; `git grep -n 'OPTION_LIST_ROWS(' -- test` prints three lines of `option_list_fake.c` alone; `git grep -n -E '(keymap|option_choice)_test_(long_|layout_)?option_list' -- test` prints nothing.
- [x] 3.2 Read `README.md` and `docs/` against the tree for statements the change makes false; fix each. Check: the findings in this task's notes; `mise run docs:build` exits 0.
  No finding: `rg` for the fakes, the lists and the suites over `README.md` and `docs/` meets only `host-tests.md`, whose bullet 2.1 wrote.

## 4. Close

- [x] 4.1 Check: clean; 261 `ok` lines;
  `mise exec -- prek run --all-files` and `mise exec -- openspec validate test-files-by-seam --strict` exit 0;
  `git diff --name-only develop` lists the proposal's Impact and this change's files alone.

## Workflow follow-up

- In the branch's last commit: `mise exec -- openspec archive test-files-by-seam -y`; `git status --short -- openspec/specs` then shows nothing, as the change sets `skip_specs: true`.
- On the owner's word, `git flow feature finish test-files-by-seam --squash-message "test(option-list): write the suites' lists once"`.
