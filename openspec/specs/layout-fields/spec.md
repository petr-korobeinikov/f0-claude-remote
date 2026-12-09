# layout-fields Specification

## Purpose

Says how the fields of a file that holds a layout of the buttons are written on the SD card,
a field a line, as the device's own formats write theirs, and which lines are no field.

## Requirements

### Requirement: A layout file is text, a field a line
A layout file SHALL be text of one field a line:
the field's name, a colon and a space, then its value, every byte up to the line's end, LF or CRLF.
The last line SHALL need no end.
An empty line, a line that opens with `#` and a line with no colon SHALL be passed over.
The application SHALL hand the core every field in the file's order, skipping none,
and a field with nothing after its space as one whose value is empty.

#### Scenario: Comments and line ends
- **WHEN** the folder's only file is `layout-folder`'s `10-first`, written with CRLF line ends,
  the lines `# mine` and `mine` and an empty one after its name, and no line end after its last field
- **THEN** the main screen's frame is the one `On the card` gives

#### Scenario: No field skipped
- **WHEN** the folder's only file is that scenario's `05-broken`
- **THEN** the frame equals `D_Main`: the file is rejected whole, not read with Up's tap lost

#### Scenario: A field with no value
- **WHEN** the folder's only file is `10-first` with `text: ` as the last line of Left's hold's block, the space its last byte
- **THEN** the frame equals the one `On the card` gives but for Left's plate, its hold unassigned at its least, as `plate-fit` has it:
  the plate stands in x 23..42, nothing left of it, and its hold shows `main-screen`'s dots, with no black,
  at x 25 and 29 in rows 35 and 39 and at x 27 and 31 in rows 37 and 41

### Requirement: A field's line counts every line before it
The application SHALL answer the core a field's line as its number in the file, from 1,
every line before it counted, a comment, an empty line and a line with no colon among them,
whether LF or CRLF ends each.

#### Scenario: Lines counted
- **WHEN** the folder's only file is `Comments and line ends`' file, with the `action` of Up's tap named `acton`
- **THEN** the notice reads `10-first, line 9:` over `unexpected field`
