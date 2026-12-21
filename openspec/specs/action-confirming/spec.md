# action-confirming Specification

## Purpose

Tells the user that keys were sent or a dictation started, and which cell sent the keys.

## Requirements

### Requirement: Showing what was sent
When a tap or a hold sends keys, its half of the ring SHALL flash, and the status row SHALL read `Sent:` and the cell's label in place of the layout's name, for longer than the flash.

#### Scenario: Keys sent
- **WHEN** a tap or a hold sends keys
- **THEN** its half alone flashes, with `Sent:` from the flash's first frame on

#### Scenario: A lone arrow or page key
- **WHEN** the cell's keys are one arrow, PageUp or PageDown alone
- **THEN** the flash is shorter than for other keys, so quick taps flash apart

#### Scenario: A text the ring leaves out
- **WHEN** OK's cell, its label a mark and a text, sends keys
- **THEN** the status row shows both, though the ring does not

#### Scenario: A label too long
- **WHEN** the label is too wide for the status row
- **THEN** its mark is whole, and its text is cut short of the battery

#### Scenario: No label
- **WHEN** the cell has no label
- **THEN** its half flashes, and the status row reads `Sent:` alone

### Requirement: One confirmation at a time
Keys sent SHALL end the flash and `Sent:` of those before. The start of a dictation SHALL end both. A tap or a hold that does no action SHALL leave both as they are.

#### Scenario: Sent again
- **WHEN** the same cell or another sends keys while `Sent:` shows
- **THEN** only the half that sent last flashes, and its label shows for its full time

#### Scenario: A dictation starts
- **WHEN** a dictation starts while `Sent:` shows
- **THEN** the main screen after it shows the layout's name

#### Scenario: Nothing sent
- **WHEN** an unassigned tap or hold is made while `Sent:` shows
- **THEN** no flash starts, and the label stays no longer for it

#### Scenario: Away from the main screen
- **WHEN** the options open or the link drops while `Sent:` shows
- **THEN** it shows on the main screen alone, and there again only for what is left of its time

### Requirement: Vibrating
With `Vibration` `On`, the device SHALL vibrate once each time keys are sent or a dictation starts, unless the device itself silences it. The app SHALL make it vibrate for nothing else.

#### Scenario: Keys sent or a dictation started
- **WHEN** a tap or a hold does either
- **THEN** the device vibrates once, however many keys are sent

#### Scenario: Nothing else
- **WHEN** a tap or a hold is unassigned, the options are used, a dictation ends, the layout or the link changes, or the app gives up, starts over or exits
- **THEN** the app makes nothing vibrate

#### Scenario: `Vibration` `Off`
- **WHEN** the user sets `Vibration` to `Off`
- **THEN** from the next action on nothing vibrates, and all else is as before

#### Scenario: Silenced by the device
- **WHEN** vibration is off in the device's settings, or its stealth mode is on
- **THEN** nothing vibrates, and all else is as before
