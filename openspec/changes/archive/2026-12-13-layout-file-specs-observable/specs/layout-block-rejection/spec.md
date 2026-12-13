## REMOVED Requirements

### Requirement: The first block not loaded is answered with a reason
**Reason**: An answer of the core is seen by no user; the notice is where a block's reason shows.

**Migration**: `The notice tells of the first block not loaded` states it as the notice gives it, with its three scenarios.

### Requirement: A block's reason is answered with its line
**Reason**: The source of the fields and the reader's suite are the code's; the line is seen in the notice.

**Migration**: `A block's reason comes with the mistake's line` states it, with `The line of a block's mistake` in place of `Every scenario pinned`.

## ADDED Requirements

### Requirement: The notice tells of the first block not loaded
For a layout file loaded, the notice SHALL give one reason,
that of the first block not loaded, by the file's lines:
`layout-blocks`' for a block that assigns nothing, `layout-actions`' for a broken one.
Where every block gave its cell, the notice SHALL give none.
Where a mistake past such a block keeps the file from loading, the notice SHALL give `layout-rejection`'s reason and line alone.

#### Scenario: No reason
- **WHEN** a file's two blocks each give their cell
- **THEN** the file is loaded, and the notice gives no reason for it

#### Scenario: The first block
- **WHEN** line 6 names a key not allowed and line 7 opens a block with `button: Back`,
  and again when one block reads `button: Back` on line 4 and names that key on line 6
- **THEN** the notice gives a key, at line 6, then the button, at line 4

#### Scenario: A rejection after it
- **WHEN** line 6 names a key not allowed, and `color` stands on line 7
- **THEN** the file is not loaded, and the notice gives a field, at line 7

### Requirement: A block's reason comes with the mistake's line
With a block's reason the notice SHALL give the line of the field the mistake stands at:
the one whose value is not allowed, or the one standing where `gesture` or `action` belongs;
and no line where the file ends there.

#### Scenario: The line of a block's mistake
- **WHEN** line 6 reads `action: pgup`; `mark` stands on line 6, where `action` belongs;
  and a file ends at line 5's `gesture`
- **THEN** the notice gives line 6, line 6, then no line
