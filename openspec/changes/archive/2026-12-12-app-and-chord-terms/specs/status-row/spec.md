# Spec Delta

## MODIFIED Requirements

### Requirement: The status row names the layout
The status row of the main screen and of the voice screen SHALL read, after the link's mark,
the name of the layout of the buttons in use, its file's `Name` or the built-in layout's `Built-in`,
except while it names an action sent or says there is no next layout.
A board that reads `Connected` was drawn before the name:
a frame SHALL equal it outside the name's place, between the link's mark and the legend, and read the name there.

#### Scenario: Default
- **WHEN** the app is launched with no folder `layout`, and Back is tapped twice
- **THEN** the frames equal `D_Main` with the name's place as `D_layout_default` draws it,
  then `D_layout_default`, the battery's box aside

#### Scenario: On the voice screen
- **WHEN** the voice board is drawn for OK's hold under `A long name`'s file and read off the device
- **THEN** it equals `D_voice` with `OpenSpec...` in the name's place, white on black

### Requirement: The status row says there is no next layout
From a press of the next layout's cell that `layout-switch` finds no other layout for,
or of Left or Right on the options' `Layout` row that `options-layout-row` finds none for,
the main screen's status row SHALL read `No next layout`, whole, a column short of the battery or more,
in place of the name or of `Sent:`, for 3 s or until another cell acts,
as `The status row names the action sent` has it of `Sent:`.
A press SHALL set every state of the row at once.

#### Scenario: Three seconds
- **WHEN** the folder holds `layout-switch`'s `10-read` alone, the app is launched,
  and Up is held twice, a second apart
- **THEN** after each hold a frame equals `Next and round`'s first outside the status row past the link's mark,
  which reads `No next layout` from the name's place, and no other ink up to a column short of the battery;
  3 s after the second, not before, one equals that first again, the battery's box aside

#### Scenario: Set at once
- **WHEN** `git grep -n -A10 '^void screen_confirm' -- src/platform/screen.c` runs
- **THEN** it prints the flash, the action sent and `No next layout` each set from its time, then one set of the state
