# layout-file Specification

## Purpose

Says how a file that holds a layout of the buttons opens and how large it may be,
the two things a file is not loaded for, whatever its blocks hold.

## Requirements

### Requirement: A layout file opens with its type, its version and its name
A layout file SHALL open with three fields, in this order:
`Filetype`, reading `Claude Remote Layout`; `Version`, reading `1`;
and `Name`, the name of its layout of the buttons, one byte or more, each printable ASCII, 0x20 to 0x7E.
A field's name and these three values SHALL be read as written,
and a file that opens any other way SHALL not be loaded.

#### Scenario: The opening alone
- **WHEN** a file holds these three fields and nothing after them
- **THEN** it is loaded, and every tap and hold is unassigned, with no label

#### Scenario: Another type or version
- **WHEN** the type reads `Claude Remote Options` or `claude remote layout`, or the version `2`
- **THEN** the file is not loaded

#### Scenario: No name
- **WHEN** the file ends at its version, or `button` or `name` stands where `Name` belongs
- **THEN** the file is not loaded

#### Scenario: A name outside ASCII
- **WHEN** the name is empty, or holds a Cyrillic letter, a tab or the byte 0x7F
- **THEN** the file is not loaded

### Requirement: A layout file is 4096 bytes at most
A layout file larger than 4096 bytes SHALL not be loaded.
Nothing but that size SHALL cap how many keys an action holds, or how long a label is.

#### Scenario: At the cap
- **WHEN** a file is 4096 bytes, and again when the same fields make a file of 4097
- **THEN** the first is loaded, and the second is not

#### Scenario: A long action
- **WHEN** a file of 4096 bytes, its name one letter, holds one block, Up's tap,
  whose action reads `up` 1338 times, as many as the file has room for
- **THEN** its cell holds 1338 keys, each Up's arrow

#### Scenario: A long label
- **WHEN** such a file's one block, Up's tap, reads `action: up` and a `text` of 4004 characters,
  as many as the file has room for
- **THEN** its cell keeps all 4004

### Requirement: A layout carries its file's name
A layout file's layout of the buttons SHALL carry the file's `Name`, byte for byte,
and nothing but the file's size SHALL cap its length.

#### Scenario: The name kept
- **WHEN** two files are read in turn, the first's `Name` `My layout` and the second's ` ~`
- **THEN** each layout carries its own file's name

#### Scenario: The longest name
- **WHEN** a file of 4096 bytes holds its three opening fields alone, the `Name` 4047 characters,
  as many as the file has room for
- **THEN** its layout carries all 4047
