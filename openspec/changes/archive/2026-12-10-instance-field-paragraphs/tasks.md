# Tasks

The work runs on `feature/instance-field-paragraphs`, started with `git flow feature start instance-field-paragraphs`, a commit for each of 1.1 and 2.2 to 2.6.
No task needs the device: lines move and empty lines are added, and the design's proof shows it.
Each step is `design.md`'s, by its text, readings and table.
Clean means `mise run build`, `mise exec -- ufbt lint` and `mise run clang-tidy` exit 0,
and `mise run test | grep '^ok '` equals 2.1's list.
Narrowed means the design's check and proof run on the task's folder alone; the check then prints only that folder's rows of the table.
Equal means `canvas-check/trace/trace.sh` on the checkout gives 2.1's `base.txt`, byte for byte.

## 1. The rule

- [x] 1.1 Add the design's paragraph to `openspec/config.yaml` after the blank-line rule's bullets. Check: `git diff -- openspec/config.yaml` adds that paragraph alone; `mise exec -- openspec instructions tasks --change instance-field-paragraphs --json` carries it in `context`.

## 2. The tree

- [x] 2.1 Save `mise run test | grep '^ok '` and what `blank-line-paragraphs`' and `source-file-skeleton`'s checks print in a `mktemp -d` folder, and run `trace.sh` twice, keeping one output as `base.txt`. Check: 253 `ok` lines, expected, as neither queued plan adds a test; both traces equal; the design's check prints nothing.
  - 253 `ok` lines; `blank-line-paragraphs`' check prints nothing, `source-file-skeleton`'s 13 lines; two traces equal; the design's check prints nothing.
- [x] 2.2 Bring `src/core/`'s three structs to the table, and `keymap_alloc` to `Keymap`'s order. Check: narrowed; clean.
  - Narrowed: 3 files, 7 empty lines; the proof prints nothing.
- [x] 2.3 Bring `src/platform/`'s ten structs to the table, and move `app_alloc`'s notification line above the backlight's. Check: narrowed; clean.
  - Narrowed: 10 files, 14 empty lines; the proof prints nothing.
- [x] 2.4 Bring `ViewState` to the table. Check: narrowed; clean; equal.
  - Narrowed: 1 file, 4 empty lines; the proof prints nothing.
- [x] 2.5 Bring `test/`'s three structs to the table, and `layout_source_fake_alloc` to its struct's order. Check: narrowed; clean.
  - Narrowed: 3 files, 4 empty lines; the proof prints nothing.
- [x] 2.6 Read `git diff develop -- src test` struct by struct against the table and the design's readings: each group, each comment on its field, each moved `alloc` statement in its function. Check: the misses fixed listed in this task's notes; the check prints the design's 17 files, 29 in all, and the proof nothing.
  - No misses: every group, comment and moved statement stands as the table and readings give.

## 3. The docs against the tree

- [x] 3.1 Read `README.md` and `docs/` against the tree for statements the change makes false; fix each. Check: the findings listed in this task's notes; `mise run docs-build` exits 0.
  - No findings: neither `README.md` nor `docs/` states a struct's fields or an `alloc`'s order.

## 4. Close

- [x] 4.1 Check: clean; equal; the check prints the design's 17 files, 29 in all, and the proof nothing; those two checks print what 2.1 saved; `mise exec -- prek run --all-files` and `mise exec -- openspec validate instance-field-paragraphs --strict` exit 0; `git diff --name-only develop` lists `openspec/config.yaml`, the table's files and this change's alone; `wc -w` holds the budgets.
  - `source-file-skeleton`'s check prints 2.1's 13 lines with 4 line numbers shifted by the new empty lines, as the plan's "prints what 2.1 saved" did not foresee.

## Workflow follow-up

- `mise exec -- openspec archive instance-field-paragraphs -y` in the branch's last commit; `git status --short -- openspec/specs` then shows nothing, the change setting `skip_specs: true`.
- On the owner's word, `git flow feature finish instance-field-paragraphs --squash-message "refactor: group every struct's fields by meaning"`.
