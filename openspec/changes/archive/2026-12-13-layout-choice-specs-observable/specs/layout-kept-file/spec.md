## REMOVED Requirements

### Requirement: The core answers the name in use
**Reason**: The name the core answers for the platform to write is the code's interface; which name `options.txt` keeps is seen in that file.

**Migration**: `layout-across-launches` writes the name of the file moved to and none at an opening; `Next from the kept file` moves to `layout-choice`'s `The next layout is the next file by name that loads`.

## MODIFIED Requirements

### Requirement: The kept file opens first
At a launch the app SHALL open with the layout of the buttons of the kept file, the one `options.txt` names,
where the folder holds that file and it loads.
Where it does not load, or the folder holds no file of that name,
the app SHALL open as `layout-choice` chooses with no kept file, and a kept file gone from the folder SHALL bring no notice.
The notice SHALL name the first file by name with a mistake, as `layout-choice` says, the kept one among them.

#### Scenario: The kept file
- **WHEN** the folder holds `20-b`, `10-a` and `30-c`, each holding a layout, `options.txt` reads `Layout: 20-b`,
  and the app is launched
- **THEN** it opens with `20-b`'s

#### Scenario: The kept file gone
- **WHEN** the folder holds `10-a` and `20-b`, each holding a layout, `options.txt` reads `Layout: 30-c`,
  and the app is launched; and again when the folder holds no file
- **THEN** it opens with `10-a`'s, then with the built-in layout, and no notice shows either time

#### Scenario: The kept file rejected
- **WHEN** `10-a` and `30-c` each hold a layout, `20-b` does not load for its version, at line 2,
  `options.txt` reads `Layout: 20-b`, and the app is launched
- **THEN** it opens with `10-a`'s, under a notice that reads `20-b, line 2:` over the version's words

#### Scenario: The first mistake by name
- **WHEN** `10-a` and `20-b` each hold a layout but for one block, not loaded for a key, at line 12 and at line 7,
  `options.txt` reads `Layout: 20-b`, and the app is launched
- **THEN** it opens with `20-b`'s, under a notice that reads `Block not loaded` over `10-a, line 12:`
