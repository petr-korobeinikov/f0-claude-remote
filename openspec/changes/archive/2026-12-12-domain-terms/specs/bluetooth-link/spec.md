## MODIFIED Requirements

### Requirement: The application is a keyboard of its own
While the application offers the link on Bluetooth, the device SHALL advertise as a keyboard
named `Claude Remote`,
at an address and with a key file of its own,
whatever the device's Bluetooth setting.

#### Scenario: Name
- **WHEN** the application offers the link and the Mac's Bluetooth settings are open
- **THEN** they list `Claude Remote`

#### Scenario: Bluetooth off in the device's settings
- **WHEN** Bluetooth is off in the device's settings and the application opens
- **THEN** the Mac's Bluetooth settings list it

#### Scenario: Keys apart
- **WHEN** the user has paired
- **THEN** `/ext/apps_data/f0_claude_remote/.bt_hid.keys` exists,
  and `/ext/apps_data/hid_ble/.bt_hid.keys` keeps its MD5

### Requirement: Pairing starts on the Mac and ends in the device's own dialog
Pairing SHALL start from the Mac's Bluetooth settings
and end with the firmware's `Verify code` dialog,
with no screen of the application's for it.

#### Scenario: Confirmed
- **WHEN** no bond exists, the user connects from the Mac and presses OK in the dialog
- **THEN** a frame read off the device equals `D_Main`

#### Scenario: Canceled
- **WHEN** no bond exists, the user connects from the Mac and presses Cancel in the dialog
- **THEN** the application stays open, a frame equals `D_disconnected`,
  and the Mac shows no connection

#### Scenario: Opened again
- **WHEN** the application closes and opens again after pairing
- **THEN** the link returns with no dialog and no press on either device

#### Scenario: Pairing again
- **WHEN** the Mac forgets the device and connects to it again
- **THEN** the dialog shows, and OK in it brings the link up
