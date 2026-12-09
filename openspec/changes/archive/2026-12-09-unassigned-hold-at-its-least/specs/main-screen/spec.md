## MODIFIED Requirements

### Requirement: An unassigned half shows dots
Under any layout of the buttons and Unassigned `Dots`, an unassigned half of Up, Down, Left or Right,
as `host-tests`' `The core says whether a tap or a hold is assigned` tells one,
SHALL show, in place of a label and of a hold's black plate, dots 4 px apart in a row,
the rows 2 px apart and every second one 2 px to the right:
as many rows, and dots in each, as the half's cells less 1 px all round hold, centered, the spare pixel after them.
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
