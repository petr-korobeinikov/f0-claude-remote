# dictating Specification

## Purpose

Lets the user dictate into Claude Code's prompt for as long as a button is held.

## Requirements

### Requirement: Holding to dictate
On the main screen a hold whose cell's action is voice SHALL start a dictation at its long press. The dictation SHALL send Ctrl+Q down, keep it down until the same button's release or the loss of the link, and send no other key.

#### Scenario: Held
- **WHEN** the user holds the button on the main screen
- **THEN** the computer gets Ctrl+Q down at the long press, and it stays down as long as the button does while the link lasts

#### Scenario: Released
- **WHEN** the user releases the button during the dictation
- **THEN** Ctrl+Q is released, no other key is sent, the button's own tap included, and the main screen shows

### Requirement: Nothing else during a dictation
While a dictation lasts, no press, tap, hold or release of another button SHALL act.

#### Scenario: Another button
- **WHEN** the user taps or holds another button during a dictation, even one whose hold is voice too
- **THEN** no key is sent, and the dictation goes on

#### Scenario: Back held
- **WHEN** the user holds Back during a dictation
- **THEN** the app does not exit, and the dictation goes on

### Requirement: The voice screen
While a dictation lasts, the voice screen SHALL tell that a dictation is under way, and which button to release.

#### Scenario: Listening
- **WHEN** the hold of any button starts a dictation
- **THEN** the voice screen takes the main screen's place and names that button

### Requirement: A link lost during a dictation
A link lost during a dictation SHALL end it at once and bring the voice-cut screen. Only a new hold with the link up SHALL start another dictation.

#### Scenario: The drop
- **WHEN** the link drops during a dictation
- **THEN** the voice-cut screen tells that the dictation has ended, what the app waits for, and which button to release

#### Scenario: Keys after the drop
- **WHEN** the link returns and the user sends keys
- **THEN** the computer gets them without Ctrl+Q

#### Scenario: Released after the drop
- **WHEN** the user releases the dictation's button on the voice-cut screen
- **THEN** the no-link screen shows, and no key is sent

#### Scenario: On the voice-cut screen
- **WHEN** the user taps any other button, or holds any but Back, on the voice-cut screen
- **THEN** nothing is done, the link is not switched, and the voice-cut screen stays

#### Scenario: Still held when the link returns
- **WHEN** the link returns with the dictation's button still down
- **THEN** the main screen shows, no dictation starts, and that button's release does nothing

#### Scenario: Held again
- **WHEN** the main screen shows again, and the user makes a new hold whose action is voice
- **THEN** a dictation starts
