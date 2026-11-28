# Tasks

Task 1.1's suite closes `host-tests`' `The built-in layout`;
2.1's suite `Another layout` and `Back`, and its greps `Named by the layout alone` and `The platform hands it over`.
Build, lint, clang-tidy and docs-build are `mise run build`, `mise exec -- ufbt lint`, `mise run clang-tidy` and `mise run docs-build`.
Group 3 takes the device, unlocked on the cable, with the paired Mac in range:
`sent-probe/walk.py`, beside the repository, reads frames over RPC
and holds each against its board outside the battery's box, x 99..124 of rows 1..10.
3.1's only presses are Back's taps.
3.2's tap is the owner's, on a scratch Claude Code session, and buzzes, so it waits for the owner's word.

## 1. The built-in layout

- [ ] 1.1 Note `mise run test`'s count of `ok` lines, 125 expected. Write `test/layout_builtin_test.c`, the design's three tests; then `keymap_key.h`, which `keymap.h` includes for its enum, `layout.h`, `layout_builtin.h` and `layout_builtin.c`, per the design. Check: `mise run test` fails at the missing `src/core/layout_builtin.c`, then prints 128 `ok` lines, expected; build, lint and clang-tidy exit 0.

## 2. The keymap

- [ ] 2.1 Give `test/keymap_test.c` its two layouts, its 31 openings and the design's three tests; then `keymap.h` and `keymap.c` their layout, and `app.c` its opening, per the design. Check: `mise run test` fails at `keymap_alloc`'s argument, then prints 131 `ok` lines, expected; build, lint and clang-tidy exit 0; the spec's two greps hold.
- [ ] 2.2 Write the architecture page's rows and lines, per the design. Check: docs-build exits 0; the page names every file of `git ls-files src` once.

## 3. On the device

- [ ] 3.1 Run `mise run launch`, then the walk, `walk.py walk`. Observe: a frame 0 cells from `D_Main`, and after Back's two taps one 0 cells from `D_main_battery`.
- [ ] 3.2 With frames logged by `walk.py log`, the owner taps Up once. Observe: a frame 0 cells from `D_sent_up`.

## 4. Close

- [ ] 4.1 Check: `mise run test`, build, lint, clang-tidy, docs-build, `mise exec -- prek run --all-files` and `mise exec -- openspec validate actions-from-the-layout --strict` exit 0; `git diff --name-only develop` lists the proposal's Impact and this change's files alone; `wc -w` holds the budgets.

## Workflow follow-up

- After `mise exec -- openspec archive actions-from-the-layout -y`, `git diff --numstat -- openspec/specs` prints `29 0` for `host-tests`,
  and `mise exec -- openspec validate --specs --strict` prints `Totals: 32 passed, 0 failed (32 items)`, each expected.
