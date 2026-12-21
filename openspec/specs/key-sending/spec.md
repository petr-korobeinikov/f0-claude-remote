# key-sending Specification

## Purpose

Lets the user send a cell's keys to the computer with one tap or one hold.

## Requirements

### Requirement: Keystrokes in the cell's order
On the main screen a tap or a hold whose cell's action is keys to send SHALL send them as keystrokes in the cell's order, each key released before the next one goes down, and SHALL send no other key.

#### Scenario: One key
- **WHEN** the cell has one key
- **THEN** the computer gets one keystroke, however long the button stays down

#### Scenario: Several keys
- **WHEN** the cell has several keys, as for a chord
- **THEN** the computer gets a keystroke for each, in the cell's order, with Ctrl released between two of them

### Requirement: Sent, not applied
The device SHALL respond to the keys it sends in the same way whatever the computer does with them.

#### Scenario: Nothing takes the keys
- **WHEN** the keys reach a window that does nothing with them
- **THEN** the device does all that it does when Claude Code takes them
