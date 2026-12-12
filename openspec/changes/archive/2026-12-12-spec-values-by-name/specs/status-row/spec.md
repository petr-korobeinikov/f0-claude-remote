## MODIFIED Requirements

### Requirement: A long name is cut
A name wider than its room in the row SHALL be cut to its longest start no wider than that room less the width of `...`, with `...` after it.
Whole or cut, a name SHALL end short of x 74, where the legend starts,
and read alike in every status row that reads it.
However long the name, the screen SHALL answer a press within a second.

#### Scenario: A long name
- **WHEN** the folder's only file is the built-in layout written as its ten blocks, with the `Name` `OpenSpec review`
- **THEN** the row reads `OpenSpec...` in x 12..69, as `D_layout_long`'s does, before Back's two taps and after them

#### Scenario: The widest cut
- **WHEN** that file's `Name` is `11111111111`, eleven of them
- **THEN** the row reads nine of them and `...`, ending at x 73, the legend whole

#### Scenario: A name that fills its file
- **WHEN** the folder's only file is 4096 bytes, its three opening fields, each ended by LF, the `Name` 4047 `W`,
  and Back is tapped twice
- **THEN** the row reads `WWWW...`, and the main screen is back within a second of the second tap

### Requirement: A sent label is cut to the row
Under any layout of the buttons, the status row SHALL draw the label after `Sent:` from x 41, in the room `D_sent_long` gives it:
the mark, then the text past it by the mark's gap, or in its place with no mark, in what is left,
whichever half of the ring the label stands in, and whatever that half shows of it.
A text wider than what is left SHALL be cut as `main-screen`'s `A label is cut to its half` cuts one,
and whole or cut the label SHALL end short of x 98, a column before the battery.

#### Scenario: A long label named
- **WHEN** the folder's only file is the built-in layout written as its ten blocks,
  but the `text` of Up's hold reads `effortishe ultramegahigh`,
  and the row is drawn naming Up's hold and read off the device
- **THEN** the row equals `D_sent_long`'s, the battery's box aside:
  the slash at x 41 and `effortishe u...` in x 45..96,
  while Up's hold on the ring reads `effortish...` after its slash

#### Scenario: A tap's text named
- **WHEN** Up's tap of that file adds `text: scroll`, and the row is drawn naming Up's tap
- **THEN** the row equals `D_sent_up`'s with `scroll` in x 49..69 after the arrow,
  while Up's tap on the ring reads the arrow and `scroll` too, and its hold `eff...` after its slash
