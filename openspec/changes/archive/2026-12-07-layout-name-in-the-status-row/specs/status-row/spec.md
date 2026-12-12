# Spec Delta

## Purpose

Says what the status row reads after the link's mark:
the name of the layout of the buttons in use, and for 3 s the action sent.

## ADDED Requirements

### Requirement: The status row names the layout
The status row of the main screen and of the voice screen SHALL read, after the link's mark,
the name of the layout of the buttons in use, its file's `Name` or the built-in layout's `Default`,
except while it names an action sent.
A board that reads `Connected` was drawn before the name:
a frame SHALL equal it outside x 11..73 of rows 0..11, the name's place, and read the name there.

#### Scenario: Default
- **WHEN** the application is launched with no folder `layout`, and Back is tapped twice
- **THEN** the frames equal `D_Main` with the name's place as `D_layout_default` draws it,
  then `D_layout_default`, the battery's box aside

#### Scenario: On the voice screen
- **WHEN** the voice board is drawn for OK's hold under `A long name`'s file and read off the device
- **THEN** it equals `D_voice` with `OpenSpec...` in the name's place, white on black

### Requirement: A long name is cut
A name wider than its room in the row SHALL be cut to its longest start no wider than that room less the width of `...`, with `...` after it.
Whole or cut, a name SHALL end short of x 74, where the legend starts,
and read alike on every board that reads it.
However long the name, the screen SHALL answer a press within a second.

#### Scenario: A long name
- **WHEN** the folder's only file is the built-in layout written as its ten blocks, with the `Name` `OpenSpec review`
- **THEN** the row reads `OpenSpec...` in x 12..69, as `D_layout_long`'s does, before Back's two taps and after them

#### Scenario: The widest cut
- **WHEN** that file's `Name` is `11111111111`, eleven of them
- **THEN** the row reads nine of them and `...`, ending at x 73, the legend whole

#### Scenario: A name that fills its file
- **WHEN** the folder's only file is 4096 bytes, its three opening fields, each ended by LF, the `Name` 4047 `W`,
  and Back is tapped twice
- **THEN** the row reads `WWWW...`, and the main screen is back within a second of the second tap

### Requirement: The status row names the action sent
From an action's flash on, the main screen's status row SHALL read `Sent:` and the action's label, as the ring draws it,
in place of the layout's name, for 3 s or until another action is sent:
one that flashes takes the row for 3 s of its own, and the start of voice leaves it to the name.

#### Scenario: Three seconds
- **WHEN** an action flashes, and no other is sent
- **THEN** the row names it for 3 s from the flash's start, and a frame then equals `D_Main`

#### Scenario: Another action
- **WHEN** Down is tapped while the row names Up's tap
- **THEN** a frame equals `D_sent_down`, and none equals `D_Main` until 3 s after Down's tap

#### Scenario: Voice
- **WHEN** voice starts while the row names an action, and stops before its 3 s pass
- **THEN** a frame equals `D_Main`
