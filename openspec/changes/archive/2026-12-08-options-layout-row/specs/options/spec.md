## MODIFIED Requirements

### Requirement: On the options the arrows and Back act
On the options a tap on Down SHALL move the cursor to the next row and Up to the one before,
a tap on Left or Right SHALL give the option under the cursor its other value,
or on `Layout`'s row move as `options-layout-row` says,
holding Back SHALL end the application,
and no gesture but these and Back's tap SHALL do anything.
None SHALL send a key, buzz or flash.
The cursor SHALL stand on the first row when the application opens,
and SHALL move on a tap of Up or Down on the options alone.

#### Scenario: The cursor
- **WHEN** the options open for the first time since a launch with the built-in layout, and Up is tapped, then Down
- **THEN** the cursor's frame stands on `Vibration`, on `Backlight`, then on `Vibration`

#### Scenario: A value
- **WHEN** Left or Right is tapped on `Vibration` or `Backlight`
- **THEN** the row under the cursor shows its other value, and every other row what it had

#### Scenario: Every other gesture
- **WHEN** OK is tapped and held on the options, and Up, Down, Left and Right are held
- **THEN** the options do not change, voice does not start, and no key is sent

#### Scenario: Exit
- **WHEN** Back is held on the options until the long press fires
- **THEN** the application ends

#### Scenario: The cursor stays
- **WHEN** the cursor stands on `Backlight`, and the options are closed and opened again
- **THEN** the cursor's frame stands on `Backlight`
