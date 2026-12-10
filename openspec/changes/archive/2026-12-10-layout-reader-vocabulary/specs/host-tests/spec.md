## MODIFIED Requirements

### Requirement: The core reads a layout file by its fields
What `layout-file`, `layout-blocks`, `layout-actions`, `layout-keys` and `layout-labels` say
of a file that holds a layout of the buttons SHALL be decided in `src/core/`,
which asks for the file's fields one at a time, by name, through an interface it names,
and builds the layout from the values handed to it, keeping no value past its next read.
The vocabulary's suite and the reader's, on a source of its own that frees each value at the next read,
SHALL pin every scenario of the five.

#### Scenario: Every scenario pinned
- **WHEN** `mise run test` runs
- **THEN** the vocabulary's suite prints an `ok` line for `Named in either case`, `Every key by its name`, `Keys in either case`,
  `Another name`, `A reserved letter`, `Every mark by its name` and `A bad label`,
  the reader's suite for each other scenario of the five, and the sanitizers report nothing

#### Scenario: Read again
- **WHEN** a reader that rejected a file after two blocks of it reads another, which names the tap or hold of one of them
- **THEN** it answers the second's layout, with nothing of the first
