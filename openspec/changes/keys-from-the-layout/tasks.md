# Tasks

Task 2.1's suite closes `host-tests`' `The built-in keys`;
3.1's `Answered with the action` and `Answered with nothing else`;
4.1's `Sent as handed` and `Not sent by the rest`, and its greps `Keys named by the layout alone` and `The platform hands the keys over`.
Standing as closed, by 2.1's and 4.1's suites together: `prompt-control`'s `The plain keys` and `Clear's keys`,
and `effort-control`'s `Effort high's keys` and `Effort max's keys`.
Build, lint, clang-tidy and docs-build are `mise run build`, `mise exec -- ufbt lint`, `mise run clang-tidy` and `mise run docs-build`.
Group 5 takes the device, unlocked on the cable, with the paired Mac in range.
5.1's only presses are Back's taps: `sent-probe/walk.py`, beside the repository, reads frames over RPC
and holds each against its board outside the battery's box, x 99..124 of rows 1..10.
5.2's hold is the owner's, on a scratch Claude Code session, and buzzes, so it waits for the owner's word.

## 1. The keys' headers

- [ ] 1.1 Note `mise run test`'s `ok` lines, 131 expected. Move `TransportKey` to `transport_key.h`, `TransportKeyNone` first, and write `key_sequence.h`, with `transport.h`'s include, `transport_hid.c`'s row, and the architecture page's two rows and `:16`, per the design. Check: the count stands; build, lint, clang-tidy and docs-build exit 0; the page names every file of `git ls-files src` once.

## 2. The cell

- [ ] 2.1 Give `test/layout_builtin_test.c` its `cells` and the design's two tests; then `layout.h` its `LayoutCell`, `layout_builtin.c` its keys, and `keymap.c` and both layouts of `test/keymap_test.c` their `cells`, per the design. Check: `mise run test` fails at `cells`, no field of `Layout`, then prints 133 `ok` lines, expected; build, lint and clang-tidy exit 0.

## 3. The keymap's answer

- [ ] 3.1 Give `test/keymap_test.c`'s other layout its keys and the design's three tests; then `keymap.h` and `keymap.c` their `keymap_action_keys`, per the design. Check: `mise run test` fails at undeclared `keymap_action_keys`, then prints 136 `ok` lines, expected; build, lint and clang-tidy exit 0.

## 4. The keys sent

- [ ] 4.1 Rewrite `test/actions_test.c` as the design lists; then give `actions_perform` its sequence, with `app.c`'s call, and part the comment between `actions.c` and `layout_builtin.c`, per the design. Check: `mise run test` fails at `actions_perform`'s third argument, then prints 130 `ok` lines, expected; build, lint and clang-tidy exit 0; the spec's two greps hold.
- [ ] 4.2 Write the architecture page's `actions` row and step 4, per the design. Check: docs-build exits 0; `internals-guide`'s `Files` and `Path` hold.

## 5. On the device

- [ ] 5.1 Run `mise run launch`, then `walk.py walk`. Observe: a frame 0 cells from `D_Main`, and after Back's two taps one 0 cells from `D_main_battery`.
- [ ] 5.2 The owner holds Down. Observe: Claude Code prints `Set effort level to max (this session only)`.

## 6. Close

- [ ] 6.1 Check: `mise run test`, build, lint, clang-tidy, docs-build, `mise exec -- prek run --all-files` and `mise exec -- openspec validate keys-from-the-layout --strict` exit 0; `git diff --name-only develop` lists the proposal's Impact and this change's files alone; `wc -w` holds the budgets.

## Workflow follow-up

- After `mise exec -- openspec archive keys-from-the-layout -y`, `git diff --numstat -- openspec/specs` prints `43 0` for `host-tests`,
  and `mise exec -- openspec validate --specs --strict` prints `Totals: 32 passed, 0 failed (32 items)`, each expected.
