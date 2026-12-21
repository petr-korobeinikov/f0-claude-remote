# Design

## Context

The code already does what the specs say; see `proposal.md` for why they are written.
The plan rests on the code at `502ae24`,
on firmware 1.5.1's sources, where a half of a scenario is the firmware's,
and on what earlier changes saw on the device, kept in their archived tasks under tag `v0.4`.

## Goals / Non-Goals

**Goals:** every scenario closed by a host test, a line of code, a source or a check seen on the device.

**Non-Goals:** new behavior, new tests, and what other specs hold:

| Rule | Spec |
| --- | --- |
| A press on the stopped screen; the wait under the voice-cut screen | `link-awaiting` |
| Back's hold, from whichever screen its press was made | `app-leaving`, change 4 |
| Which cells the built-in layout has | `built-in-layout`, change 4 |
| XP, the vibration, the flash and `Sent:` | `xp-earning`, change 4; `action-confirming`, change 6 |
| Voice on a hold only; which keys a file can name | `action-assigning`, change 8 |
| What the next layout does | `layout-switching`, change 9 |

## Decisions

- **No device walk**, over repeating the checks: the rules are pinned by host tests, and the Bluetooth and USB calls are the ones the archived checks saw.
- **`Keys after the drop` has a scenario**, over saying that Ctrl+Q is released at the drop: with no link the release reaches nobody, and what the user would meet is Ctrl+Q going out with the next key.
- **The options and the notice have a scenario of their own**, over `The screen changed` alone: there the link moves and the screen stays.
- **`Another screen` covers no link, the options, the notice and voice**, over `No link` alone: the rule is the main screen's, whatever took its place.

### Terms

| Term | Definition in `docs/domain.md` | Section |
| --- | --- | --- |
| Voice `#voice` | The action that dictates into Claude Code's prompt. | Buttons, changed |
| Dictation `#dictation` | One run of voice, from its start to its end. | Buttons, changed |
| Layout in use `#layout-in-use` | The layout whose cells the buttons have at a moment. | Assignments, new, after Layout file |
| Voice screen `#voice-screen` | The screen that tells a dictation is under way. | Screens, new, after Stopped screen |
| Voice-cut screen `#voice-cut-screen` | The screen that tells a lost link has ended a dictation. | Screens, new, after Voice screen |

### What closes each scenario

No rule moves: taps, holds, voice and the keystrokes' order are the core's,
in `src/core/keymap.c` and `src/core/actions.c`,
and the host tests reach them through `Keymap` and a fake `transport`.
Turning a key into its code is platform-specific,
since only the firmware's Bluetooth and USB calls send it; its seam is `transport.h`.

