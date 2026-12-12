## MODIFIED Requirements

### Requirement: A plate's halves fit their labels
Under any layout of the buttons, each half of Up, Down, Left and Right SHALL be as wide as its whole label with the label's margins,
one before it and one after it, which differs for a text and for a mark alone; an unassigned label takes no width,
but no narrower than its least: a tap's width on `D_Main`, or a hold's least.
The plate SHALL keep `D_Main`'s outer edge and end past both halves, Right's at x 99, or 107 to 117 by 2, the spare pixels to the hold.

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

#### Scenario: Text in a tap
- **WHEN** the folder's only file is the built-in layout written as its ten blocks, named `Read`,
  but Up's, Down's and Left's taps read `text: PgUp`, `PgDn` and `Tab` with no `mark`,
  Up's, Left's and Right's holds `mark: Voice`, `Enter` and `Voice` with no `text`, and Down's hold `text: apply`;
  Back is tapped twice after the launch
- **THEN** the frame equals `D_share_text`, the battery's box aside
