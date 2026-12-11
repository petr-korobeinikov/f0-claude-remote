## MODIFIED Requirements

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
  `OpenSpec` keeps the built-in's taps of Up, Down, Left, Right and OK, OK's hold and Left's `/clear`,
  with propose on Up's hold, apply on Down's, Right's hold `next layout`;
  `Read` gives Up's tap `pageup`, Down's `pagedown`, Left's hold `esc`, Right's `next layout`,
  OK's two as the built-in, nothing else

#### Scenario: The chords
- **WHEN** the page is read
- **THEN** `OpenSpec`'s block binds `ctrl+x ctrl+p` with `ctrl+p` and `ctrl+g`, in turn,
  to `command:` `openspec-propose` and `openspec-apply-change`, and to no other command,
  apply taking `g` as `ctrl+a` is reserved;
  no chord on the page or in `docs/layouts/` holds `ctrl+o`, the page saying a terminal multiplexer may take it as its prefix;
  and `Read`'s page keys scroll only under fullscreen rendering, linking `https://code.claude.com/docs/en/fullscreen`

#### Scenario: On the device
- **WHEN** the folder holds the three alone, the application launched, and Right is held three times
- **THEN** no notice shows, the status row reads `Default`, `OpenSpec`, `Read`, then `Default`,
  and Right's hold stands whole on each
