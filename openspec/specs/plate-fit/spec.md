# plate-fit Specification

## Purpose

Says how wide the two halves of a plate stand on the main screen: as their labels need, within what the recess leaves.

## Requirements

### Requirement: A plate's halves fit their labels
Under any layout of the buttons, each half of Up, Down, Left and Right SHALL be as wide as its whole label with the label's margins,
one before it and one after it, which differs for a text and for a mark alone; an unassigned label takes no width,
but no narrower than its least: a tap's width on `D_Main`, or a hold's least.
The plate SHALL keep `D_Main`'s outer edge and end past both halves, Right's only where its end clears the recess's diagonal, the spare pixels to the hold.

#### Scenario: Fitted
- **WHEN** the folder's only file is the built-in layout written as its ten blocks, named `OpenSpec`,
  but Up's hold reads `text: propose`, Down's `text: apply`, and Right's `mark: Enter` with no `text`;
  the app is launched, and Back is tapped twice
- **THEN** the frame equals `D_layout_fit_openspec`, the battery's box aside,
  but for Right's hold, which shows Enter's arrow, centered, in place of the microphone

#### Scenario: At its least
- **WHEN** the folder's only file is `main-screen`'s `The other halves`'
- **THEN** Down's and Left's plates stand at their least, each half at its least,
  and nothing stands left of either plate in its rows

#### Scenario: Text in a tap
- **WHEN** the folder's only file is the built-in layout written as its ten blocks, named `Read`,
  but Up's, Down's and Left's taps read `text: PgUp`, `PgDn` and `Tab` with no `mark`,
  Up's, Left's and Right's holds `mark: Voice`, `Enter` and `Voice` with no `text`, and Down's hold `text: apply`;
  Back is tapped twice after the launch
- **THEN** the frame equals `D_share_text`, the battery's box aside

### Requirement: Halves too wide for their plate
Where a plate's halves need more than its widest, `D_Main`'s or, for Right, the widest that clears the recess's diagonal,
the narrower SHALL keep its width if the wider is left its least, the tap counted narrower on a tie, and the wider SHALL take the rest;
else the plate SHALL split in two, the spare pixel to the hold.

#### Scenario: Both long
- **WHEN** the folder's only file is the built-in layout written as its ten blocks, named `OpenSpec`,
  but Up's tap reads `mark: Command`, `text: openspec-explore`, Up's hold `text: openspec-propose`,
  Down's hold `text: openspec-apply-change`, Left's tap `mark: Command`, `text: compact`,
  and Right's tap `text: Shift+Tab` with no `mark`;
  Back is tapped twice after the launch
- **THEN** the frame equals `D_share_long`, the battery's box aside

#### Scenario: A tap's text
- **WHEN** the folder's only file is the built-in layout written as its ten blocks,
  but Up's tap adds `text: scroll` and Left's reads `text: back` with no `mark`
- **THEN** Up's tap reads the up arrow and `scroll` whole, its hold the slash and `eff...`;
  Left's tap `back` whole, its hold the slash alone
