# Spec Delta

## MODIFIED Requirements

### Requirement: The reader's memory holds the largest file
The reader SHALL keep a layout's name, keys and texts in memory of its own, until it reads again or ends,
with room for all of them that a file of 4096 bytes can hold, however many bytes a key takes.
It SHALL drop the cell of a block whose keys or text that room cannot take,
and reject a file whose name it cannot, writing nothing past it.
The reader's suite SHALL pin the room by `layout-file`'s `A long action`, `A long label` and `The longest name`,
and what lies past it by the scenarios below.

#### Scenario: Past the room
- **WHEN** the suite's source, giving a size of 4096 bytes, hands a block that stands,
  then a tap whose action names 4097 keys, then a hold of `voice` whose `text` is 4097 characters long
- **THEN** the first cell stands, the other two are dropped, and the sanitizers report nothing

#### Scenario: A name past the room
- **WHEN** the suite's source, giving a size of 4096 bytes, hands a `Name` of 4096 characters
- **THEN** the core rejects the file, and the sanitizers report nothing

### Requirement: The core says how long a sent action stays named
For how long the status row names an action, as `status-row` has it, SHALL be decided in `src/core/`:
3 s for each action that flashes, and no time for any other.
The feedback's suite SHALL pin it, and the platform SHALL name an action by that answer alone.

#### Scenario: Named
- **WHEN** the core is asked of the action that sends its cell's keys
- **THEN** it answers 3000 ms

#### Scenario: Not named
- **WHEN** it is asked of no action, the start or the stop of voice, exit, giving up or starting over
- **THEN** it answers none

#### Scenario: By that answer alone
- **WHEN** `git grep -n 'feedback_sent_ms' -- src/ui src/platform` runs
- **THEN** it prints one line of `app.c`

## ADDED Requirements

### Requirement: The built-in layout's name is the core's
The name `status-row` gives the built-in layout SHALL be that layout's data in `src/core/`,
pinned by its suite and spelled nowhere else under `src/`.

#### Scenario: The built-in name
- **WHEN** the built-in layout's suite reads the layout's name
- **THEN** it reads `Default`

#### Scenario: Spelled once
- **WHEN** `git grep -n '"Default"' -- src` runs
- **THEN** it prints one line, of `src/core/layout_builtin.c`
