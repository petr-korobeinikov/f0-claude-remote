## MODIFIED Requirements

### Requirement: An unassigned half shows dots
Under any layout of the buttons and Unassigned `Dots`, an unassigned half of Up, Down, Left or Right,
as `host-tests`' `The core says whether a tap or a hold is assigned` tells one,
SHALL show, in place of a label and of a hold's black plate, dots in `D_layout_fill_dots`'s lattice:
as many rows, and dots in each, as the half's cells less the lattice's inset all round hold, centered, the spare pixel after them.
Every other half SHALL stand as with none unassigned.

#### Scenario: Halves on the board
- **WHEN** the folder's only file is the built-in layout written as its ten blocks, named `Minimal`,
  but with no block for Up's hold, Left's tap, Right's tap, Right's hold or OK's hold
- **THEN** the frame equals `D_Main` with `Minimal` in the name's place, outside Up's, Left's and Right's plates and OK's element;
  Left's plate equals `D_layout_fill_dots`'s;
  Up's is its outline and its arrow, with dots from x 6 to 50 in rows 16 and 20 and from x 8 to 52 in rows 18 and 22;
  and Right's is its outline alone, with dots at x 83 in rows 35 and 39 and at x 85 in rows 37 and 41,
  then from x 92 to 104 in the first two and from x 94 to 106 in the other two

#### Scenario: The other halves
- **WHEN** that file leaves out instead the blocks of Up's tap, Down's tap, Down's hold, Left's hold and OK's tap
- **THEN** Up's tap shows dots at x 58 and 62 in rows 16 and 20 and at x 60 and 64 in rows 18 and 22,
  and Down's tap the same 38 rows lower;
  Down's hold shows no plate, and dots from x 5 to 49 in rows 54 and 58 and from x 7 to 51 in rows 56 and 60;
  and Left's hold likewise, from x 5 to 29 in rows 35 and 39 and from x 7 to 31 in rows 37 and 41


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
