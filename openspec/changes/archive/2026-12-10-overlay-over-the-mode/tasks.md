# Tasks

The work runs on `feature/overlay-over-the-mode`, started with `git flow feature start overlay-over-the-mode`:
one commit for 2.1, one for 2.2 and 2.3 together, as the device build needs both, one for 3.1.
No task needs the device. Each step is `design.md`'s.
Clean means `mise run build`, `mise exec -- ufbt lint` and `mise run clang-tidy` exit 0.
Equal means `canvas-check/trace/trace.sh` on the checkout gives 1.1's `base.txt`, byte for byte.

## 1. The trace

- [x] 1.1 Start the branch; run `trace.sh` twice on its start and keep one output as `base.txt`; save `mise run test | grep '^ok '` in a `mktemp -d` folder. Check: both traces equal; 254 `ok` lines, expected, as no plan is queued.
  - Both traces equal by `cmp`; 254 `ok` lines.

## 2. The overlay

- [x] 2.1 Add `design.md`'s `test_press_never_crosses_an_overlay` to `test/keymap_test.c`. Check: `mise run test` gives 255 `ok` lines, the new one green on the code as it stands.
  - 255 `ok` lines, the new one green.
- [x] 2.2 Rewrite `keymap_test.c`'s 20 tests and `display_test.c` by `design.md`'s table, renaming the two tests; see `mise run test` stop at `Overlay` undeclared. Make the core's changes: `overlay.h`, `mode.h`, `keymap.h`, `keymap.c`, `display.c`. Check: 255 `ok` lines, the saved 254 among them, two by their new names.
  - 59 reads of `keymap_overlay` in 25 functions, not the planned 20 tests: both "opens nothing" tests and `test_legend_stays_away` read it too, as their main passes with the options standing.
  - Red at `keymap_overlay` undeclared; dropping `keymap_set_overlay`'s forget fails `test_press_never_crosses_an_overlay`.
- [x] 2.3 Carry the overlay into `view_state.h`, `view.c` and `app.c`, and into `driver.c`'s options and notice. Check: clean; equal; `git grep -n -E 'Mode(Options|Notice)' -- src test` prints nothing.
  - `driver.c`'s frame header printed the mode's number, which the enum renumbers: the header drops it, and `base.txt` drops it on its 2064 `==` lines alone; then equal.

## 3. The docs

- [x] 3.1 Edit `architecture.md` by `design.md`; read `README.md` and `docs/` against the tree for statements the change makes false and fix each. Check: the findings in this task's notes; `architecture.md` names every file of `src/` once; `mise run docs-build` exits 0.
  - Beyond `design.md`'s three edits, `architecture.md`'s `keymap.c` row and step 4 said "given the mode", now "given the mode and what stands over it"; `README.md` and the rest of `docs/` hold no statement the change makes false.

## 4. Close

- [x] 4.1 Check: clean; equal; 255 `ok` lines; `layout-notice-state`'s grep over `src/platform` prints one line of `app.c`, and `host-tests`' `display_light` grep two;
  `mise exec -- prek run --all-files` and `mise exec -- openspec validate overlay-over-the-mode --strict` exit 0;
  `git diff --name-only develop` lists the proposal's Impact and this change's files alone; `wc -w` holds the budgets.
  - All pass; design 822 words, within a tenth over 800.

## Workflow follow-up

- `mise exec -- openspec archive overlay-over-the-mode -y` in the branch's last commit; `git status --short -- openspec/specs` then shows `host-tests` and `layout-notice-state`.
- On the owner's word, `git flow feature finish overlay-over-the-mode --squash-message "refactor(keymap): open the options and the notice over the mode"`.
