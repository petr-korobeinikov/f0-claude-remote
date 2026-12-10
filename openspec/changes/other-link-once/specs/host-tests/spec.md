## MODIFIED Requirements

### Requirement: The core decides which link is in use
Which of the links of `bluetooth-link` and `usb-link` the remote is on, and which is the other one,
SHALL be decided in `src/core/` by the keymap,
which answers both after every event, and SHALL be named there by no action and by no call on the transport.
The keymap's suite SHALL pin when the link moves to the other and when it stays,
and the platform SHALL put the transport on that link, as it shows it on the screen,
at the opening as after an event.

#### Scenario: Moved
- **WHEN** Right's hold fires on the no-link screen, from a press made there
- **THEN** the core answers the other link it answered before the hold, and no action

#### Scenario: Stayed
- **WHEN** any other event comes:
  another button's event on the no-link screen, Right tapped there,
  its hold fired there from no press or from one made on another screen,
  Right held on another screen, or a change of mode
- **THEN** the core answers the link it held

#### Scenario: The other link
- **WHEN** the core is on Bluetooth, or on USB
- **THEN** it answers USB as the other link for the first, and Bluetooth for the second

#### Scenario: Named by no action and no call
- **WHEN** `git grep -l -E 'Usb|Bluetooth' -- src/core` runs
- **THEN** it prints `src/core/keymap.c` and `src/core/link.h` alone

#### Scenario: The platform follows
- **WHEN** `git grep -n 'keymap_link' -- src/platform` runs
- **THEN** it prints three lines of `app.c`:
  the one that gives the screen's state the link, at the opening as after an event,
  and the two that open the transport and set it after an event

## ADDED Requirements

### Requirement: The switch shows the other link the core answers
The plate reading `Switch to` on `app-screen`'s no-link boards SHALL show the mark of the other link the keymap answers,
which the platform SHALL hand the screen at the opening as after an event,
and the UI SHALL write each link's mark once.

#### Scenario: The switch draws the core's answer
- **WHEN** `git grep -n 'other_link' -- src/ui src/platform` runs,
  then `git grep -n -w -E 'I_usb|I_bluetooth' -- src/ui`
- **THEN** the first prints the field of `view_state.h`, one line of `view.c`, which hands the no-link board that link's mark,
  and one line of `app.c`, which gives the screen's state the other link, at the opening as after an event;
  the second prints two lines of `view.c`, a link's mark each
