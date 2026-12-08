# Spec Delta

## MODIFIED Requirements

### Requirement: The first file by name not rejected is chosen
The core SHALL read once every file of the folder it does not pass over,
from the last to the first in the order of their names' bytes,
and SHALL answer the layout of the buttons of the first by name it does not reject: the last layout it reads.
Where it rejects every file, or the folder lists none, it SHALL answer the layout it was handed to fall back on.

#### Scenario: The first by name
- **WHEN** the folder lists `20-b`, `10-a` and `30-c`, in this order, each holding a layout
- **THEN** the core answers `10-a`'s, having read `30-c`, `20-b`, then `10-a`, once each

#### Scenario: The order of names
- **WHEN** the folder holds `b` and `B`, then `B` and `9-b`, then `9-b` and `10-a`, each holding a layout
- **THEN** the core answers `B`'s, `9-b`'s and `10-a`'s:
  a capital stands before a small letter, a digit before a letter, and `1` before `9`

#### Scenario: A rejected file
- **WHEN** `10-a` is rejected, and `20-b` and `30-c` each hold a layout
- **THEN** the core answers `20-b`'s, having read `30-c`, `20-b`, then `10-a`, once each

#### Scenario: No file
- **WHEN** the folder lists no name, or holds three files of which each is rejected
- **THEN** the core answers the layout it was handed,
  having read no file, or each of the three once, from the last name to the first

### Requirement: The first file with a mistake is named
With the layout of the buttons it answers, the core SHALL name, in the notice it is handed,
the first file, in the order of names, the folder answered a reason for:
one it rejected, by `layout-rejection`, or one that gave its layout, by `layout-block-rejection`.
It SHALL name that file byte for byte, with the reason and the line as the folder answered them
and with whether it gave its layout,
and SHALL name none where the folder answered no reason, whatever that notice named before.

#### Scenario: A rejected file named
- **WHEN** `10-a` holds a layout, `20-b` is rejected for its version, at line 2, and `30-c` for a field, at line 6,
  and again when the folder's one file is rejected, its name 255 bytes long
- **THEN** the core names `20-b`, with the version and line 2, then all 255 bytes,
  each as a file that gave no layout, and the sanitizers report nothing

#### Scenario: None named
- **WHEN** the folder lists no name, and again when `10-a` and `20-b` each hold a layout,
  the core handed each time a notice that names a file already
- **THEN** it names no file

#### Scenario: A block named
- **WHEN** `10-a` holds a layout, the folder answering for it a key, at line 12, and `20-b` is rejected;
  again when `05-x`, rejected for a field, at line 6, stands before them;
  and again when `05-x` holds a layout instead
- **THEN** the core names `10-a`, with the key and line 12, as a file that gave its layout;
  then `05-x`, with the field and line 6, as one that gave none;
  then `10-a` as at first, while it answers `05-x`'s
