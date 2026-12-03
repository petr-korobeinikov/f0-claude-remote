# Tasks

Task 1.1's greps close `app-screen`'s `No action read` and `No box of the flash's own`;
2.1 `The ring`, and 2.2 `A label and a flash of each shape`.
Standing as closed, each seen again in 1.1: `The layout the keymap holds`, on the keymap's suite,
and `Named by the layout alone` and `The platform hands them over`, on lines the change leaves.
`app-screen`'s `The long flash`, `The short flash` and `Only the half that acted flashes` stand on 2.2's four presses,
and for the other five actions on 2.1's frames (`design.md`, Test seams).
The change holds no rule of the core, so no task opens with a failing test:
1.1 opens with what the two greps print on `develop`.
Build, lint, clang-tidy and docs-build are `mise run build`, `mise exec -- ufbt lint`, `mise run clang-tidy` and `mise run docs-build`.
Group 2 takes the device, unlocked on the cable, with the paired Mac in range:
`sent-probe/walk.py`, beside the repository, reads frames over RPC
and holds each against its board outside the battery's box, x 99..124 of rows 1..10.
2.1's only presses are Back's taps.
2.2's presses are the owner's, on a scratch Claude Code session, and buzz, so it waits for the owner's word.

## 1. The halves

- [x] 1.1 Note `mise run test`'s `ok` lines, 134 expected, and what the two greps print, `src/ui/view_main.c:15` and `:9` expected. Give `view_main.c` its types, plates and components, per the design. Check: 134 `ok` lines; the two greps print nothing and `:1`, the delta's other three as their scenarios say; build, lint and clang-tidy exit 0.
  Before: 134 `ok`, `:15`, `:9`; after: 134 `ok`, nothing, `:1`; `Named by the layout alone` `:7`, `app.c` two lines.

## 2. On the device

- [x] 2.1 Run `mise run launch`, then `walk.py walk`. Observe: a frame 0 cells from `D_Main`, and after Back's two taps one 0 cells from `D_main_battery`.
  `launched` 0 cells from `D_Main`, `main-battery` 0 from `D_main_battery`.
- [x] 2.2 With frames logged by `walk.py log flash up enter max esc`, the owner taps Up, taps OK, holds Down and holds Right. Observe: per press its `D_sent_*`, then the same with its flash gone, each 0 cells apart; no frame logged `UNKNOWN`; `D_main_battery` last.
  Each board then its flash gone, 83, 383, 380 and 379 ms apart; three voice runs of OK's hold before them, each a known board.

## 3. Close

- [x] 3.1 Check: `mise run test`, build, lint, clang-tidy, docs-build, `mise exec -- prek run --all-files` and `mise exec -- openspec validate flash-from-the-layout --strict` exit 0; `git status --short` lists `src/ui/view_main.c` and this change's files alone; `wc -w` holds the budgets.
  All exit 0, 134 `ok`; `wc -w`: proposal 587, design 876, spec 456, tasks 484 with the notes.

## Workflow follow-up

- After `mise exec -- openspec archive flash-from-the-layout -y`, `git diff --numstat -- openspec/specs` prints `11 5` for `app-screen`,
  and `mise exec -- openspec validate --specs --strict` prints `Totals: 32 passed, 0 failed (32 items)`, each expected.
