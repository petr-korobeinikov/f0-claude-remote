# link-switching Specification

## Purpose

Lets the user take USB where the computer holds no Bluetooth link, and return to Bluetooth.

## Requirements

### Requirement: Switching by holding Right
A hold of Right made wholly on the no-link screen, and nothing else, SHALL switch the link between Bluetooth and USB, sending no key. The no-link screen SHALL tell that the hold switches, and to which link.

#### Scenario: USB taken
- **WHEN** the user holds Right on the no-link screen on Bluetooth, with the cable out
- **THEN** the no-link screen on USB shows at once

#### Scenario: Returned
- **WHEN** the user holds Right on the no-link screen on USB
- **THEN** the no-link screen on Bluetooth shows at once, and a computer can connect again

#### Scenario: A tap of Right
- **WHEN** the user taps Right on the no-link screen
- **THEN** the link is not switched

#### Scenario: Another screen
- **WHEN** the user holds Right, and another screen shows at the press or before the long press
- **THEN** the link is not switched

#### Scenario: The link left comes up late
- **WHEN** the link left comes up as the user switches
- **THEN** the main screen shows only once the other link comes up

### Requirement: A keyboard on the cable
On USB, a computer that allows it SHALL find the device as a keyboard named `Claude Remote`, with nothing to pair. With no press, the link SHALL drop with the cable and, during a wait, come up with it.

#### Scenario: Cable in
- **WHEN** the user takes USB with the cable in, or connects it on the no-link screen
- **THEN** the computer lists the keyboard `Claude Remote`, and the main screen shows

#### Scenario: Cable out
- **WHEN** the cable comes out while the main screen shows
- **THEN** the no-link screen shows, still on USB

#### Scenario: The buttons
- **WHEN** the link is up on USB
- **THEN** every tap and hold does what it does on Bluetooth, dictation included

#### Scenario: Declined on the computer
- **WHEN** the user declines the keyboard on the computer
- **THEN** no key reaches the computer, whatever the device shows

### Requirement: What USB takes and gives back
While the app is on USB, the device SHALL offer no USB console, and its Bluetooth SHALL be as its settings have it. The return SHALL bring the console back.

#### Scenario: Bluetooth
- **WHEN** the user takes USB
- **THEN** no computer finds the app's keyboard over Bluetooth, and a phone paired with the device can connect if the settings have Bluetooth on

#### Scenario: The console
- **WHEN** the cable is in on USB, and again after the return
- **THEN** the computer finds no console, then does

#### Scenario: A console in use
- **WHEN** the user takes USB while a program on the computer uses the console
- **THEN** the link is switched, and the program loses the console

### Requirement: Bluetooth at every launch
The app SHALL open on Bluetooth, whichever link it was on at the last exit.

#### Scenario: Opened again
- **WHEN** the user exits the app on USB and opens it again, even with the cable in
- **THEN** the app is on Bluetooth
