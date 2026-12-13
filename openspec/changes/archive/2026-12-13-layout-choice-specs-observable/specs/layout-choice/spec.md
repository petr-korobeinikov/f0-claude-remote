## REMOVED Requirements

### Requirement: The first file by name not rejected is chosen
**Reason**: The files read, their order and the layout "handed" are the core's; a launch shows only the layout it opens, and the domain's word is "not loaded".

**Migration**: `The launch opens the first file by name that loads` states it as a launch, with its four scenarios.

### Requirement: The choice holds three names and no open folder
**Reason**: The core's memory and its listings are the code's, and a name over 255 bytes cannot stand on the card: firmware 1.5.1 keeps a name of 255 single-byte characters at most (`targets/f7/fatfs/ffconf.h:89`, `:118`, `:134`).

**Migration**: None; the reason stays in `2026-12-07-layout-from-the-card`'s design, and the choice's suite keeps `a_name_too_long`.

### Requirement: The next file by name not rejected is chosen
**Reason**: The core "asked", its reads and its place are the code's; no press asks for the next layout while the built-in layout is in use, and an action that does not ask is the core's interface.

**Migration**: `The next layout is the next file by name that loads` states it as a move, with four of its scenarios and `layout-kept-file`'s `Next from the kept file`; `From the fallback` and `Any other action` go.

## ADDED Requirements

### Requirement: The launch opens the first file by name that loads
At its launch the app SHALL open with the layout of the buttons of the first file of the folder that loads,
in the order of the names' bytes, whatever order the files came to the card in,
unless the kept file opens, as `layout-kept-file` says.
Where no file loads, or the folder holds none, it SHALL open as `layout-folder`'s `With no layout file the app opens as before` has it.

#### Scenario: The first by name
- **WHEN** `20-b`, `10-a` and `30-c`, each holding a layout, are copied to the folder in this order, and the app is launched
- **THEN** it opens with `10-a`'s

#### Scenario: The order of names
- **WHEN** the folder holds `a` and `B`, then `B` and `9-b`, then `9-b` and `10-a`, each holding a layout,
  and the app is launched on each pair
- **THEN** it opens with `B`'s, `9-b`'s and `10-a`'s:
  a capital stands before a small letter, a digit before a letter, and `1` before `9`

#### Scenario: A rejected file
- **WHEN** `10-a` does not load, `20-b` and `30-c` each hold a layout, and the app is launched
- **THEN** it opens with `20-b`'s

#### Scenario: No file
- **WHEN** the folder holds no file, and again three files none of which loads, and the app is launched
- **THEN** it opens with the built-in layout each time

### Requirement: The next layout is the next file by name that loads
A move to the next layout SHALL open the layout of the buttons of the first file that loads past the file in use,
in the order of the names' bytes, then among those before it, from the first name, as the folder holds them at that move.
Where none of them loads, or the folder holds no other file, there SHALL be no next layout.

#### Scenario: The next by name
- **WHEN** the folder holds `20-b`, `10-a` and `30-c`, each holding a layout,
  the app is launched, and three moves to the next layout are made
- **THEN** `20-b`'s opens, `30-c`'s, then `10-a`'s

#### Scenario: A rejected file passed over
- **WHEN** `10-a`'s layout is in use, `20-b` does not load, `30-c` holds a layout but for one block not loaded,
  and a move to the next layout is made
- **THEN** `30-c`'s opens

#### Scenario: No other layout
- **WHEN** `10-a` lies alone, and again with `20-b` and `30-c` beside it, neither of which loads,
  `10-a`'s layout is in use, and two moves to the next layout are made
- **THEN** `10-a`'s stays in use each time

#### Scenario: The file in use renamed
- **WHEN** `20-b`'s layout is in use, that file is renamed `05-b`, `10-a` and `30-c` each hold a layout,
  and three moves to the next layout are made
- **THEN** `30-c`'s opens, `05-b`'s, then `10-a`'s

#### Scenario: Next from the kept file
- **WHEN** the folder holds `10-a`, `20-b` and `30-c`, each holding a layout, `options.txt` reads `Layout: 20-b`,
  the app is launched, and two moves to the next layout are made
- **THEN** `30-c`'s opens, then `10-a`'s

## MODIFIED Requirements

### Requirement: The first file with a mistake is named
The notice at a launch SHALL tell of one file, the first in the order of names with a mistake, whether or not it is the file opened:
one not loaded, by `layout-rejection`, as `layout-notice` shows it,
or one whose layout loaded but for a block, by `layout-block-rejection`, as `layout-block-notice` shows it.
No notice SHALL show where no file has a mistake.

#### Scenario: A rejected file named
- **WHEN** `10-a` holds a layout, `20-b` does not load for its version, at line 2, and `30-c` for a field, at line 6,
  and the app is launched; and again when the folder's one file does not load, its name 255 bytes long
- **THEN** the notice reads `Layout not loaded` over `20-b, line 2:` and the version's words;
  then over that one file's name, cut as `layout-notice`'s `The notice says where` cuts it

#### Scenario: None named
- **WHEN** the folder holds no file, and again when `10-a` and `20-b` each hold a layout, and the app is launched
- **THEN** no notice shows either time

#### Scenario: A block named
- **WHEN** `10-a` holds a layout but for one block, not loaded for a key, at line 12, and `20-b` does not load;
  again when `05-x`, not loaded for a field, at line 6, stands before them;
  and again when `05-x` holds a layout instead; and the app is launched each time
- **THEN** the notice reads `Block not loaded` over `10-a, line 12:` and the key's words;
  then `Layout not loaded` over `05-x, line 6:` and the field's words;
  then as at first, under the name of `05-x`'s layout

### Requirement: A name that opens with a dot is passed over
The app SHALL pass over a file whose name opens with a dot, neither opening its layout nor naming it in a notice,
as the Mac leaves such files beside the ones it copies to the card.

#### Scenario: A hidden file
- **WHEN** the folder holds `.DS_Store` and `._10-a`, neither a layout file, and `10-a`, which holds a layout,
  and again `.DS_Store` alone, and the app is launched
- **THEN** it opens with `10-a`'s, then with the built-in layout, and no notice shows either time
