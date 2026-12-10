# Tasks

The work runs on `feature/layout-reader-vocabulary`, started with `git flow feature start layout-reader-vocabulary`, a commit for each of 2.1, 2.2, 2.3 and 3.1.
No task needs the device. Each step is `design.md`'s.
Clean means `mise run build`, `mise exec -- ufbt lint` and `mise run clang-tidy` exit 0.
Equal means `mise run test | grep '^ok ' | sort` gives 1.1's list, line for line.

## 1. The base

- [x] 1.1 Start the branch; save `mise run test | grep '^ok ' | sort` in a `mktemp -d` folder. Check: 255 lines, expected, as no plan before it in the queue adds a test; `grep -c 'test_run(' test/layout_reader_test.c` prints 49.
  255 and 49, as expected.

## 2. The vocabulary

- [x] 2.1 Make every suite link every `.c` under `src/core/` beside the fakes. Check: equal; `mise exec -- prek run --all-files` exits 0, shellcheck reading the task.
  Equal, 255 lines; `mise run test` took 6.80 s on the Mac against 6.36 s before.
- [x] 2.2 Write `test/layout_vocabulary_test.c`, the seven tests and their tables out of `layout_reader_test.c`; see `mise run test` stop at `layout_vocabulary.h` not found. Add `layout_vocabulary.h` and `.c` by the header and the tables; `layout_reader.c` asks them. Check: clean; equal; the two suites print 42 and 7 `ok` lines.
  Red at `layout_vocabulary.h` not found, then clean, equal, 42 and 7.
  The name tables are `layout_vocabulary_button_names`, `_gesture_names` and `_key_names`: `layout_vocabulary_keys` is the function's; `_marks` keeps its name.
- [x] 2.3 Name the keep. Check: clean; equal; `git grep -n -E '(key|text)_count \+=' -- src/core` prints one line in `layout_reader_keep_text` and one in `layout_reader_keep_cell`.

## 3. The docs

- [x] 3.1 Edit `architecture.md` and `host-tests.md`; read `README.md` and `docs/` against the tree for statements the change makes false, and fix each. Check: the findings in this task's notes; `architecture.md` names every file of `src/` once; `mise run docs-build` exits 0.
  Found false: `host-tests.md:26-27` alone; `README.md` names no suite or core file. The reader's row takes `design.md`'s task.
  Every file of `src/` named once; docs-build exits 0.

## 4. Close

- [x] 4.1 Check: clean; equal; `grep -cv '^[[:space:]]*$'` gives `layout_reader.c` about 200 and `layout_vocabulary.c` about 155, expected;
  `host-tests`' `layout_reader_read` grep over `src/platform` prints as at the branch's start;
  `mise exec -- prek run --all-files` and `mise exec -- openspec validate layout-reader-vocabulary --strict` exit 0;
  `git diff --name-only develop` lists the proposal's Impact and this change's files alone; `wc -w` holds the budgets.
  `layout_reader.c` 208, `layout_vocabulary.c` 157; the grep as at the start; every check exits 0.
  `wc -w`: proposal 499, design 880, within a tenth over 800, the spec 202, tasks 447.

## Workflow follow-up

- `mise exec -- openspec archive layout-reader-vocabulary -y` in the branch's last commit; `git status --short -- openspec/specs` then shows `host-tests`.
- On the owner's word, `git flow feature finish layout-reader-vocabulary --squash-message "refactor(layout): move the words to a vocabulary"`.
