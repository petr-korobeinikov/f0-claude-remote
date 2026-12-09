## ADDED Requirements

### Requirement: Where a label stands
Under any layout of the buttons, a plate's text and the mark before it SHALL stand on one line,
the text's capitals starting 2 rows under the plate's top, as `D_Main` draws every hold.
A mark with no text beside it SHALL stand centered in its half, the spare pixel right and below,
and on OK in the middle of its half, where `D_Main` centers the Enter arrow and the microphone.
`Voice` SHALL show `Icons`' small microphone, but on OK's hold `D_Main`'s.

#### Scenario: One line
- **WHEN** the application is launched with no folder `layout`
- **THEN** Up's hold slash and `effort high` start in row 16, Down's hold's in row 54, Left's and Right's in row 35,
  and the frame equals `D_Main` with the name's place as `D_layout_default` draws it

#### Scenario: Marks alone
- **WHEN** the folder's only file is the built-in layout written as its ten blocks,
  but Up's tap reads `mark: Voice`, Up's hold `mark: Voice` and Right's hold `mark: Down`, both holds with no `text`,
  OK's tap `mark: Up` and OK's hold `mark: Enter`
- **THEN** the small microphone stands in x 59..63 of rows 16..22 on Up's tap and, white, in x 47..51 of the same rows on Up's hold;
  the down arrow, white, in x 95..101 of rows 36..39 on Right's hold;
  the up arrow in x 65..71 of rows 40..43 on OK's tap, and Enter's arrow, white, in x 49..57 of rows 33..39 on OK's hold

## MODIFIED Requirements

### Requirement: A tap and OK show the mark alone
Under any layout of the buttons, a tap's half of Up, Down, Left and Right and each half of OK
SHALL draw its label's mark where `Where a label stands` puts a mark with no text beside it, and no text.

#### Scenario: A mark alone
- **WHEN** the folder's only file is the built-in layout written as its ten blocks,
  but Up's tap adds `text: scroll`, OK's tap `text: send` and OK's hold `text: talk`,
  and Left's tap reads `text: back` with no `mark`
- **THEN** those four halves stand as `D_Main` draws them, but Left's tap, which is empty
