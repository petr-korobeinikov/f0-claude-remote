# layout-rejection Specification

## Purpose

Says why the core rejects a file that holds a layout of the buttons, and at which of its lines,
so the launch's notice can tell both.

## Requirements

### Requirement: A rejected file is answered with its reason
For a file it rejects, the core SHALL answer one reason, that of the first mistake it meets, the size before any field:
the size, where the file is over `layout-file`'s cap;
the type, the version or the name, where that field of `layout-file`'s opening is not in its place,
or the core does not take its value;
a field, where one past the name stands out of `layout-blocks`' order or bears another name;
a repeat, where a block names a button and gesture named before.

#### Scenario: Too large
- **WHEN** the core reads a file of 4097 bytes
- **THEN** it answers the size, and no line

#### Scenario: Not a layout file
- **WHEN** `Version` stands first, the type reads `Claude Remote Options`, or the file holds no field
- **THEN** it answers the type: at line 1, at line 1, and with no line

#### Scenario: Another version
- **WHEN** `Name` stands second, the version reads `2`, or the file ends at its type
- **THEN** it answers the version: at line 2, at line 2, and with no line

#### Scenario: A name not taken
- **WHEN** `button` stands third, the name holds a tab, or the file ends at its version
- **THEN** it answers the name: at line 3, at line 3, and with no line

#### Scenario: A field out of place
- **WHEN** line 6 reads `acton` for the `action` of the first block,
  and again when `color` follows a file's one block, on line 7
- **THEN** it answers a field, at line 6, then at line 7

#### Scenario: A pair named again
- **WHEN** lines 4 to 6 give Right's hold, and lines 7 and 8 name it again
- **THEN** it answers a repeat, at line 8

#### Scenario: The first mistake
- **WHEN** a file of 4097 bytes opens with another type,
  and again when a file of version `2` names a pair twice
- **THEN** it answers the size, then the version at line 2

### Requirement: A rejected file is answered with its line
With the reason the core SHALL answer the line of the field it stopped at:
the one whose value it does not take, the one standing where another belongs,
or the `gesture` that completes a pair named before;
and no line for a file over the cap, or one that ends where a field belongs.
It SHALL take the line from the source of the fields,
and the reader's suite SHALL pin every scenario of this capability on its source,
whose fields are a line each, the first on line 1.

#### Scenario: Every scenario pinned
- **WHEN** `mise run test` runs
- **THEN** the reader's suite prints an `ok` line for each scenario of this capability but this one,
  and the sanitizers report nothing
