## MODIFIED Requirements

### Requirement: On the options the arrows and Back act
On the options a tap on Down SHALL move the cursor to the next row and Up to the one before,
a tap on Right SHALL give the cursor's option its next value and Left the one before,
or on `Layout`'s row move as `options-layout-row` says,
holding Back SHALL end the app,
and no gesture but these and Back's tap SHALL do anything.
None SHALL send a key, buzz or flash.
The cursor SHALL stand on the first row when the app opens,
and SHALL move on a tap of Up or Down on the options alone.

#### Scenario: The cursor
- **WHEN** the options open for the first time since a launch with the built-in layout, and Up is tapped, then Down
- **THEN** the cursor's outline stands on `Vibration`, on `Backlight`, then on `Vibration`

#### Scenario: A value
- **WHEN** Left or Right is tapped on `Vibration` or `Backlight`
- **THEN** the row under the cursor shows its other value, and every other row what it had

#### Scenario: Every other gesture
- **WHEN** OK is tapped and held on the options, and Up, Down, Left and Right are held
- **THEN** the options do not change, voice does not start, and no key is sent

#### Scenario: Exit
- **WHEN** Back is held on the options until the long press fires
- **THEN** the app ends

#### Scenario: The cursor stays
- **WHEN** the cursor stands on `Backlight`, and the options are closed and opened again
- **THEN** the cursor's outline stands on `Backlight`

## ADDED Requirements

### Requirement: The cursor and a value step round
On the options the cursor SHALL step round the rows, the first following the last on Down and the last preceding the first on Up,
and the option under it round its values, the first following the last on Right and the last preceding the first on Left,
however many rows or values there are.

#### Scenario: Round the rows
- **WHEN** a file gives the layout, the options open for the first time since a launch, and Down is tapped four times, then Up four times
- **THEN** the cursor's outline stands on `Unassigned`, `Vibration`, `Backlight` and `Layout`,
  then on `Backlight`, `Vibration`, `Unassigned` and `Layout`, every row's value as it was, and no key is sent

#### Scenario: Round the values to the right
- **WHEN** a file gives the layout, the cursor stands on `Unassigned`, which shows Dots, and Right is tapped three times
- **THEN** the row shows Tread, Cross, then Dots, each time with every other row and the cursor as they were, and no key is sent

#### Scenario: Round the values to the left
- **WHEN** that row shows Dots, and Left is tapped three times
- **THEN** it shows Cross, Tread, then Dots

#### Scenario: The row's option
- **WHEN** a file gives the layout, the cursor stands on `Vibration`, the third of four rows, and Right is tapped
- **THEN** `Vibration` shows its other value, and every other row what it had
