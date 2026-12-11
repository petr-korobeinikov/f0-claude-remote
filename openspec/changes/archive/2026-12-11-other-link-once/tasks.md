# Tasks

The work runs on `feature/other-link-once`, started with `git flow feature start other-link-once`:
one commit for 2.1 and 2.2 together, as 2.1 alone stops the build, one for 2.3, one for 3.1 if it fixes a statement.
No task needs the device. Each step is `design.md`'s, by its table.
Clean means `mise run build`, `mise exec -- ufbt lint` and `mise run clang-tidy` exit 0.
Equal means `canvas-check/trace/trace.sh` on the checkout gives 1.1's `base.txt`, byte for byte.
The counts are `develop`'s 256 `ok` lines with `option-values-once`'s one test, expected; `battery-timers-loops-marks` adds none.

## 1. Start

- [x] 1.1 Start the branch; run `trace.sh` twice on its start and keep one output as `base.txt`, replacing the one there; save `mise run test | grep '^ok '` in a `mktemp -d` folder. Check: both traces equal; 257 `ok` lines, 111 of them `keymap_test.c`'s.
  - Traces equal; `base.txt` replaced. 257 `ok`, 111 `keymap_test.c`'s.

## 2. The other link

- [x] 2.1 Add `test_right_held_takes_the_other_link` to `test/keymap_test.c`, run after `test_right_held_again_switches_back_and_forth`, by `design.md`'s Test seams; run `mise run test`. Check: the build stops at `keymap_other_link`, undeclared.
  - Red: `call to undeclared function 'keymap_other_link'` at `keymap_test.c:756`.
- [x] 2.2 Add `keymap_other_link` and move the hold to it. Check: 258 `ok` lines, 112 of them `keymap_test.c`'s; `git grep -l -E 'Usb|Bluetooth' -- src/core` prints `src/core/keymap.c` and `src/core/link.h` alone.
  - 258 `ok`, 112 `keymap_test.c`'s; the grep prints the two files.
- [x] 2.3 Carry `other_link` through `view_state.h`, `app.c`, `view.c` and `view_no_link.*`; set `driver_state`'s `.other_link`. Check: clean; equal; the delta's greps of `The platform follows` and `The switch draws the core's answer` print what they say.
  - Clean; equal. Platform grep: `app.c:70`, `:140`, `:233`; `other_link`: `view_state.h:21`, `view.c:68`, `app.c:71`; marks: `view.c:23`, `:28`.

## 3. The docs

- [x] 3.1 Name the other link among what `app.c` writes into the `ViewState`, `architecture.md:105` at `49b3aee`, `:106` after `option-values-once`'s row; read `README.md` and `docs/` against the tree for statements the change makes false and fix each. Check: the findings in this task's notes; `mise run docs-build` exits 0.
  - `architecture.md:106` names the other link. `usb.md:13`, `using-the-remote.md:91-93`, `architecture.md:62` stay true. Docs build exits 0.

## 4. Close

- [x] 4.1 Check: clean; equal; 258 `ok` lines; `mise exec -- prek run --all-files` and `mise exec -- openspec validate other-link-once --strict` exit 0;
  `git diff --name-only develop` lists the proposal's Impact and this change's files alone; `wc -w` holds the budgets.
  - All pass; tasks 439 words, specs 431, design 592, proposal 421.

## Workflow follow-up

- In the branch's last commit: `mise exec -- openspec archive other-link-once -y`; `git status --short -- openspec/specs` then shows `host-tests/spec.md` alone.
- On the owner's word, `git flow feature finish other-link-once --squash-message "refactor(keymap): write the other link once"`.
