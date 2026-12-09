# layout-folder Specification

## Purpose

Says where on the SD card the remote looks for files that hold a layout of the buttons,
when it reads them, and what it opens with when the core takes one and when it takes none.

## Requirements

### Requirement: Layout files lie in one folder of the SD card
At its opening the application SHALL read every file of `apps_data/f0_claude_remote/layout/`
on the SD card, whatever their names, as `layout-choice` says, and SHALL open with the layout of the buttons chosen.
After it, it SHALL read them at a press of the next layout's cell or of the options' `Layout` row alone.
A file rejected at the opening SHALL bring the notice `layout-notice` gives it and change nothing else,
and the application SHALL neither make that folder nor write to it.

#### Scenario: On the card
- **WHEN** the folder holds three files, each the built-in layout written as its ten blocks,
  but `05-broken` names the `action` of Up's tap `acton`,
  `10-first` gives Up's hold `action: ctrl+x ctrl+x` with no `mark` and no `text`,
  and `20-second` leaves Down's hold out;
  and the application is launched, and its notice ended by a tap
- **THEN** the main screen's frame equals `D_Main` outside Up's plate, x 3..67 of rows 14..24,
  where the plate stands in x 43..67, its hold black with no label in x 43..55 and its tap as `D_Main`'s,
  and nothing stands left of it;
  and the folder still holds the three files as planted

#### Scenario: A file past the one opened
- **WHEN** the folder holds `layout-switch`'s `10-read` and `20-broken`,
  and the application is launched with the paired Mac in range
- **THEN** a frame equals `D_layout_error_notice` outside rows 30..47,
  which read `20-broken, line 6:` in x 26..100, and under it `unexpected field` in x 30..96

### Requirement: With no layout file the remote opens as before
With no such folder, no file in it, or none that the core takes,
the application SHALL open with the built-in layout.

#### Scenario: As before
- **WHEN** the application is launched with no folder `layout`,
  and again with `07-large` alone in it, which is `On the card`'s `10-first` brought to 4097 bytes by a comment
- **THEN** each main screen's frame equals `D_Main`, and the first launch leaves the card with no folder `layout`

### Requirement: A layout file's cells take the buttons
With a layout file chosen, a tap and a hold of Up, Down, Left, Right and OK on the main screen
SHALL act and be labeled as that file's cells give,
and SHALL do nothing and show no label where the file gives no cell.
What `button-actions`, `prompt-control`, `effort-control`, `voice-control`, `dolphin-deeds`, `app-screen`,
`main-screen` and `status-row` require of those taps and holds, they require of the built-in layout,
except where a requirement names any layout of the buttons.

#### Scenario: The file's keys
- **WHEN** `On the card`'s `10-first` is the folder's only file, the application is launched,
  and Up is held on the main screen with the link up
- **THEN** Claude Code prints `Set effort level to max (this session only)`, where the built-in layout sets `high`

#### Scenario: The page keys
- **WHEN** the folder's only file is the built-in layout written as its ten blocks, named `Read`,
  but Up's tap reads `action: pageup` and Down's `action: pagedown`;
  the application is launched, and Up, then Down, is tapped on the main screen with the link up,
  Claude Code showing a conversation longer than its window
- **THEN** the conversation scrolls up, then down, as `Fn+↑` and `Fn+↓` on the Mac's keyboard scroll it

### Requirement: A folder among the layout files is passed over
The application SHALL neither read nor name a folder inside `layout/`,
whatever its name and whatever it holds.

#### Scenario: A folder among the files
- **WHEN** `layout/` holds `layout-notice`'s `read.txt` and a folder `05-old`, which holds `On the card`'s `05-broken`,
  and the application is launched
- **THEN** with no tap a frame equals `D_Main` with `Read` in the name's place
