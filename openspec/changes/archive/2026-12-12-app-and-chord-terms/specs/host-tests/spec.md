# Spec Delta

## RENAMED Requirements

- FROM: `### Requirement: The core chooses the layout the remote opens with`
- TO: `### Requirement: The core chooses the layout the app opens with`

## MODIFIED Requirements

### Requirement: The core decides when the wait is counted
What the 60 s of `bluetooth-link` and `usb-link` are counted from, and what ends the count,
SHALL be decided in `src/core/`, which answers every event with what the count does:
it starts, it stops, or it stays as it is.
The keymap's suite SHALL pin that answer,
and the platform SHALL start and stop its timer by it alone, keeping no count of its own.

#### Scenario: Started
- **WHEN** the app opens, the link drops, a press starts over on the stopped screen, or Right's hold switches the link
- **THEN** the core answers that the count starts

#### Scenario: Stopped
- **WHEN** the link comes up, or the 60 s end
- **THEN** the core answers that the count stops

#### Scenario: Left as it is
- **WHEN** any other event comes:
  a button event with no link, a drop reported again, OK released after a cut,
  or an event with the link up or on the stopped screen that starts nothing over
- **THEN** the core answers that the count stays as it is

#### Scenario: Nothing counted in the platform
- **WHEN** `git grep -n 'wait_ms[^(]' -- src/platform` runs
- **THEN** it prints nothing

### Requirement: The core decides which link is in use
Which of the links of `bluetooth-link` and `usb-link` the app is on, and which is the other one,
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

### Requirement: The core chooses the layout the app opens with
Which of the folder's files the app opens with and moves to SHALL be decided in `src/core/`,
which asks for names and layouts through an interface it names, and is handed the kept name, the fallback and the notice.
The choice's suite SHALL pin `layout-choice`'s, `layout-choice-previous`' and `layout-kept-file`'s scenarios on a folder of its own,
which frees each name at the next it hands,
and the platform SHALL open the keymap with the core's answer, comparing no names itself.

#### Scenario: Every scenario pinned
- **WHEN** `mise run test` runs
- **THEN** the choice's suite prints an `ok` line for each of `layout-choice`'s, `layout-choice-previous`' and `layout-kept-file`'s scenarios
  but `Listings ended`, which the twenty-four close together, and the sanitizers report nothing

#### Scenario: The platform follows
- **WHEN** `git grep -n -E 'layout_choice_(first|next)|layout_reader_read|strcmp' -- src/platform` runs
- **THEN** it prints two lines of `app.c`, which hand the keymap's opening the core's choice and ask it of an action,
  and one of `layout_folder_card.c`, which hands the core's reader a file's fields
