## MODIFIED Requirements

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
- **WHEN** the choice's suite runs its twenty tests on its own folder,
  which stops at a file read during a listing and at a listing left open
- **THEN** that folder stops none
