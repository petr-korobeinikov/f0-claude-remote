## MODIFIED Requirements

### Requirement: Left and Right on the layout's row move to another layout
On the options, a tap on Right on `Layout`'s row SHALL open the layout `layout-choice` answers for the next layout,
and a tap on Left the one `layout-choice-previous` answers, as the next layout's cell does:
the row SHALL read its name at once, the main screen SHALL take it, and `options.txt` SHALL keep it.
Neither SHALL send a key, buzz, flash or bring a notice.
Where none is answered the options SHALL stay, and the status row SHALL say so.
The keymap's suite SHALL pin both answers.

#### Scenario: Right and Left
- **WHEN** the folder holds the `Next and round` files and the card no `options.txt`,
  the application is launched, its notice ended, Back tapped, then Right, Left and Left, then Back
- **THEN** the frames after Back and the first Left equal `E_options_layout`
  with `Read` in place of `OpenSpec`, those after Right and the second Left equal it,
  then one equals `Next and round`'s second, the status row's end aside;
  `options.txt` reads `Layout: 30-spec`, and nothing buzzes, flashes or tells of `20-broken`

#### Scenario: No other layout
- **WHEN** the folder holds `10-read` alone, the application is launched, Back tapped, then Right, Left and Back within 3 s
- **THEN** the options' frames equal `Right and Left`'s first, and then the status row reads `No next layout`

#### Scenario: The keymap's answers
- **WHEN** a keymap opened with a list whose first row is the layout's is tapped Right, then Left, on that row,
  on the options with the link and with none
- **THEN** it answers the action that asks for the next layout, then the one that asks for the layout before,
  every value and the cursor as they were
