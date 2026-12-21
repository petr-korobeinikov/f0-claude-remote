# Design

## Context

The code already does what the specs say; see `proposal.md` for why they are written.
The plan rests on the code at `3df5d48`,
on firmware 1.5.1's sources, where a half of a scenario is the firmware's,
and on what earlier changes saw on the device, kept in their archived tasks under tag `v0.4`.

## Goals / Non-Goals

**Goals:** every scenario closed by a host test, a line of code, a source or a check seen on the device.

**Non-Goals:** new behavior, new tests, and what other specs hold:

| Rule | Spec |
| --- | --- |
| Back's hold during a dictation; how a dictation runs | `dictating` |
| How a cell's keys go, and that the device does not learn what became of them | `key-sending` |
| Back's tap and the options | `option-changing`, change 5 |
| No vibration at exiting; the backlight given back | `action-confirming` and `display-lighting`, change 6 |
| How a label shows | `cell-labeling`, change 7 |
| When the built-in layout is in use, and where its name shows | `layout-choosing` and `layout-switching`, change 9 |

## Decisions

- **No device walk**, over repeating the checks: the rules are pinned by host tests, and the Bluetooth, USB and dolphin calls are the ones the archived checks saw.
- **`built-in-layout` names its keys**, over pointing at `src/core/layout_builtin.c`: the user's `keybindings.json` binds these chords, so they are a contract, as Ctrl+Q is in `dictating`.
- **Each command's chord has a scenario**, over one for the three: each is a binding of its own, and effort max's has a trap, as a chord that ends in Ctrl+Q starts a recording.
- **`Released before the long press` has a scenario**, over leaving it to `button-pressing`: that spec exempts Back's hold from its rule, so the bound belongs with the exemption.

### What closes each scenario

No rule moves: what exits the app, which keys a cell has and what is a deed are the core's,
in `src/core/keymap.c`, `layout_builtin.c` and `deed.c` beside it,
and the host tests reach them through `Keymap`, `layout_builtin` and `deed_earned`.
Giving back Bluetooth and USB, the answer to a close and the deed's XP are platform-specific code,
since only the firmware's calls do them;
the seams are `ActionExit` and `Deed`.

