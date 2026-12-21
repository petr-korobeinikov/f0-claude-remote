# Design

## Context

The code already does what the specs say; see `proposal.md` for why they are written.
The plan rests on the code at `b8bfa98`,
on firmware 1.5.1's sources, where a half of a scenario is the firmware's,
and on what earlier changes saw on the device, kept in their archived tasks.

## Goals / Non-Goals

**Goals:** every scenario closed by a host test, a line of code, a source or a check seen on the device.

**Non-Goals:** new behavior, new tests, and what other specs hold:

| Rule | Spec |
| --- | --- |
| Keys count as sent whatever the computer does with them | `key-sending` |
| The rows of `Vibration` and `Backlight`, and their first values | `option-changing` |
| When the app gives up and starts over | `link-awaiting` |
| XP for an action | `xp-earning` |
| A label on the ring, and the legend | `cell-labeling`, change 7 |
| A change of the layout ends the flash and `Sent:`; `No next layout` | `layout-switching`, change 9 |

## Decisions

- **No device walk**, over repeating the checks: the calls to the firmware for the vibration and the backlight are the ones the archived checks saw, and the rules above them are pinned by host tests.
- **The flash's and `Sent:`'s times stay out, their order goes in**, over 100, 400 and 3,000 ms in the spec: the times are named in `src/core/feedback.c`, and what the user sees is that quick taps flash apart and the label outlasts the flash.
- **`Silenced by the device` has a scenario of its own**, over a clause of `Vibration` `Off`: its cause is the device's, and the row still reads `On`.
- **`Given up` names no button down**, over leaving it out: the firmware lights the display on every event of a button, a held one's repeats included (`input.c:47-49`), so a button held through the end of the wait lights it again.
- **`Given up` names no pairing waiting**, over leaving it out: the firmware holds its Bluetooth lock while `Verify code` is open (`gap.c:127`, `:260-267`), so the app, which stops advertising first (`app.c:147-151`), puts the light out only after the answer.

### Terms

Both go into `docs/domain.md`, under Screens, after Half:

| Term | Definition |
| --- | --- |
| Flash | A moment for which a half stands out on the ring. |
| Backlight | The light of the device's display. |

### What closes each scenario

No rule moves: what flashes, vibrates and is named, and what light a screen has, are the core's, in `src/core/feedback.c` and `display.c`.
The vibration, the light and the timers are platform-specific code, since only the firmware's calls give them;
the seams are `feedback_*`'s answers and `DisplayLight`.

Tests marked `f` are in `test/feedback_test.c`, `d` in `test/display_test.c`, `k` in `test/keymap_test.c`.
`sent` is [sent-in-the-status-row](https://github.com/petr-korobeinikov/f0-claude-remote/blob/e8c5645f0b786e29987d6fcad5a293f8b7dc0609/openspec/changes/archive/2026-11-15-sent-in-the-status-row/tasks.md),
`screen` [options-screen](https://github.com/petr-korobeinikov/f0-claude-remote/blob/v0.4/openspec/changes/archive/2026-11-14-options-screen/tasks.md),
`light` [options-backlight](https://github.com/petr-korobeinikov/f0-claude-remote/blob/v0.4/openspec/changes/archive/2026-11-15-options-backlight/tasks.md),
`mode` [backlight-from-the-mode](https://github.com/petr-korobeinikov/f0-claude-remote/blob/v0.4/openspec/changes/archive/2026-11-13-backlight-from-the-mode/tasks.md),
each with its task;
[`notification_app.c`](https://github.com/flipperdevices/flipperzero-firmware/blob/1.5.1/applications/services/notification/notification_app.c),
[`input.c`](https://github.com/flipperdevices/flipperzero-firmware/blob/1.5.1/applications/services/input/input.c)
and [`gap.c`](https://github.com/flipperdevices/flipperzero-firmware/blob/1.5.1/targets/f7/ble_glue/gap.c) are firmware 1.5.1's.

| Scenario | Closed by |
| --- | --- |
| `Keys sent` | f `test_other_keys_flash_for_400_ms`, `test_what_flashes_stays_named_for_3_s`; `screen.c:120-131`, one frame; sent 3.1 |
| `A lone arrow or page key` | f `test_an_arrow_alone_flashes_for_100_ms`, `test_a_page_key_alone_flashes_for_100_ms`; sent 3.2 |
| `A text the ring leaves out` | `view_main.c:164-169` draws the whole label, `view_ok_button.c:74-92` the mark alone |
| `A label too long` | `view_main.c:13-20`, `view_label.c:44-60` |
| `No label` | `layout_reader.c:169-179`; `view.c:36-37`; `view_label.c:44-78` |
| `Sent again` | `screen.c:56-63`, `:127-134`; sent 3.1, 3.2 |
| `A dictation starts` | f `test_the_rest_do_not_flash`, `test_the_rest_are_not_named`; `screen.c:127-133` |
| `Nothing sent` | k `test_tap_and_hold_given_nothing_answer_nothing`; `app.c:147-149` |
| `Away from the main screen` | `view.c:57-96` draws it for the main screen alone; `screen.c:37-54`, the timers run on; k `test_link_changes_without_voice_answer_none` |
| `Keys sent or a dictation started` | f `test_a_sent_action_and_voice_start_vibrate`; `app.c:110-112`, one call an action; screen 4.1 |
| `Nothing else` | f `test_the_rest_stay_silent`; `app.c:111`, the only call; `app.c:147-149` |
| `Vibration` `Off` | f `test_nothing_vibrates_with_vibration_off`; `app.c:110`; screen 4.1 |
| `Silenced by the device` | `notification_app.c:159-163`, `:295-297`; `app.c:111` forces nothing |
| `On` | d `test_lit_while_the_link_is_held_or_offered`; `app.c:136-139` reads no overlay; `backlight.c:28-30`; mode 4.1 |
| `Auto` | d `test_left_to_the_device_with_backlight_auto`; `app.c:136-139`; light 4.2 |
| `A press in the dark` | `notification_app.c:507-512`; `app.c:155-161` reads no light; light 4.2 |
| `Changed` | `app.c:151`, in the tap's own event |
| `Exited` | `backlight.c:48-62`, the lock given back once for each time taken; light 4.2 |
| `Given up` | d `test_dark_once_the_offer_stops`; `backlight.c:24-33`; mode 4.1 |
| `Started over` | `app.c:151`; `notification_app.c:507-512` with `Auto`; mode 4.2 |

## Risks / Trade-offs

- [`Silenced by the device` was never seen on the device] → the firmware has one path to the motor for an app's message, and both checks stand on it.
- [`Exited` after starting over was never seen on the device] → the lock is taken and given back in `backlight_set` alone, which does nothing when the light stays the same.
