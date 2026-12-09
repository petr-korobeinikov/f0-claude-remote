# Tasks

The work runs on `feature/blank-line-paragraphs`, started with `git flow feature start blank-line-paragraphs`, a commit for each task.
No task takes the device or the owner's hands: only empty lines change, and the design's proof shows it.
Each step is `design.md`'s, by its text and readings.
Clean means `mise run build`, `mise exec -- ufbt lint` and `mise run clang-tidy` exit 0;
narrowed means the design's check and its proof's `git diff` line run on the task's folders alone.

## 1. The rule

- [x] 1.1 Add the design's paragraph to `openspec/config.yaml` where the design puts it. Check: `git diff -- openspec/config.yaml` adds that paragraph alone; `mise exec -- openspec instructions tasks --change blank-line-paragraphs --json` carries it in `context`.

## 2. The tree

- [x] 2.1 Save `mise run test | grep '^ok '` in a `mktemp -d` folder, then bring `src/core/` and `test/` to the rule. Check: narrowed, the check and the `git diff` line print nothing; `mise run test | grep '^ok '` equals the saved list; clean.
  - 253 `ok` lines before and after; 628 empty lines added in 26 files, none removed.
  - The design's check carried `p` across files and flagged `src/core/keymap.c:1` after `key_sequence.h`'s macro; it now resets at `FNR == 1`.
- [x] 2.2 Bring `src/ui/` to the rule. Check: narrowed, the check and the `git diff` line print nothing; clean.
  - 113 empty lines added in 8 files.
- [x] 2.3 Bring `src/platform/` to the rule. Check: narrowed, the check and the `git diff` line print nothing; clean.
  - 105 empty lines added in 11 files.
- [x] 2.4 Read `git diff -- src test` file by file against the rule's declaration and paragraph clauses, which the check cannot see; fix each miss. Check: the misses fixed listed in this task's notes; the check and the `git diff` line print nothing.
  - No miss: the `allocs[]` function-pointer arrays and the `static const struct` table in `test/keymap_test.c` already stood apart.
  - 51 empty lines kept between plain statements part arrange, act and assert, or one setup from the next; 2 between unrelated declarations.

## 3. The docs against the tree

- [x] 3.1 Read `README.md` and `docs/` against the tree for statements the change makes false, or true again; fix each false one. Check: the findings listed in this task's notes; `mise run docs-build` exits 0.
  - No finding: `docs/development/build-and-run.md:36` stays true, and nothing else in `README.md` or `docs/` speaks of empty lines in code.

## 4. Close

- [x] 4.1 Check: clean; the check and the `git diff` line print nothing; `mise run test | grep '^ok '` equals 2.1's list; `mise exec -- prek run --all-files` and `mise exec -- openspec validate blank-line-paragraphs --strict` exit 0; `git diff --name-only` lists `openspec/config.yaml`, files under `src/` and `test/` and this change's alone; `wc -w` holds the budgets.

## 5. The exception

- [x] 5.1 Replace the declaration bullet in `openspec/config.yaml` with the design's. Check: `git diff -- openspec/config.yaml` changes that bullet alone; `mise exec -- openspec instructions tasks --change blank-line-paragraphs --json` carries it in `context`.
- [x] 5.2 Save `mise run test | grep '^ok '` in a `mktemp -d` folder, then drop the empty line between each declaration group and the simple statement after it that uses a name the group declares, across `src/` and `test/`. Check: the check and the `git diff` line print nothing; `mise run test | grep '^ok '` equals the saved list; clean.
  - 338 empty lines dropped in 32 files; 253 `ok` lines before and after.
- [x] 5.3 Read `git diff -- src test` file by file against the exception and the design's readings; fix each miss. Check: the misses fixed listed in this task's notes; the check and the `git diff` line print nothing.
  - No miss: the diff glues no comment, compound statement or `return` to a group.
  - 33 groups keep their blank line, the statement after them using none of their names;
    `src/platform/layout_folder_card.c:80`'s next statement reads the member `layout_folder->kept`, not the local `kept`.
- [x] 5.4 Check: 4.1's checks, `git diff develop --name-only` for its list and 5.2's list for its tests.

## Workflow follow-up

- After `mise exec -- openspec archive blank-line-paragraphs -y`,
  `git status --short -- openspec/specs` prints nothing, the change setting `skip_specs: true`.
- On the owner's word, `git flow feature finish blank-line-paragraphs --squash-message "style: split every body into paragraphs"`.
