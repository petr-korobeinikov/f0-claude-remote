# unassigned-look Specification

## Purpose

Says how an unassigned half of the main screen looks while the option `Unassigned` picks Tread or Cross, beside `main-screen`'s dots.

## Requirements

### Requirement: An unassigned half shows Tread when Unassigned picks it
Under any layout of the buttons and Unassigned `Tread`, an unassigned half SHALL show,
where `Dots` would show dots and in the same cells, 2 px dashes, `/` and `\` by turns,
4 px apart in a row, the rows 3 px apart and every second one 2 px to the right,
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

### Requirement: An unassigned half shows Cross when Unassigned picks it
Under any layout of the buttons and Unassigned `Cross`, an unassigned half SHALL show,
where `Dots` would show dots, one 5 by 5 `×` at the middle of the same cells, the spare pixel after it;
in OK, whose middle lies on the diagonal, where `Cross on the board` and `Cross in the other halves` place it.

#### Scenario: Cross on the board
- **WHEN** the folder's only file is `Halves on the board`'s, Unassigned is turned `Cross`, and Back is tapped
- **THEN** the frame equals `Halves on the board`'s but in the plates and OK's element it names, which equal `D_layout_fill_cross`'s:
  a cross each, centered on (49, 19) in Up's hold, (37, 38) in Left's tap, (84, 38) in Right's tap, (94, 38) in its hold
  and (53, 36) in OK's

#### Scenario: Cross in the other halves
- **WHEN** the folder's only file is `main-screen`'s `The other halves`', and Unassigned is turned `Cross`
- **THEN** the crosses are centered on (68, 42) in OK's tap, (61, 19) in Up's tap, (61, 57) in Down's,
  (49, 57) in Down's hold and (28, 38) in Left's
