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
- **THEN** Up's hold reads the Enter arrow and `effort h...` in x 16..51,
  Left's the up arrow and `cle...` in x 14..30, short of its half's end,
  and Right's the Enter arrow and `E...` in x 102..112 of a hold taking what Right's widest leaves its tap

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
  but in Up's, Left's and Right's plates and OK's element, x 3..67 of rows 14..24, x 3..42 and x 80..109 of rows 33..43
  and x 46..75 of rows 28..48, which equal `D_layout_fill_dots`'s

#### Scenario: The other halves
- **WHEN** that file leaves out instead the blocks of Up's tap, Down's tap, Down's hold, Left's hold and OK's tap
- **THEN** Up's tap shows dots at x 58 and 62 in rows 16 and 20 and at x 60 and 64 in rows 18 and 22,
  and Down's tap the same 38 rows lower;
  Down's hold shows no black, and dots at x 46 and 50 in rows 54 and 58 and at x 48 and 52 in rows 56 and 60;
  and Left's hold likewise, at x 25 and 29 in rows 35 and 39 and at x 27 and 31 in rows 37 and 41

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
  and its tap shows 12 dots, from x 61, 65 and 69 in row 46 to x 71 alone in row 36
