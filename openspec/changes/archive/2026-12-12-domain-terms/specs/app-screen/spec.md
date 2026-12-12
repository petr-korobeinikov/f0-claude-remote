## MODIFIED Requirements

### Requirement: A sent action flashes its element
Effort high, effort max, clear, Esc and Enter SHALL each invert the inside of their part of their element for 400 ms,
and the four arrows theirs for 100 ms,
with the element's frame unchanged.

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

### Requirement: The status follows the link
The screen SHALL show the ring, under the name of the layout of the buttons,
only while the Mac holds the link, which over Bluetooth means paired.
While the link is offered with none up and the options are closed, it SHALL show `No link` and `Reconnecting...` with no ring,
and `Keys are not sent` unless a voice was cut.
Every no-link board SHALL keep its two lines on the rows of `D_stopped`.

#### Scenario: Opened with no link
- **WHEN** the application opens with no Mac connected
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
- **THEN** the status row ends in `HOLD`, white on a black plate, with no `TAP`

### Requirement: USB has boards of its own
Once USB is taken, the status row SHALL show a USB mark where Bluetooth's boards show theirs,
`Connect the cable` in place of `Reconnecting...`,
and, on `D_usb_disconnected` alone, Right's hold for Bluetooth on a black plate reading `Switch to` and the Bluetooth mark,
with the legend of `D_disconnected`.

#### Scenario: Boards
- **WHEN** the application is on USB
- **THEN** `D_usb_main`, `D_usb_voice`, `D_usb_disconnected`, `D_usb_disc_voice` and `D_usb_stopped`
  stand in for `D_Main`, `D_voice`, `D_disconnected`, `D_disc_voice` and `D_stopped`

#### Scenario: A flash
- **WHEN** an action flashes on USB
- **THEN** its element flashes as on Bluetooth, under the USB mark

#### Scenario: On Bluetooth
- **WHEN** the application is on Bluetooth
- **THEN** no status row shows a USB mark

#### Scenario: The legend on USB
- **WHEN** the developer looks at `D_usb_disconnected` on the device
- **THEN** the status row ends in `HOLD`, white on a black plate, with no `TAP`

### Requirement: No link shows Right's hold for USB
`D_disconnected` alone SHALL show Right's hold for USB, on a black plate reading `Switch to` and the USB mark,
and a legend of `HOLD` alone, white on a black plate, ending the status row where `D_Main`'s legend ends.
`D_disc_voice` SHALL show no legend.

#### Scenario: Right's hold for USB
- **WHEN** the developer looks at `D_disconnected` on the device
- **THEN** Right's hold shows on a black plate reading `Switch to` and the USB mark
