# layout-file Specification

## Purpose

Says how a file that holds a layout of the buttons opens and how large it may be,
the two things the core refuses a file whole for before it reads a block.

## Requirements

### Requirement: A layout file opens with its type, its version and its name
A layout file SHALL open with three fields, in this order:
`Filetype`, reading `Claude Remote Layout`; `Version`, reading `1`;
and `Name`, the name of its layout of the buttons, one byte or more, each printable ASCII, 0x20 to 0x7E.
A field's name and these three values SHALL be read as written,
and the core SHALL reject a file that opens any other way, answering no layout.

#### Scenario: The opening alone
- **WHEN** the core reads a file of these three fields and nothing after them
- **THEN** it answers a layout in which no tap and no hold has an action, a key or a label

#### Scenario: Another type or version
- **WHEN** the type reads `Claude Remote Options` or `claude remote layout`, or the version `2`
- **THEN** the core rejects the file

#### Scenario: No name
- **WHEN** the file ends at its version, or `button` or `name` stands where `Name` belongs
- **THEN** the core rejects the file

#### Scenario: A name outside ASCII
- **WHEN** the name is empty, or holds a Cyrillic letter, a tab or the byte 0x7F
- **THEN** the core rejects the file

### Requirement: A layout file is 4096 bytes at most
The core SHALL reject a layout file larger than 4096 bytes.
Nothing but that size SHALL cap how many keys an action holds, or how long a label is.

#### Scenario: At the cap
- **WHEN** the core reads a file of 4096 bytes, then the same fields as a file of 4097
- **THEN** it answers the first's layout, and rejects the second

#### Scenario: A long action
- **WHEN** a file of 4096 bytes, its name one letter, holds one block, Up's tap,
  whose action reads `up` 1338 times, as many as the file has room for
- **THEN** its cell holds 1338 keys, each Up's arrow

#### Scenario: A long label
- **WHEN** such a file's one block, Up's tap, reads `action: up` and a `text` of 4004 characters,
  as many as the file has room for
- **THEN** its cell keeps all 4004

### Requirement: A layout carries its file's name
The layout of the buttons the core answers for a file SHALL carry the file's `Name`, byte for byte,
and nothing but the file's size SHALL cap its length.

#### Scenario: The name kept
- **WHEN** the core reads a file whose `Name` is `My layout`, and then, with the same reader, one whose `Name` is ` ~`
- **THEN** each layout it answers carries its own file's name

#### Scenario: The longest name
- **WHEN** a file of 4096 bytes holds its three opening fields alone, the `Name` 4047 characters,
  as many as the file has room for
- **THEN** its layout carries all 4047
