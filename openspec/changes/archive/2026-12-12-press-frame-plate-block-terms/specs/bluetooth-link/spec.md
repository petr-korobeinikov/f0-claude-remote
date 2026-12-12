## MODIFIED Requirements

### Requirement: Pairing starts on the Mac and ends in the device's own dialog
Pairing SHALL start from the Mac's Bluetooth settings
and end with the firmware's `Verify code` dialog,
with no screen of the app's for it.

#### Scenario: Confirmed
- **WHEN** no bond exists, the user connects from the Mac and presses OK in the dialog
- **THEN** a frame read off the device equals `D_Main`

#### Scenario: Canceled
- **WHEN** no bond exists, the user connects from the Mac and presses Cancel in the dialog
- **THEN** the app stays open, a frame equals `D_disconnected`,
  and the Mac shows no connection

#### Scenario: Opened again
- **WHEN** the app closes and opens again after pairing
- **THEN** the link returns with no dialog, no press on the device and nothing done on the Mac

#### Scenario: Pairing again
- **WHEN** the Mac forgets the device and connects to it again
- **THEN** the dialog shows, and OK in it brings the link up
