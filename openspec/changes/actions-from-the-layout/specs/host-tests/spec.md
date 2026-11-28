# Spec Delta

## ADDED Requirements

### Requirement: The keymap reads each button's action from a layout
What a tap and a hold of each button but Back do on the main screen SHALL be data:
a layout of the buttons, which the keymap is handed at its opening.
The built-in layout SHALL be a unit of `src/core/` with a suite of its own, which pins its every cell.
The keymap's suite SHALL pin, with layouts of its own, that the keymap answers what its layout gives,
and the platform SHALL hand the keymap the built-in layout.

#### Scenario: The built-in layout
- **WHEN** the built-in layout's suite reads the tap and the hold of every button
- **THEN** Up, Down, Left and Right give their arrow on a tap, and effort high, effort max, clear and Esc on a hold,
  OK gives Enter on a tap and the start of voice on a hold,
  and Back gives nothing

#### Scenario: Another layout
- **WHEN** a keymap opens with a layout unlike the built-in one, and its buttons are tapped and held on the main screen
- **THEN** the core answers the action that layout gives each tap and hold, and none where it gives none

#### Scenario: Back
- **WHEN** a keymap opens with a layout that gives Back's tap and hold an action
- **THEN** Back's tap opens the options with no action, and its hold answers exit

#### Scenario: Named by the layout alone
- **WHEN** `git grep -n -E 'Action(Enter|Arrow|Esc|Effort|Clear)' -- src/core/keymap.c` runs
- **THEN** it prints nothing

#### Scenario: The platform hands it over
- **WHEN** `git grep -n 'layout_builtin' -- src/platform` runs
- **THEN** it prints two lines of `app.c`: the include, and the one that opens the keymap
