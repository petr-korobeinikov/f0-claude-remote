# options-layout-row Specification

## Purpose

Says when the options lead with the layout of the buttons in use,
what that row reads, and how Left and Right on it move to another layout.

## Requirements

### Requirement: The options lead with the layout while a file gives it
While a file of the folder gives the layout of the buttons in use, the options SHALL show `Layout` as their first row,
its value the layout's name, cut at the width of `status-row`'s `A long name is cut`, in the options' smaller font,
then `Unassigned`, `Vibration` and `Backlight`, three at once, as `options-scroll` shows them;
while the built-in layout is in use, `Vibration` and `Backlight` alone, as `options` has them.

#### Scenario: Shown
- **WHEN** the folder holds `layout-switch`'s `Next and round` files and the card no `options.txt`,
  the app is launched, its notice ended by a tap of OK, Up held once, then Back tapped, then Down three times
- **THEN** the frames after Back, the first Down and the third equal `E_options_layout`, `E_options_unassigned_dots`
  and `E_options_layout_scrolled`

#### Scenario: With the built-in layout
- **WHEN** the folder is not on the card, and Back is tapped on `D_Main`
- **THEN** a frame equals `E_options_vibration_on`

#### Scenario: A long name
- **WHEN** the folder's only file is `status-row`'s `A long name is cut` file, named `OpenSpec review`, and Back is tapped
- **THEN** a frame equals `E_options_layout_long`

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
