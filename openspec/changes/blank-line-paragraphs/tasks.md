# Tasks

The work runs on `feature/blank-line-paragraphs`, started with `git flow feature start blank-line-paragraphs`, a commit for each task.
No task takes the device or the owner's hands: only empty lines change, and the design's proof shows it.
Each step is `design.md`'s, by its text and readings.
Clean means `mise run build`, `mise exec -- ufbt lint` and `mise run clang-tidy` exit 0;
narrowed means the design's check and its proof's `git diff` line run on the task's folders alone.

## 1. The rule

- [ ] 1.1 Add the design's paragraph to `openspec/config.yaml` where the design puts it. Check: `git diff -- openspec/config.yaml` adds that paragraph alone; `mise exec -- openspec instructions tasks --change blank-line-paragraphs --json` carries it in `context`.

## 2. The tree

- [ ] 2.1 Save `mise run test | grep '^ok '` in a `mktemp -d` folder, then bring `src/core/` and `test/` to the rule. Check: narrowed, the check and the `git diff` line print nothing; `mise run test | grep '^ok '` equals the saved list; clean.
- [ ] 2.2 Bring `src/ui/` to the rule. Check: narrowed, the check and the `git diff` line print nothing; clean.
- [ ] 2.3 Bring `src/platform/` to the rule. Check: narrowed, the check and the `git diff` line print nothing; clean.
- [ ] 2.4 Read `git diff -- src test` file by file against the rule's declaration and paragraph clauses, which the check cannot see; fix each miss. Check: the misses fixed listed in this task's notes; the check and the `git diff` line print nothing.

## 3. The docs against the tree

- [ ] 3.1 Read `README.md` and `docs/` against the tree for statements the change makes false, or true again; fix each false one. Check: the findings listed in this task's notes; `mise run docs-build` exits 0.

## 4. Close

- [ ] 4.1 Check: clean; the check and the `git diff` line print nothing; `mise run test | grep '^ok '` equals 2.1's list; `mise exec -- prek run --all-files` and `mise exec -- openspec validate blank-line-paragraphs --strict` exit 0; `git diff --name-only` lists `openspec/config.yaml`, files under `src/` and `test/` and this change's alone; `wc -w` holds the budgets.

## Workflow follow-up

- After `mise exec -- openspec archive blank-line-paragraphs -y`,
  `git status --short -- openspec/specs` prints nothing, the change setting `skip_specs: true`.
- On the owner's word, `git flow feature finish blank-line-paragraphs --squash-message "style: split every body into paragraphs"`.
