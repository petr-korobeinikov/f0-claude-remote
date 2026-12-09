# Tasks

The work runs on `feature/drawn-coordinates-named`, started with `git flow feature start drawn-coordinates-named` once `geometry-shapes` has landed,
a commit for each of tasks 2.1 to 3.5, and one for section 4's fixes, if any.
No task takes the device. Each step is `design.md`'s.
Clean means `mise run build`, `mise exec -- ufbt lint` and `mise run clang-tidy` exit 0,
and `mise run test` prints 253 `ok` lines, expected: `geometry-shapes`' count, as neither plan adds a test.
Equal means `trace.sh` on the checkout gives `develop.txt`, byte for byte.
Bare means `git grep -n -E '(\(|^ +)canvas, [0-9]|^ +[0-9]+[,)]|draw_[a-z_]+\(canvas, .*[ (][0-9]+[,)]'`, which prints 65 lines over `src/ui` at `8f878fb`.

## 1. The trace

- [x] 1.1 Find in `develop.txt` the states `design.md`'s Test seam lists; add any missing to the driver, run it twice on `8f878fb` and keep the trace as `develop.txt`. Check: both runs equal; `develop.txt` holds a call drawing each prefix of `design.md`'s table.
  The driver already drew every state the Test seam lists: no change, `develop.txt` kept; both runs on `8f878fb` and one on `025c222` equal it, 2064 frames.

## 2. The functions

- [x] 2.1 Add `view_point.c`, `view_screen.h` and `.c`; move the radius into `view_rectangle.c` and add `view_rectangle_draw_rbox`; give every `view_plate_*` a point, with `view_plate_height`, `frame` and `solid`, its callers passing `&(ViewPoint){x, y}` of what they pass now; add the rows to `docs/internals/architecture.md`. Check: clean; equal; `mise run docs-build` exits 0.
  `view_options_preview_radius` went here, not in 3.3: `-Wunused-const-variable` stops the build once the radius leaves the call.

## 3. The boards

- [x] 3.1 Rewrite `view.c` to `design.md`'s rows `view_title` to `view_stopped`. Check: clean; equal; Bare over `src/ui/view.c` prints nothing.
- [x] 3.2 Rewrite `view_main.c` to its rows. Check: clean; equal; Bare over it prints only lines `design.md`'s `Left bare` names; `git grep -c -E '(canvas|view_rectangle)_draw_box' -- src/ui/view_main.c` prints `src/ui/view_main.c:1`, closing `app-screen`'s `No box of the flash's own`.
  Bare prints nothing: the `1`, `2`, `3` left bare fall outside its pattern.
- [x] 3.3 Rewrite `view_options.c` to its rows. Check: clean; equal; Bare over it prints nothing; `git grep -n -E 'view_options_(name_center|name_width|preview_radius)|left_x' -- src` prints nothing.
- [x] 3.4 Rewrite `view_notice.c` to its row. Check: clean; equal; Bare over it prints only the centering's line, its `/ 2` left bare.
  Bare prints nothing: the centering's line no longer holds `canvas, 128`.
- [x] 3.5 Read `README.md` and `docs/` against the tree for statements the change makes false; fix each. Check: the findings in this task's notes; `mise run docs-build` exits 0.
  None: no statement in `README.md` or `docs/` names a coordinate, the radius or a changed function; `architecture.md`'s rows came with 2.1.

## 4. Close

- [x] 4.1 Check: clean; equal; Bare over `src/ui` prints only lines `Left bare` names; `git grep -n -E 'canvas_draw_r(box|frame)\(' -- src/ui` prints `view_rectangle.c`'s two; `design.md`'s fact 5 greps print what they did but `canvas_draw_box`'s.
  Bare over `src/ui` prints nothing; of fact 5's greps only `canvas_draw_box`'s count over `view_main.c` moves, from 1 to none.
- [x] 4.2 Check: `mise run docs-build`, `mise exec -- prek run --all-files` and `mise exec -- openspec validate drawn-coordinates-named --strict` exit 0; `git diff --name-only develop` lists the proposal's Impact and this change's files alone; `wc -w` holds the budgets.
  Proposal 485, design 866, within its tenth, spec 395.

## Workflow follow-up

- `mise exec -- openspec archive drawn-coordinates-named -y` in the branch's last commit; `git status --short -- openspec/specs` then shows `app-screen` alone.
- On the owner's word, `git flow feature finish drawn-coordinates-named --squash-message "refactor(view): name every drawn coordinate"`.
