# button-pressing Specification

## Purpose

Settles what a press becomes, a tap or a hold, and when it does the action its cell has in the layout in use.

## Requirements

### Requirement: Acting once
On the main screen a tap of any button but Back SHALL do its cell's action on the release, and a hold at its long press, each once. Nothing else SHALL do a cell's action.

#### Scenario: Tap
- **WHEN** the user taps a button on the main screen
- **THEN** the tap's action is done once, on the release, and the hold's is not

#### Scenario: Hold
- **WHEN** the user holds a button on the main screen
- **THEN** the hold's action is done once, at the long press, however long the button stays down, and the tap's is not

#### Scenario: Before a release or a long press
- **WHEN** a button goes down on the main screen
- **THEN** no cell's action is done until the release or the long press

### Requirement: The cell in the layout in use
The action SHALL be the one the layout in use gives the tap or hold. Back SHALL have no cell in any layout. On the main screen any other unassigned tap or hold SHALL do nothing.

#### Scenario: A layout in use
- **WHEN** the user taps or holds a button under the built-in layout or a layout file
- **THEN** the action done is the one that layout gives it

#### Scenario: Unassigned
- **WHEN** the user makes an unassigned tap or hold on the main screen
- **THEN** no action is done, and no key is sent

#### Scenario: Back
- **WHEN** the user taps or holds Back, whatever the layout in use
- **THEN** no cell's action is done, and no key is sent

#### Scenario: Another screen
- **WHEN** the user taps or holds a button off the main screen, as with no link
- **THEN** no cell's action is done, and a tap or a hold made once the main screen is back does its own

### Requirement: A press and its screen
On every screen a tap or hold, but for Back's hold, SHALL act only if the screen, the link and the layout in use have stayed the same since its press.

#### Scenario: The screen changed
- **WHEN** another screen shows between the press and the release or the long press, as when the link returns, the options open or the press itself starts over
- **THEN** the tap or the hold, but for Back's hold, does nothing

#### Scenario: The link changed under a screen
- **WHEN** the link comes up or drops under the options or the notice while a button is down
- **THEN** the tap of that button does nothing

#### Scenario: The layout changed
- **WHEN** one button changes the layout in use while another is down
- **THEN** the tap or the hold of the other, but for Back's hold, does nothing

#### Scenario: The same screen
- **WHEN** only what the screen shows changes while a button is down, as the status row's text or the cursor's row
- **THEN** the tap or the hold does what it does on that screen
