# Tasks

Task 1.1's suite closes the four scenarios of `layout-keys`, the keys of a file holding a layout of the buttons;
1.2's greps `app-build`'s four;
1.3's suite `host-tests`' `An arrow alone`, `A page key alone`, `Any other keys` and `Any other action`,
with `Handed the cell's keys` on a line this change leaves;
2.2's taps `layout-folder`'s `The page keys`, while `The file's keys` stands as closed, on rows this change leaves.
Clean means `mise run build`, `mise exec -- ufbt lint` and `mise run clang-tidy` exit 0.
Group 2 takes the device, unlocked on the cable, the paired Mac in range,
opening and ending with no `layout` folder on the card, on the tree's build.
Each board is `canvas-check/`'s newest copy, beside the repository, by sha256 the canvas's at `1796452723-5070`.
2.2's taps are the owner's and buzz, so they wait for the owner's word.

## 1. The keys

- [x] 1.1 Note `mise run test`'s `ok` lines, 188 expected. Give `transport_key.h` the eight keys, the reader's suite their names, its count 32, and `test_another_name` the design's two; then `layout_reader_keys` their rows, per the design. Check: `mise run test` fails in `test_every_key_by_its_name`, then prints 188 `ok` lines, expected; clean.
  188 before; red in `test_every_key_by_its_name` (Up's cell dropped for `backspace`); 188 after.
  `ufbt format` lays both tables of names one row a line: the longer names break its two columns.
- [x] 1.2 Note what `app-build`'s `A row for every key` and `Each of the eight's own code` print: 40 and 32, then nothing, each expected. Give `transport_hid.c` the eight rows and their comment, per the design. Check: they print 40 twice, then `src/platform/transport_hid.c:8`; `Every letter named` and `Each letter's own code` print 26; clean.
  40, 32, nothing before; 40, 40, `src/platform/transport_hid.c:8` after; 26 and 26.
- [x] 1.3 Add `test_a_page_key_alone_flashes_for_100_ms` and `feedback_test_others`' seven sequences; then the predicate's two keys, its name and its comment, per the design. Check: `mise run test` fails in the new test, then prints 189 `ok` lines, expected; clean; `host-tests`' `Handed the cell's keys` holds.
  Red in `test_a_page_key_alone_flashes_for_100_ms`; 189 after.
  `Handed the cell's keys`: `src/platform/app.c:56`, one line.

## 2. On the device

- [x] 2.1 Give `layout-probe/walk.py` its `plant-read`, per the design; `mise run launch`, then run it. Observe: the frame 0 cells from `D_Main`, the name's place 0 cells from `D_layout_read`'s.
  0 cells from `D_Main` outside the name's place, 0 from `D_layout_read` at `1796375419-f0ef` inside it;
  the run is `layout-probe/log-page-keys-2.1.txt`.
- [x] 2.2 The owner's, with `10-read` planted, the application open and a Claude Code conversation longer than its window focused on the Mac: a tap of Up, then of Down. Observe: the conversation scrolls up, then down, as `Fn+↑` and `Fn+↓` scroll it; then `walk.py clean`, `storage stat` finding no `layout`.
  The owner's taps, 2026-12-08, on this session's conversation: up, then down.
  `storage stat`: `file/dir not exist`.

## 3. Close

- [x] 3.1 Check: clean; `mise run test`, `mise exec -- prek run --all-files` and `mise exec -- openspec validate keys-the-transport-lacks --strict` exit 0; `git status --short` lists the proposal's Impact and this change's files alone; `wc -w` holds the budgets.
  189 `ok`; proposal 643, design 874, tasks 568, specs 220 to 274 words.

## Workflow follow-up

- After `mise exec -- openspec archive keys-the-transport-lacks -y`,
  `git diff --numstat -- openspec/specs` prints `10 3` for `app-build`, `7 2` for `host-tests`, `7 0` for `layout-folder` and `5 3` for `layout-keys`,
  and `mise exec -- openspec validate --specs --strict` totals 44 passed, 0 failed, each expected.
