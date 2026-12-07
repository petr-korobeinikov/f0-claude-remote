# main-screen Specification

## Purpose

Says what the main screen shows while the Mac holds the link:
a status row above a ring of the device's buttons, in the outline of the recess the case has around them.

## Requirements

### Requirement: The screen shows the status and every button's action
The main screen, with the link up, voice off and no flash running, SHALL show a status row above a ring of the device's buttons,
with a thin frame on every action taken by a press,
a black plate on every held one,
and, until a button is pressed on it, a legend saying so.
The ring and Back's plate SHALL stand in one outline, shaped as the recess the device's case has around its buttons.

#### Scenario: Status row
- **WHEN** the main screen shows with no flash running, before a press on it
- **THEN** the top row reads, left to right,
  a Bluetooth mark, the name of the layout of the buttons, and a legend of `HOLD` joined to `TAP`,
  above a line across the display

#### Scenario: Legend
- **WHEN** the main screen shows with no flash running
- **THEN** a ring holds an element split by a diagonal,
  a microphone at its upper left and an Enter arrow at its lower right,
  with `/effort high` and an up arrow at the ring's top,
  `/clear` and a left arrow on its left,
  a right arrow and `Esc` on its right,
  `/effort max` and a down arrow at its bottom,
  and a Back mark and `exit` under `Esc`

#### Scenario: The recess
- **WHEN** the main screen shows with no flash running
- **THEN** one outline holds the split element and Back's plate, and passes under the ring's four plates:
  round about the ring, then narrowing to a round end past Back's plate, with a level bottom,
  and no line of it inside a plate

#### Scenario: Hold and press read apart
- **WHEN** the main screen shows with no flash running, before a press on it
- **THEN** `HOLD`, `/effort high`, `/effort max`, the microphone, `/clear`, `Esc`, `exit` and the Back mark stand white on a black plate,
  and `TAP`, the four arrows and the Enter arrow stand black in a thin frame

#### Scenario: The board
- **WHEN** the link comes up with voice off and no flash running, before a press on the main screen
- **THEN** a frame read off the device equals board `D_Main`

#### Scenario: Nothing clipped
- **WHEN** the application is open, in any state
- **THEN** every label is whole and stands clear of its neighbors

### Requirement: A hold's text is cut to its half
Under any layout of the buttons, the hold's half of Up, Down, Left and Right SHALL draw its label
in the half less 5 px, 2 before it and 3 after, 46, 47, 24 and 14 px wide:
the mark, then the text 1 px past it, or in its place with no mark, in what is left.
A text wider than that SHALL be cut as `status-row` cuts a name,
to its longest start no wider than that less 5 px, with `...` after it,
and where under 5 px are left the half SHALL draw no text.
No label SHALL move or resize a plate.

#### Scenario: The built-in labels
- **WHEN** the application is launched with no folder `layout`
- **THEN** `effort high`, `effort max`, `clear` and `Esc`, 42, 43, 20 and 14 px wide, stand whole:
  the frame equals `D_Main` with the name's place as `D_layout_default` draws it

#### Scenario: Long labels
- **WHEN** the folder's only file is the built-in layout written as its ten blocks, named `OpenSpec review`,
  but the `text` of its holds reads `openspec-propose` for Up, `openspec-apply-change` for Down,
  `Shift+Tab` for Left, with no `mark`, and `Escape twice` for Right
- **THEN** the frame equals `D_layout_long` outside Up's plate, x 3..67 of rows 14..24,
  which is `D_Main`'s with `openspe...` in x 10..48 for its text

#### Scenario: A mark takes its room
- **WHEN** the folder's only file is the built-in layout written as its ten blocks,
  but Up's hold reads `mark: Enter`, Left's `mark: Up`, and Right's `mark: Enter` before its `text`
- **THEN** Up's hold reads the Enter arrow and `effort h...` in x 16..51,
  Left's the up arrow and `cle...` in x 14..30, 2 px short of its half's end,
  and Right's the Enter arrow alone, 4 px being left

### Requirement: A tap and OK show the mark alone
Under any layout of the buttons, a tap's half of Up, Down, Left and Right and each half of OK
SHALL draw its label's mark where `D_Main` draws one, and no text.

#### Scenario: A mark alone
- **WHEN** the folder's only file is the built-in layout written as its ten blocks,
  but Up's tap adds `text: scroll`, OK's tap `text: send` and OK's hold `text: talk`,
  and Left's tap reads `text: back` with no `mark`
- **THEN** those four halves stand as `D_Main` draws them, but Left's tap, which is empty

### Requirement: A long text does not slow the screen
Under any layout of the buttons, however long a label's text, the screen SHALL answer a press within a second.

#### Scenario: A label that fills its file
- **WHEN** the folder's only file is 4096 bytes, the built-in layout written as its ten blocks, each field ended by LF,
  the `text` of Up's hold as many `W` as fill the file, and Back is tapped twice
- **THEN** Up's hold reads the slash and `WWWW...` in x 10..46,
  and the main screen is back within a second of the second tap
