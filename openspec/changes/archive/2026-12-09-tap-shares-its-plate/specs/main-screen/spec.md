## RENAMED Requirements

- FROM: `### Requirement: A hold's text is cut to its half`
- TO: `### Requirement: A label is cut to its half`

- FROM: `### Requirement: A tap and OK show the mark alone`
- TO: `### Requirement: OK shows the mark alone`

## MODIFIED Requirements

### Requirement: A label is cut to its half
Under any layout of the buttons, a tap's or a hold's half of Up, Down, Left and Right
SHALL cut its label to the width `plate-fit` gives the half less the label's margins:
the mark, then the text past it by the mark's gap, or in its place with no mark, in what is left.
A text wider than that SHALL be cut as `status-row` cuts a name,
to its longest start no wider than that less the width of `...`, with `...` after it;
where less than the width of `...` is left, or a mark's text reads `...` alone, the half SHALL draw no text.

#### Scenario: The built-in labels
- **WHEN** the application is launched with no folder `layout`
- **THEN** `effort high`, `effort max`, `clear` and `Esc` stand whole:
  the frame equals `D_Main` with the name's place as `D_layout_default` draws it

#### Scenario: Long labels
- **WHEN** the folder's only file is the built-in layout written as its ten blocks, named `OpenSpec review`,
  but the `text` of its holds reads `openspec-propose` for Up, `openspec-apply-change` for Down,
  `Shift+Tab` for Left, with no `mark`, and `Escape twice` for Right
- **THEN** the frame equals `D_layout_long`

#### Scenario: A mark takes its room
- **WHEN** the folder's only file is the built-in layout written as its ten blocks,
  but Up's hold reads `mark: Enter`, Left's `mark: Up`, and Right's `mark: Enter` before its `text`
- **THEN** Up's hold reads the Enter arrow and `effort h...` in x 16..51,
  Left's the up arrow and `cle...` in x 14..30, short of its half's end,
  and Right's the Enter arrow and `E...` in x 102..112 of a hold taking what Right's widest leaves its tap

### Requirement: OK shows the mark alone
Under any layout of the buttons, each half of OK
SHALL draw its label's mark where `Where a label stands` puts a mark with no text beside it, and no text.

#### Scenario: A mark alone
- **WHEN** the folder's only file is the built-in layout written as its ten blocks,
  but OK's tap adds `text: send` and OK's hold `text: talk`
- **THEN** OK's element stands as `D_Main` draws it

### Requirement: A long text does not slow the screen
Under any layout of the buttons, however long a label's text, the screen SHALL answer a press within a second.

#### Scenario: A label that fills its file
- **WHEN** the folder's only file is 4096 bytes, the built-in layout written as its ten blocks, each field ended by LF,
  the `text` of Up's hold as many `W` as fill the file, and Back is tapped twice
- **THEN** Up's hold reads the slash at x 8 and `WWWW...` in x 12..48,
  and the main screen is back within a second of the second tap
