# charge-checking Specification

## Purpose

Shows the user the device's charge on the main screen, as the app covers the firmware's status bar.

## Requirements

### Requirement: The battery in the status row
From the first press on the main screen on, its status row SHALL end in a battery that shows the charge and whether the device is charging, as the firmware reports them.

#### Scenario: After the first press
- **WHEN** the user presses any button on the main screen for the first time since the launch
- **THEN** the battery takes the legend's place, and is there each time the main screen shows until the app exits

#### Scenario: The charge
- **WHEN** the charge changes, whichever screen shows, or changed before the launch
- **THEN** the battery, when it shows, is filled as far as the charge, with no press for it: a little at the lowest charge above none, and whole at a full one

#### Scenario: Charging
- **WHEN** the device is charging, since before the launch or after it
- **THEN** a lightning shows on the battery, until the device is charged or the charger disconnected

#### Scenario: Other screens
- **WHEN** any screen but the main one shows, the options included
- **THEN** it has no battery
