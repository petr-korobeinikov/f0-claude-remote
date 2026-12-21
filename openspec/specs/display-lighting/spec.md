# display-lighting Specification

## Purpose

Keeps the display lit, or leaves its light to the device, while the app waits for the link or has it, and puts it out once the app gives up.

## Requirements

### Requirement: Holding the backlight
While the app waits for the link or has it, the backlight SHALL stay on with `Backlight` `On`, as bright as the device's settings make it, and SHALL go by the device's own Backlight Time with `Auto`. Exiting SHALL leave the backlight to the device.

#### Scenario: `On`
- **WHEN** no button is down for longer than the Backlight Time on any screen but the stopped one, the options and the notice included
- **THEN** the backlight stays on

#### Scenario: `Auto`
- **WHEN** no button is down for the Backlight Time on any of those screens
- **THEN** the backlight goes off

#### Scenario: A press in the dark
- **WHEN** the user presses a button after the backlight went off with `Auto`
- **THEN** the backlight comes on, and the tap or the hold does what it does with the backlight on

#### Scenario: Changed
- **WHEN** the user changes `Backlight` on the options
- **THEN** the backlight goes by the new value at once, with the options still open

#### Scenario: Exited
- **WHEN** the app exits, however often the user changed `Backlight` or started over
- **THEN** the backlight goes off once the Backlight Time passes with no button down

### Requirement: Dark once given up
When the app gives up, the backlight SHALL go off, whatever the value of `Backlight`, and the app SHALL not turn it on until the user starts over.

#### Scenario: Given up
- **WHEN** a wait ends with no link, no button down and no pairing waiting for an answer on the device
- **THEN** the backlight goes off at once, with `On` and with `Auto`, whatever is left of the Backlight Time

#### Scenario: Started over
- **WHEN** the user starts over
- **THEN** the backlight comes on at the press, then goes by `Backlight` again
