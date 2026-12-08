## ADDED Requirements

### Requirement: Button layouts are written down
`docs/guide/layouts.md` SHALL say where layout files go and their order, how one is written,
what each action, key and mark gives, which Ctrl letters a file cannot send and why, what each mistake costs,
and how `keybindings.json` runs a command, linking `https://code.claude.com/docs/en/keybindings`.

#### Scenario: Content
- **WHEN** the page is read
- **THEN** it names `apps_data/f0_claude_remote/layout/`, the order by name;
  `layout-file`'s three opening fields and `layout-blocks`' five, in order;
  `voice` on a hold, `next layout`, the 14 keys' names and `ctrl+` with a letter;
  each of `layout-keys`' eight reserved letters with who takes it;
  the seven marks; each of the 13 reasons' words with its cost, the file or the block;
  that a broken file shows a notice at launch and the remote opens a layout that loads;
  that a file's `/clear` earns no XP; and `command:<name>`

### Requirement: Button layouts give three examples
`docs/guide/layouts.md` SHALL show `docs/layouts/10-default.txt`, `20-openspec.txt` and `30-read.txt` whole,
each with its download link and its `keybindings.json` lines, and the site SHALL serve the three.

#### Scenario: Served
- **WHEN** `mise run docs-build` has run
- **THEN** `.site/layouts/` holds the three files byte for byte,
  and the built page shows each one's text in a code block, linked with a `download` attribute

#### Scenario: The cells
- **WHEN** the three files are read
- **THEN** `Default` is the built-in layout but Right's hold, `next layout`;
  `OpenSpec` keeps the built-in's taps of Up, Down and OK, OK's hold and Left's `/clear`,
  with propose on Up's hold, apply on Down's, explore on Left's tap, archive on Right's, Right's hold `next layout`;
  `Read` gives Up's tap `pageup`, Down's `pagedown`, Left's hold `esc`, Right's `next layout`,
  OK's two as the built-in, nothing else

#### Scenario: The chords
- **WHEN** the page is read
- **THEN** `OpenSpec`'s block binds `ctrl+x ctrl+o` with `ctrl+p`, `ctrl+g`, `ctrl+e` and `ctrl+r`, in turn,
  to `command:` `openspec-propose`, `openspec-apply-change`, `openspec-explore` and `openspec-archive-change`,
  apply taking `g` as `ctrl+a` is reserved;
  and `Read`'s page keys scroll only under fullscreen rendering, linking `https://code.claude.com/docs/en/fullscreen`

#### Scenario: On the device
- **WHEN** the folder holds the three alone, the application launched, and Right is held three times
- **THEN** no notice shows, the status row reads `Default`, `OpenSpec`, `Read`, then `Default`,
  and Right's hold stands whole on each

### Requirement: The guide leads to Button layouts
`docs/guide/claude-code-setup.md` SHALL link `docs/guide/layouts.md` after its block,
and `docs/guide/using-the-remote.md` before its keys table, which it SHALL call the built-in layout of the buttons.

#### Scenario: Links
- **WHEN** both pages are read
- **THEN** each links it there

## MODIFIED Requirements

### Requirement: Troubleshooting maps symptoms to fixes
`docs/guide/troubleshooting.md` SHALL give each failure the specs and archived changes record
as symptom, cause and fix.

#### Scenario: Rows
- **WHEN** the page is read
- **THEN** it has a row for no `Verify code` over the open Apps browser, Connect timing out,
  a recording ending about 2.2 s in, a tap during `Voice: processing…`, `/clear` showing no change,
  `mise run launch` failing on a PIN-locked device, a press with no buzz,
  `No link` gone too soon for Right's hold on a paired Mac,
  `mise run launch` finding no device on USB,
  `Layout not loaded` or `Block not loaded` at launch,
  and `No next layout` in the status row
