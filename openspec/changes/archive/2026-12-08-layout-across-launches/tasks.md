# Tasks

Tasks 1.1-1.3 close `layout-kept-file`'s five scenarios, `layout-choice`'s `Listings ended` and `host-tests`' `Every scenario pinned`;
2.1's greps `layout-across-launches`' `The core's name` and `host-tests`' `The platform follows`;
2.2 `user-guide`'s `Content`; 3.1's walk `layout-across-launches`' `Kept` and `Gone and back` and `options-file`'s `The layout's line`.
Every other scenario of the deltas stands on its suite or on a walk of `develop`'s.
Each step is `design.md`'s. Clean means `mise run build`, `mise exec -- ufbt lint` and `mise run clang-tidy` exit 0; docs-build is `mise run docs-build`.

## 1. The choice

- [x] 1.1 Note `mise run test`'s `ok` lines, 229 expected. Add `test_the_kept_file`, `test_the_kept_file_gone` and `test_the_kept_file_rejected`, names aside, and `""` to the fifteen; then `kept`, the skip and the read after the pass, `app.c` handing `""`. Check: `mise run test` fails to build at `layout_choice_first`'s four arguments, then prints 232 `ok` lines, expected; clean.
  229 `ok` before; red at `expected 3, have 4`; 232 after.
  One read of `nearest` with its notice, `layout_choice_read_nearest`, serves the pass and the kept file.
- [x] 1.2 Add `test_the_first_mistake_by_name`; then `layout_choice_note`. Check: `mise run test` fails at its notice's file, `20-b`, then prints 233 `ok` lines, expected; clean.
  Red at `strcmp(notice.file, "10-a") == 0`; 233 after.
- [x] 1.3 Add `test_next_from_the_kept_file` and the names the first two tests assert; then `layout_choice_in_use`. Check: `mise run test` fails at `layout_choice_in_use`, undeclared, then prints 234 `ok` lines, expected, 20 of them the choice's; clean.
  Red at `layout_choice_in_use` undeclared; 234 after, 20 the choice's.

## 2. The file

- [x] 2.1 Give `options_file.h` and `.c` the layout's read, set and line, and `app.c` its opening and move. Check: clean; `mise run test` prints 234 `ok` lines; the greps of `layout-across-launches`' `The core's name` and `host-tests`' `The platform follows` print as their scenarios say.
  The header's check, `options_file_open_existing`, serves both reads; a failed string read empties the name held.
  `options_file_free` follows `keymap_free`, the reverse of the new opening.
- [x] 2.2 In `docs/guide/layouts.md`, have a launch open the file `next layout` moved to last, if it loads; in `docs/internals/architecture.md`, give `options_file.c` the design's task and the opening and move their hand-overs of the name. Check: docs-build exits 0; `user-guide`'s `Content` holds.

## 3. On the device

- [x] 3.1 Give `layout-probe/walk.py` the design's walk `kept`; `mise run launch`, then run it. Observe: each frame 0 cells from what its scenario gives; each `storage read` shows the line its scenario gives; `options.txt` after the walk equals the one saved.
  Thirteen checks at 0, four launches; `options.txt` restored, md5 equal; no press vibrated.
  Vibration turned `Off` in the second launch, after its frame, so `Kept` stays as written.

## 4. Close

- [x] 4.1 Check: clean; `mise run test`, docs-build, `mise exec -- prek run --all-files` and `mise exec -- openspec validate layout-across-launches --strict` exit 0; `git diff --name-only develop` lists the proposal's Impact and this change's files alone; `wc -w` holds the budgets.
  234 `ok`; `git diff --name-only develop` lists nine files, the Impact's and `tasks.md`; tasks 521 words.

## Workflow follow-up

- After `mise exec -- openspec archive layout-across-launches -y`,
  `git status --short -- openspec/specs` shows four specs changed and two added,
  and `mise exec -- openspec validate --specs --strict` totals 53 passed, 0 failed, each expected.
