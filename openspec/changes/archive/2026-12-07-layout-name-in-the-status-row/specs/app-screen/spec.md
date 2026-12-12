# Spec Delta

## MODIFIED Requirements

### Requirement: Voice has a screen of its own
While voice is on, the screen SHALL show, white on black,
the Bluetooth mark and the name of the layout of the buttons, as `status-row` gives it, above a line across the display,
a microphone, `Listening` and `Release OK to stop`,
with no legend and no ring.
When the hold of Up, Down, Left or Right started voice,
that button's arrow SHALL take `OK`'s place, `Release` before it and `to stop` after it, as `D_voice_down_icon` spaces them,
standing on the line as `Sent:` stands it.

#### Scenario: Voice on
- **WHEN** voice starts
- **THEN** a frame read off the device equals board `D_voice`

#### Scenario: Voice off
- **WHEN** voice stops
- **THEN** a frame read off the device equals board `D_Main`

#### Scenario: Voice on Down's hold
- **WHEN** the voice board is drawn for Down's hold and read off the device
- **THEN** it equals board `D_voice_down_icon`, and on USB `D_usb_voice_down_icon`

#### Scenario: Voice on another arrow's hold
- **WHEN** the voice board is drawn for the hold of Up, Left or Right and read off the device
- **THEN** it equals `D_voice_down_icon` but for that button's arrow in Down's,
  with `to stop` past it as `D_voice_down_icon` spaces Down's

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
- **WHEN** the owner looks at `D_disconnected` on the device
- **THEN** the status row ends in `HOLD`, white on a black plate, with no `TAP`

## REMOVED Requirements

### Requirement: The screen shows the status and every button's action
**Reason**: What the main screen shows is a capability of its own, apart from the other boards.
**Migration**: `main-screen` holds the requirement and its six scenarios, `Status row` naming the layout.

### Requirement: The status row names the action sent
**Reason**: What the status row reads after the link's mark is a capability of its own, now that it names the layout.
**Migration**: `status-row` holds the requirement and its three scenarios, the layout's name in `Connected`'s place.
