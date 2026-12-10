## MODIFIED Requirements

### Requirement: A table is as long as its enum
A table indexed by an enum SHALL take its length from the enum's `…MAX`, never from its rows,
so no value of the enum reads past the table's end.
A list no enum indexes SHALL take its length from its rows and count them with `sizeof`,
never with a number written by hand, which a row added or dropped leaves wrong.

#### Scenario: No table sized by its rows
- **WHEN** `git grep -n '\[\] = {' -- src` runs
- **THEN** each line it prints declares a list no enum indexes:
  the widths an arrow's plate may take, or the marks a label may name

#### Scenario: No count by hand
- **WHEN** `git grep -n -E '^#define [A-Z_]+ [0-9]+$' -- src` runs
- **THEN** it prints one line, `LAYOUT_FOLDER_NAME_SIZE`'s, an array's length
