# Tasks

## 1. Docs

- [x] 1.1 Write the proposal's five terms into `docs/domain.md` word for word, each with an anchor: Press under Buttons after Long press, Block under Assignments after Layout file, Frame and Plate under Screens after Ring, Binding block under Keys after Chord, linking `https://code.claude.com/docs/en/keybindings`; check: `mise run docs:build` exits 0.
- [x] 1.2 In `docs/guide/using-the-remote.md`, `docs/guide/usb.md`, write a tap for `a press` that means one, `outline` for a tap's or the cursor's `frame`, `white on black` or `black` for a hold's `black plate`; check: `rg -n -w 'black plate|thin frame|the frame to|framed' docs` prints nothing.
- [x] 1.3 Write `binding block` for `keybindings.json`'s `block` in `docs/quick-start.md`, `docs/guide/claude-code-setup.md`, `docs/guide/layouts.md`, and reword `blocks pairing` in `docs/internals/bluetooth.md` as `internals-guide` says; check: `rg -n -w 'blocks pairing|Chat. block|Add this block|take one block' docs` prints nothing.
  Implementing found the binding block called `the block` in `claude-code-setup.md`'s description and close, `layouts.md` twice and `docs/guide/troubleshooting.md`: reworded.
- [x] 1.4 Write keys sent `down` and `up` for keys pressed and released in `docs/internals/architecture.md`, `docs/internals/bluetooth.md`, `docs/internals/keys-in-claude-code.md`, `docs/development/host-tests.md`; check: `rg -n -iw 'pressed key|presses and releases|first press arms|each press and release' docs` prints nothing.
- [x] 1.5 Write `click`, `choose` or `push` for the Mac's, Flipper Mobile App's, Flipper Lab's, CLion's and the debug board's buttons in `docs/quick-start.md`, `docs/guide/{installation,pairing}.md`, `docs/development/{debugging,debug-probe}.md`, as the proposal says; check: `rg -n -iw 'press (Install|Update|Connect|Resume|Stop|SAVE|RESET|🗑)' docs` prints nothing, and `mise run docs:build` exits 0.

## 2. Code

- [x] 2.1 Through CLion's rename, `view_plate_draw_outline` becomes `view_plate_draw_cleared_outline`, then `view_plate_draw_frame` becomes `view_plate_draw_outline` and `view_rectangle_draw_rframe` `view_rectangle_draw_outline`; check: `mise run build` and `mise run test` exit 0, 258 tests as before.
- [x] 2.2 Rename to `outline` the locals and the parameter named `frame` in `src/ui/view_{rectangle,plate,options,ok_button}.{h,c}`, and write `outline` for `frame` in `view_options.c`'s two comments; check: `rg -n -w 'frame|view_rectangle_draw_rframe|view_plate_draw_frame' src test` prints only `src/platform/screen.c`'s four frames drawn, `mise run build` exits 0.
  CLion's MCP server offers no rename: 2.1 to 2.3 renamed by whole-word replacement, proved by `mise run build`, 258 tests and the checks' `rg`.
- [x] 2.3 Through CLion's rename, `test/`, outside the compile commands, by hand: `transport_press` and `transport_release` become `transport_key_down` and `transport_key_up`, so do `TransportLink`'s and each link's; `TransportFakeEvent.pressed` and its parameters `down`; `actions_tap` `actions_send_keystrokes`; `test_a_sent_action_taps_*` `test_a_sent_action_sends_*_keystroke*`, `test_voice_stop_releases_ctrl_q` `test_voice_stop_sends_ctrl_q_up`; check: `rg -n -w 'press|release|pressed|transport_(\w+_)?(press|release)|actions_tap|taps_\w+' src/platform/transport_* src/core/actions.c src/core/transport.h test/actions_test.c test/transport_fake.*` prints nothing, 258 tests pass.

## 3. Integration

- [x] 3.1 In a copy of the repository, run `openspec archive press-frame-plate-block-terms -y`; check there: `openspec validate --specs --strict` passes 57 of 57, as before, and `rg -n -w 'black plate|thin frame|cursor.s frame|element.s frame|in a frame|short press|Short press|press and read|presses Ctrl|press Ctrl|press and release|presses and releases|blocks pairing|keybindings.json. block|s block binds' openspec/specs` prints nothing.
  57 of 57 after; the rg prints nothing.
- [x] 3.2 Run `mise exec -- prek run --all-files` and `mise run test`; check: both exit 0, 258 tests as before, and `git diff --stat src test` shows only the files the proposal names.
  Both exit 0; 258 tests, the four renamed among them.

## Workflow follow-up

- Run `openspec-verify-change`, then `openspec-archive-change` with its sync, inside this change's commit on `feature/update-copier-f0`.
