# Spec Delta

## ADDED Requirements

### Requirement: The first file rejected is named
With the layout of the buttons it answers, the core SHALL name, in the notice it is handed,
the first file it rejected, in the order of names, byte for byte,
and SHALL name none where it rejected none, whatever that notice named before.

#### Scenario: A rejected file named
- **WHEN** `10-a` and `20-b` are rejected and `30-c` holds a layout,
  and again when the folder's one file is rejected, its name 255 bytes long
- **THEN** the core names `10-a`, then all 255 bytes, and the sanitizers report nothing

#### Scenario: None named
- **WHEN** the folder lists no name, and again when `10-a` holds a layout and `20-b` is rejected,
  the core handed each time a notice that names a file already
- **THEN** it names no file

### Requirement: A name that opens with a dot is passed over
The core SHALL neither read nor name a file whose name opens with a dot,
as the Mac leaves such files beside the ones it copies to the card.

#### Scenario: A hidden file
- **WHEN** the folder lists `.DS_Store` and `._10-a`, each rejected, and `10-a`, which holds a layout,
  and again when it lists `.DS_Store` alone
- **THEN** the core answers `10-a`'s, having read it alone, then the layout it was handed, having read none,
  and names no file either time

## MODIFIED Requirements

### Requirement: The choice holds two names and no open folder
The core SHALL keep the names it compares in memory of its own, two names of 255 bytes at most,
however many files the folder holds, and SHALL pass over a longer name, writing nothing past that memory.
It SHALL end each listing of the folder before it reads a file, and leave none open.

#### Scenario: A name too long
- **WHEN** the folder lists a name of 256 bytes and one of 255, each holding a layout
- **THEN** the core answers the second's, never reads the first, and the sanitizers report nothing

#### Scenario: Listings ended
- **WHEN** the choice's suite runs its eight tests on its own folder,
  which stops at a file read during a listing and at a listing left open
- **THEN** that folder stops none
