# Tasks

Task 1.1 closes `host-tests`' `Its button answered`, 2.3 its `The platform hands it over`;
3.2 closes six of `app-screen`'s nine voice scenarios;
`Voice off`, `OK released` and `The link returns with OK still down` stand as closed, as the lines that leave the two modes do not change.
Build, lint and clang-tidy are `mise run build`, `mise exec -- ufbt lint` and `mise run clang-tidy`.
Group 3 takes the device on the cable, the app on Bluetooth, with no press;
`canvas-check/`, `usb-probe/` and `sent-probe/` are beside the repository.

## 1. The core

- [x] 1.1 Note `mise run test`'s `ok` lines, 139 expected. Give `test/keymap_test.c` `test_voice_key_answers_its_button`, on Up, Down and OK, per the design; then `keymap.h` and `keymap.c` `keymap_voice_key`. Check: the suite first fails to build at `keymap_voice_key`, then `mise run test` prints 140 `ok` lines, 103 the keymap's, expected; build, lint and clang-tidy exit 0.
  139 `ok` before; red on `keymap_voice_key` undeclared; then 140, 103 the keymap's.

## 2. The UI

- [x] 2.1 Add `src/ui/view_line.h` and `view_line.c` per the design, and have `view_main_draw_label` call them, `view_main_label_rows` and the drop's comment leaving `view_main.c`. Check: build, lint and clang-tidy exit 0; after `mise run launch`, `sent-probe/walk.py walk` reads `D_Main`, then `D_main_battery`, each 0 cells apart.
  `walk.py walk`: `launched` 0 cells from `D_Main`, `main-battery` 0 from `D_main_battery`.
- [x] 2.2 Give `ViewState` `voice_key`, and `view.c` `view_voice_arrows`, the voice board's hint and `view_draw_voice_cut`, per the design. Check: build, lint and clang-tidy exit 0; `git grep -n Action -- src/ui` prints nothing, as on `develop`.
- [x] 2.3 Have `app_follow_keymap` set `state->voice_key`. Check: the spec's grep prints that one line; build exits 0.

## 3. On the device

- [x] 3.1 Save `D_voice`, `D_disc_voice` and the four `_down_icon` boards, Bluetooth's and USB's, from canvas `1796307233-ca50` to `canvas-check/1796307233-ca50/`; write `canvas-check/voice.py`, which reads one frame over RPC, as `usb-probe/probe.py` does, and compares it to the board the design names for a button and a board. Check: each saved board's sha256 equals `list_files`'.
  Six boards, each sha256 equal to `list_files`' at `1796307233-ca50`; `voice.py self` rebuilds Down's four from themselves 0 cells apart.
- [x] 3.2 For each of the five buttons and both boards, and for Down's two on USB's mark, add the design's temporary first line to `view_draw`, `mise run launch`, run `voice.py`. Check: all twelve frames 0 cells apart; then `git diff -- src/ui/view.c` shows no temporary line.
  Twelve frames, each 0 cells apart; the device left on this change's real build.

## 4. Docs

- [x] 4.1 In `docs/internals/architecture.md`, add `view_line`'s row to the unit table, after `view_plate`'s: `Places a picture or a text on a line of the small font`; name voice's button among what `app.c` writes into the `ViewState` (`:67`). Check: `mise run docs-build` exits 0.

## 5. Close

- [x] 5.1 Check: `mise run test`, build, lint, clang-tidy, `mise exec -- prek run --all-files` and `mise exec -- openspec validate voice-names-its-button --strict` exit 0; `git status --short` lists the proposal's files and this change's alone; `wc -w` holds the budgets.

## Workflow follow-up

- After `mise exec -- openspec archive voice-names-its-button -y`,
  `mise exec -- openspec validate --specs --strict` prints `Totals: 32 passed, 0 failed (32 items)`, expected.
