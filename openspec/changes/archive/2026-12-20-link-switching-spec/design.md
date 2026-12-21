# Design

## Context

The code already does what the spec says; see `proposal.md` for why it is written.
The plan rests on the code at `a4192d9`,
on firmware 1.5.1's sources, where a half of a scenario is the firmware's,
and on what earlier changes saw on the device, kept in their archived tasks under tag `v0.4`.

## Goals / Non-Goals

**Goals:** every scenario closed by a host test, a line of code, a source or a check seen on the device.

**Non-Goals:** new behavior, new tests, and what other specs hold:

| Rule | Spec |
| --- | --- |
| A switch starts the wait afresh; starting over with the cable in | `link-awaiting` |
| The mark of the link, and the screens as the link comes and goes | `computer-connecting` |
| A tap or a hold begun on another screen, for every button | `button-pressing`, change 3 |
| What leaving gives back | `app-leaving`, change 4 |
| No vibration and no XP for a switch | `action-confirming`, change 6; `xp-earning`, change 4 |

## Decisions

- **No device walk**, over repeating the checks: the rules of the switch are pinned by host tests, and the Bluetooth and USB calls are the ones the archived checks saw.
- **`The link left comes up late` has a scenario**, over leaving it to the code: without the guard at `transport_hid.c:86-95` the main screen would show with no link under it.
- **`A console in use` has a scenario**, over folding it into `The console`: an open session locks the firmware's USB mode, so the switch would fail without the unlock at `transport_usb.c:31-33`.
- **Bluetooth and the console share a requirement**, over one each: both are what USB changes on the device, and the draft with one each ran to 703 words.

### What closes each scenario

No rule moves: which link is in use, and what switches it, are the core's, in `src/core/keymap.c`,
and the host tests reach them through `Keymap`.
The keyboard on the cable, the cable's state, the console and the Bluetooth handed back are platform-specific code,
since only the firmware's Bluetooth and USB calls give them;
`keymap_link` is the seam: the platform opens the link it names.

Tests are in `test/keymap_test.c`.
`usb` is [usb-transport](https://github.com/petr-korobeinikov/f0-claude-remote/blob/v0.4/openspec/changes/archive/2026-11-09-usb-transport/tasks.md),
`from-link` [transport-from-the-link](https://github.com/petr-korobeinikov/f0-claude-remote/blob/v0.4/openspec/changes/archive/2026-11-13-transport-from-the-link/tasks.md),
each with its task;
`bt.c`, `furi_hal_usb.c`, `furi_hal_usb_hid.c` and `rpc_cli.c` are firmware 1.5.1's.

| Scenario | Closed by |
| --- | --- |
| `USB taken` | `test_right_held_on_no_link_takes_usb_once`; `app.c:141-145` shows the screen before it switches; `view.c:66-69` names the other link; usb 4.2 for the screen alone, before the USB keyboard was written |
| `Returned` | `test_right_held_again_switches_back_and_forth`, `test_right_held_takes_the_other_link`; usb 4.3; from-link 5.1 |
| `A tap of Right` | `test_right_tapped_on_no_link_does_nothing`, `test_right_tapped_on_usb_no_link_does_nothing` |
| `Another screen` | `test_right_held_elsewhere_takes_no_usb`, `test_right_held_elsewhere_on_usb_keeps_usb`, `test_notice_acts_only_on_held_back`; the options by `keymap.c:248-250`; begun elsewhere, the four `test_right_pressed_on_*`; ended elsewhere, `keymap.c:76` and `:244-246` |
| `The link left comes up late` | `transport_hid.c:86-95` closes the link left, then empties its reports |
| `Cable in` | `transport_usb.c:14-18`, `:20-24`, `:34`; `furi_hal_usb_hid.c:279-289` reports a link already up; usb 6.1, 6.3 |
| `Cable out` | `test_link_down_ends_main`, `test_right_pressed_on_usb_main_returns_nothing`; usb 6.3 |
| `The buttons` | `transport_hid.c:15-57`, one table of keys for both links; `test_link_stays_through_every_mode`; usb 6.2 |
| `Declined on the computer` | Apple's page, cited in `proposal.md`; `furi_hal_usb_hid.c:433-441` reports the link with no word from the computer |
| `Bluetooth` | `transport_hid.c:92`, `transport_bluetooth.c:54-63`; `bt.c:395-413` reads the setting, and only with it on lets devices connect |
| `The console` | `transport_usb.c:29-33`, `:39-45`; usb 6.1, 6.5 |
| `A console in use` | `transport_usb.c:31-33`; `rpc_cli.c:49` locks the mode; usb 6.5 |
| `Opened again` | `test_fresh_keymap_is_on_bluetooth`; `app.c:236`; usb 6.4 |

## Risks / Trade-offs

- [No archived check shows `Declined on the computer`, `The link left comes up late`, `Bluetooth`, or `USB taken` with the cable out] → they rest on the tests and the sources cited above.
- [The link also drops when the computer suspends the cable's bus, `furi_hal_usb.c:299-312`] → `Cable in` assumes a computer that is awake; a scenario waits until someone meets it in use.
