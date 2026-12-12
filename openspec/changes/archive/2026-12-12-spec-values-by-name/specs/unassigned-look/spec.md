## MODIFIED Requirements

### Requirement: An unassigned half shows Tread when Unassigned picks it
Under any layout of the buttons and Unassigned `Tread`, an unassigned half SHALL show,
where `Dots` would show dots and in the same cells, dashes in `D_layout_fill_tread`'s lattice, `/` and `\` by turns,
as many as fit whole, centered, the spare pixel after them;
in OK, only those whose every pixel keeps the dots' side of the diagonal.

#### Scenario: Tread on the board
- **WHEN** the folder's only file is `main-screen`'s `Halves on the board`'s, Unassigned is turned `Tread`, and Back is tapped
- **THEN** the frame equals `main-screen`'s `Halves on the board`'s but in the plates and OK's element it names,
  which equal `D_layout_fill_tread`'s

#### Scenario: Tread in the other halves
- **WHEN** the folder's only file is `main-screen`'s `The other halves`', and Unassigned is turned `Tread`
- **THEN** OK's tap shows 10 dashes in x 59..72 of rows 33..46;
  Up's tap 4 in x 57..64 of rows 17..21, and Down's the same 38 rows lower;
  Down's hold 4 in x 45..52 of rows 55..59, and Left's hold 2 in x 26..29 of rows 36..40