Tests are in `test/keymap_test.c`, but for the ones marked `actions`, in `test/actions_test.c`.
`ble` is [ble-transport](https://github.com/petr-korobeinikov/f0-claude-remote/blob/v0.4/openspec/changes/archive/2026-11-04-ble-transport/tasks.md),
`remote` [remote-actions](https://github.com/petr-korobeinikov/f0-claude-remote/blob/v0.4/openspec/changes/archive/2026-11-04-remote-actions/tasks.md),
`gesture` [same-screen-gesture](https://github.com/petr-korobeinikov/f0-claude-remote/blob/v0.4/openspec/changes/archive/2026-11-11-same-screen-gesture/tasks.md),
`usb` [usb-transport](https://github.com/petr-korobeinikov/f0-claude-remote/blob/v0.4/openspec/changes/archive/2026-11-09-usb-transport/tasks.md),
each with its task;
[`input.c`](https://github.com/flipperdevices/flipperzero-firmware/blob/1.5.1/applications/services/input/input.c),
[`hid_profile.c`](https://github.com/flipperdevices/flipperzero-firmware/blob/1.5.1/lib/ble_profile/extra_profiles/hid_profile.c)
and [`furi_hal_usb_hid.c`](https://github.com/flipperdevices/flipperzero-firmware/blob/1.5.1/targets/f7/furi_hal/furi_hal_usb_hid.c) are firmware 1.5.1's.

| Scenario | Closed by |
| --- | --- |
| `Tap` | `test_tap_acts`, `test_tap_and_hold_answer_their_own_cell`; `input.c:146-149` tells a tap only where no long press came |
| `Hold` | `test_hold_acts`, `test_repeat_never_acts`, `test_release_without_voice_does_nothing`; `input.c:43-49` tells one long press, then repeats |
| `Before a release or a long press` | `test_press_never_acts` |
| `A layout in use` | `test_tap_and_hold_answer_the_layout_handed`, `test_tap_and_hold_answer_their_cells_keys`, `test_layout_set_is_the_one_answered` |
| `Unassigned` | `test_tap_and_hold_given_nothing_answer_nothing`; `app.c:147` does nothing for no action |
| `Back` | `test_back_stays_the_keymaps_in_any_layout`, `test_nothing_else_answers_keys` |
| `Another screen` | `test_no_link_acts_only_on_held_back_or_right`, `test_voice_ignores_every_other_event`, `test_options_act_only_on_held_back`, `test_notice_acts_only_on_held_back`, `test_buttons_act_after_link_returns`; ble 4.4 |
| `The screen changed` | `test_tap_through_link_return_does_nothing`, `test_press_never_crosses_an_overlay`, `test_started_over_on_a_cable_sends_nothing`, `test_back_tap_begun_elsewhere_opens_nothing`; gesture 3.1 |
| `The link changed under a screen` | `test_tap_through_a_drop_on_the_options_does_nothing`, `test_notice_acts_only_on_held_back` |
| `The layout changed` | `test_press_before_a_layout_set_never_acts` for the hold; `keymap.c:244-246` treats a tap alike |
| `The same screen` | `test_tap_acts`, `test_hold_acts`, whose press ends the legend, `test_press_on_the_main_screen_ends_the_legend`; `keymap.c:67-89`, `:302-306`: presses are forgotten there alone |
| `One key` | `test_a_sent_action_sends_one_keystroke_handed` (actions) |
| `Several keys` | `test_a_sent_action_sends_two_keystrokes_in_order`, `test_a_sent_action_sends_three_keystrokes_in_order` (actions); Ctrl goes with its letter, `transport_hid.c:22-47`, `hid_profile.c:188-227`, `furi_hal_usb_hid.c:292-312`; usb 6.2 |
| `Nothing takes the keys` | `transport.h:7-9` answers nothing, so `app.c:100-123` has nothing to tell by |
| `Held` | `test_hold_ok_turns_voice_on`, `test_voice_ends_on_its_buttons_release`; `test_voice_start_leaves_ctrl_q_down` (actions); remote 4.1 |
| `Released` | `test_release_ok_stops_voice_once`; `test_voice_stop_sends_ctrl_q_up` (actions); `input.c:146-149` tells no tap after a long press |
| `Another button`, `Back held` | `test_voice_ignores_every_other_event`, `test_voice_ignores_every_event_but_its_buttons_release` |
| `Listening` | `test_voice_key_answers_its_button`; `view.c:63-65`, `view_voice.c:23-43`, `view_voice_key.c:10-36` |
| `The drop` | `test_link_down_cuts_voice`, `test_voice_key_answers_its_button`; `view.c:70-73`, `view_no_link.c:50-58`, `:82-95`; ble 4.5 |
| `Keys after the drop` | `test_cut_answers_voice_stop_once`; `test_voice_stop_sends_ctrl_q_up` (actions); `hid_profile.c:208-227` and `furi_hal_usb_hid.c:303-312` clear the key with no link too |
| `Released after the drop` | `test_release_ok_after_cut_stops_nothing`, `test_voice_cut_ends_on_its_buttons_release`; ble 4.5 |
| `On the voice-cut screen` | `test_voice_cut_acts_only_on_held_back`, `test_right_held_elsewhere_takes_no_usb` |
| `Still held when the link returns` | `test_link_up_ends_voice_cut`, `test_link_up_after_cut_answers_none`, `test_release_ok_after_link_returned_stops_nothing`; ble 4.5 |
| `Held again` | `test_hold_ok_after_cut_starts_voice_again`, `test_voice_ignores_every_event_but_its_buttons_release`; ble 4.5 |

## Risks / Trade-offs

- [`The same screen` has no test for the options or for `Sent:`] → there it rests on the two places cited above.
- [`Keys after the drop` was never seen on the device] → it rests on the firmware's sources cited above.
