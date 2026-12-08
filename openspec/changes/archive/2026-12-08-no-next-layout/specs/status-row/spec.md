# Spec Delta

## MODIFIED Requirements

### Requirement: The status row names the layout
The status row of the main screen and of the voice screen SHALL read, after the link's mark,
the name of the layout of the buttons in use, its file's `Name` or the built-in layout's `Default`,
except while it names an action sent or says there is no next layout.
A board that reads `Connected` was drawn before the name:
a frame SHALL equal it outside x 11..73 of rows 0..11, the name's place, and read the name there.

#### Scenario: Default
- **WHEN** the application is launched with no folder `layout`, and Back is tapped twice
- **THEN** the frames equal `D_Main` with the name's place as `D_layout_default` draws it,
  then `D_layout_default`, the battery's box aside

#### Scenario: On the voice screen
- **WHEN** the voice board is drawn for OK's hold under `A long name`'s file and read off the device
- **THEN** it equals `D_voice` with `OpenSpec...` in the name's place, white on black

### Requirement: The status row names the action sent
From an action's flash on, the main screen's status row SHALL read `Sent:` and the label of the cell that acted,
as `A sent label is cut to the row` draws it,
in place of the layout's name, for 3 s or until another cell acts:
one that flashes takes the row for 3 s of its own,
the start of voice leaves it to the name,
and the next layout's cell to the name or to `No next layout`.

#### Scenario: Three seconds
- **WHEN** an action flashes, and no other is sent
- **THEN** the row names it for 3 s from the flash's start, and a frame then equals `D_Main`

#### Scenario: Another action
- **WHEN** Down is tapped while the row names Up's tap
- **THEN** a frame equals `D_sent_down`, and none equals `D_Main` until 3 s after Down's tap

#### Scenario: Voice
- **WHEN** voice starts while the row names an action, and stops before its 3 s pass
- **THEN** a frame equals `D_Main`

## ADDED Requirements

### Requirement: The status row says there is no next layout
From a press of the next layout's cell that `layout-switch` finds no other layout for,
the main screen's status row SHALL read `No next layout`, whole, short of x 98,
in place of the name or of `Sent:`, for 3 s or until another cell acts,
as `The status row names the action sent` has it of `Sent:`.
A press SHALL set every state of the row at once.

#### Scenario: Three seconds
- **WHEN** the folder holds `layout-switch`'s `10-read` alone, the application is launched,
  and Up is held twice, a second apart
- **THEN** after each hold a frame equals `Next and round`'s first outside x 11..127 of rows 0..11,
  with `No next layout` in x 12..84 and no other ink to x 97;
  3 s after the second, not before, one equals that first again, the battery's box aside

#### Scenario: Set at once
- **WHEN** `git grep -n -A10 '^void screen_confirm' -- src/platform/screen.c` runs
- **THEN** it prints the flash, the action sent and `No next layout` each set from its time, then one set of the state
