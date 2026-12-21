# option-keeping Specification

## Purpose

Keeps the options on the SD card, so that the next launch opens with them as the user left them.

## Requirements

### Requirement: Writing a change
The app SHALL write a change of an option at once to `options.txt`, in its own folder on the SD card. Opening the options, moving the cursor and closing them SHALL write nothing.

#### Scenario: Changed
- **WHEN** the user changes an option and exits the app right after
- **THEN** the file holds the new value

#### Scenario: Nothing changed
- **WHEN** the app opens with no file, and the user opens the options, moves the cursor, closes them and exits the app
- **THEN** there is still no file

#### Scenario: Written whole
- **WHEN** the user changes an option, whatever the file held
- **THEN** the file holds the value of every option, `Unassigned` too under the built-in layout, and no line the app does not know

### Requirement: Opening with what was kept
At launch each option SHALL have the value the file keeps for it, or, where the file keeps none, the one it has until it is changed.

#### Scenario: Opened again
- **WHEN** the user changes options, exits the app and launches it again
- **THEN** the options show the values left, and the app goes by them from the launch on

#### Scenario: No file, or not the app's
- **WHEN** the app opens with no file, or with one of another type or version
- **THEN** every option has the value it has until it is changed

#### Scenario: A line missing, or a word not its option's
- **WHEN** the app opens with a file that lacks an option's line, or gives it a word the app does not write for it
- **THEN** that option alone has the value it has until it is changed, and the others have the ones kept

### Requirement: A write that fails
When the file cannot be written, an option SHALL still have its new value until the app exits.

#### Scenario: Not written
- **WHEN** the user changes an option, and the file cannot be written
- **THEN** the options show the new value, the app goes by it, and nothing else changes

#### Scenario: The launch after
- **WHEN** the app is launched again after such a change, with nothing written to the file since
- **THEN** the options open without the change
