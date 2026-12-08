# Tasks

Task 1.2's suites close `layout-actions`' `Next layout`, `layout-switch-state`'s `Pinned` and `host-tests`' two `Assigned`;
2.1's that spec's `Taken` and `A press before it`;
3.2's `layout-choice`'s six of the next file and `Listings ended`, with `host-tests`' `Every scenario pinned`;
4.1's grep `source-layers`' `Drawn with the copy held`; 4.2's the platform's two; 5.1's walk `layout-switch`'s two.
Every other scenario of the deltas stands on its suite or on a walk of `develop`'s.
Each step is `design.md`'s. Clean means `mise run build`, `mise exec -- ufbt lint` and `mise run clang-tidy` exit 0; docs-build is `mise run docs-build`.
Tasks 1.1 and 5.1 take the device, unlocked on the cable, the paired Mac in range, no `layout` folder on the card before or after;
the walk, `layout-probe/walk.py` beside the repository, holds Up alone, which under its files sends no key and does not buzz.

## 1. The action

- [ ] 1.1 Before any code, `mise run launch` and read the console's `free`. Check: `Free heap size` reads 32768 or more, five times a reader, the notes giving it with `Maximum heap block`; under it, stop for the owner.
- [ ] 1.2 Note `mise run test`'s `ok` lines, 209 expected. Add `test_the_next_layout_sends_nothing` and the action to the tests the design lists; then `ActionNextLayout`, its case in every `switch` and the reader's answer. Check: `mise run test` fails at `ActionNextLayout`, undeclared, then prints 210 `ok` lines, expected; clean.

## 2. The keymap

- [ ] 2.1 Add the keymap's two tests; then `keymap_set_layout`. Check: `mise run test` fails at `keymap_set_layout`, undeclared, then prints 212 `ok` lines, expected, 110 of them the keymap's; clean.

## 3. The choice

- [ ] 3.1 Give the choice's nine tests an instance; then `LayoutChoice`, its `_alloc` and `_free`, `layout_choice_first` on it, and `app.c`'s opening and free. Check: `mise run test` fails at `layout_choice_alloc`, undeclared, then prints 212 `ok` lines; clean; `host-tests`' grep of `layout_builtin` prints its two lines.
- [ ] 3.2 Add the choice's six tests of the next file; then `layout_choice_next`. Check: `mise run test` fails at `layout_choice_next`, undeclared, then prints 218 `ok` lines, expected, 15 of them the choice's; clean.
- [ ] 3.3 In `openspec/specs/layout-choice/spec.md`'s Purpose, write `opens with and moves to`, `and the next after it` after `reject`, and `three` for `two`; give `layout_choice`'s row of `docs/internals/architecture.md` the design's task. Check: `git diff` changes those alone; docs-build exits 0.

## 4. The move

- [ ] 4.1 Give `layout_folder_card.c` its two readers and `layout_folder.h` its comment, and have `screen.c` draw under its mutex. Check: clean; `mise run test` prints 218 `ok` lines; `source-layers`' grep prints its three lines, and `layout_reader_read` stands on one line of `layout_folder_card.c`.
- [ ] 4.2 Add `app_show_keymap` and `app_perform`'s move. Check: clean; the greps of `host-tests`' `The platform follows`, `layout-switch-state`'s `The platform hands it over` and `app-screen`'s `The platform hands them over` print as their scenarios say.
- [ ] 4.3 In `docs/internals/architecture.md`, have `app.c` ask `layout_choice.c` of the action after the buzz and hand `keymap.c` the layout it answers, and the draw callback draw under the mutex. Check: docs-build exits 0.

## 5. On the device

- [ ] 5.1 Give `layout-probe/walk.py` the design's walk; `mise run launch`, then run it and `walk.py reason`. Observe: each frame 0 cells from what its scenario gives; `top` shows the application's thread at 512 or more under `Stack Min`; the notes give the milliseconds from each hold to its frame.

## 6. Close

- [ ] 6.1 Check: clean; `mise run test`, docs-build, `mise exec -- prek run --all-files` and `mise exec -- openspec validate several-layouts --strict` exit 0; `git diff --name-only develop` lists the proposal's Impact and this change's files alone; `wc -w` holds the budgets.

## Workflow follow-up

- After `mise exec -- openspec archive several-layouts -y`,
  `git status --short -- openspec/specs` shows six specs changed and two added,
  and `mise exec -- openspec validate --specs --strict` totals 49 passed, 0 failed, each expected.
