# Spec Delta

## RENAMED Requirements

- FROM: `### Requirement: Using the remote covers every button and screen`
- TO: `### Requirement: Using the app covers every button and screen`
- FROM: `### Requirement: Using the remote gives the dolphin's XP`
- TO: `### Requirement: Using the app gives the dolphin's XP`

## MODIFIED Requirements

### Requirement: Using the app covers every button and screen
`docs/guide/using-the-remote.md` SHALL give each button's tap and hold, what it sends and does in Claude Code,
the buzz, the flash and the status row's `Sent:` confirming it, and each screen, below its screenshot.

#### Scenario: Content
- **WHEN** the page is read
- **THEN** it holds the twelve rows of the keys table,
  what the left arrow does on an empty prompt,
  that the status row reads `Sent:` and the button's label for 3 s after an action,
  that Vibration `Off` leaves the screen alone to confirm,
  and the main screen, whose legend gives its place at the first press there to the battery as the device's status bar draws it, the lightning included,
  the options with what Up, Down, Left, Right and Back do there,
  that Backlight `Auto` leaves the screen to the device's Backlight Time, where a press lights it and acts,
  and that a change is saved on the SD card for the next launch,
  `Listening`, `No link` with `Keys are not sent` and Right's hold for USB and back,
  `Voice stopped: release OK`,
  and `Reconnect stopped` with what a press does there

#### Scenario: Screenshots
- **WHEN** the built page is read
- **THEN** its images are `main.png`, `options-bt.png`, `voice-bt.png`, `no-link-bt.png`, `no-link-usb.png`, `voice-cut-bt.png`
  and `stopped-bt.png` from `asset/screenshot/`, in that order,
  each directly above the paragraph of the screen it shows

### Requirement: Using the app gives the dolphin's XP
`docs/guide/using-the-remote.md` SHALL give the XP each dictation and each `/clear` earn,
the Apps menu's for a launch, and the firmware's daily cap,
naming the firmware these were read from.

#### Scenario: The dolphin
- **WHEN** the page is read
- **THEN** it gives 1 XP a dictation, 10 a `/clear` and 2 a launch from the Apps menu,
  and 20 XP a day for the Flipper Apps Catalog's apps together, by firmware 1.5.1

### Requirement: Button layouts are written down
`docs/guide/layouts.md` SHALL say where layout files go, their order and which one a launch opens,
how the options' `Layout` row moves between them and their `Unassigned` row picks an unassigned half's look, how one is written,
what each action, key and mark gives, which Ctrl letters a file cannot send and why, what each mistake costs,
and how `keybindings.json` runs a command, linking `https://code.claude.com/docs/en/keybindings`.

#### Scenario: Content
- **WHEN** the page is read
- **THEN** it names `apps_data/f0_claude_remote/layout/`, the order by name;
  `layout-file`'s three opening fields and `layout-blocks`' five, in order;
  `voice` on a hold, `next layout`, the 14 keys' names and `ctrl+` with a letter;
  each of `layout-keys`' eight reserved letters with who takes it;
  the nine marks; each of the 13 reasons' words with its cost, the file or the block;
  that a broken file shows a notice at launch and the app opens a layout that loads;
  that a launch opens the file `next layout` or the options moved to last, if it loads;
  that the options lead with `Layout` while a file gives the layout, Left opening the one before and Right the next;
  that `Unassigned` follows it, its values `Dots`, `Tread` and `Cross`, `Dots` until changed;
  that a file's `/clear` earns no XP; and `command:<name>`

### Requirement: Button layouts give three examples
`docs/guide/layouts.md` SHALL show `docs/layouts/10-default.txt`, `20-openspec.txt` and `30-read.txt` whole,
each with its download link and its `keybindings.json` lines, and the site SHALL serve the three.

#### Scenario: Served
- **WHEN** `mise run docs:build` has run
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
- **WHEN** the folder holds the three alone, the app launched, and Right is held three times
- **THEN** no notice shows, the status row reads `Default`, `OpenSpec`, `Read`, then `Default`,
  and Right's hold stands whole on each
