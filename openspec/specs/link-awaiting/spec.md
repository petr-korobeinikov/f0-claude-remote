# link-awaiting Specification

## Purpose

Bounds the time the app waits for the link, and lets the user start the wait over.

## Requirements

### Requirement: Waiting for the link
With no link, the app SHALL wait 60 s, counted from the launch, a drop, a switch of the link or the press that starts over. No other press SHALL lengthen the wait. The no-link screen SHALL say what the app waits for.

#### Scenario: On the no-link screen
- **WHEN** the no-link screen shows
- **THEN** it says the app is reconnecting, or on USB asks for the cable, and that no keys are sent

#### Scenario: Counted from
- **WHEN** the app opens, the link drops, or the user switches it or starts over
- **THEN** a new wait of 60 s begins

#### Scenario: The link comes up
- **WHEN** the link comes up during a wait
- **THEN** the wait ends, and the app does not give up while the link lasts

#### Scenario: A press during the wait
- **WHEN** during a wait the user presses a button without switching the link or exiting the app
- **THEN** no key is sent, and the wait ends no later

### Requirement: Giving up
When a wait ends with no link, the app SHALL give up: the stopped screen SHALL show, no key SHALL be sent, and on Bluetooth no computer SHALL find or connect to the device.

#### Scenario: No link for the whole wait
- **WHEN** 60 s pass with no link
- **THEN** the stopped screen says how to start over or exit, and on Bluetooth not even a paired computer connects

#### Scenario: Pairing not yet confirmed
- **WHEN** a wait ends before the user confirms a pairing on the device
- **THEN** no link comes up, whatever the user answers

#### Scenario: With the options or the notice open
- **WHEN** a wait ends with the options or the notice open
- **THEN** the stopped screen takes their place, and starting over does not reopen them

#### Scenario: With a button held
- **WHEN** a wait ends while the user holds a button, as after a lost link cut a dictation
- **THEN** the stopped screen shows

#### Scenario: A connection that comes too late
- **WHEN** a computer connects just as the app gives up, or the cable is connected on the stopped screen
- **THEN** the stopped screen stays, and its mark shows no link

### Requirement: Starting over
On the stopped screen a press of any button but Back SHALL start over: the no-link screen SHALL show, a new wait SHALL begin, and no key SHALL be sent.

#### Scenario: Any button but Back
- **WHEN** the user presses a button other than Back on the stopped screen
- **THEN** the no-link screen shows, no key is sent, and on Bluetooth a computer can connect again

#### Scenario: A cable already in
- **WHEN** the user starts over on USB with the cable already connected
- **THEN** the main screen shows at once, and no key is sent

#### Scenario: A button held since before
- **WHEN** a button other than Back, held since before the stopped screen, stays down or is released
- **THEN** the stopped screen stays
