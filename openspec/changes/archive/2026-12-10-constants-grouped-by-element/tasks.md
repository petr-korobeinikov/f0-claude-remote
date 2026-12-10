# Tasks

The work runs on `feature/constants-grouped-by-element`, started with `git flow feature start constants-grouped-by-element`, with one commit for each of tasks 2.1 to 3.4.
No task needs the device. Each step is `design.md`'s.
Clean means `mise run build`, `mise exec -- ufbt lint` and `mise run clang-tidy` exit 0,
and `mise run test` prints 253 `ok` lines, as `blank-line-paragraphs` left it, since no test is added.
Equal means `canvas-check/trace/trace.sh` on the checkout gives `base.txt`, byte for byte.

## 1. The trace

- [x] 1.1 Run `trace.sh` twice on `develop` at the branch's start and keep the output as `base.txt` beside `develop.txt`. Check: both runs are equal.
  - Both runs equal, and equal to `develop.txt`: 99,050 lines.

## 2. The plate

- [x] 2.1 Add `ViewPlate` and `view_plate_narrowed` to `view_plate.h` and `.c`, and pass a `ViewPlate` at all 14 plate calls, keeping each constant as it is. Check: clean, as a point passed for a plate stops the build; equal.
  - Each plate's point and width became one `ViewPlate` under the point's name; the hold widths stay loose until 3.x.

## 3. The groups

- [x] 3.1 Rewrite `view.c`'s constants to `design.md`'s rows `view_title` to `view_stopped`. Check: clean; equal.
- [x] 3.2 Rewrite `view_main.c`'s constants to its rows. Check: clean; equal.
- [x] 3.3 Rewrite `view_options.c`'s and `view_notice.c`'s constants to their rows. Check: clean; equal.
- [x] 3.4 Rewrite `view_plate.c`'s and `view_unassigned.c`'s constants to their rows. Check: clean; equal; `git grep -c -E '^static const (ViewPoint|ViewSegment|ViewRectangle|int32_t|size_t|uint8_t) ' -- src/ui`, 91 lines over nine files at `ecb626e`, prints `view.c:1`, `view_line.c:1`, `view_main.c:1`, `view_options.c:1`, `view_rectangle.c:1`, `view_screen.c:1`, `view_unassigned.c:1`, the lone seven.

## 4. Close

- [x] 4.1 Check: `mise run docs-build`, `mise exec -- prek run --all-files` and `mise exec -- openspec validate constants-grouped-by-element --strict` exit 0; `git diff --name-only develop` lists only the proposal's Impact and this change's files; `wc -w` stays within the budgets.

## Workflow follow-up

- `mise exec -- openspec archive constants-grouped-by-element -y` in the branch's last commit; `git status --short -- openspec/specs` then shows nothing.
- On the owner's word, `git flow feature finish constants-grouped-by-element --squash-message "refactor(view): group each element's constants"`.
