# main-screen Specification

## Purpose

Says what the main screen shows while the Mac holds the link:
a status row above a ring of the device's buttons, in the outline of the recess the case has around them.

## Requirements

### Requirement: A label is cut to its half
Under any layout of the buttons, a tap's or a hold's half of Up, Down, Left and Right
SHALL cut its label to the width `plate-fit` gives the half less the label's margins:
the mark, then the text past it by the mark's gap, or in its place with no mark, in what is left.
A text wider than that SHALL be cut as `status-row` cuts a name;
where less than the width of `...` is left, or a mark's text reads `...` alone, the half SHALL draw no text.

#### Scenario: The built-in labels
- **WHEN** the app is launched with no folder `layout`
- **THEN** `effort high`, `effort max`, `clear` and `Esc` stand whole:
  the frame equals `D_Main` with the name's place as `D_layout_default` draws it

#### Scenario: Long labels
- **WHEN** the folder's only file is the built-in layout written as its ten blocks, named `OpenSpec review`,
  but the `text` of its holds reads `openspec-propose` for Up, `openspec-apply-change` for Down,
  `Shift+Tab` for Left, with no `mark`, and `Escape twice` for Right
- **THEN** the frame equals `D_layout_long`

#### Scenario: A mark takes its room
- **WHEN** the folder's only file is the built-in layout written as its ten blocks,
  but Up's hold reads `mark: Enter`, Left's `mark: Up`, and Right's `mark: Enter` before its `text`
- **THEN** Up's hold reads the Enter arrow and `effort h...`,
  Left's the up arrow and `cle...`, short of its half's end,
  and Right's the Enter arrow and `E...` in a hold taking what Right's widest leaves its tap

### Requirement: OK shows the mark alone
Under any layout of the buttons, each half of OK
SHALL draw its label's mark where `Where a label stands` puts a mark with no text beside it, and no text.

#### Scenario: A mark alone
- **WHEN** the folder's only file is the built-in layout written as its ten blocks,
  but OK's tap adds `text: send` and OK's hold `text: talk`
- **THEN** OK's element stands as `D_Main` draws it

### Requirement: A long text does not slow the screen
Under any layout of the buttons, however long a label's text, the screen SHALL answer a press within a second.

#### Scenario: A label that fills its file
- **WHEN** the folder's only file is 4096 bytes, the built-in layout written as its ten blocks, each field ended by LF,
  the `text` of Up's hold as many `W` as fill the file, and Back is tapped twice
- **THEN** Up's hold reads the slash and `WWWW...`,
  and the main screen is back within a second of the second tap

### Requirement: An unassigned half shows dots
Under any layout of the buttons and Unassigned `Dots`, an unassigned half of Up, Down, Left or Right,
as `host-tests`' `The core says whether a tap or a hold is assigned` tells one,
SHALL show, in place of a label and of a hold's black, dots in `D_layout_fill_dots`'s lattice:
as many rows, and dots in each, as the half's cells less the lattice's inset all round hold, centered, the spare pixel after them.
Every other half SHALL stand as with none unassigned.

#### Scenario: Halves on the board
- **WHEN** the folder's only file is the built-in layout written as its ten blocks, named `Minimal`,
  but with no block for Up's hold, Left's tap, Right's tap, Right's hold or OK's hold
- **THEN** the frame equals `D_Main` with `Minimal` in the name's place,
  but in Up's, Left's and Right's plates and OK's element, which equal `D_layout_fill_dots`'s

#### Scenario: The other halves
- **WHEN** that file leaves out instead the blocks of Up's tap, Down's tap, Down's hold, Left's hold and OK's tap
- **THEN** Up's tap, Down's tap, Down's hold and Left's hold each show 8 dots, 4 rows of 2,
  and neither hold shows black

