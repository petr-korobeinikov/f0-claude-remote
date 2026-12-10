# Tasks

The work runs on `feature/mark-advance-once`, started with `git flow feature start mark-advance-once`, a commit for task 2.1, and for 2.2 if it fixes a statement.
No task needs the device. Each step is `design.md`'s, by its signature and table.
Clean means `mise run build`, `mise exec -- ufbt lint` and `mise run clang-tidy` exit 0,
and `mise run test | grep '^ok '` equals 1.1's list.
Equal means `canvas-check/trace/trace.sh` on the checkout gives 1.1's `base.txt`, byte for byte.

## 1. The trace

- [x] 1.1 Run `trace.sh` twice on the branch's start and keep one output as `base.txt`, replacing the one there; save `mise run test | grep '^ok '` in a `mktemp -d` folder. Check: both traces equal; 254 `ok` lines.

## 2. The advance

- [x] 2.1 Add `view_main_mark_advance` and write the three sites through it by `design.md`'s table. Check: clean; equal; `git grep -c mark_gap -- src/ui` prints `src/ui/view_main.c:3`; `design.md`'s Context fact 6 count still prints `view_main.c` 5.
  - clang-format breaks the measure's line after `width =` and gives the draw call an argument a line. Casts: `view_main.c` 5, `view_notice.c` 1, `view_plate.c` 1, `view_rectangle.c` 4.
- [x] 2.2 Read `README.md` and `docs/` against the tree for statements the change makes false; fix each. Check: the findings in this task's notes; `mise run docs-build` exits 0.
  - No finding: `README.md` and `docs/` name no gap or advance; `architecture.md:55` stays true. No commit for it.

## 3. Close

- [x] 3.1 Check: clean; equal; `app-screen`'s greps over `src/ui/view_main.c` and `host-tests`' `plate_fit(` grep print what they did at the branch's start; `mise exec -- prek run --all-files` and `mise exec -- openspec validate mark-advance-once --strict` exit 0; `git diff --name-only develop` lists `src/ui/view_main.c` and this change's files alone; `wc -w` holds the budgets.
  - The greps print as at `develop`, `plate_fit(` at `view_main.c:416`, not `:406`. Words: proposal 345, design 479, tasks 299 as planned.

## Workflow follow-up

- `mise exec -- openspec archive mark-advance-once -y` in the branch's last commit; `git status --short -- openspec/specs` then shows nothing, the change setting `skip_specs: true`.
- On the owner's word, `git flow feature finish mark-advance-once --squash-message "refactor(view): write a mark's advance once"`.
