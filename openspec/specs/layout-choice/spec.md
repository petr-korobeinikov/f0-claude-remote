# layout-choice Specification

## Purpose

Says which file of the remote's folder of layouts of the buttons it opens with and moves to:
the first by name that the core does not reject, and the next after it,
chosen with three names in memory and no folder left open.

## Requirements

### Requirement: The first file by name not rejected is chosen
The core SHALL read once every file of the folder it does not pass over,
from the last to the first in the order of their names' bytes, a kept file last, as `layout-kept-file` says,
and SHALL answer the layout of the buttons of the first by name it does not reject: the last layout it reads,
unless the kept file gives one.
Where it rejects every file, or the folder lists none, it SHALL answer the layout it was handed to fall back on.

#### Scenario: The first by name
- **WHEN** the folder lists `20-b`, `10-a` and `30-c`, in this order, each holding a layout
- **THEN** the core answers `10-a`'s, having read `30-c`, `20-b`, then `10-a`, once each

#### Scenario: The order of names
- **WHEN** the folder holds `b` and `B`, then `B` and `9-b`, then `9-b` and `10-a`, each holding a layout
- **THEN** the core answers `B`'s, `9-b`'s and `10-a`'s:
  a capital stands before a small letter, a digit before a letter, and `1` before `9`

#### Scenario: A rejected file
- **WHEN** `10-a` is rejected, and `20-b` and `30-c` each hold a layout
- **THEN** the core answers `20-b`'s, having read `30-c`, `20-b`, then `10-a`, once each

#### Scenario: No file
- **WHEN** the folder lists no name, or holds three files of which each is rejected
- **THEN** the core answers the layout it was handed,
  having read no file, or each of the three once, from the last name to the first

### Requirement: The choice holds three names and no open folder
The core SHALL keep in memory of its own the name of the file whose layout of the buttons it answered last
and the two names it compares, three names of 255 bytes at most,
however many files the folder holds, and SHALL pass over a longer name, writing nothing past that memory.
It SHALL end each listing of the folder before it reads a file, and leave none open.

#### Scenario: A name too long
- **WHEN** the folder lists a name of 256 bytes and one of 255, each holding a layout
- **THEN** the core answers the second's, never reads the first, and the sanitizers report nothing

#### Scenario: Listings ended
- **WHEN** the choice's suite runs its twenty-four tests on its own folder,
  which stops at a file read during a listing and at a listing left open
- **THEN** that folder stops none

### Requirement: The first file with a mistake is named
With the layout of the buttons it answers, the core SHALL name, in the notice it is handed,
the first file, in the order of names, the folder answered a reason for:
one it rejected, by `layout-rejection`, or one that gave its layout, by `layout-block-rejection`.
It SHALL name that file byte for byte, with the reason and the line as the folder answered them
and with whether it gave its layout,
and SHALL name none where the folder answered no reason, whatever that notice named before.

#### Scenario: A rejected file named
- **WHEN** `10-a` holds a layout, `20-b` is rejected for its version, at line 2, and `30-c` for a field, at line 6,
  and again when the folder's one file is rejected, its name 255 bytes long
- **THEN** the core names `20-b`, with the version and line 2, then all 255 bytes,
  each as a file that gave no layout, and the sanitizers report nothing

#### Scenario: None named
- **WHEN** the folder lists no name, and again when `10-a` and `20-b` each hold a layout,
  the core handed each time a notice that names a file already
- **THEN** it names no file

#### Scenario: A block named
- **WHEN** `10-a` holds a layout, the folder answering for it a key, at line 12, and `20-b` is rejected;
  again when `05-x`, rejected for a field, at line 6, stands before them;
  and again when `05-x` holds a layout instead
- **THEN** the core names `10-a`, with the key and line 12, as a file that gave its layout;
  then `05-x`, with the field and line 6, as one that gave none;
  then `10-a` as at first, while it answers `05-x`'s

### Requirement: A name that opens with a dot is passed over
The core SHALL neither read nor name a file whose name opens with a dot,
as the Mac leaves such files beside the ones it copies to the card.

#### Scenario: A hidden file
- **WHEN** the folder lists `.DS_Store` and `._10-a`, each rejected, and `10-a`, which holds a layout,
  and again when it lists `.DS_Store` alone
- **THEN** the core answers `10-a`'s, having read it alone, then the layout it was handed, having read none,
  and names no file either time

### Requirement: The next file by name not rejected is chosen
Asked of the action that asks for the next layout,
the core SHALL try the files past the one whose layout it answered last,
in the order of their names' bytes, then those before it, from the first name,
and SHALL answer the layout of the first it does not reject, reading none after it and that file itself never.
Where it rejects each, or the folder lists no other, it SHALL answer none and keep its place.
Asked of any other action but the layout before's, it SHALL answer none and read no file.

#### Scenario: The next by name
- **WHEN** the folder lists `20-b`, `10-a` and `30-c`, each holding a layout,
  and the core, opened with `10-a`'s, is asked three times
- **THEN** it answers `20-b`'s, `30-c`'s, then `10-a`'s, reading at each asking the file it answers alone

#### Scenario: A rejected file passed over
- **WHEN** the core is on `10-a`'s, `20-b` is rejected, and `30-c`'s layout comes with a key's reason
- **THEN** it answers `30-c`'s, having read `20-b`, then `30-c`, once each

#### Scenario: No other layout
- **WHEN** `10-a` lies alone, and again with `20-b` and `30-c` beside it, each rejected,
  and the core, on `10-a`'s, is asked twice
- **THEN** it answers none each time, having read no file, then those two once at each asking and `10-a` at neither

#### Scenario: The file in use renamed
- **WHEN** the core is on `20-b`'s, that file is renamed `05-b`, `10-a` and `30-c` each hold a layout,
  and it is asked three times
- **THEN** it answers `30-c`'s, `05-b`'s, then `10-a`'s

#### Scenario: From the fallback
- **WHEN** the core has answered the layout handed to fall back on, `10-a` and `20-b` each rejected,
  and is asked, then again once `20-b` holds a layout
- **THEN** it answers none, having read each once, then `20-b`'s

#### Scenario: Any other action
- **WHEN** it is asked of every other action but the one that asks for the layout before, the one that sends keys among them
- **THEN** it answers none, having read no file
