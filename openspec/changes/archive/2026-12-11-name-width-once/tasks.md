# Tasks

The work runs on `feature/name-width-once`, started with `git flow feature start name-width-once` once the plans before it are on `develop`:
one commit for group 2, one for 3.1. No task needs the device. Each step is `design.md`'s.
Clean means `mise run build`, `mise exec -- ufbt lint` and `mise run clang-tidy` exit 0.
Equal means `canvas-check/trace/trace.sh` on the checkout gives 1.1's `base.txt`, byte for byte.

## 1. Start

- [x] 1.1 Start the branch; run `mise run test | grep -c '^ok '`; run `trace.sh` twice on its start and keep one output as `base.txt`, replacing the one there. Check: 258, expected (256 at `49b3aee`, one test each from `option-values-once` and `other-link-once`); both traces equal.
  258 `ok`; both traces equal, 99084 lines.

## 2. One width

- [x] 2.1 Add `src/ui/view_layout_name.h`, `.c`; `view_status_row_draw` and `view_options_draw_layout` read `view_layout_name_width`; drop `view_status_row.width`, `view_options_row_items.layout_name_width` and its comment. Check: clean; `git grep -n -w 60 -- src/ui` prints `view_layout_name.c`'s line alone; `git grep -c view_layout_name_width -- src` prints four files, 1 each.
  As checked, the new files staged intent-to-add so `git grep` sees them; `ufbt lint`'s folder-name warnings on `openspec/changes/*/specs/` predate the change.
- [x] 2.2 Run `trace.sh` on the checkout. Check: equal.
  Equal.

## 3. The docs

- [x] 3.1 Add `view_layout_name`'s row to `docs/internals/architecture.md` and reword `docs/guide/layouts.md:63`; read `README.md` and `docs/` against the tree for statements the change makes false and fix each. Check: the findings in this task's notes; `architecture.md` names every file of `src/` once; `mise run docs-build` exits 0.
  Findings: `layouts.md:63` alone; `:38`'s "past 60 px" stays true. `architecture.md` names each of `src/`'s files once; docs build exits 0.

## 4. Close

- [x] 4.1 Check: clean; equal; 258 `ok` lines; `mise exec -- prek run --all-files` and `mise exec -- openspec validate name-width-once --strict` exit 0;
  `git diff --name-only develop` lists the proposal's Impact and this change's files alone; `wc -w` holds the budgets.
  Clean; equal; 258 `ok`. Words: proposal 418, design 689, tasks 366 as planned, specs 203 and 199.

## Workflow follow-up

- In the branch's last commit: `mise exec -- openspec archive name-width-once -y`; `git diff -- openspec/specs` then shows the two sentences of the deltas alone.
- On the owner's word, `git flow feature finish name-width-once --squash-message "refactor(view): hold a layout's name to one width"`.
