# status-row Specification

## Purpose

Says what the status row reads after the link's mark:
the name of the layout of the buttons in use,
and for 3 s the action sent or that there is no next layout.

## Requirements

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

### Requirement: A long name is cut
A name wider than 60 px SHALL be cut to its longest start no wider than 52 px, with `...` after it.
Whole or cut, a name SHALL end short of x 74, where the legend starts,
and read alike in every status row that reads it.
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

### Requirement: A sent label is cut to the row
Under any layout of the buttons, the status row SHALL draw the label after `Sent:` in 56 px from x 41:
the mark, then the text 1 px past it, or in its place with no mark, in what is left,
whichever half of the ring the label stands in, and whatever that half shows of it.
A text wider than what is left SHALL be cut as `main-screen`'s `A label is cut to its half` cuts one,
and whole or cut the label SHALL end short of x 98, a column before the battery.

#### Scenario: A long label named
- **WHEN** the folder's only file is the built-in layout written as its ten blocks,
  but the `text` of Up's hold reads `effortishe ultramegahigh`,
  and the row is drawn naming Up's hold and read off the device
- **THEN** the row equals `D_sent_long`'s, the battery's box aside:
  the slash at x 41 and `effortishe u...` in x 45..96,
  while Up's hold on the ring reads `effortish...` after its slash

#### Scenario: A tap's text named
- **WHEN** Up's tap of that file adds `text: scroll`, and the row is drawn naming Up's tap
- **THEN** the row equals `D_sent_up`'s with `scroll` in x 49..69 after the arrow,
  while Up's tap on the ring reads the arrow and `scroll` too, and its hold `eff...` after its slash

### Requirement: The status row says there is no next layout
From a press of the next layout's cell that `layout-switch` finds no other layout for,
or of Left or Right on the options' `Layout` row that `options-layout-row` finds none for,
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
