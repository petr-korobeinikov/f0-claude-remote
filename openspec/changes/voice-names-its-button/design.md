# Design

## Context

See `proposal.md`, Why.
The button is answered in the core, crosses in the platform and is drawn in the UI, as every field of `ViewState` is.

| Fact | Where |
|---|---|
| 1. The keymap keeps voice's button in `voice_key`, opening as `keymap_no_voice_key` (`KeymapKeyMAX`), set at the hold that starts voice and never reset | `keymap.c:14`, `:25`, `:114`, `:164` |
| 2. Voice is entered only from that hold, Back's aside, and the cut only from voice | `keymap.c:157-166`, `:220-222` |
| 3. The voice board draws `Release OK to stop` at (39, 48), the cut its hint through `view_draw_no_link` at baseline 41 | `src/ui/view.c:40-50`, `:52-58`, `:106` |
| 4. A label's picture drops onto a line of 7 rows by a rule `Sent:` and the ring share | `src/ui/view_main.c:93-114` |
| 5. The arrow boards: `Release` (39, 48), `I_down` (73, 43), `to stop` (83, 48); `Voice stopped: release` (13, 41), `I_down` (107, 36); `noteVoiceKey` gives the arrows' rule | canvas `1796307233-ca50` |
| 6. `app.c` writes each answer of the keymap into the state | `src/platform/app.c:72-81` |

## Goals / Non-Goals

**Goals:** the specs', with every frame of voice on OK's hold, and every other board, as it is.

**Non-Goals:** Back, whose hold never starts voice (fact 2); every line naming OK outside the two requirements (`proposal.md`).

## Decisions

- **`keymap_voice_key` answers the field as it stands,** not `KeymapKeyMAX` outside the two modes:
  the view reads it in them alone, where fact 2 makes it a button,
  and a second rule for the other modes would pin nothing a frame shows.
- **`ViewState` gains `KeymapKey voice_key`,** not the arrow's picture: which picture names a button is the UI's.
- **`view.c` holds `view_voice_arrows`, a `const Icon*` table by `KeymapKey`, its OK and Back rows left `NULL`,** not a `switch`:
  `KeymapKey` has a `…MAX` and indexes tables (`layout.h`), so the config forbids a `switch` over it.
  `NULL` means the word: OK's strings stay whole (`proposal.md`).
- **`src/ui/view_line.c` places a picture and a text on a line of the small font, given the line's top,** not by baseline:
  the ring's points are tops (`view_main.c`'s plates), and by baseline every one of them would move.
  It holds `view_line_rows`, 7, and fact 4's rule, which leaves `view_main.c` with its comment;
  `view_main_draw_label` calls `view_line_draw_mark` and `view_line_draw_str`.
- **Each hint is drawn through `view_line` by its line's top, one `static const` per line,** not a baseline beside a top:
  `view_voice_hint_top`, 41, for the voice hint, OK's whole string too;
  `view_no_link_hint_top`, 34, for `view_draw_no_link`'s hint, `Keys are not sent` too, and the cut's arrow,
  so the text and its arrow cannot part.
  The arrow stands at x 73 on the voice board, `to stop` `view_hint_gap`, 3 (`noteVoiceKey`), past its width;
  the cut's text at x 13 for an arrow and 11 for OK, its arrow at x 107.

`src/core/keymap.h` declares `KeymapKey keymap_voice_key(const Keymap* keymap);`, after `keymap_mode`;
`keymap.c` answers `keymap->voice_key`.
`src/ui/view_line.h` declares `view_line_draw_mark(Canvas*, int32_t x, int32_t top, const Icon* mark)`
and `view_line_draw_str(Canvas*, int32_t x, int32_t top, const char* str)`.
`view.c`: `view_draw_voice(Canvas*, Link, KeymapKey)` ends in the hint;
`view_draw_voice_cut(Canvas*, Link, KeymapKey)` takes `ModeVoiceCut`'s line.
`app_follow_keymap` sets `state->voice_key` after `state->mode`.

The tests:

- `test/keymap_test.c` gains `test_voice_key_answers_its_button`, beside `test_voice_ends_on_its_buttons_release` (`:329`):
  for Up and Down, each held on a keymap of `keymap_test_alloc_voice_layout`,
  and for OK, held by `keymap_test_alloc_voice` on the layout shaped as the built-in one (`:59-64`),
  the hold enters `ModeVoice` with `keymap_voice_key` that button,
  and the link's drop enters `ModeVoiceCut` with it still.
  Its red: the suite does not build, `keymap_voice_key` undeclared under `-Werror`.
- The UI has no suite (`config.yaml`, apply guidance). Frames are read over RPC from temporary builds,
  each with a first line in `view_draw` drawing one board and returning,
  for the five buttons and both boards on Bluetooth, and Down's on USB's mark, by `canvas-check/voice.py` beside the repository:
  OK's against `D_voice` and `D_disc_voice`, Down's against the four `_down_icon` boards,
  and Up's, Left's and Right's against those with fact 4's arrow in Down's place and, on the voice board, `to stop` moved by the width's difference.
- `view_line`'s extraction is read off the device by `sent-probe/walk.py walk`: `D_Main`, then `D_main_battery`.

## Risks / Trade-offs

- `view_voice_arrows[KeymapKeyMAX]` would read past the table → the view reads `voice_key` in the two modes alone; the suite pins the button in both.
- RPC has no console on USB → USB's frames are drawn by the temporary line with `LinkUsb` on a device on Bluetooth, as `options-screen` staged `main-usb.png`.
