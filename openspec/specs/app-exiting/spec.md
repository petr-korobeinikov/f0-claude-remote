# app-exiting Specification

## Purpose

Lets the user exit the app from the device, and gives the device back the Bluetooth and the USB the app took.

## Requirements

### Requirement: Holding Back
On every screen but the voice screen, a hold of Back SHALL exit the app at its long press, unless its press already has, whichever screen its press was made on, and SHALL send no key.

#### Scenario: Held
- **WHEN** the user holds Back on the main screen, the no-link screen, the voice-cut screen, the options or the notice
- **THEN** the app exits at the long press, before the release, and no key is sent

#### Scenario: Held through a change of screen
- **WHEN** another screen but the voice screen takes the place of the one Back was pressed on, as when the link drops, the wait ends or a dictation ends, and the long press comes there
- **THEN** the app exits

#### Scenario: Released before the long press
- **WHEN** the user presses Back on any screen but the stopped one, and releases it before the long press
- **THEN** the app does not exit

### Requirement: Back on the stopped screen
On the stopped screen a press of Back SHALL exit the app at once, and SHALL send no key.

#### Scenario: Pressed
- **WHEN** the user presses Back on the stopped screen
- **THEN** the app exits before the release or the long press, and no new wait begins

### Requirement: Giving back Bluetooth and USB
Exiting SHALL end the link, or the wait for it, and SHALL give the device back its own Bluetooth and its own USB.

#### Scenario: On Bluetooth
- **WHEN** the user exits the app on Bluetooth, from the stopped screen too
- **THEN** no computer finds or holds the keyboard `Claude Remote`, and a phone paired with the device can connect if the device's settings have Bluetooth on

#### Scenario: On USB
- **WHEN** the user exits the app on USB with the cable in
- **THEN** the computer no longer lists the keyboard `Claude Remote`, and finds the USB console it had before the app took USB

### Requirement: Closed from the computer
When the firmware asks the app to close, the app SHALL close on any screen, and give back what exiting does.

#### Scenario: A launch over a running copy
- **WHEN** the developer launches the app from the computer while a copy of it runs on Bluetooth, with no pairing waiting for an answer on the device
- **THEN** the running copy closes with no button pressed, and the new one opens
