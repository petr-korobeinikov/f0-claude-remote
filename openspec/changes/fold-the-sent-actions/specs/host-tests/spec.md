# Spec Delta

## MODIFIED Requirements

### Requirement: The core says how long a sent action stays named
For how long `app-screen`'s status row names an action SHALL be decided in `src/core/`:
3 s for each action that flashes, and no time for any other.
The feedback's suite SHALL pin it, and the platform SHALL name an action by that answer alone.

#### Scenario: Named
- **WHEN** the core is asked of the action that sends its cell's keys
- **THEN** it answers 3000 ms

#### Scenario: Not named
- **WHEN** it is asked of no action, the start or the stop of voice, exit, giving up or starting over
- **THEN** it answers none

#### Scenario: By that answer alone
- **WHEN** `git grep -n 'feedback_sent_ms' -- src/ui src/platform` runs
- **THEN** it prints one line of `app.c`

### Requirement: The keymap reads each button's action from a layout
What a tap and a hold of each button but Back do on the main screen SHALL be data:
a layout of the buttons, which the keymap is handed at its opening.
Any tap or hold that sends keys SHALL give the same action, whatever its keys.
The built-in layout SHALL be a unit of `src/core/` with a suite of its own, which pins its every cell.
The keymap's suite SHALL pin, with layouts of its own, that the keymap answers what its layout gives,
and the platform SHALL hand the keymap the built-in layout.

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
- **THEN** it prints two lines of `app.c`: the include, and the one that opens the keymap
