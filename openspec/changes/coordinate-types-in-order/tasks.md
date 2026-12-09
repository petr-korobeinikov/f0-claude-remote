# Tasks

The work runs on `feature/coordinate-types-in-order`, started with `git flow feature start coordinate-types-in-order`, a commit for each of tasks 2.1 to 3.4.
No task needs the device. Each step is `design.md`'s, by its signatures and tables.
Clean means `mise run build`, `mise exec -- ufbt lint` and `mise run clang-tidy` exit 0.
Equal means `canvas-check/trace/trace.sh` on the checkout gives 1.1's `base.txt`, byte for byte.
Counted means `design.md`'s count by cast, run over the files the task names.

## 1. The trace

- [ ] 1.1 Run `trace.sh` twice on the branch's start and keep one output as `base.txt` beside `develop.txt`; save `mise run test | grep '^ok '` in a `mktemp -d` folder. Check: both traces equal; 253 `ok` lines, expected, as no queued plan adds a test.

## 2. The core

- [ ] 2.1 Add `design.md`'s test of a bar 300 cells wide to `test/charge_test.c`; run `mise run test` and see the build stop at 300 narrowed to `uint8_t`. Retype `charge_cells` to `design.md`'s signature and drop `view_main.c:314`'s cast. Check: 254 `ok` lines, the saved 253 among them; clean; equal.

## 3. The UI

- [ ] 3.1 Add `view_rectangle_point` and `view_rectangle_rows`; place `middle`, the unassigned lattice and the thumb through them. Check: clean; equal; counted, 4 in `view_rectangle.c` and none in `view_unassigned.c` or `view_options.c`.
- [ ] 3.2 Replace `ViewMainHalf` with `ViewPlate` in `view_main.c`, `view_main_draw_label` taking the half alone. Check: clean; equal; `git grep -n -E 'ViewMainHalf|plate_y' -- src` prints nothing.
- [ ] 3.3 Retype `view_line.c`'s rows and height and `mark_gap` by `design.md`'s second table, casting at `view_main.c:277`; drop the cast on `canvas_string_width` in `view_notice.c`. Check: clean; equal; counted over `src/ui`, `design.md`'s count when done.
- [ ] 3.4 Read `README.md` and `docs/` against the tree for statements the change makes false; fix each. Check: the findings in this task's notes; `mise run docs-build` exits 0.

## 4. Close

- [ ] 4.1 Check: clean; equal; 254 `ok` lines; `design.md`'s Context fact 7 greps print what they did at the branch's start; `mise exec -- prek run --all-files` and `mise exec -- openspec validate coordinate-types-in-order --strict` exit 0; `git diff --name-only develop` lists the proposal's Impact and this change's files alone; `wc -w` holds the budgets.

## Workflow follow-up

- `mise exec -- openspec archive coordinate-types-in-order -y` in the branch's last commit; `git status --short -- openspec/specs` then shows nothing, the change setting `skip_specs: true`.
- On the owner's word, `git flow feature finish coordinate-types-in-order --squash-message "refactor(view): put the coordinate types in order"`.
