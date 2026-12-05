# Tasks

Task 1.1's suite closes the four scenarios of `layout-file`'s opening;
1.2's `layout-blocks`' `Blocks`, `Named in either case` and `Skipped`, `layout-actions`' six but `Next layout`, `layout-keys`' five,
`layout-file`'s `A long action` and `host-tests`' `The clear chord`;
1.3's `layout-labels`' three, `layout-actions`' `Next layout`, `layout-file`'s `A long label` and `host-tests`' `Past the room`;
1.4's `layout-blocks`' `Out of order`, `Another field` and `Named twice`, `layout-file`'s `At the cap`, `host-tests`' `Read again`,
and with them `Every scenario pinned`.
Build, lint, clang-tidy and docs-build are `mise run build`, `mise exec -- ufbt lint`, `mise run clang-tidy` and `mise run docs-build`.
No task takes the device: nothing the package runs calls the reader, and the build stops at an import the firmware lacks (`design.md`, Risks).

## 1. The reader

- [x] 1.1 Note `mise run test`'s `ok` lines, 141 expected. Add `layout_source.h`, the fake source and the suite with the opening's four tests; then `layout_reader.h` and `layout_reader.c` reading the opening, per the design. Check: `mise run test` fails at the missing `src/core/layout_reader.c`, then prints 145 `ok` lines, expected; build, lint and clang-tidy exit 0.
  141 before; red at the missing `src/core/layout_reader.c`, then 145.
  The build's APPCHK passes: the package imports neither of the source's two functions, as the Risk assumed.
- [x] 1.2 Add this task's 15 tests; then the blocks with their buttons, gestures, actions and keys, a `mark` and a `text` taken and not read, per the design. Check: `mise run test` fails in `test_blocks`, then prints 160 `ok` lines, expected; build, lint and clang-tidy exit 0.
  Red in `test_blocks`, then 160.
- [x] 1.3 Add this task's six tests; then the marks, the texts and both arrays' room, per the design. Check: `mise run test` fails in `test_labels`, then prints 166 `ok` lines, expected; build, lint and clang-tidy exit 0.
  Red in `test_labels`, then 166.
- [x] 1.4 Add this task's five tests; then the source's end, the pairs named and the cap, per the design. Check: `mise run test` fails in `test_out_of_order`, then prints 171 `ok` lines, expected, 30 of them the reader's; build, lint and clang-tidy exit 0.
  Red in `test_out_of_order`, then 171, 30 of them the reader's.
- [x] 1.5 In `docs/internals/architecture.md`, add two rows after `layout_builtin`'s: `src/core/layout_source.h`, `Names what the core needs of a layout file`; `src/core/layout_reader.h` and `.c`, `Reads a layout file into a layout`. In `docs/development/host-tests.md`, name `layout_source_fake_alloc` after the transport's fake. Check: docs-build exits 0; the page names every file of `git ls-files src` once.

## 2. Close

- [x] 2.1 Check: `mise run test`, build, lint, clang-tidy, docs-build, `mise exec -- prek run --all-files` and `mise exec -- openspec validate layout-from-a-file --strict` exit 0; `git diff --name-only develop` lists the proposal's Impact and this change's files alone; `wc -w` holds the budgets.

## Workflow follow-up

- After `mise exec -- openspec archive layout-from-a-file -y`,
  `git diff --numstat -- openspec/specs` prints `37 0` for `host-tests`,
  and `mise exec -- openspec validate --specs --strict` prints `Totals: 37 passed, 0 failed (37 items)`, each expected.
