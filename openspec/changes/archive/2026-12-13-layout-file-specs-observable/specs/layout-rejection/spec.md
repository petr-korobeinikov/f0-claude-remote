## REMOVED Requirements

### Requirement: A rejected file is answered with its reason
**Reason**: An answer of the core is seen by no user; the notice is where a file's reason shows, and the domain's word is "not loaded".

**Migration**: `A file not loaded has one reason` states it as the notice gives it, with its seven scenarios.

### Requirement: A rejected file is answered with its line
**Reason**: The source of the fields and the reader's suite are the code's; the line is seen in the notice.

**Migration**: `The reason comes with the mistake's line` states it, with `The line of each mistake` in place of `Every scenario pinned`.

## ADDED Requirements

### Requirement: A file not loaded has one reason
For a layout file not loaded, the notice SHALL give one reason, that of the file's first mistake, the size before any field:
the size, where the file is over `layout-file`'s cap;
the type, the version or the name, where that field of `layout-file`'s opening is not in its place,
or holds a value `layout-file` does not allow;
a field, where one past the name stands out of `layout-blocks`' order or bears another name;
a repeat, where a block names a button and gesture named before.

#### Scenario: Too large
- **WHEN** a file is 4097 bytes
- **THEN** the notice gives the size, and no line

#### Scenario: Not a layout file
- **WHEN** `Version` stands first, the type reads `Claude Remote Options`, or the file holds no field
- **THEN** the notice gives the type: at line 1, at line 1, and with no line

#### Scenario: Another version
- **WHEN** `Name` stands second, the version reads `2`, or the file ends at its type
- **THEN** the notice gives the version: at line 2, at line 2, and with no line

#### Scenario: A name not taken
- **WHEN** `button` stands third, the name holds a tab, or the file ends at its version
- **THEN** the notice gives the name: at line 3, at line 3, and with no line

#### Scenario: A field out of place
- **WHEN** line 6 reads `acton` for the `action` of the first block,
  and again when `color` follows a file's one block, on line 7
- **THEN** the notice gives a field, at line 6, then at line 7

#### Scenario: A pair named again
- **WHEN** lines 4 to 6 give Right's hold, and lines 7 and 8 name it again
- **THEN** the notice gives a repeat, at line 8

#### Scenario: The first mistake
- **WHEN** a file of 4097 bytes opens with another type,
  and again when a file of version `2` names a pair twice
- **THEN** the notice gives the size, then the version at line 2

### Requirement: The reason comes with the mistake's line
With the reason the notice SHALL give the line of the field the mistake stands at:
the one whose value is not allowed, the one standing where another belongs,
or the `gesture` that completes a pair named before;
and no line for a file over the cap, or one that ends where a field belongs.

#### Scenario: The line of each mistake
- **WHEN** the version reads `2`; `button` stands third; lines 7 and 8 name again the pair lines 4 to 6 gave;
  a file is 4097 bytes; and a file ends at its type
- **THEN** the notice gives line 2, line 3 and line 8, then no line, twice
