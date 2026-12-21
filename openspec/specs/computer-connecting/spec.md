# computer-connecting Specification

## Purpose

Makes the device a Bluetooth keyboard of its own for the computer, and shows the user whether the computer holds the link.

## Requirements

### Requirement: A keyboard of its own
While the app waits for the link on Bluetooth, a computer SHALL find the device as a keyboard named `Claude Remote`, separate from the firmware's Remote app.

#### Scenario: Looking for devices
- **WHEN** a computer looks for Bluetooth devices during a wait on Bluetooth
- **THEN** it finds a keyboard named `Claude Remote`

#### Scenario: Paired with the Remote app too
- **WHEN** the user pairs a computer that the Remote app is already paired with
- **THEN** the Remote app's pairing stays as it was

#### Scenario: Bluetooth off in the device's settings
- **WHEN** Bluetooth is off in the device's settings during a wait on Bluetooth
- **THEN** a computer still finds the keyboard

### Requirement: Pairing confirmed on the device
On Bluetooth the link SHALL come up only with a paired computer, and a pairing SHALL complete only once the user confirms it on the device.

#### Scenario: Confirmed
- **WHEN** during a wait the user pairs a computer, new or one that has forgotten the device, and confirms on the device
- **THEN** the link comes up, and not before

#### Scenario: Canceled
- **WHEN** during a wait the user pairs a computer and cancels on the device
- **THEN** no link comes up, and the wait goes on

#### Scenario: Paired before
- **WHEN** a computer paired in this launch or an earlier one connects during a wait
- **THEN** the link comes up with nothing to press or confirm

### Requirement: No other Bluetooth connection
While the app is on Bluetooth, the device SHALL hold no Bluetooth connection but the app's.

#### Scenario: A phone connected at launch
- **WHEN** the app is launched with a phone connected to the device
- **THEN** the phone's connection ends, and none returns until the app takes USB or exits

### Requirement: Following the link
The app SHALL open with no link. With no press, the no-link screen SHALL give way to the main screen when the link comes up, and return when it drops. Neither change SHALL send a key.

#### Scenario: Opened
- **WHEN** the app opens with no notice to show
- **THEN** the no-link screen shows first, even with a paired computer in range

#### Scenario: The link comes up
- **WHEN** the link comes up while the no-link screen shows
- **THEN** the main screen shows, and no key is sent

#### Scenario: The link drops
- **WHEN** the link drops while the main screen shows
- **THEN** the no-link screen shows

### Requirement: The mark of the link
On every screen the status row's mark SHALL tell whether the app is on Bluetooth or USB, and whether it has the link.

#### Scenario: The link changes under a screen
- **WHEN** the link comes up or drops, even with the options or the notice open
- **THEN** the mark tells whether the app has the link

#### Scenario: The link is switched
- **WHEN** the user switches between Bluetooth and USB
- **THEN** the mark shows the one switched to