Tests marked `k` are in `test/keymap_test.c`, `b` in `test/layout_builtin_test.c`,
`d` in `test/deed_test.c`, `a` in `test/actions_test.c`, `r` in `test/layout_reader_test.c`.
`ble` is [ble-transport](https://github.com/petr-korobeinikov/f0-claude-remote/blob/v0.4/openspec/changes/archive/2026-11-04-ble-transport/tasks.md),
`usb` [usb-transport](https://github.com/petr-korobeinikov/f0-claude-remote/blob/v0.4/openspec/changes/archive/2026-11-09-usb-transport/tasks.md),
`deeds` [dolphin-deeds](https://github.com/petr-korobeinikov/f0-claude-remote/blob/v0.4/openspec/changes/archive/2026-11-08-dolphin-deeds/tasks.md),
each with its task;
[`bt.c`](https://github.com/flipperdevices/flipperzero-firmware/blob/1.5.1/applications/services/bt/bt_service/bt.c),
[`event_loop.c`](https://github.com/flipperdevices/flipperzero-firmware/blob/1.5.1/furi/core/event_loop.c),
[`dolphin_deed.c`](https://github.com/flipperdevices/flipperzero-firmware/blob/1.5.1/applications/services/dolphin/helpers/dolphin_deed.c)
and [`dolphin_state.c`](https://github.com/flipperdevices/flipperzero-firmware/blob/1.5.1/applications/services/dolphin/helpers/dolphin_state.c) are firmware 1.5.1's.

| Scenario | Closed by |
| --- | --- |
| `Held` | k `test_hold_acts`, `test_no_link_acts_only_on_held_back_or_right`, `test_voice_cut_acts_only_on_held_back`, `test_options_act_only_on_held_back`, `test_notice_acts_only_on_held_back`; a `test_none_and_exit_send_nothing`; `app.c:131-133` ends the loop |
| `Held through a change of screen` | k `test_back_held_through_drop_exits`, `test_stopped_back_hold_exits`, `test_buttons_act_again_after_voice` |
| `Released before the long press` | k `test_tap_on_back_opens_the_options`, `test_tap_on_back_closes_the_options`, `test_tap_on_back_opens_nothing_elsewhere`, `test_notice_acts_only_on_held_back`, `test_stopped_ignores_every_other_event` |
| `Pressed` | k `test_stopped_back_press_exits`; `keymap.c:196-198` returns before a wait can begin; a `test_none_and_exit_send_nothing` |
| `On Bluetooth` | `transport_bluetooth.c:54-63`; `bt.c:395-413` starts the device's own Bluetooth, and lets devices connect only with the setting on; ble 4.7, struck, saw the desktop's Bluetooth mark |
| `On USB` | `transport_usb.c:29`, `:39-45`; usb 6.4 |
| `A launch over a running copy` | `event_loop.c:35-47` ends the loop at the firmware's request, `app.c:185-192`, `:263-266` answer it once the loop has ended; ble 3.2 |
| `An arrow`, `Enter` | b `test_taps_are_sent_actions`, `test_taps_send_one_key`; a `test_a_sent_action_sends_one_keystroke_handed`; k `test_tap_and_hold_answer_their_cells_keys`; `transport_hid.c:15-57`, the keys' codes |
| `Esc`, `Effort high`, `Effort max`, `Clear` | b `test_holds_are_sent_actions_and_voice`, `test_holds_send_their_keys`; a `test_a_sent_action_sends_one_keystroke_handed`, `test_a_sent_action_sends_two_keystrokes_in_order`; k and the codes as above |
| `A non-Latin keyboard layout` | `layout_builtin.c:21`, `:32`, `:43`: fixed keys, and the app reads nothing of the computer's keyboard layout |
| `Dictating` | b `test_taps_are_sent_actions`, `test_holds_are_sent_actions_and_voice`; k `test_hold_ok_turns_voice_on` |
| `Named` | b `test_the_built_in_name` |
| `Labeled` | b `test_taps_show_a_mark_alone`, `test_holds_show_their_labels` |
| `Dictation` | d `test_voice_start_earns_a_dictation`; `app.c:104-108`; deeds 4.2 |
| `Clear` (XP) | d `test_a_sent_action_that_clears_earns_a_clear`; b `test_left_hold_alone_clears`; `app.c:46-49` with `dolphin_deed.c:43-44`, 1 XP and 10; deeds 4.2 |
| `A layout file's chord for /clear` | r `test_the_clear_chord`; d `test_a_sent_action_that_does_not_clear_earns_nothing` |
| `No XP from the firmware` | `dolphin_state.c:135-145`; `app.c:100-108` reads no answer; `view_state.h:16-38` holds no XP |
| `Every other action` | d `test_the_rest_earn_nothing`, `test_a_sent_action_that_does_not_clear_earns_nothing`; `app.c:107`, the one call; deeds 4.1 for the opening |
| `No link` | k `test_no_link_acts_only_on_held_back_or_right`, `test_voice_cut_acts_only_on_held_back`, `test_options_act_only_on_held_back`, `test_notice_acts_only_on_held_back`, `test_tap_ok_ends_the_notice`, the `test_stopped_*`; d `test_the_rest_earn_nothing` |

## Risks / Trade-offs

- [After exiting, a phone connecting, the keyboard gone from the computer, the setting off and the stopped screen were never seen on the device] → they rest on `bt.c:395-413`.
- [A close asked while `Verify code` waits hangs until the answer, and the launch fails: `gap.c:127`, `:265`, `:517`; ble 4.1 saw it with the dialog hidden behind the Apps browser] → the scenario excludes it.
- [A close asked before the event loop starts, as the app opens, is refused: `app.c:234-236`, `:264`] → a second launch succeeds.
- [A launch from the Apps menu brings XP too] → the firmware gives it to every app, `loader_applications.c:130`; `Every other action` speaks of the app's own deeds.
