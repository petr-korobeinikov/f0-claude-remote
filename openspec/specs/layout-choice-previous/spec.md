# layout-choice-previous Specification

## Purpose

Says which layout of the buttons the core answers when asked for the one before the layout in use:
the files before it by name, round from the last.

## Requirements

### Requirement: The file before by name not rejected is chosen
Asked of the action that asks for the layout before,
the core SHALL try the files before the one whose layout of the buttons it answered last,
from the nearest down in the order of their names' bytes, then those past it, from the last name,
and SHALL answer the layout of the first it does not reject, reading none after it and that file itself never.
Where it rejects each, or the folder lists no other, it SHALL answer none and keep its place.
The choice's suite SHALL pin it on its own folder.

#### Scenario: The one before by name
- **WHEN** the folder lists `20-b`, `10-a` and `30-c`, each holding a layout,
  and the core, opened with `10-a`'s, is asked three times
- **THEN** it answers `30-c`'s, `20-b`'s, then `10-a`'s, reading at each asking the file it answers alone

#### Scenario: A rejected file passed over
- **WHEN** the core is on `30-c`'s, `20-b` is rejected, and `10-a`'s layout comes with a key's reason
- **THEN** it answers `10-a`'s, having read `20-b`, then `10-a`, once each

#### Scenario: No other layout
- **WHEN** `10-a` lies alone, and again with `20-b` and `30-c` beside it, each rejected,
  and the core, on `10-a`'s, is asked twice
- **THEN** it answers none each time, having read no file, then those two once at each asking and `10-a` at neither

#### Scenario: Both ways
- **WHEN** the core is on `10-a`'s, with `20-b` and `30-c` each holding a layout,
  and is asked for the next layout, then for the one before twice
- **THEN** it answers `20-b`'s, `10-a`'s, then `30-c`'s
