# Tasks

The work runs on `feature/plate-fit-sums-once`, started with `git flow feature start plate-fit-sums-once`:
one commit for 2.1 and 2.2 together, as 2.1 alone stops the build, one each for 2.3 and 2.4, one for 2.5 if it fixes a statement.
No task needs the device. Each step is `design.md`'s, by its table.
Clean means `mise run build`, `mise exec -- ufbt lint` and `mise run clang-tidy` exit 0.
Equal means `canvas-check/trace/trace.sh` on the checkout gives 1.1's `base.txt`, byte for byte.
The counts are the 258 `ok` lines at `74b35ae` and `notice-from-the-app`'s two: 260 expected, as `label-width-once` adds no test.

## 1. Start

- [x] 1.1 Start the branch; run `trace.sh` twice on its start and keep one output as `base.txt`, replacing the one there; save `mise run test | grep '^ok '` in a `mktemp -d` folder. Check: both traces equal; 260 `ok` lines, 6 of them `plate_fit_test.c`'s.

## 2. The core and its caller

- [x] 2.1 Add `test_the_widest_is_the_last_width` by `design.md`'s Test seams; run `mise run test`. Check: the build stops at `plate_fit_most`, undeclared.
- [x] 2.2 Declare `plate_fit_most` in `plate_fit.h` and move its definition to open the public functions. Check: 261 `ok` lines, 7 of them `plate_fit_test.c`'s.
- [x] 2.3 Add `plate_fit_taken` and sum through it in `plate_fit_need` and `plate_fit_offset`. Check: the `ok` lines 2.2 printed; `git grep -c 'label->after' -- src/core/plate_fit.c` prints `src/core/plate_fit.c:1`, 2 at the start.
- [x] 2.4 Read the widest through `plate_fit_most` in `view_ring_plate.c`. Check: clean; equal; `host-tests`' `By that answer alone` greps print `view_ring_plate.c:111`, then `view_ring_plate.c:103` and `view_main.c:81`, `:94`, `:107`, `:120`.
- [x] 2.5 Read `README.md` and `docs/` against the tree for statements the change makes false; fix each. Check: the findings in this task's notes; `mise run docs:build` exits 0.
  - None: `docs/internals/architecture.md:54`, the one page naming `plate_fit`, stays true; no commit for 2.5.

## 3. Close

- [x] 3.1 Check: clean; equal; 261 `ok` lines; `app-screen`'s greps over `src/ui` print what they did at the branch's start;
  `mise exec -- prek run --all-files` and `mise exec -- openspec validate plate-fit-sums-once --strict` exit 0;
  `git diff --name-only develop` lists the proposal's Impact and this change's files alone.

## Workflow follow-up

- In the branch's last commit: `mise exec -- openspec archive plate-fit-sums-once -y`; `git status --short -- openspec/specs` then shows `host-tests/spec.md` alone.
- On the owner's word, `git flow feature finish plate-fit-sums-once --squash-message "refactor(plate-fit): write the widest and a label's room once"`.
