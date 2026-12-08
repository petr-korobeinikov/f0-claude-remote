# layout-choice Specification

## Purpose

Says which file of the remote's folder of layouts of the buttons it opens with:
the first by name that the core does not reject, chosen with two names in memory and no folder left open.

## Requirements

### Requirement: The first file by name not rejected is chosen
The core SHALL try the folder's files in the order of their names' bytes,
and SHALL answer the layout of the buttons of the first it does not reject, reading none after it.
Where it rejects every file, or the folder lists none, it SHALL answer the layout it was handed to fall back on.

#### Scenario: The first by name
- **WHEN** the folder lists `20-b`, `10-a` and `30-c`, in this order, each holding a layout
- **THEN** the core answers `10-a`'s, and reads no other file

#### Scenario: The order of names
- **WHEN** the folder holds `b` and `B`, then `B` and `9-b`, then `9-b` and `10-a`, each holding a layout
- **THEN** the core answers `B`'s, `9-b`'s and `10-a`'s:
  a capital stands before a small letter, a digit before a letter, and `1` before `9`

#### Scenario: A rejected file
- **WHEN** `10-a` is rejected, and `20-b` and `30-c` each hold a layout
- **THEN** the core answers `20-b`'s, having read `10-a`, then `20-b`, once each

#### Scenario: No file
- **WHEN** the folder lists no name, or holds three files of which each is rejected
- **THEN** the core answers the layout it was handed,
  having read no file, or each of the three once, in the order of their names

### Requirement: The choice holds two names and no open folder
The core SHALL keep the names it compares in memory of its own, two names of 255 bytes at most,
however many files the folder holds, and SHALL pass over a longer name, writing nothing past that memory.
It SHALL end each listing of the folder before it reads a file, and leave none open.

#### Scenario: A name too long
- **WHEN** the folder lists a name of 256 bytes and one of 255, each holding a layout
- **THEN** the core answers the second's, never reads the first, and the sanitizers report nothing

#### Scenario: Listings ended
- **WHEN** the choice's suite runs its nine tests on its own folder,
  which stops at a file read during a listing and at a listing left open
- **THEN** that folder stops none

### Requirement: The first file with a mistake is named
With the layout of the buttons it answers, the core SHALL name, in the notice it is handed,
the first file, in the order of names, the folder answered a reason for:
one it rejected, by `layout-rejection`, or the one whose layout it answers, by `layout-block-rejection`.
It SHALL name that file byte for byte, with the reason and the line as the folder answered them
and with whether the file gave its layout,
and SHALL name none where the folder answered no reason, whatever that notice named before.

#### Scenario: A rejected file named
- **WHEN** `10-a` is rejected for its version, at line 2, `20-b` for a field, at line 6, and `30-c` holds a layout,
  and again when the folder's one file is rejected, its name 255 bytes long
- **THEN** the core names `10-a`, with the version and line 2, then all 255 bytes,
  each as a file that gave no layout, and the sanitizers report nothing

#### Scenario: None named
- **WHEN** the folder lists no name, and again when `10-a` holds a layout and `20-b` is rejected,
  the core handed each time a notice that names a file already
- **THEN** it names no file

#### Scenario: A block named
- **WHEN** `10-a` holds a layout, the folder answering for it a key, at line 12, and `20-b` is rejected,
  and again when `05-x`, rejected for a field, at line 6, stands before them
- **THEN** the core names `10-a`, with the key and line 12, as a file that gave its layout, having read it alone;
  then `05-x`, with the field and line 6, as one that gave none

### Requirement: A name that opens with a dot is passed over
The core SHALL neither read nor name a file whose name opens with a dot,
as the Mac leaves such files beside the ones it copies to the card.

#### Scenario: A hidden file
- **WHEN** the folder lists `.DS_Store` and `._10-a`, each rejected, and `10-a`, which holds a layout,
  and again when it lists `.DS_Store` alone
- **THEN** the core answers `10-a`'s, having read it alone, then the layout it was handed, having read none,
  and names no file either time
