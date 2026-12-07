# Tasks

Task 1.1's suite closes `layout-choice`'s `The first by name` and `The order of names`;
1.2's its other four, with `host-tests`' `Every scenario pinned`;
2.1's greps `host-tests`' `The platform hands it over` and `The platform follows`;
3.1's walk `layout-folder`'s `On the card` and `As before` and `layout-fields`' three;
3.3's hold `layout-folder`'s `The file's keys`.
The other five scenarios of `host-tests`' modified requirement stand closed on their suites.
Build, lint, clang-tidy and docs-build are `mise run build`, `mise exec -- ufbt lint`, `mise run clang-tidy` and `mise run docs-build`.
Group 3 takes the device, unlocked on the cable, with the paired Mac in range and no `layout` folder on the card.
Its walk, beside the repository, plants each scenario's files over the console, launches with `loader open`
and reads the frame over RPC, as `sent-probe/walk.py` does, against `D_Main` at `1794763775-4775`;
a hold's missing label is its fill's box, solid (`src/ui/view_main.c:141`).
3.3's hold is the owner's, on a scratch Claude Code session, and buzzes, so it waits for the owner's word.

## 1. The choice

- [x] 1.1 Note `mise run test`'s `ok` lines, 171 expected. Add, per the design, `layout_folder.h`, the fake folder and the suite with its first two tests; then `layout_choice.h` and `layout_choice.c`, reading the least name alone. Check: `mise run test` fails at the missing `src/core/layout_choice.c`, then prints 173 `ok` lines, expected; build, lint and clang-tidy exit 0.
  171 `ok` lines before, 173 after; red at `clang: error: no such file or directory: 'src/core/layout_choice.c'`.
- [x] 1.2 Add the suite's other three tests; then the pass after a rejected file and the names' room, per the design. Check: `mise run test` fails in `test_a_rejected_file`, then prints 176 `ok` lines, expected, 5 of them the choice's; build, lint and clang-tidy exit 0.
  Red at `test_a_rejected_file`'s first assert; 176 `ok` lines after.
- [x] 1.3 In `docs/internals/architecture.md`, add two rows after `layout_reader`'s, with the design's tasks for `layout_folder.h` and `layout_choice`; in `docs/development/host-tests.md`, name `layout_folder_fake_alloc` after the source's fake. Check: docs-build exits 0; the page names every file of `git ls-files src` once.

## 2. The card

- [x] 2.1 Add `layout_source_file` and `layout_folder_card`, each a header and a source, and `app.c`'s lines, per the design. Check: build, lint and clang-tidy exit 0; `mise run test` prints 176 `ok` lines; `host-tests`' two greps print as their scenarios say.
  `flipper_format_get_raw_stream` takes `flipper_format_i.h`; the probe's end is `stream_eof`, the stream's own word for a position at the file's size.
- [x] 2.2 In the architecture page, add the two units' rows after `keymap_input`'s, and have the opening hand `layout_choice.c` the folder and the built-in layout, then `keymap.c` its answer; in the host tests' page, add the layout files to what only the device checks. Check: docs-build exits 0; the page names every file of `git ls-files src` once.

## 3. On the device

- [x] 3.1 Run `mise run launch`, then the walk. Observe: each scenario's frame 0 cells from the one it gives; after `On the card` the console lists the three files with the sizes planted; after `As before`'s first launch, and at the walk's end, `storage stat` finds no `layout`.
  Each of the six frames 0 cells from its board, compared outside the battery's box, whose charge the canvas fixes; the walk is `layout-probe/walk.py` beside the repository.
- [x] 3.2 In that walk, after `On the card`'s frame, read the console's `top`. Check: the application's thread shows 512 or more under `Stack Min`; the notes give that number and the milliseconds from `loader open` to the frame.
  `Stack Min` 1316 of 2044; 1274 ms from `loader open` to the frame, the Bluetooth link's coming up included.
- [x] 3.3 With `10-first` alone planted and the application launched, the owner holds Up. Observe: Claude Code prints `Set effort level to max (this session only)`; the folder then removed, `storage stat` finds no `layout`.
  The owner's hold printed the line, the label absent; on USB with the debugger attached the link did not come up, so the owner switched to Bluetooth.

## 4. Close

- [x] 4.1 Check: `mise run test`, build, lint, clang-tidy, docs-build, `mise exec -- prek run --all-files` and `mise exec -- openspec validate layout-from-the-card --strict` exit 0; `git diff --name-only develop` lists the proposal's Impact and this change's files alone; `wc -w` holds the budgets.

## Workflow follow-up

- After `mise exec -- openspec archive layout-from-the-card -y`,
  `git diff --numstat -- openspec/specs` prints `21 2` for `host-tests`,
  `git status --short -- openspec/specs` adds the three new specs,
  and `mise exec -- openspec validate --specs --strict` prints `Totals: 40 passed, 0 failed (40 items)`, each expected.
