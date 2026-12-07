# Tasks

Task 1.2's suite closes `layout-choice`'s `A rejected file named` and `None named`;
1.3's its `A hidden file` and `Listings ended`, with `host-tests`' `Every scenario pinned`;
2.1's suites `layout-notice-state`'s first six;
1.2's grep `host-tests`' `The platform follows`, 2.1's its `OK named nowhere in the keymap`, 2.3's `layout-notice-state`'s;
3.1's walk `layout-notice`'s first five and `layout-folder`'s `On the card`; 3.2's frame `No link`.
Every other scenario of the deltas stands on its suite.
Clean means `mise run build`, `mise exec -- ufbt lint` and `mise run clang-tidy` exit 0; docs-build is `mise run docs-build`.
A new file goes under `git add -N`, for `git grep` and `git ls-files`.
Group 3 takes the device, unlocked on the cable, the paired Mac in range,
each task opening and ending with no `layout` folder on the card, on the tree's build.
Each board is `canvas-check/`'s newest copy, by sha256 the canvas's at `1796452723-5070`.

## 1. The choice

- [x] 1.1 Move the name's size to `layout_folder_name.h`, per the design. Check: `mise run test` prints 180 `ok` lines, expected; clean.
- [x] 1.2 Add `layout_notice.h` and the choice's `test_a_rejected_file_named` and `test_none_named`, its five handing a notice; then the notice in `layout_choice_first`, handed `App`'s member, per the design. Check: `mise run test` fails at `layout_choice_first`'s third argument, then prints 182 `ok` lines, expected; clean; `host-tests`' two greps of `app.c` print as the design says.
- [x] 1.3 Add `test_a_hidden_file`; then the dot in `layout_choice_least_past`, per the design. Check: `mise run test` fails in `test_a_hidden_file`, then prints 183 `ok` lines, expected, 8 of them the choice's; clean.
- [x] 1.4 In `docs/internals/architecture.md`, add the two headers' rows, with the design's tasks, and have the opening hand `layout_choice.c` the notice. Check: docs-build exits 0; the page names every file of `git ls-files src` once.

## 2. The notice

- [x] 2.1 Add the keymap's five tests, an empty notice in its four openings, and both modes in the display's list; then the modes, their light, the keymap's part, `view.c`'s title row and `app.c`'s hand-over, per the design. Check: `mise run test` fails at `ModeNotice`, undeclared, then prints 188 `ok` lines, expected; clean; `OK named nowhere in the keymap` holds.
- [x] 2.2 Write `asset/image/ok.png` from the design's grid, mode `1`, through the toolchain's Pillow, the script outside the repository. Check: the PNG read back holds 17 black cells of 49; `mise run build` exits 0.
- [x] 2.3 Add `view_notice.h` and `view_notice.c`; give `ViewState` the notice and `view.c`'s two modes the board, per the design. Check: clean; `mise run test` prints 188 `ok` lines; `layout-notice-state`'s `The platform follows` and `source-layers`' `Drawn from one state` hold.
- [x] 2.4 In the architecture page, add `view_notice`'s row, have the opening hand `keymap.c` the notice, and `app.c` write it into the `ViewState`. Check: as 1.4's.

## 3. On the device

- [x] 3.1 Give `layout-probe/walk.py` the design's walk; `mise run launch`, then run it. Observe: each of the six scenarios' frames 0 cells from what it gives, the main screen's after OK's tap on the notice.
  `walk.py notice`: 0 cells in each of the seven frames; offline, `openspec.txt` 53 px at x 37..89, the long name cut to `openspec-propose-and-ap...`, x 4..123.
  `On the card` listed its three files at 636, 604 and 557 bytes after the tap; `log-notice-3.1.txt` is the run.
- [x] 3.2 With the design's temporary first line of `view_draw`, `mise run launch` under `A rejected file`'s files and read the frame over RPC. Check: 0 cells from what `No link` gives; then `git diff -- src/ui/view.c` shows no temporary line.
  `walk.py plant-rejected`, then `walk.py notice-no-link`: 0 cells; `I_bluetooth_off` 0 cells from `E_options_no_link`'s mark.
  The card left with no folder and the tree's build installed, closed.

## 4. Close

- [x] 4.1 Check: clean; `mise run test`, docs-build, `mise exec -- prek run --all-files` and `mise exec -- openspec validate layout-error-at-launch --strict` exit 0; `git diff --name-only develop` lists the proposal's Impact and this change's files alone; `wc -w` holds the budgets.

## Workflow follow-up

- After `mise exec -- openspec archive layout-error-at-launch -y`,
  `git diff --numstat -- openspec/specs` prints `6 6` for `host-tests`, `26 1` for `layout-choice` and `2 2` for `layout-folder`,
  `git status --short -- openspec/specs` adds the two new specs,
  and `mise exec -- openspec validate --specs --strict` totals 44 passed, 0 failed, each expected.
