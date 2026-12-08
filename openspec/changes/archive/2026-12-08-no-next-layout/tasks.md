# Tasks

Task 1.1's tests close `host-tests`' `Said`, `Moved` and `Any other action`;
2.1's greps its `By that answer alone` and `status-row`'s `Set at once`;
3.1's frames `status-row`'s `Three seconds` and `layout-switch`'s `No other layout`.
Standing as closed, on lines this change leaves: `status-row`'s `Default`, `On the voice screen`,
and the three of `The status row names the action sent`; the first seen again in 3.1's launch frames.
Each step is `design.md`'s. Clean means `mise run build`, `mise exec -- ufbt lint` and `mise run clang-tidy` exit 0; docs-build is `mise run docs-build`.
Task 3.1 takes the device, unlocked on the cable, the paired Mac in range;
its holds of Up send no key and do not buzz (`openspec/specs/layout-switch-state/spec.md`, `Pinned`).
`layout-probe/` and `canvas-check/` lie beside the repository, under one `README.md`.

## 1. The time

- [x] 1.1 Note `mise run test`'s `ok` lines, 226 expected. Add the feedback's three tests; then `feedback_no_next_layout_ms` and `feedback_row_ms`. Check: `mise run test` fails at `feedback_no_next_layout_ms`, undeclared, then prints 229 `ok` lines, expected; clean.

## 2. The row

- [x] 2.1 Give `ViewState` `no_next_layout`, `view_draw_title_row` its width and `view.c` the words; `screen_confirm` its time and `Screen` its timer; `app.c` the call and the opening; the architecture page its words. Check: `mise run test` prints 229 `ok` lines; clean; docs-build exits 0; `host-tests`' grep prints one line of `app.c`; `status-row`'s `Set at once` prints as it says; `app-screen`'s `The platform hands them over` still prints two lines.

## 3. The device

- [x] 3.1 Give `layout-probe/walk.py`'s `switch` walk the design's frames and timing, with its line in that `README.md`; `mise run launch`, then `walk.py switch-check` and `walk.py switch`. Check: `round`'s frames 0 cells apart as before; `alone`'s and `beside`'s 0 cells apart after each hold, the words read until 3 s after the second hold, then `read`.
  `round` 0 cells apart; `alone` and `beside` 0 after each hold, 2 frames with the words each, `Read` at 3065 and 3108 ms; `log-no-next-layout-3.1.txt`.
  The second hold's long press came 1326 ms after the first's frame: the press at 1 s, the long 0.32 s after it.
  The end frame is `read` with the legend's x 74..97 cleared, as the first press puts it down; the design said `read`.

## 4. Close

- [x] 4.1 Edit the Purpose of `openspec/specs/status-row/spec.md` to name the words. Check: clean; `mise run test`, docs-build, `mise exec -- prek run --all-files` and `mise exec -- openspec validate no-next-layout --strict` exit 0; `git diff --name-only develop` lists the proposal's Impact and this change's files alone; `wc -w` holds the budgets.
  `status-row`'s delta is 545 words, within a tenth over its 500.

## Workflow follow-up

- After `mise exec -- openspec archive no-next-layout -y`,
  `git status --short -- openspec/specs` shows three specs changed,
  and `mise exec -- openspec validate --specs --strict` totals 51 passed, 0 failed, each expected.
