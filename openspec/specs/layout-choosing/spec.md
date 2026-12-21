# layout-choosing Specification

## Purpose

Settles which layout the app opens with, and which file it keeps for the next launch.

## Requirements

### Requirement: The layout folder
The app SHALL take for a layout file every file in the layout folder, `layout` in its own folder on the SD card, whose name does not open with a dot. It SHALL read them only at a launch and when the user asks for another layout, and never make the folder or write to it. A layout file's name SHALL be ASCII, unchecked by the app.

#### Scenario: On the card
- **WHEN** layout files lie in the layout folder, however many and however named
- **THEN** each that is loaded can be in use, and the files stay as they were

#### Scenario: Passed over
- **WHEN** the layout folder holds another folder, or a file whose name opens with a dot
- **THEN** the app does what it does without it

#### Scenario: Changed during a run
- **WHEN** layout files are added, edited or removed while the app runs
- **THEN** nothing changes until the files are read again, the one in use only at a launch or a move back to it

### Requirement: The order of names
Layout files SHALL be ordered by their names, byte by byte: a digit before a letter, a capital before a small letter.

#### Scenario: By name
- **WHEN** one name opens with `10` and another with `9`
- **THEN** `10` comes first, whichever file was copied first

### Requirement: The layout at launch
The app SHALL open with the kept file's layout, or else with that of the first file by name that is loaded, or else with the built-in layout.

#### Scenario: The kept file
- **WHEN** the kept file is loaded
- **THEN** the app opens with its layout, whatever files come before it by name

#### Scenario: No kept file
- **WHEN** a file is loaded, and the app is launched before any move, or with no `options.txt` or one not the app's
- **THEN** it opens with the first such file by name

#### Scenario: The kept file gone or not loaded
- **WHEN** the kept file has been renamed or removed, or is not loaded
- **THEN** the app opens as with no kept file

#### Scenario: No file loaded
- **WHEN** there is no layout folder, or no file in it is loaded
- **THEN** the app opens with the built-in layout

### Requirement: Keeping the file moved to
The file a move opens SHALL at once become the kept file, its name written to `options.txt`, and only a move SHALL name another.

#### Scenario: Kept
- **WHEN** the user moves to another layout, exits the app right after and launches it again
- **THEN** the app opens with that layout

#### Scenario: Opened with another file
- **WHEN** the app opens without the kept file, which is gone, and the user changes an option
- **THEN** the next launch with that file back in the layout folder opens with it

#### Scenario: Not written
- **WHEN** the user moves to another layout, and `options.txt` cannot be written
- **THEN** the layout is in use until another move or the app's exit
