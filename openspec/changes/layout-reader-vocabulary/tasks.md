# Tasks

The work runs on `feature/layout-reader-vocabulary`, started with `git flow feature start layout-reader-vocabulary`, a commit for each of 2.1, 2.2, 2.3 and 3.1.
No task needs the device. Each step is `design.md`'s.
Clean means `mise run build`, `mise exec -- ufbt lint` and `mise run clang-tidy` exit 0.
Equal means `mise run test | grep '^ok ' | sort` gives 1.1's list, line for line.

## 1. The base

- [ ] 1.1 Start the branch; save `mise run test | grep '^ok ' | sort` in a `mktemp -d` folder. Check: 255 lines, expected, as no plan before it in the queue adds a test; `grep -c 'test_run(' test/layout_reader_test.c` prints 49.

## 2. The vocabulary

- [ ] 2.1 Make every suite link every `.c` under `src/core/` beside the fakes. Check: equal; `mise exec -- prek run --all-files` exits 0, shellcheck reading the task.
- [ ] 2.2 Write `test/layout_vocabulary_test.c`, the seven tests and their tables out of `layout_reader_test.c`; see `mise run test` stop at `layout_vocabulary.h` not found. Add `layout_vocabulary.h` and `.c` by the header and the tables; `layout_reader.c` asks them. Check: clean; equal; the two suites print 42 and 7 `ok` lines.
- [ ] 2.3 Name the keep. Check: clean; equal; `git grep -n -E '(key|text)_count \+=' -- src/core` prints one line in `layout_reader_keep_text` and one in `layout_reader_keep_cell`.

## 3. The docs

- [ ] 3.1 Edit `architecture.md` and `host-tests.md`; read `README.md` and `docs/` against the tree for statements the change makes false, and fix each. Check: the findings in this task's notes; `architecture.md` names every file of `src/` once; `mise run docs-build` exits 0.

## 4. Close

- [ ] 4.1 Check: clean; equal; `grep -cv '^[[:space:]]*$'` gives `layout_reader.c` about 200 and `layout_vocabulary.c` about 155, expected;
  `host-tests`' `layout_reader_read` grep over `src/platform` prints as at the branch's start;
  `mise exec -- prek run --all-files` and `mise exec -- openspec validate layout-reader-vocabulary --strict` exit 0;
  `git diff --name-only develop` lists the proposal's Impact and this change's files alone; `wc -w` holds the budgets.

## Workflow follow-up

- `mise exec -- openspec archive layout-reader-vocabulary -y` in the branch's last commit; `git status --short -- openspec/specs` then shows `host-tests`.
- On the owner's word, `git flow feature finish layout-reader-vocabulary --squash-message "refactor(layout): move the words to a vocabulary"`.
