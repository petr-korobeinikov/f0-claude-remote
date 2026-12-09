# plate-fit Specification

## Purpose

Says how wide a hold's plate stands on the main screen: as its label needs, within what the recess leaves, decided in the core.

## Requirements

### Requirement: A hold's plate fits its label
Under any layout of the buttons, an assigned hold of Up, Down, Left and Right SHALL be as wide as its label, cut as `main-screen` cuts it, and 5 px:
at least 11 px for Up and Down and 9 for Left, at most its half on `D_Main`, and for Right 9, 17 or 19 px, the least that holds it.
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
from the label's width, the 5 px around it and the widths its button allows:
the least allowed width that holds the label and the 5 px, the widest where none does,
and the label at half the spare pixels, a pixel dropped.
A suite of its own SHALL pin it, and the UI SHALL size a hold's half by that answer alone.

#### Scenario: Exact
- **WHEN** the core is asked for a label 46 px wide in Up's widths, 11 to 51
- **THEN** it answers 51 px, the label 2 px in

#### Scenario: Raised to the least
- **WHEN** it is asked for a label 0 px wide in Up's widths
- **THEN** it answers 11 px, the label 5 px in

#### Scenario: Between Right's widths
- **WHEN** it is asked for labels 9 and 14 px wide in Right's widths, 9, 17 and 19
- **THEN** it answers 17 px, the label 4 px in, and 19 px, the label 2 px in

#### Scenario: Past every width
- **WHEN** it is asked for a label 15 px wide in Right's widths
- **THEN** it answers 19 px, the label 2 px in

#### Scenario: By that answer alone
- **WHEN** `git grep -n 'plate_fit(' -- src/ui` runs
- **THEN** it prints one line of `view_main.c`
