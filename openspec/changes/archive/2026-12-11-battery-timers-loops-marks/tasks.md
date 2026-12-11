# Tasks

The work runs on `feature/battery-timers-loops-marks`, started with `git flow feature start battery-timers-loops-marks`:
one commit for each of 2.1, 3.1, 4.1 with 4.2, 5.1 with 5.2, and 6.1.
No task changes behavior, so none opens with a failing test: the suites as they stand pin it.
Each step is `design.md`'s, by its text.
Clean means `mise run build`, `mise exec -- ufbt lint` and `mise run clang-tidy` exit 0,
and `mise run test | grep '^ok '` equals 1.1's list.

## 1. Start

- [x] 1.1 Start the branch; save `mise run test | grep '^ok '` in a `mktemp -d` folder. Check: 257 `ok` lines, expected: `develop`'s 256 and `option-values-once`'s one.

## 2. Loops from 0

- [x] 2.1 Add the design's paragraph to `openspec/config.yaml` after the table rule; start the 54 loops by name at `0`. Check: clean; `git grep -n -E 'for\([A-Z][A-Za-z]+ [a-z_]+ = [A-Z]' -- src test` prints nothing, and `git grep -n -E 'for\([A-Z][A-Za-z]+ [a-z_]+ = 0;' -- src test | wc -l` prints 57.

## 3. The marks

- [x] 3.1 Size `layout_vocabulary_marks` by its rows, add `layout_vocabulary_mark_count`, drop `LAYOUT_VOCABULARY_MARKS`. Check: clean, `test_every_mark_by_its_name` among the `ok` lines; the delta's `No table sized by its rows` prints five lines, the four widths and the marks, and `No count by hand` prints its one.

## 4. The battery

- [x] 4.1 Give `battery.h` and `battery.c` the design's queue, reading and callback; move `app.c` to `app_battery_callback`. Check: clean; `git grep -n -E 'charge_queue|charging_queue|app_charg' -- src` prints nothing; `host-tests`' `git grep -n 'charging_now' -- src/ui src/platform` prints one line of `battery.c`.
- [x] 4.2 On the device, launched with the cable in: `app-screen`'s `The first press`, then `The lightning`, the cable pulled and plugged back with the application open. Check: the frames and the owner's look in this task's notes.
  - `The first press` at `charge.level 100`, `charged`: x 99..124 of rows 1..10 equal the desktop's, 0 cells apart; rows 12..63 as at the launch.
  - `The lightning` at `99`, `charging`: the owner relaunched the application with the cable out and plugged it in, so the lightning came through the queue; 0 cells apart from the charging desktop, 20 from the full one.

## 5. The timers

- [x] 5.1 Register `screen_timer_callback` for the three timers in place of their three callbacks. Check: clean; `git grep -c 'screen_timer_callback' -- src/platform/screen.c` prints 4; `status-row`'s `Set at once` grep prints what it prints on `develop`.
- [x] 5.2 On the device: `status-row`'s `Three seconds` and `Another action` of `The status row names the action sent`. Check: the frames in this task's notes.
  - `Three seconds`: Up's `Sent:` held past the flash's end (a frame at +0.095 s) and the opening frame came back 2.996 s after the flash's start.
  - `Another action` struck by the owner: Down's restart is `screen_set_timer`, which 5.1 leaves as it was.

## 6. The docs against the tree

- [x] 6.1 Put the design's paragraph in `docs/internals/architecture.md` for the charge's; read `README.md` and `docs/` against the tree for statements the change makes false; fix each. Check: the findings in this task's notes; `internals-guide`'s `Path` still holds; `mise run docs-build` exits 0.
  - Read `README.md` and `docs/` for queues, timers, callbacks, loops and the marks: the charge's paragraph alone was false; `Path` still holds.

## 7. Close

- [x] 7.1 Check: clean; `mise exec -- prek run --all-files` and `mise exec -- openspec validate battery-timers-loops-marks --strict` exit 0;
  `git diff --name-only develop` lists the proposal's Impact and this change's files alone; `wc -w` holds the budgets.

## Workflow follow-up

- In the branch's last commit: `mise exec -- openspec archive battery-timers-loops-marks -y`; `git status --short -- openspec/specs` then shows `app-build/spec.md` alone.
- On the owner's word, `git flow feature finish battery-timers-loops-marks --squash-message "refactor: one battery and timer callback, enum loops from 0"`.
