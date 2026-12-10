# Tasks

The work runs on `feature/view-main-plate`, started with `git flow feature start view-main-plate`: one commit for 2.1, one for 3.1.
No task needs the device. Each step is `design.md`'s, by its tables and header.
Clean means `mise run build`, `mise exec -- ufbt lint` and `mise run clang-tidy` exit 0,
and `mise run test | grep '^ok '` equals 1.1's list.
Equal means `canvas-check/trace/trace.sh` on the checkout gives 1.1's `base.txt`, byte for byte.

## 1. The trace

- [ ] 1.1 Start the branch; run `trace.sh` twice on its start and keep one output as `base.txt`, replacing the one there; save `mise run test | grep '^ok '` in a `mktemp -d` folder. Check: both traces equal; 258 `ok` lines, expected: 256 at `49b3aee`, `option-values-once`'s one and `other-link-once`'s one.

## 2. The plate

- [ ] 2.1 Add `view_ring_plate.h` and `view_ring_plate.c`; `view_main.c` draws its four plates through `view_ring_plate_draw`. Check: clean; equal; `git grep -n -E 'ViewMainPlate|view_main_(label|fit|draw_label|place|draw_plate)|layout_cell|view_mark' -- src/ui/view_main.c` prints nothing; the deltas' greps print what they say.

## 3. The docs

- [ ] 3.1 Add `view_ring_plate`'s row to `architecture.md` after `view_battery`'s, with `design.md`'s task; read `README.md` and `docs/` against the tree for statements the change makes false, and fix each. Check: findings in this task's notes; `architecture.md` names every file of `src/` once; `mise run docs-build` exits 0.

## 4. Close

- [ ] 4.1 Check: clean; equal; `host-tests`' `layout_cell_assigned` grep prints four lines, two of `view_ring_plate.c`; `mise exec -- prek run --all-files` and `mise exec -- openspec validate view-main-plate --strict` exit 0; `git diff --name-only develop` lists the Impact and this change's files alone; `wc -w` holds the budgets.

## Workflow follow-up

- `mise exec -- openspec archive view-main-plate -y` in the branch's last commit; `git status --short -- openspec/specs` then shows `app-screen` and `host-tests`.
- On the owner's word, `git flow feature finish view-main-plate --squash-message "refactor(view): give the ring's plate a file"`.
