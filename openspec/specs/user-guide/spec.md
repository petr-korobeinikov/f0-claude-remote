# user-guide Specification

## Purpose

Takes a user from nothing to a working app through Home, Quick start and the Guide.

## Requirements

### Requirement: Home says what the app is
`docs/index.md` SHALL show `asset/screenshot/main.png`, the tagline, the README's Why and Features,
and lead to Quick start.

#### Scenario: Home
- **WHEN** the built Home page is read
- **THEN** it shows all four, and its first link is Quick start

### Requirement: Quick start reaches a dictated prompt
`docs/quick-start.md` SHALL take a reader to a prompt dictated and sent from the device,
each step linking its Guide page.

#### Scenario: Steps
- **WHEN** the page is read
- **THEN** it holds, in order, the install from the Flipper Apps Catalog, pairing, the `keybindings.json` binding block with `/voice hold`,
  and a try: hold OK, speak, release, wait out `Voice: processing…`, tap OK

### Requirement: Installation offers each route
`docs/guide/installation.md` SHALL name what the app needs,
then offer the Flipper Apps Catalog, the latest Release's `.fap` and the source, in that order,
each with its update and removal.

#### Scenario: Routes
- **WHEN** the page is read
- **THEN** it names firmware 1.5.1, a computer taking a Bluetooth keyboard or, over a cable, a USB one,
  Claude Code 2.1.311 as tried,
  and for the source an Apple Silicon Mac with mise;
  the Flipper Apps Catalog installs from `https://lab.flipper.net/apps/f0_claude_remote`
  through Flipper Mobile App or Flipper Lab, and updates and removes under Installed;
  the `.fap` goes into the SD card's `apps/Bluetooth/` through qFlipper,
  and the source runs `mise trust`, `mise install`, `mise run setup` and `mise run launch`

### Requirement: Pairing is written down
`docs/guide/pairing.md` SHALL hold the pairing steps, moved from the README, and what follows them:
reconnecting, pairing again, and the radio, held only while the app is on Bluetooth.

#### Scenario: Moved
- **WHEN** `README.md` is read
- **THEN** it holds none of the page's steps

#### Scenario: Steps
- **WHEN** the page is read
- **THEN** it holds, in order, `mise run launch` not over the open Apps browser, a press if `Reconnect stopped` shows,
  Connect on `Claude Remote` in the Mac's Bluetooth settings, OK in `Verify code`
  and closing Keyboard Setup Assistant

#### Scenario: After pairing
- **WHEN** the page is read
- **THEN** it says the Mac connects by itself within a second of a drop,
  the app reconnects with no press when it opens again,
  past a minute with no link the device needs a press on `Reconnect stopped`,
  and pairing again starts by forgetting the device on the Mac

#### Scenario: The radio
- **WHEN** the page is read
- **THEN** it says the app holds the radio while on Bluetooth, so the phone app's connection waits,
  and hands it back on taking USB or leaving, the device's Bluetooth then standing as its setting says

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

### Requirement: The README leads to the site
`README.md` SHALL keep every section but Usage and Debugging, which move to the site,
and link the site, its Quick start, its Debugging and its Contributing.

#### Scenario: README
- **WHEN** `README.md` is read
- **THEN** it links those four pages, and has no `## Usage` or `## Debugging`

### Requirement: USB is written down
`docs/guide/usb.md` SHALL say when USB can be taken, how, what the Mac asks, what USB changes, and how it returns,
and show the main screen on USB.

#### Scenario: Content
- **WHEN** the page is read
- **THEN** it says USB is a fallback for a Mac with no Bluetooth link,
  that a paired Mac in range takes forgetting the device or turning Bluetooth off,
  the hold of Right on `No link`, the cable, the Mac's alert for a new accessory,
  that the keys and `keybindings.json` stay the same,
  that the device has no console until leaving USB,
  that the hold of Right on `No link` with the cable out returns to Bluetooth,
  and that the next launch opens on Bluetooth

#### Scenario: Screenshot
- **WHEN** the built page is read
- **THEN** its one image is `asset/screenshot/main-usb.png`, directly above the paragraph naming the status row's USB mark

### Requirement: The README shows every screen
`README.md` SHALL show `asset/screenshot/main.png` on top
and, in `## Screens` after `## Features`, the other seven screenshots, two to a row and the last alone, all at one width.

#### Scenario: Screens
- **WHEN** `README.md` is read
- **THEN** `## Screens` follows `## Features` and shows, row by row,
  `main-usb.png` and `voice-bt.png`, `no-link-bt.png` and `no-link-usb.png`, `voice-cut-bt.png` and `stopped-bt.png`, then `options-bt.png`,
  each `width="256"` with alt text naming its screen

### Requirement: The README and Home link the Flipper Apps Catalog
`README.md`'s Installation SHALL open with a link to `https://lab.flipper.net/apps/f0_claude_remote`,
and `docs/index.md` SHALL link it after Quick start.

#### Scenario: Links
- **WHEN** `README.md` and the built Home page are read
- **THEN** the README's Installation links the page before its first command,
  and Home links it while its first link stays Quick start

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
- **THEN** `OpenSpec`'s `keybindings.json` lines bind `ctrl+x ctrl+p` with `ctrl+p` and `ctrl+g`, in turn,
  to `command:` `openspec-propose` and `openspec-apply-change`, and to no other command,
  apply taking `g` as `ctrl+a` is reserved;
  no chord on the page or in `docs/layouts/` holds `ctrl+o`, the page saying a terminal multiplexer may take it as its prefix;
  and `Read`'s page keys scroll only under fullscreen rendering, linking `https://code.claude.com/docs/en/fullscreen`

#### Scenario: On the device
- **WHEN** the folder holds the three alone, the app launched, and Right is held three times
- **THEN** no notice shows, the status row reads `Default`, `OpenSpec`, `Read`, then `Default`,
  and Right's hold stands whole on each

### Requirement: The guide leads to Button layouts
`docs/guide/claude-code-setup.md` SHALL link `docs/guide/layouts.md` after its block,
and `docs/guide/using-the-remote.md` before its keys table, which it SHALL call the built-in layout of the buttons.

#### Scenario: Links
- **WHEN** both pages are read
- **THEN** each links it there

### Requirement: Claude Code setup gives the binding block
`docs/guide/claude-code-setup.md` SHALL give the `keybindings.json` binding block, where that file lives,
and what else dictation needs on the Mac: `/voice hold` and key repeat.

#### Scenario: The binding block
- **WHEN** the page's binding block is compared with the README's before this change
- **THEN** both bind the same four keys to the same four actions
