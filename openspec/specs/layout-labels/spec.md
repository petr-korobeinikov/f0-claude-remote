# layout-labels Specification

## Purpose

Says what a block of a file that holds a layout of the buttons may show for its tap or hold:
a mark from a closed list, a text, both or neither.

## Requirements

### Requirement: A label is a mark, a text or both
A block's `mark` SHALL read `Up`, `Down`, `Left`, `Right`, `PageUp`, `PageDown`, `Enter`, `Command` or `Voice`, in either case of its letters,
and its `text` SHALL be one byte or more, each printable ASCII, 0x20 to 0x7E, kept as written.
Its cell SHALL carry as its label the mark, the text, both or neither, as the block gives them.
A block with any other `mark` or `text` SHALL leave its tap or hold unassigned,
as `layout-actions`' `A broken block costs its own cell` says.

#### Scenario: Labels
- **WHEN** four blocks give a mark with a text, a text alone, a mark alone, and neither
- **THEN** each cell's label holds what its block gave, a text letter for letter

#### Scenario: Every mark by its name
- **WHEN** a block is read for each of the nine names, and for `command`, `VOICE` and `pageup`
- **THEN** each gives its own mark: the four arrows', the two page keys', Enter's, a command's and voice's

#### Scenario: A bad label
- **WHEN** a block's `mark` reads `Slash` or `PgUp`, or its `text` is empty or holds a Cyrillic letter or a tab
- **THEN** its tap or hold is unassigned
