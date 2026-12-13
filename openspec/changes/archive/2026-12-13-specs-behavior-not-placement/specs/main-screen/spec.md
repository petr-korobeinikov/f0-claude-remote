## MODIFIED Requirements

### Requirement: An unassigned half shows dots
Under any layout of the buttons and Unassigned `Dots`, an unassigned half of Up, Down, Left or Right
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
