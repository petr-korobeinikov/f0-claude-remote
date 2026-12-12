# Spec Delta

## MODIFIED Requirements

### Requirement: With no link only holding Back or Right acts
With no link and the options closed, holding Back SHALL exit,
holding Right on `D_disconnected` or `D_usb_disconnected` SHALL switch the link, as `usb-link` and `bluetooth-link` say,
and no other press SHALL act, vibrate or flash,
so, with Vibration `On`, a press with no buzz was not sent;
`D_stopped` alone answers a press otherwise, as its requirements say.

#### Scenario: Every other press
- **WHEN** the link is offered with none up and the options are closed, every button but Back and Right is tapped and held, and Back and Right are tapped
- **THEN** nothing acts, the device does not vibrate and the screen does not change

#### Scenario: Exit
- **WHEN** there is no link and Back is held until the long press fires
- **THEN** the app ends

#### Scenario: The link returns
- **WHEN** the link returns and Up is tapped
- **THEN** the up arrow acts

### Requirement: A lost link stops voice
A link lost during voice SHALL stop voice at once, with no buzz,
and voice SHALL stay off until OK is released and held again with the link up.

#### Scenario: Released after the drop
- **WHEN** the link drops during voice and OK is released
- **THEN** nothing acts, Enter included

#### Scenario: The link returns with OK still down
- **WHEN** the link drops during voice and returns with OK still down, and OK is released
- **THEN** voice stays off and nothing acts

#### Scenario: Held again
- **WHEN** OK was released after the drop and is held again with the link up
- **THEN** voice starts

#### Scenario: Exit with OK still down
- **WHEN** the link dropped during voice, OK stays down and Back is held until the long press fires
- **THEN** the app ends

### Requirement: A tap or hold acts on the screen it began on
A tap, or a hold other than Back's, SHALL act only if the screen, a flash aside, has not changed since its press.

#### Scenario: Started over on a cable
- **WHEN** Up is tapped, or OK, Up, Down or Left is held, on `D_usb_stopped` with the cable in
- **THEN** `D_usb_main` shows, the device does not vibrate, voice does not start, and no key is sent

#### Scenario: The link returns during a tap
- **WHEN** Up goes down on `D_disconnected`, and the link returns before its release
- **THEN** the device does not vibrate, and no key is sent

#### Scenario: Back held through a drop
- **WHEN** Back goes down on `D_Main`, and the link drops before its long press fires
- **THEN** the app ends
