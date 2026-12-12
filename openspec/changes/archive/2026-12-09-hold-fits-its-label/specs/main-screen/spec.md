## MODIFIED Requirements

### Requirement: A hold's text is cut to its half
Under any layout of the buttons, the hold's half of Up, Down, Left and Right SHALL cut its label
to its half on `D_Main` less the label's margins:
the mark, then the text past it by the mark's gap, or in its place with no mark, in what is left.
A text wider than that SHALL be cut as `status-row` cuts a name,
to its longest start no wider than that less the width of `...`, with `...` after it,
and where less than the width of `...` is left the half SHALL draw no text.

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
  and Right's the Enter arrow alone, less than the width of `...` being left, in x 94..102 of a hold at the middle of Right's widths

### Requirement: A long text does not slow the screen
Under any layout of the buttons, however long a label's text, the screen SHALL answer a press within a second.

#### Scenario: A label that fills its file
- **WHEN** the folder's only file is 4096 bytes, the built-in layout written as its ten blocks, each field ended by LF,
  the `text` of Up's hold as many `W` as fill the file, and Back is tapped twice
- **THEN** Up's hold reads the slash at x 11 and `WWWW...` in x 15..51,
  and the main screen is back within a second of the second tap
