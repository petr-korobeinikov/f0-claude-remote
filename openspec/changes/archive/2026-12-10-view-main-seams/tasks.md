# Tasks

The work runs on `feature/view-main-seams`, started with `git flow feature start view-main-seams`: a commit for each of 2.1 to 2.4, and one for 3.1.
No task needs the device. Each step is `design.md`'s, by its tables and headers.
Clean means `mise run build`, `mise exec -- ufbt lint` and `mise run clang-tidy` exit 0,
and `mise run test | grep '^ok '` equals 1.1's list.
Equal means `canvas-check/trace/trace.sh` on the checkout gives 1.1's `base.txt`, byte for byte.

## 1. The trace

- [x] 1.1 Start the branch; run `trace.sh` twice on its start and keep one output as `base.txt`; save `mise run test | grep '^ok '` in a `mktemp -d` folder. Check: both traces equal; 255 `ok` lines, expected, as no plan before it in the queue adds a test.
  - Both traces equal; 255 `ok` lines.

## 2. The four files

- [x] 2.1 Add `view_mark.h` and `view_mark.c`; `view_main.c`'s three callers call `view_mark_icon`. Check: clean; equal; `app-screen`'s pictures grep, run over `src/ui/view_mark.c src/ui/view_main.c`, prints `view_mark.c:9` and `view_main.c:1`.
- [x] 2.2 Add `view_label.h` and `view_label.c`; `view_main.c` measures, cuts and draws a line through them. Check: clean; equal; `git grep -n -E 'ViewMainLabel|mark_gap|mark_advance' -- src/ui` prints lines of `view_label.c` alone.
- [x] 2.3 Add `view_ok_button.h` and `view_ok_button.c`; `view_main_draw` calls `view_ok_button_draw`. Check: clean; equal; `git grep -c layout_cell_assigned -- src/ui` prints `view_main.c:2` and `view_ok_button.c:2`; `git grep -n KeymapKeyOk -- src/ui/view_main.c` prints nothing; `app-screen`'s pictures grep prints as its delta says.
- [x] 2.4 Add `view_battery.h` and `view_battery.c`; `view_main_draw` calls `view_battery_draw`. Check: clean; equal; `host-tests`' `charge_cells` grep and `app-screen`'s box grep print as their deltas say.

## 3. The docs

- [x] 3.1 Add the four files' rows to `architecture.md`, each with `design.md`'s task, `view_ok_button` and `view_battery` after `view_main`, `view_label` and `view_mark` after `view_unassigned`; read `README.md` and `docs/` against the tree for statements the change makes false, and fix each. Check: findings in this task's notes; `architecture.md` names every file of `src/` once; `mise run docs-build` exits 0.
  - No statement of `README.md` or `docs/` names `view_main.c`'s parts; none made false.

## 4. Close

- [x] 4.1 Check: clean; equal; the deltas' greps print what they say, `host-tests`' `plate_fit(` grep one line of `view_main.c`; `mise exec -- prek run --all-files` and `mise exec -- openspec validate view-main-seams --strict` exit 0; `git diff --name-only develop` lists the Impact and this change's files alone; `wc -w` holds the budgets.

## Workflow follow-up

- `mise exec -- openspec archive view-main-seams -y` in the branch's last commit; `git status --short -- openspec/specs` then shows `app-screen` and `host-tests`.
- On the owner's word, `git flow feature finish view-main-seams --squash-message "refactor(view): split four parts off the main board"`.
