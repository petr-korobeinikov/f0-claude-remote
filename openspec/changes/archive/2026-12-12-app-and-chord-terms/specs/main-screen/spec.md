# Spec Delta

## MODIFIED Requirements

### Requirement: The screen shows the status and every button's action
The main screen, with the link up, voice off and no flash running, SHALL show a status row above a ring of the device's buttons,
with a thin frame on every action taken by a press,
a black plate on every held one,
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

#### Scenario: Hold and press read apart
- **WHEN** the main screen shows with no flash running, before a press on it
- **THEN** `HOLD`, `/effort high`, `/effort max`, the microphone, `/clear`, `Esc`, `exit` and the Back mark stand white on a black plate,
  and `TAP`, the four arrows and the Enter arrow stand black in a thin frame

#### Scenario: The board
- **WHEN** the link comes up with voice off and no flash running, before a press on the main screen
- **THEN** a frame read off the device equals board `D_Main`

#### Scenario: Nothing clipped
- **WHEN** the app is open, in any state
- **THEN** every label is whole and stands clear of its neighbors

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
