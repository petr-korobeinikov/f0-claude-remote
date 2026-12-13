## REMOVED Requirements

### Requirement: Left and Right on the layout's row move to another layout
**Reason**: Its last clause names a suite, and `The keymap's answers` reads the keymap's interface.

**Migration**: The requirement on Right and Left on `Layout`'s row takes the rest, with `Right and Left`, `No other layout`, and `With no link` in place of `The keymap's answers`.

## ADDED Requirements

### Requirement: Right and Left on `Layout`'s row open the next layout and the one before
On the options, a tap on Right on `Layout`'s row SHALL open the next layout, as `layout-choice` says,
and a tap on Left the layout before, as `layout-choice-previous` says, as the next layout's cell does:
the row SHALL read its name at once, the main screen SHALL take it, and `options.txt` SHALL keep it.
Neither SHALL send a key, buzz, flash or bring a notice.
Where there is none the options SHALL stay, and the status row SHALL say so.

#### Scenario: Right and Left
- **WHEN** the folder holds the `Next and round` files and the card no `options.txt`,
  the app is launched, its notice ended, Back tapped, then Right, Left and Left, then Back
- **THEN** the frames after Back and the first Left equal `E_options_layout`
  with `Read` in place of `OpenSpec`, those after Right and the second Left equal it,
  then one equals `Next and round`'s second, the status row's end aside;
  `options.txt` reads `Layout: 30-spec`, and nothing buzzes, flashes or tells of `20-broken`

#### Scenario: No other layout
- **WHEN** the folder holds `10-read` alone, the app is launched, Back tapped, then Right, Left and Back within 3 s
- **THEN** the options' frames equal `Right and Left`'s first, and then the status row reads `No next layout`

#### Scenario: With no link
- **WHEN** the app is launched as in `Right and Left`, its notice ended, Back tapped,
  the link dropped on the options, then Right and Left tapped
- **THEN** `Layout`'s row reads `OpenSpec`, then `Read`, under the no-link mark, every other row and the cursor as they were
