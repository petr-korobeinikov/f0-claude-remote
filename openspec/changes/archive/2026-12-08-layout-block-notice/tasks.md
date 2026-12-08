# Tasks

Task 1.1's suite closes `layout-block-rejection`'s `No reason` and `layout-blocks`' `An unknown button` and `No gesture`;
1.2's `layout-actions`' four and `layout-block-rejection`'s `The first block`, `A rejection after it` and `Every scenario pinned`;
2.1's `layout-choice`'s `A rejected file named`, `A block named` and `Listings ended`, with `host-tests`' `Every scenario pinned`;
3.1's walk `layout-block-notice`'s three, `layout-notice`'s `A rejected file`, `No layout to open`, `A long name` and `No notice`,
and `layout-fields`' `A field with no value`.
Every other scenario of the deltas stands on its suite, and `layout-notice`'s `Continued` on `keymap.c` and `view.c`, which this change leaves.
Clean means `mise run build`, `mise exec -- ufbt lint` and `mise run clang-tidy` exit 0; docs-build is `mise run docs-build`.
Group 3 takes the device, unlocked on the cable, the paired Mac in range,
opening and ending with no `layout` folder on the card, on the tree's build;
its walk taps OK alone, which sends no key and does not buzz.
`layout-probe/` and `canvas-check/` lie beside the repository;
the board is `canvas-check/1796376453-f1df/`'s `D_layout_error_notice`, by sha256 the canvas's at `1796452723-5070`.

## 1. The reader

- [x] 1.1 Note `mise run test`'s `ok` lines, 199 expected. Add `test_no_reason`, `test_an_unknown_button` and `test_no_gesture` on their helper; then the eight enumerators, `view_notice.c`'s eight cases, and the reader's answer for none, the button and the gesture, with its header's comment and `layout_source_file.c`'s, per the design. Check: `mise run test` fails at `LayoutRejectionReasonNone`, undeclared, then prints 202 `ok` lines, expected; clean.
- [x] 1.2 Add the reader's other six tests; then the answers for the action, voice, a key, the mark and the text, the first block's alone written, per the design. Check: `mise run test` fails in `test_an_action_left_out`, then prints 208 `ok` lines, expected, 49 of them the reader's; clean.
- [x] 1.3 In `docs/internals/architecture.md`, give `layout_rejection.h`'s row the design's task. Check: docs-build exits 0; the page names every file of `git ls-files src` once.

## 2. The choice and the notice

- [x] 2.1 Add `test_a_block_named` and the design's changes to the choice's suite and the folder's fake; then `layout_folder.h`'s comment, `LayoutNotice`'s `loaded` and the choice's naming, per the design. Check: `mise run test` fails at `loaded`, no member of `LayoutNotice`, then prints 209 `ok` lines, expected, 9 of them the choice's; clean.
- [x] 2.2 Have `view_notice.c` draw the message by `loaded`, centered, per the design. Check: clean; `mise run test` prints 209 `ok` lines; `source-layers`' `Drawn from one state` holds.
- [x] 2.3 In `docs/development/host-tests.md`, have the folder's fake hand the layout and the rejection given each. Check: docs-build exits 0.

## 3. On the device

- [x] 3.1 Give `layout-probe/walk.py` the design's walk; `mise run launch`, then run it and `walk.py reason`. Observe: each frame 0 cells from what its scenario gives, this change's nine and `reason`'s 13.
  The Mac dropped the link after a few launches, twice; reconnected by the owner, `block` gave nine 0s,
  `reason` 0 for the first two, 0 below the status row for the next nine, the link's mark off,
  and 0 for `no-notice` and `a-folder-among-the-files` run again alone.

## 4. Close

- [x] 4.1 Check: clean; `mise run test`, docs-build, `mise exec -- prek run --all-files` and `mise exec -- openspec validate layout-block-notice --strict` exit 0; `git diff --name-only develop` lists the proposal's Impact and this change's files alone; `host-tests`' grep of `layout_reader_read` prints its two lines; `wc -w` holds the budgets.

## Workflow follow-up

- After `mise exec -- openspec archive layout-block-notice -y`,
  `git diff --numstat -- openspec/specs` prints `1 1` for `host-tests`, `24 0` for `layout-actions`, `14 0` for `layout-blocks`,
  `15 6` for `layout-choice` and `2 2` for `layout-notice`,
  `git status --short -- openspec/specs` adds `layout-block-notice` and `layout-block-rejection`,
  and `mise exec -- openspec validate --specs --strict` totals 47 passed, 0 failed, each expected.
