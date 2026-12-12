## Purpose

Says how wide a hold's plate stands on the main screen: as its label needs, within what the recess leaves, decided in the core.

## ADDED Requirements

### Requirement: A hold's plate fits its label
Under any layout of the buttons, an assigned hold of Up, Down, Left and Right SHALL be as wide as its label, cut as `main-screen` cuts it, with the label's margins:
at least a hold's least, at most its half on `D_Main`, and for Right the least of its widths that holds it.
The label SHALL stand centered, a spare pixel after it,
and the half SHALL keep its edge beside its tap, the plate's outline and black following it.

#### Scenario: Fitted
- **WHEN** the folder's only file is the built-in layout written as its ten blocks, named `OpenSpec`,
  but Up's hold reads `text: propose`, Down's `text: apply`, and Right's `mark: Enter` with no `text`;
  the application is launched, and Back is tapped twice
- **THEN** the frame equals `D_layout_fit_openspec`, the battery's box aside,
  but for Right's hold, which shows Enter's arrow in x 94..102 in place of the microphone

### Requirement: An unassigned hold keeps its half
Under any layout of the buttons, an unassigned hold of Up, Down, Left and Right SHALL keep its half on `D_Main`.

#### Scenario: Halves left as they were
- **WHEN** the folder's only file is `main-screen`'s `Halves on the board`'s
- **THEN** the frame equals the one that scenario gives

### Requirement: The core fits a plate
How wide a hold's half stands, and how far into it its label starts, SHALL be decided in `src/core/`,
from the label's width, the label's margins and the widths its button allows:
the least allowed width that holds the label and its margins, the widest where none does,
and the label at half the spare pixels, a pixel dropped.
A suite of its own SHALL pin it, and the UI SHALL size a hold's half by that answer alone.

#### Scenario: Exact
- **WHEN** the core is asked for a label that with its margins fills the widest of Up's widths
- **THEN** it answers that widest, the label at half the spare pixels

#### Scenario: Raised to the least
- **WHEN** it is asked for a label that takes no width in Up's widths
- **THEN** it answers the least of Up's widths, the label at half the spare pixels

#### Scenario: Between Right's widths
- **WHEN** it is asked for a label that with its margins needs a width between two of Right's widths, then one that needs Right's widest exactly
- **THEN** it answers the next width Right allows, then the widest, each label at half the spare pixels

#### Scenario: Past every width
- **WHEN** it is asked for a label that with its margins needs more than Right's widest
- **THEN** it answers Right's widest, the label at half the spare pixels

#### Scenario: By that answer alone
- **WHEN** `git grep -n 'plate_fit(' -- src/ui` runs
- **THEN** it prints one line of `view_main.c`
