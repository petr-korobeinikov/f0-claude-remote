# layout-composing Specification

## Purpose

Lets the user write a layout as a text file on the device's SD card.

## Requirements

### Requirement: A field a line
A layout file SHALL be text of one field a line: the field's name, read as written, a colon and one space, then its value to the line's end, LF or CRLF. An empty line, a line that opens with `#` or `:` and a line with no colon SHALL be passed over.

#### Scenario: Comments and line ends
- **WHEN** a layout file within its size has CRLF line ends, no end on its last line, or lines that are passed over
- **THEN** it gives the layout it gives without them

#### Scenario: A space too many
- **WHEN** a value has a space before or after it besides the one past the colon
- **THEN** the space is part of the value: a word so written is not taken, and a name or a text keeps it

#### Scenario: An empty value
- **WHEN** nothing follows the space past a field's colon
- **THEN** its value is empty, which no field takes

### Requirement: The opening
A layout file SHALL open with `Filetype`, reading `Claude Remote Layout`, `Version`, reading `1`, and `Name`, the layout's name in printable ASCII, in this order and read as written. A file that opens in any other way SHALL not be loaded.

#### Scenario: The opening alone
- **WHEN** a file holds its opening and no block
- **THEN** it is loaded, and every tap and hold is unassigned

#### Scenario: Another opening
- **WHEN** a field of the opening is missing, out of its place or given another value, as the type in small letters or a name outside ASCII, or the file has no field
- **THEN** the file is not loaded

#### Scenario: Two files with one name
- **WHEN** two layout files have the same `Name`
- **THEN** both are loaded

### Requirement: Blocks after the opening
Only blocks SHALL follow the opening, in any order, one at most for each cell. A file with a field out of place or a second block for the same cell SHALL not be loaded.

#### Scenario: A field out of place
- **WHEN** a field of another name, or out of its block's order, stands after the opening
- **THEN** the file is not loaded, rather than loaded without that field

#### Scenario: Named twice
- **WHEN** two blocks are for the same cell, even with the first not loaded
- **THEN** the file is not loaded

### Requirement: Size
A layout file larger than 4096 bytes SHALL not be loaded. Nothing but that size SHALL limit how long a name or a text is, or how many keys an action has.

#### Scenario: At the limit
- **WHEN** a file is 4096 bytes, and again when it is 4097
- **THEN** the first is loaded, and the second is not

#### Scenario: One long value
- **WHEN** a name, a text or an action's keys take all the room a file of 4096 bytes has
- **THEN** the layout has all of it, and under a name or a text so long the screen answers a press within a second
