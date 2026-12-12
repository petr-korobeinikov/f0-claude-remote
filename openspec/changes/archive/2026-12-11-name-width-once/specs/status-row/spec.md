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
