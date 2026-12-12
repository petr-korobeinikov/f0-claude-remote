## MODIFIED Requirements

### Requirement: A hold's plate fits its label
Under any layout of the buttons, a hold of Up, Down, Left and Right SHALL be as wide as its label, cut as `main-screen` cuts it, with the label's margins,
an unassigned hold's label taking no width:
at least a hold's least, at most its half on `D_Main`, and for Right the least of its widths that holds it.
The label SHALL stand centered, a spare pixel after it,
and the half SHALL keep its edge beside its tap, the plate's outline and its black or look following it.

#### Scenario: Fitted
- **WHEN** the folder's only file is the built-in layout written as its ten blocks, named `OpenSpec`,
  but Up's hold reads `text: propose`, Down's `text: apply`, and Right's `mark: Enter` with no `text`;
  the application is launched, and Back is tapped twice
- **THEN** the frame equals `D_layout_fit_openspec`, the battery's box aside,
  but for Right's hold, which shows Enter's arrow in x 94..102 in place of the microphone

#### Scenario: At its least
- **WHEN** the folder's only file is `main-screen`'s `The other halves`'
- **THEN** Down's plate stands in x 43..67 and Left's in x 23..42, their holds at their least beside their taps,
  and nothing stands left of either plate in its rows

## REMOVED Requirements

### Requirement: An unassigned hold keeps its half
**Reason**: An unassigned hold stands at its least, as `A hold's plate fits its label` now sizes every hold.
**Migration**: `Halves left as they were`' file gives the plates `main-screen`'s `Halves on the board` now draws.
