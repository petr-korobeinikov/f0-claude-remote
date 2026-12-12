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

### Requirement: A voice cut by the link has a screen of its own
While the button whose hold started voice stays down after a link lost during voice,
the screen SHALL show `No link`, `Reconnecting...` and `Voice stopped: release OK`.
When the hold of Up, Down, Left or Right started voice,
that button's arrow SHALL take `OK`'s place past `Voice stopped: release`, which starts at x 13, by the gap `Voice has a screen of its own` leaves after `Release`,
standing on the line as `Sent:` stands it.

#### Scenario: The link drops during voice
- **WHEN** the link drops during voice
- **THEN** a frame equals `D_disc_voice`

#### Scenario: OK released
- **WHEN** OK is released on that screen
- **THEN** a frame equals `D_disconnected`

#### Scenario: The link returns with OK still down
- **WHEN** the link returns on that screen
- **THEN** a frame equals `D_Main`

#### Scenario: Cut on Down's hold
- **WHEN** the board of a voice cut by the link is drawn for Down's hold and read off the device
- **THEN** it equals board `D_disc_voice_down_icon`, and on USB `D_usb_disc_voice_down_icon`

#### Scenario: Cut on another arrow's hold
- **WHEN** the board of a voice cut by the link is drawn for the hold of Up, Left or Right and read off the device
- **THEN** it equals `D_disc_voice_down_icon` but for that button's arrow in Down's
