# Spec Delta

## ADDED Requirements

### Requirement: A button's label comes from the layout
The label the main screen shows for a tap and for a hold of each button but Back SHALL be data:
a mark, a text or both, which the layout of the buttons holds in the cell beside the action and its keys.
The built-in layout's suite SHALL pin every cell's label.

#### Scenario: The built-in labels
- **WHEN** the built-in layout's suite reads the label of every cell
- **THEN** the taps of Up, Down, Left and Right give their arrow's mark and OK's gives Enter's, each with no text,
  the holds of Up, Down and Left give a command's mark with `effort high`, `effort max` and `clear`,
  Right's gives `Esc` with no mark, OK's gives voice's mark with no text,
  and Back gives no mark and no text

### Requirement: The main screen draws the labels it is handed
The UI SHALL draw the ring's labels from the layout of the buttons it is handed, and `Sent:`'s from the cell that acted,
naming no text of that layout's and each mark's picture once.
The keymap's suite SHALL pin that the keymap answers the layout it holds,
and the platform SHALL hand the screen that layout and the cell the keymap answers.

#### Scenario: The layout the keymap holds
- **WHEN** a keymap opens with a layout, and another with a layout unlike it
- **THEN** the core answers each the layout it was handed

#### Scenario: Named by the layout alone
- **WHEN** `git grep -n -E 'layout_builtin|"(effort high|effort max|clear|Esc)"' -- src/ui` runs,
  then `git grep -c -E '&I_(up|down|left|right|enter|slash|microphone_9x13)' -- src/ui/view_main.c`
- **THEN** the first prints nothing, and the second `src/ui/view_main.c:7`, a picture for each mark

#### Scenario: An action read for the flash alone
- **WHEN** `git grep -c 'Action' -- src/ui` runs
- **THEN** it prints `src/ui/view_main.c:15` alone, the cases of the flash's switch

#### Scenario: The platform hands them over
- **WHEN** `git grep -n -E 'keymap_layout|screen_confirm' -- src/platform/app.c` runs
- **THEN** it prints two lines: the one that gives the screen's state the layout, at the opening as after an event,
  and the one that has the screen confirm the cell of `host-tests`' `The platform hands the keys over`

#### Scenario: The ring
- **WHEN** the main screen is read off the device before a press, and after Back's two taps
- **THEN** the frames equal `D_Main` and, the battery's box aside, `D_main_battery`

#### Scenario: A label of each shape
- **WHEN** Up is tapped, OK tapped, Down held and Right held
- **THEN** a frame equals `D_sent_up`, `D_sent_enter`, `D_sent_max` and `D_sent_esc`, the battery's box aside,
  each with its flash and then without:
  a mark of 4 rows, one of 7, a mark with its text, and a text alone
