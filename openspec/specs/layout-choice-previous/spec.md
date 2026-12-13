# layout-choice-previous Specification

## Purpose

Says which layout of the buttons the app moves to when asked for the one before the layout in use:
the files before it by name, round from the last.

## Requirements

### Requirement: The layout before is the file before by name that loads
A move to the layout before SHALL open the layout of the buttons of the first file that loads before the file in use,
from the nearest down in the order of the names' bytes, then among those past it, from the last name,
as the folder holds them at that move.
Where none of them loads, or the folder holds no other file, there SHALL be no layout before.

#### Scenario: The one before by name
- **WHEN** the folder holds `20-b`, `10-a` and `30-c`, each holding a layout,
  the app is launched, and three moves to the layout before are made
- **THEN** `30-c`'s opens, `20-b`'s, then `10-a`'s

#### Scenario: A rejected file passed over
- **WHEN** `30-c`'s layout is in use, `20-b` does not load, `10-a` holds a layout but for one block not loaded,
  and a move to the layout before is made
- **THEN** `10-a`'s opens

#### Scenario: No other layout
- **WHEN** `10-a` lies alone, and again with `20-b` and `30-c` beside it, neither of which loads,
  `10-a`'s layout is in use, and two moves to the layout before are made
- **THEN** `10-a`'s stays in use each time

#### Scenario: Both ways
- **WHEN** `10-a`'s layout is in use, with `20-b` and `30-c` each holding a layout,
  and a move to the next layout is made, then two to the layout before
- **THEN** `20-b`'s opens, `10-a`'s, then `30-c`'s
