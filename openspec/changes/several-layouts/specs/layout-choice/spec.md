# Spec Delta

## RENAMED Requirements

- FROM: `### Requirement: The choice holds two names and no open folder`
- TO: `### Requirement: The choice holds three names and no open folder`

## MODIFIED Requirements

### Requirement: The choice holds three names and no open folder
The core SHALL keep in memory of its own the name of the file whose layout of the buttons it answered last
and the two names it compares, three names of 255 bytes at most,
however many files the folder holds, and SHALL pass over a longer name, writing nothing past that memory.
It SHALL end each listing of the folder before it reads a file, and leave none open.

#### Scenario: A name too long
- **WHEN** the folder lists a name of 256 bytes and one of 255, each holding a layout
- **THEN** the core answers the second's, never reads the first, and the sanitizers report nothing

#### Scenario: Listings ended
- **WHEN** the choice's suite runs its fifteen tests on its own folder,
  which stops at a file read during a listing and at a listing left open
- **THEN** that folder stops none

## ADDED Requirements

### Requirement: The next file by name not rejected is chosen
Asked of the action that asks for the next layout,
the core SHALL try the files past the one whose layout of the buttons it answered last,
in the order of their names' bytes, then those before it, from the first name,
and SHALL answer the layout of the first it does not reject, reading none after it and that file itself never.
Where it rejects each, or the folder lists no other, it SHALL answer none and keep its place.
Asked of any other action, it SHALL answer none and read no file.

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
- **WHEN** it is asked of every other action, the one that sends keys among them
- **THEN** it answers none, having read no file
