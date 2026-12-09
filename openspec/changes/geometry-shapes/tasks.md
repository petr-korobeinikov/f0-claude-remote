# Tasks

The work runs on `feature/geometry-shapes`, started with `git flow feature start geometry-shapes`, a commit for each of tasks 2.1 to 3.3, and 3.4's with any fix.
No task takes the device. Each step is `design.md`'s.
Clean means `mise run build`, `mise exec -- ufbt lint` and `mise run clang-tidy` exit 0, and `mise run test` prints 253 `ok` lines.
Equal means `trace.sh` on the checkout gives `develop.txt`, byte for byte.

## 1. The trace

- [ ] 1.1 Write `canvas-check/trace/` as `design.md`'s Test seams gives: `trace.sh <tree> <out>`, the stubs, the driver; the icons' sizes from `asset/image/`. Add its line to the working files' `README.md`. Check: two runs on `develop` at `8f878fb` print the same trace, kept as `develop.txt`; it holds OK's frame, the diagonal, the preview's frame and the track's dots.
- [ ] 1.2 Run `trace.sh` on a copy of `develop` with `view_main_ok_left` 48 and `view_main_ok_right` 75. Check: its trace differs from `develop.txt`; the copy is removed.

## 2. The types

- [ ] 2.1 Add `src/ui/view_point.h`, `view_rectangle.h`, `view_rectangle.c`, `view_segment.h`, `view_segment.c`, and their rows to `docs/internals/architecture.md`. Check: clean; equal; `mise run docs-build` exits 0.

## 3. The shapes

- [ ] 3.1 Rewrite `view_unassigned.h`, `view_unassigned.c` and `view_plate.c` to the design's Unassigned and Plate rows; `view_main.c` and `view_options.c` hand `view_unassigned_half` a rectangle. Check: clean; equal; `git grep -n -E 'ViewUnassignedStroke|cross_x|cross_y' -- src` prints nothing.
- [ ] 3.2 Rewrite `view_main.c` to the OK and `Sent:` rows. Check: clean; equal; `git grep -n -E 'ViewMainPoint|view_main_ok_(left|right|top|bottom)|view_main_sent_(x|end)' -- src` prints nothing; `Context`'s fact 7 greps print what they did.
- [ ] 3.3 Rewrite `view_options.c` to the Preview and Track rows. Check: clean; equal; `git grep -n -E 'view_options_(preview_(x|top|width|height)|first_top|scrollbar_x|track_length)' -- src` and `git grep -n '(size_t)(' -- src/ui` print nothing.
- [ ] 3.4 Read `README.md` and `docs/` against the tree for statements the change makes false; fix each. Check: the findings in this task's notes; `mise run docs-build` exits 0.

## 4. Close

- [ ] 4.1 Check: clean; equal; `mise run docs-build`, `mise exec -- prek run --all-files` and `mise exec -- openspec validate geometry-shapes --strict` exit 0; `git diff --name-only develop` lists the proposal's Impact and this change's files alone; `wc -w` holds the budgets.

## Workflow follow-up

- `mise exec -- openspec archive geometry-shapes -y` in the branch's last commit leaves `openspec/specs` unchanged, as `skip_specs` is set.
- On the owner's word, `git flow feature finish geometry-shapes --squash-message "refactor(view): turn coordinate groups into shapes"`.
