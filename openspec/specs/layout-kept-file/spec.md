# layout-kept-file Specification

## Purpose

Says how the core opens with a kept file of the folder of layouts of the buttons, the name it is handed,
and which name it answers for the platform to keep.

## Requirements

### Requirement: The kept file opens first
Handed the name of a kept file, the core SHALL read it after every other file of the folder it does not pass over,
and SHALL answer its layout of the buttons where it does not reject it.
Where the folder does not list that name, the core SHALL not read it.
Where it rejects that file or does not list it, the core SHALL answer as `layout-choice` chooses with no kept file.
The notice SHALL name the first file by name with a mistake, as `layout-choice` says, the kept one among them.

#### Scenario: The kept file
- **WHEN** the folder lists `20-b`, `10-a` and `30-c`, each holding a layout, and the core is handed `20-b` as kept
- **THEN** it answers `20-b`'s and the name `20-b`, having read `30-c`, `10-a`, then `20-b`, once each

#### Scenario: The kept file gone
- **WHEN** the folder lists `10-a` and `20-b`, each holding a layout, and the core is handed `30-c` as kept,
  and again when the folder lists no name
- **THEN** it answers `10-a`'s and the name `10-a`, having read `20-b`, then `10-a`, and names no file;
  then the layout it was handed and an empty name, having read no file

#### Scenario: The kept file rejected
- **WHEN** `10-a` and `30-c` each hold a layout, `20-b` is rejected for its version, at line 2,
  and the core is handed `20-b` as kept
- **THEN** it answers `10-a`'s, having read `30-c`, `10-a`, then `20-b`, once each,
  and names `20-b`, with the version and line 2, as a file that gave no layout

#### Scenario: The first mistake by name
- **WHEN** `10-a` and `20-b` each give a layout, the folder answering for them a key, at line 12 and at line 7,
  and the core is handed `20-b` as kept
- **THEN** it answers `20-b`'s and names `10-a`, with the key and line 12

### Requirement: The core answers the name in use
The core SHALL answer the name of the file whose layout of the buttons it answered last,
empty for the layout handed to fall back on, and the next layout SHALL be the one past that file.

#### Scenario: Next from the kept file
- **WHEN** the folder lists `10-a`, `20-b` and `30-c`, each holding a layout,
  and the core, opened with `20-b` as kept, is asked twice for the next layout
- **THEN** it answers `30-c`'s and the name `30-c`, then `10-a`'s and the name `10-a`
