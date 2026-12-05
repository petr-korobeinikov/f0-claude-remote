# Spec Delta

## ADDED Requirements

### Requirement: The core reads a layout file by its fields
What `layout-file`, `layout-blocks`, `layout-actions`, `layout-keys` and `layout-labels` say
of a file that holds a layout of the buttons SHALL be decided in `src/core/`,
which asks for the file's fields one at a time, by name, through an interface it names,
and builds the layout from the values handed to it, keeping no value past its next read.
The reader's suite SHALL pin every scenario of the five on a source of its own,
which frees each value at the next read.

#### Scenario: Every scenario pinned
- **WHEN** `mise run test` runs
- **THEN** the reader's suite prints an `ok` line for each scenario of the five, and the sanitizers report nothing

#### Scenario: Read again
- **WHEN** a reader that rejected a file after two blocks of it reads another, which names the tap or hold of one of them
- **THEN** it answers the second's layout, with nothing of the first

### Requirement: The reader's memory holds the largest file
The reader SHALL keep a layout's keys and texts in memory of its own, until it reads again or ends,
with room for every key and every text a file of 4096 bytes can hold, however many bytes a key takes.
It SHALL drop the cell of a block whose keys or text that room cannot take, writing nothing past it.
The reader's suite SHALL pin the room by `layout-file`'s `A long action` and `A long label`,
and what lies past it by the scenario below.

#### Scenario: Past the room
- **WHEN** the suite's source, giving a size of 4096 bytes, hands a block that stands,
  then a tap whose action names 4097 keys, then a hold of `voice` whose `text` is 4097 characters long
- **THEN** the first cell stands, the other two are dropped, and the sanitizers report nothing

### Requirement: No cell of a layout file says it runs /clear
Whether a tap or a hold runs `/clear` SHALL stay the built-in layout's word alone:
a layout file has no field for it, and the reader SHALL build no cell that says so, whatever keys it sends.
The reader's suite SHALL pin it.

#### Scenario: The clear chord
- **WHEN** the reader reads a block whose action reads `ctrl+x ctrl+l`, the built-in layout's own keys for `/clear`
- **THEN** its cell gives both keys, and does not say it runs `/clear`
