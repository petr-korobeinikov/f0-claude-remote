# Design

## Context

The code already does what both specs say; see `proposal.md` for why they are written.
The plan rests on the code at `e45c892`,
on firmware 1.5.1's sources, where a half of a scenario is the firmware's,
and on what earlier changes saw on the device, kept in their archived tasks under tag `v0.4`.

## Goals / Non-Goals

**Goals:** every scenario closed by a host test, a line of code or a check seen on the device.

**Non-Goals:** new behavior, new tests, and what later specs hold:
switching the link, leaving, the backlight, a dictation cut by a lost link.

## Decisions

- **No device walk**, over repeating the checks: the rules of the wait are pinned by host tests, and the Bluetooth and USB calls are the ones the archived checks saw.
- **The link's mark is a requirement of its own**, over a sentence in `Following the link`: a requirement states one behavior, and the mark stands on every screen, the options and the notice included.
- **"Connect" stands for advertising**, over the protocol's word: the user and the computer see whether the device is found, not how.

### Terms

| Term | Definition in `docs/domain.md` | Section |
| --- | --- | --- |
| Computer `#computer` | A machine that runs Claude Code and takes the device's keys. | Actors, in the place of Mac |
| Status row `#status-row` | The line across the top of a screen. | Screens, changed |
| No-link screen `#no-link-screen` | The screen that tells of no link and of the switch between Bluetooth and USB. | Screens, new |
| Stopped screen `#stopped-screen` | The screen that tells a wait has ended with no link. | Screens, new |
| Wait `#wait` | One stretch of time given for the link to come up. | Link, new |

User, Keystroke, Keyboard layout and Link say `computer` where they said `Mac`.

### What closes each scenario

No rule moves: the wait, giving up and starting over are the core's, in `src/core/keymap.c`,
and the host tests reach them through `Keymap`.
The keyboard, pairing and the cable's state are platform-specific code,
since only the firmware's Bluetooth and USB calls give them; its seam for the core is `transport.h`.

Tests are in `test/keymap_test.c`, but for the two marked.
`ble` is [ble-transport](https://github.com/petr-korobeinikov/f0-claude-remote/blob/v0.4/openspec/changes/archive/2026-11-04-ble-transport/tasks.md),
`reconnect` [reconnect-timeout](https://github.com/petr-korobeinikov/f0-claude-remote/blob/v0.4/openspec/changes/archive/2026-11-08-reconnect-timeout/tasks.md),
`usb` [usb-transport](https://github.com/petr-korobeinikov/f0-claude-remote/blob/v0.4/openspec/changes/archive/2026-11-09-usb-transport/tasks.md),
each with its task;
`gap.c`, `bt.c`, `hid.c` and `hid_profile.c` are firmware 1.5.1's.

| Scenario | Closed by |
| --- | --- |
| `Looking for devices` | ble 3.1; `transport_bluetooth.c:25` |
| `Paired with the Remote app too` | ble 4.2; `transport_bluetooth.c:19`, `:44` |
| `Bluetooth off in the device's settings` | `transport_bluetooth.c:48`, as the stock Remote does, `hid.c:221`; `bt.c:411` reads the setting only to start advertising itself |
| `Confirmed` | ble 4.2, 4.9; `gap.c:280` reports the link only once pairing completes |
| `Canceled` | ble 4.1; `gap.c:277` ends the connection, `:143` advertises again |
| `Paired before` | ble 4.2, 4.3 |
| `A phone connected at launch` | Seen by the owner in use; `bt.c:436-439` ends the connection, `hid_profile.c:405-412` moves to another address |
| `Opened` | `test_fresh_keymap_has_no_link`, `test_fresh_keymap_with_a_notice_opens_on_it`; `app.c:234-236` shows the screen before it opens the link |
| `The link comes up` (computer) | `test_link_up_ends_no_link`, `test_link_changes_without_voice_answer_none` |
| `The link drops` | `test_link_down_ends_main`, `test_link_changes_without_voice_answer_none` |
| `The link changes under a screen` | `view.c:43-55`, `:81-96`, the options and the notice by these lines alone; ble 4.2, 4.3; usb 6.1, 6.3 |
| `The link is switched` | `view.c:20-31`; usb 4.2, 4.3 |
| `On the no-link screen` | `view.c:66-69`, `view_no_link.c:50-80` |
| `Counted from` | `test_opening_starts_the_wait`, `test_drop_starts_the_wait`, `test_each_switch_starts_the_wait_afresh`, `test_starting_over_starts_the_wait`; the 60 s, `test_wait_runs_only_while_offering_with_no_link` |
| `The link comes up` (wait) | `test_link_up_stops_the_wait`, `test_wait_end_with_a_link_does_nothing` |
| `A press during the wait` | `test_presses_with_no_link_keep_the_wait`, `test_no_link_acts_only_on_held_back_or_right`, `test_options_keep_the_wait_but_for_the_link` |
| `No link for the whole wait` | `test_wait_ends_no_link_with_give_up`; `test_give_up_withdraws_sending_nothing` in `test/actions_test.c`; `gap.c:477-498` ends any connection and stops advertising, `:520` keeps it stopped; reconnect 4.1 |
| `Pairing not yet confirmed` | `gap.c:265` waits for the answer while the app's wait runs on, and `:480-489` then ends the connection; `test_stopped_ignores_link_reports` |
| `With the options or the notice open` | `test_wait_ends_the_options_with_give_up`, `test_wait_ends_the_notice_with_give_up` |
| `With a button held` | `test_wait_ends_voice_cut_with_give_up` |
| `A connection that comes too late` | `test_stopped_ignores_link_reports`; `view.c:48-54`; usb 6.3 |
| `Any button but Back` | `test_stopped_any_other_press_starts_over`; `test_start_over_offers_sending_nothing` in `test/actions_test.c`; reconnect 4.2 |
| `A cable already in` | `test_started_over_on_a_cable_sends_nothing`; usb 6.3 |
| `A button held since before` | `test_stopped_ignores_every_other_event`, `test_ok_released_after_stopping_stays_stopped` |

## Risks / Trade-offs

- [`Bluetooth off in the device's settings` and `Pairing not yet confirmed` were never seen on the device] → they rest on the firmware's sources cited above.
- [`Mac` and `computer` stand side by side on the site until the documentation roadmap] → both name the same machine, and nothing links to `#mac`.
