# layout-block-rejection Specification

## Purpose

Says which block of a file that holds a layout of the buttons the core answers a reason for,
where it skipped the block or dropped its cell, and at which of the file's lines,
so the launch's notice can tell both.

## Requirements

### Requirement: The first block not loaded is answered with a reason
With the layout of a file it takes, the core SHALL answer one reason,
that of the first block not loaded, by the file's lines:
`layout-blocks`' for a block it skipped, `layout-actions`' for one whose cell it dropped.
It SHALL answer no reason where every block gave its cell.
Where it rejects the file after such a block, it SHALL answer `layout-rejection`'s reason and line alone, and no layout.

#### Scenario: No reason
- **WHEN** the core reads a file whose two blocks each give their cell, handed an answer that holds a reason already
- **THEN** it answers the layout, and no reason

#### Scenario: The first block
- **WHEN** line 6 names a key not allowed and line 7 opens a block with `button: Back`,
  and again when one block reads `button: Back` on line 4 and names that key on line 6
- **THEN** it answers a key, at line 6, then the button, at line 4

#### Scenario: A rejection after it
- **WHEN** line 6 names a key not allowed, and `color` stands on line 7
- **THEN** the core rejects the file, answering a field, at line 7

### Requirement: A block's reason is answered with its line
With a block's reason the core SHALL answer the line of the field it stopped at:
the one whose value it does not take, or the one standing where `gesture` or `action` belongs;
and no line where the file ends there.
It SHALL take the line from the source of the fields,
and the reader's suite SHALL pin every scenario of this capability on its source,
whose fields are a line each, the first on line 1.

#### Scenario: Every scenario pinned
- **WHEN** `mise run test` runs
- **THEN** the reader's suite prints an `ok` line for each scenario of this capability but this one,
  and the sanitizers report nothing
