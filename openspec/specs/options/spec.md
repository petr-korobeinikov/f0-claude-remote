# options Specification

## Purpose
Lets the user change how the app behaves from the device itself,
on a screen of options that a tap on Back opens from the main screen.

## Requirements

### Requirement: A tap on Back opens and closes the options
A tap on Back on `D_Main` SHALL open the options, and a tap on Back on the options SHALL close them,
each with no buzz, no flash and no key sent.
On any other board a tap on Back SHALL open nothing.

#### Scenario: Opened
- **WHEN** Back is tapped on `D_Main`
- **THEN** the options show, the device does not vibrate, and no key is sent

#### Scenario: Closed
- **WHEN** Back is tapped on the options with the link up
- **THEN** `D_Main` shows

### Requirement: Vibration can be turned off
The options SHALL hold Vibration, `On` or `Off`, and it SHALL be `On` until it is changed.
While it is `Off` no action SHALL vibrate the device, and each SHALL act and flash as with it `On`.
A change SHALL hold from the next action, and across launches, until the next change.

#### Scenario: Off
- **WHEN** Vibration is `Off`, and Up is tapped on `D_Main`
- **THEN** the up arrow acts, a frame equals `D_sent_up`, and the device does not vibrate

#### Scenario: On again
- **WHEN** Vibration is `On` again, and Up is tapped on `D_Main`
- **THEN** the device vibrates once

#### Scenario: Opened again
- **WHEN** the app ends with Vibration `Off` and opens again
- **THEN** the options show Vibration `Off`

### Requirement: The options outlast a lost link
A link lost on the options SHALL leave them open under the no-link mark,
and its return SHALL bring the link's mark back.
With no link a tap on Back SHALL show `D_disconnected`,
and 60 s after the drop `D_stopped` SHALL take the options' place.
Vibration SHALL keep its value throughout.

#### Scenario: Dropped and back
- **WHEN** the Mac's settings disconnect the device on the options, and the Mac connects again by itself
- **THEN** the options show the no-link mark, then the link's, with no press

#### Scenario: Closed with no link
- **WHEN** the link drops on the options, and Back is tapped
- **THEN** `D_disconnected` shows, and `D_stopped` 60 s after the drop

#### Scenario: Stopped
- **WHEN** 60 s pass with no link from a drop on the options
- **THEN** `D_stopped` shows, and Vibration keeps its value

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

### Requirement: Backlight can be left to the device
The options SHALL hold Backlight, `On` or `Auto`, and it SHALL be `On` until it is changed.
`On` SHALL keep the backlight on and `Auto` leave it to the device's Backlight Time,
each as `app-screen`'s `The backlight follows the offer` says.
A change SHALL hold at once, and across launches, until the next change.

#### Scenario: Opened again
- **WHEN** the app ends with Backlight `Auto` and opens again
- **THEN** the options show Backlight `Auto`

### Requirement: Unassigned picks how an unassigned half looks
While a file gives the layout of the buttons, the options SHALL hold Unassigned: Dots, Tread or Cross,
Dots until it is changed, its value shown as a preview of the look at true size, as `E_options_unassigned_*` draw it.
Every unassigned half on the main screen SHALL show the look chosen, as `main-screen` has it.
A change SHALL hold at once, and across launches, until the next change.

#### Scenario: Stepped
- **WHEN** the folder holds `layout-switch`'s `Next and round` files and the card no `options.txt`,
  the app is launched, its notice ended by a tap of OK, Up held once, Back tapped, then Down,
  then Right three times, then Left
- **THEN** the frames after Down and each tap equal `E_options_unassigned_dots`, `_tread`, `_cross`, `_dots`, then `_cross`

#### Scenario: Opened again
- **WHEN** the app ends with Unassigned `Cross`, opens again, its notice ended by a tap of OK,
  and Back is tapped, then Down
- **THEN** a frame equals `E_options_unassigned_cross`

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
