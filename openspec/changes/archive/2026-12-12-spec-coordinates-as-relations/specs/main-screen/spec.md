## MODIFIED Requirements

### Requirement: A label is cut to its half
Under any layout of the buttons, a tap's or a hold's half of Up, Down, Left and Right
SHALL cut its label to the width `plate-fit` gives the half less the label's margins:
the mark, then the text past it by the mark's gap, or in its place with no mark, in what is left.
A text wider than that SHALL be cut as `status-row` cuts a name;
where less than the width of `...` is left, or a mark's text reads `...` alone, the half SHALL draw no text.

#### Scenario: The built-in labels
- **WHEN** the application is launched with no folder `layout`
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
SHALL show, in place of a label and of a hold's black plate, dots in `D_layout_fill_dots`'s lattice:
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
- **WHEN** the application is launched with no folder `layout`
- **THEN** each hold's slash and text start on one row, as far under its plate's top as every other hold's,
  and the frame equals `D_Main` with the name's place as `D_layout_default` draws it

#### Scenario: Marks alone
- **WHEN** the folder's only file is the built-in layout written as its ten blocks,
  but Up's tap reads `mark: Voice`, Up's hold `mark: Voice` and Right's hold `mark: Down`, both holds with no `text`,
  OK's tap `mark: Up` and OK's hold `mark: Enter`
- **THEN** each mark stands centered in its half, the spare pixel right and below:
  the small microphone on Up's tap and, white, on the same rows of Up's hold, and the down arrow, white, on Right's hold;
  the up arrow on OK's tap, and Enter's arrow, white, on OK's hold, where `D_Main` centers its own
