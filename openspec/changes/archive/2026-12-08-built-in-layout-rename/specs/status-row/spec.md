## MODIFIED Requirements

### Requirement: The status row names the layout
The status row of the main screen and of the voice screen SHALL read, after the link's mark,
the name of the layout of the buttons in use, its file's `Name` or the built-in layout's `Built-in`,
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
