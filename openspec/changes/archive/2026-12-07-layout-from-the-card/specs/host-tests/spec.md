# Spec Delta

## MODIFIED Requirements

### Requirement: The keymap reads each button's action from a layout
What a tap and a hold of each button but Back do on the main screen SHALL be data:
a layout of the buttons, which the keymap is handed at its opening.
Any tap or hold that sends keys SHALL give the same action, whatever its keys.
The built-in layout SHALL be a unit of `src/core/` with a suite of its own, which pins its every cell.
The keymap's suite SHALL pin, with layouts of its own, that the keymap answers what its layout gives,
and the platform SHALL hand the keymap the layout the core chose.

#### Scenario: The built-in layout
- **WHEN** the built-in layout's suite reads the tap and the hold of every button
- **THEN** the taps of Up, Down, Left, Right and OK and the holds of the first four give the same action, which sends its cell's keys,
  OK's hold gives the start of voice,
  and Back gives nothing

#### Scenario: Another layout
- **WHEN** a keymap opens with a layout unlike the built-in one, and its buttons are tapped and held on the main screen
- **THEN** the core answers the action that layout gives each tap and hold, and none where it gives none

#### Scenario: Each button's own cell
- **WHEN** a keymap opens with a layout that gives nine taps and holds the same action,
  and each button but Back is tapped and held on the main screen
- **THEN** with each action the core answers that button's own cell of the tap or the hold

#### Scenario: Back
- **WHEN** a keymap opens with a layout that gives Back's tap and hold an action
- **THEN** Back's tap opens the options with no action, and its hold answers exit

#### Scenario: Named by the layout alone
- **WHEN** `git grep -n 'ActionSend' -- src/core/keymap.c` runs
- **THEN** it prints nothing

#### Scenario: The platform hands it over
- **WHEN** `git grep -n 'layout_builtin' -- src/platform` runs
- **THEN** it prints two lines of `app.c`: the include,
  and the one that opens the keymap with the core's choice, the built-in layout its fallback

## ADDED Requirements

### Requirement: The core chooses the layout the remote opens with
Which of the folder's files the remote opens with, `layout-choice`'s rule, SHALL be decided in `src/core/`,
which asks for the folder's names and for a file's layout through an interface it names,
and is handed the layout to fall back on.
The choice's suite SHALL pin every scenario of `layout-choice` on a folder of its own,
which frees each name at the next it hands,
and the platform SHALL open the keymap with the core's answer, comparing no names itself.

#### Scenario: Every scenario pinned
- **WHEN** `mise run test` runs
- **THEN** the choice's suite prints an `ok` line for each of `layout-choice`'s scenarios but `Listings ended`,
  which the five close together, and the sanitizers report nothing

#### Scenario: The platform follows
- **WHEN** `git grep -n -E 'layout_choice_first|layout_reader_read|strcmp' -- src/platform` runs
- **THEN** it prints one line of `app.c`, which opens the keymap with the core's choice,
  and one of `layout_folder_card.c`, which hands the core's reader a file's fields
