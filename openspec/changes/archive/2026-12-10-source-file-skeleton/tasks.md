# Tasks

The work runs on `feature/source-file-skeleton`, started with `git flow feature start source-file-skeleton`, a commit for each of 1.1 and 2.2 to 2.6.
No task needs the device: lines only move, and the design's proof shows it.
Each step is `design.md`'s, by its text, readings and table.
Clean means `mise run build`, `mise exec -- ufbt lint` and `mise run clang-tidy` exit 0,
and `mise run test | grep '^ok '` equals 2.1's list.
Narrowed means the design's check and proof run on the task's folder alone; the check then prints only that folder's objects of the design's 13.
Equal means `canvas-check/trace/trace.sh` on the checkout gives 2.1's `base.txt`, byte for byte.

## 1. The rule

- [x] 1.1 Add the design's paragraph to `openspec/config.yaml` where the design puts it. Check: `git diff -- openspec/config.yaml` adds that paragraph alone; `mise exec -- openspec instructions tasks --change source-file-skeleton --json` carries it in `context`.

## 2. The tree

- [x] 2.1 Save `mise run test | grep '^ok '` in a `mktemp -d` folder, and run `trace.sh` twice on the checkout, keeping one output as `base.txt`. Check: 253 `ok` lines, expected, as `constants-grouped-by-element` adds no test; both traces equal.
- [x] 2.2 Bring `src/core/` to the rule by the design's table. Check: narrowed; clean.
- [x] 2.3 Bring `src/platform/` to the rule. Check: narrowed; clean.
- [x] 2.4 Bring `src/ui/` to the rule. Check: narrowed; clean; equal.
  `view_plate.c` needed no move: `constants-grouped-by-element` landed `view_plate_narrowed` where `view_plate.h` declares it.
- [x] 2.5 Bring `test/` to the rule. Check: narrowed; clean.
- [x] 2.6 Read `git diff develop -- src test` file by file against what the check cannot see: the instance's `struct` first, each public function in its header's order, each comment on its item; fix each miss. Check: the misses fixed listed in this task's notes; the check prints the design's 13 lines alone, and the proof nothing.
  No misses: every instance `struct` stands first, every public function in its header's order, then its interface's, and every comment above its item.

## 3. The docs against the tree

- [x] 3.1 Read `README.md` and `docs/` against the tree for statements the change makes false; fix each. Check: the findings listed in this task's notes; `mise run docs-build` exits 0.
  No findings: neither `README.md` nor `docs/` states a source file's order.

## 4. Close

- [x] 4.1 Check: clean; equal; the check prints the design's 13 lines alone, and the proof nothing; `mise exec -- prek run --all-files` and `mise exec -- openspec validate source-file-skeleton --strict` exit 0; `git diff --name-only develop` lists `openspec/config.yaml`, files under `src/` and `test/` and this change's alone; `wc -w` holds the budgets.
  `design.md` holds 874 words, within a tenth over its 800.

## Workflow follow-up

- `mise exec -- openspec archive source-file-skeleton -y` in the branch's last commit; `git status --short -- openspec/specs` then shows nothing, the change setting `skip_specs: true`.
- On the owner's word, `git flow feature finish source-file-skeleton --squash-message "refactor: order every source file by one skeleton"`.
