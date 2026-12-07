# Spec Delta

## MODIFIED Requirements

### Requirement: The first file rejected is named
With the layout of the buttons it answers, the core SHALL name, in the notice it is handed,
the first file it rejected, in the order of names, byte for byte,
with the reason and the line of `layout-rejection`, as the folder answered them for that file,
and SHALL name none where it rejected none, whatever that notice named before.

#### Scenario: A rejected file named
- **WHEN** `10-a` is rejected for its version, at line 2, `20-b` for a field, at line 6, and `30-c` holds a layout,
  and again when the folder's one file is rejected, its name 255 bytes long
- **THEN** the core names `10-a`, with the version and line 2, then all 255 bytes, and the sanitizers report nothing

#### Scenario: None named
- **WHEN** the folder lists no name, and again when `10-a` holds a layout and `20-b` is rejected,
  the core handed each time a notice that names a file already
- **THEN** it names no file
