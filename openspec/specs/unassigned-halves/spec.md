# unassigned-halves Specification

## Purpose

Says what an unassigned half of the main screen shows while the option `Unassigned` picks Tread or Cross, beside `main-screen`'s dots.

## Requirements

### Requirement: An unassigned half shows Tread when Unassigned picks it
Under any layout of the buttons and Unassigned `Tread`, an unassigned half SHALL show, in the cells `Dots` would fill,
the dashes of `D_layout_fill_tread`'s lattice, `/` and `\` by turns, as many as the cells hold whole, centered;
in OK, only those where `Dots` would keep its dots, on the half's side of the diagonal and clear of it.

#### Scenario: Tread on the board
- **WHEN** the folder's only file is `main-screen`'s `Halves on the board`'s, Unassigned is turned `Tread`, and Back is tapped
- **THEN** the frame equals `main-screen`'s `Halves on the board`'s but in the plates and OK's element it names,
  which equal `D_layout_fill_tread`'s

#### Scenario: Tread in the other halves
- **WHEN** the folder's only file is `main-screen`'s `The other halves`', and Unassigned is turned `Tread`
- **THEN** OK's tap, Up's tap, Down's tap, Down's hold and Left's hold show dashes, `/` and `\` by turns, each whole inside its half's cells:
  10 in OK's tap, all on the tap's side of the diagonal and clear of its line, 4 in each of Up's tap, Down's tap and Down's hold,
  and 2 in Left's hold; Down's tap shows them as Up's does

### Requirement: An unassigned half shows Cross when Unassigned picks it
Under any layout of the buttons and Unassigned `Cross`, an unassigned half SHALL show one `×`, as `D_layout_fill_cross` draws it,
centered in the cells `Dots` would fill;
in OK, whose middle lies on the diagonal, at the middle of the half, where `main-screen`'s `Where a label stands` puts a mark alone.

#### Scenario: Cross on the board
- **WHEN** the folder's only file is `main-screen`'s `Halves on the board`'s, Unassigned is turned `Cross`, and Back is tapped
- **THEN** the frame equals `main-screen`'s `Halves on the board`'s but in the plates and OK's element it names,
  which equal `D_layout_fill_cross`'s: one cross in each, centered in Up's hold, Left's tap, Right's tap and Right's hold,
  and in OK's hold where `D_Main` centers the microphone

#### Scenario: Cross in the other halves
- **WHEN** the folder's only file is `main-screen`'s `The other halves`', and Unassigned is turned `Cross`
- **THEN** OK's tap, Up's tap, Down's tap, Down's hold and Left's hold show one cross each,
  centered in its half's cells, and OK's where `D_Main` centers the Enter arrow
