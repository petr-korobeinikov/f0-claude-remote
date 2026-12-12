## REMOVED Requirements

### Requirement: Holding Back leaves the app
**Reason**: Its text and a scenario's name called a tap a short press; OpenSpec keeps a modified requirement's scenario names, so it is added again as `Holding Back ends the app`.
**Migration**: None; the behavior and every scenario stand under the new name.

## ADDED Requirements

### Requirement: Holding Back ends the app
Holding Back for the device's long press SHALL end the app, from the options as from the main screen,
and a tap SHALL end nothing,
except on `D_stopped`, where Back's press ends it at once.

#### Scenario: Long press
- **WHEN** Back is held until the long press fires
- **THEN** the app ends and the device returns to the screen it was started from

#### Scenario: A tap
- **WHEN** Back is tapped on any board but `D_stopped`
- **THEN** the app stays open, and its screen changes only as `options` says

#### Scenario: Stopped screen
- **WHEN** Back is pressed on `D_stopped`
- **THEN** the app ends at once, and the device returns to the screen it was started from

## MODIFIED Requirements

### Requirement: A sent action flashes its element
Effort high, effort max, clear, Esc and Enter SHALL each invert the inside of their part of their element for 400 ms,
and the four arrows theirs for 100 ms,
with the element's outline unchanged.

#### Scenario: The long flash
- **WHEN** one of the five acts
- **THEN** a frame read off the device equals its board,
  `D_sent_high`, `D_sent_max`, `D_sent_clear`, `D_sent_esc` or `D_sent_enter`,
  and 400 ms later one equals it with the flash gone

#### Scenario: The short flash
- **WHEN** an arrow acts
- **THEN** a frame read off the device equals `D_sent_up`, `D_sent_down`, `D_sent_left` or `D_sent_right`,
  and 100 ms later one equals it with the flash gone

#### Scenario: Only the half that acted flashes
- **WHEN** an action of Up, Down, Left, Right or OK flashes
- **THEN** the other half of its element does not change

#### Scenario: Acting again restarts it
- **WHEN** an action flashes while a flash runs
- **THEN** that action's flash shows and lasts its own duration from then on

#### Scenario: A series of arrow taps
- **WHEN** Up is tapped 5 times a second
- **THEN** frames read off the device alternate `D_sent_up` with its flash and without it, once per tap,
  and the developer sees each flash apart

#### Scenario: Voice takes over
- **WHEN** voice starts while a flash runs and stays on past its end
- **THEN** the voice screen shows throughout

### Requirement: A stopped offer has a screen of its own
Once the app stops offering the link, whatever is held,
the screen SHALL show board `D_stopped` until a button is pressed:
`D_disconnected`'s status row with no legend, `Reconnect stopped`, `Any button: retry`,
and the Back mark with `exit` in a thin outline, as a tap.

#### Scenario: Stopped
- **WHEN** the app stops offering the link
- **THEN** a frame equals `D_stopped`

#### Scenario: Stopped with OK still down
- **WHEN** OK stays down on `D_disc_voice` until the app stops offering the link
- **THEN** a frame equals `D_stopped`

#### Scenario: Started over
- **WHEN** a button but Back is pressed on `D_stopped`
- **THEN** a frame equals `D_disconnected`

### Requirement: The options have boards of their own
`D_Main` SHALL show a gear in a thin outline joined to Back's plate, for the tap that opens the options.
The options SHALL show the link's mark, `Options`,
and Back's plate, the Back mark and `EXIT` white on black joined to `BACK` in a thin outline,
above a line across the display, and below it a row for each option, its name left and its value right,
the cursor's row in an outline with its value between two arrows.

#### Scenario: Vibration
- **WHEN** Back is tapped on `D_Main` with both options `On` and the cursor on `Vibration`, then Right
- **THEN** a frame equals `E_options_vibration_on`, then `E_options_vibration_off`

#### Scenario: Backlight
- **WHEN** Down is tapped on `E_options_vibration_on`, then Right
- **THEN** a frame equals `E_options_backlight_on`, then `E_options_backlight_auto`

#### Scenario: No link
- **WHEN** the link drops on `E_options_vibration_on`
- **THEN** a frame equals `E_options_no_link`

### Requirement: The status follows the link
The screen SHALL show the ring, under the name of the layout of the buttons,
only while the Mac holds the link, which over Bluetooth means paired.
While the link is offered with none up and the options are closed, it SHALL show `No link` and `Reconnecting...` with no ring,
and `Keys are not sent` unless a voice was cut.
Every no-link board SHALL keep its two lines on the rows of `D_stopped`.

#### Scenario: Opened with no link
- **WHEN** the app opens with no Mac connected
- **THEN** a frame read off the device equals board `D_disconnected`

#### Scenario: The link drops
- **WHEN** the link drops on the main screen
- **THEN** a frame equals `D_disconnected`, with no press

#### Scenario: The link drops during a flash
- **WHEN** the link drops while a flash runs
- **THEN** a frame equals `D_disconnected`, and stays equal past the flash's end

#### Scenario: Nothing jumps
- **WHEN** OK is released on `D_disc_voice`, or the offer stops on `D_disconnected`
- **THEN** the two lines stay on their rows

#### Scenario: The legend
- **WHEN** the developer looks at `D_disconnected` on the device
- **THEN** the status row ends in `HOLD`, white on black, with no `TAP`

### Requirement: USB has boards of its own
Once USB is taken, the status row SHALL show a USB mark where Bluetooth's boards show theirs,
`Connect the cable` in place of `Reconnecting...`,
and, on `D_usb_disconnected` alone, Right's hold for Bluetooth, white on black, reading `Switch to` and the Bluetooth mark,
with the legend of `D_disconnected`.

#### Scenario: Boards
- **WHEN** the app is on USB
- **THEN** `D_usb_main`, `D_usb_voice`, `D_usb_disconnected`, `D_usb_disc_voice` and `D_usb_stopped`
  stand in for `D_Main`, `D_voice`, `D_disconnected`, `D_disc_voice` and `D_stopped`

#### Scenario: A flash
- **WHEN** an action flashes on USB
- **THEN** its element flashes as on Bluetooth, under the USB mark

#### Scenario: On Bluetooth
- **WHEN** the app is on Bluetooth
- **THEN** no status row shows a USB mark

#### Scenario: The legend on USB
- **WHEN** the developer looks at `D_usb_disconnected` on the device
- **THEN** the status row ends in `HOLD`, white on black, with no `TAP`

### Requirement: No link shows Right's hold for USB
`D_disconnected` alone SHALL show Right's hold for USB, white on black, reading `Switch to` and the USB mark,
and a legend of `HOLD` alone, white on black, ending the status row where `D_Main`'s legend ends.
`D_disc_voice` SHALL show no legend.

#### Scenario: Right's hold for USB
- **WHEN** the developer looks at `D_disconnected` on the device
- **THEN** Right's hold shows white on black, reading `Switch to` and the USB mark