### Requirement: OK's unassigned half keeps its dots off the diagonal
Under any layout of the buttons and Unassigned `Dots`, an unassigned half of OK SHALL show, in place of a mark and of the hold's black,
the dots `An unassigned half shows dots` gives OK's cells less the inset all round
that lie on its side of the diagonal and clear of it, as `D_layout_fill_dots` keeps them.
Where OK's hold is unassigned, the diagonal SHALL stand as a line.

#### Scenario: OK's hold
- **WHEN** the folder's only file is `Halves on the board`'s
- **THEN** OK's element equals `D_layout_fill_dots`'s: the diagonal's line, 25 dots left of it, and Enter's arrow

#### Scenario: OK's tap
- **WHEN** the folder's only file is `The other halves`'
- **THEN** OK's hold stands black with its microphone,
  and its tap shows 12 dots, from 3 in its lowest row to 1 in its highest

### Requirement: Where a label stands
Under any layout of the buttons, a plate's text and the mark before it SHALL stand on one line,
the text's capitals as far under the plate's top as `D_Main` draws every hold's.
A mark with no text beside it SHALL stand centered in its half, the spare pixel right and below,
and on OK in the middle of its half, where `D_Main` centers the Enter arrow and the microphone.
`Voice` SHALL show `Icons`' small microphone, but on OK's hold `D_Main`'s.

#### Scenario: One line
- **WHEN** the app is launched with no folder `layout`
- **THEN** each hold's slash and text start on one row, as far under its plate's top as every other hold's,
  and the frame equals `D_Main` with the name's place as `D_layout_default` draws it

#### Scenario: Marks alone
- **WHEN** the folder's only file is the built-in layout written as its ten blocks,
  but Up's tap reads `mark: Voice`, Up's hold `mark: Voice` and Right's hold `mark: Down`, both holds with no `text`,
  OK's tap `mark: Up` and OK's hold `mark: Enter`
- **THEN** each mark stands centered in its half, the spare pixel right and below:
  the small microphone on Up's tap and, white, on the same rows of Up's hold, and the down arrow, white, on Right's hold;
  the up arrow on OK's tap, and Enter's arrow, white, on OK's hold, where `D_Main` centers its own

### Requirement: The page marks have pictures of their own
Under any layout of the buttons, `PageUp` and `PageDown` SHALL show `Icons`' `I_pgup` and `I_pgdn`,
standing where `Where a label stands` puts any mark.

#### Scenario: Page marks
- **WHEN** the folder's only file is the built-in layout written as its ten blocks, named `Marks`,
  every block with no `text` but Up's hold,
  the taps of Up, Down, Left, Right and OK reading `mark: Voice`, `PageDown`, `Enter`, `Up` and `Voice`,
  and the holds of Down, Left, Right and OK `mark: Enter`, `PageUp`, `Voice` and `Enter`;
  Back is tapped twice after the launch
- **THEN** the frame equals `D_share_marks`, the battery's box aside

### Requirement: The main screen shows the status and every button's actions
The main screen, with the link up, voice off and no flash running, SHALL show a status row above a ring of the device's buttons,
with a thin outline round every action taken by a tap,
black under every one taken by a hold,
and, until a button is pressed on it, a legend saying so.
The ring and Back's plate SHALL stand in one outline, shaped as the recess the device's case has around its buttons.

#### Scenario: Status row
- **WHEN** the main screen shows with no flash running, before a press on it
- **THEN** the status row reads, left to right,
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

#### Scenario: Hold and tap read apart
- **WHEN** the main screen shows with no flash running, before a press on it
- **THEN** `HOLD`, `/effort high`, `/effort max`, the microphone, `/clear`, `Esc`, `exit` and the Back mark stand white on black,
  and `TAP`, the four arrows and the Enter arrow stand black in a thin outline

#### Scenario: The board
- **WHEN** the link comes up with voice off and no flash running, before a press on the main screen
- **THEN** a frame read off the device equals board `D_Main`

#### Scenario: Nothing clipped
- **WHEN** the app is open, in any state
- **THEN** every label is whole and stands clear of its neighbors
