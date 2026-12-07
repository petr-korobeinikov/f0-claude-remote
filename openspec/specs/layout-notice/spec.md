# layout-notice Specification

## Purpose

Says what the remote tells at its launch of a file it rejected as a layout of the buttons:
a notice that names the file and the layout opened in its place, and what ends that notice.

## Requirements

### Requirement: The launch names a rejected layout file
Where `layout-choice` names a rejected file, the application SHALL open on a notice, before any other board:
the link's mark and the name of the layout it opens with, as `status-row` reads and cuts it, above a line across the display;
`Layout not loaded`; the file's name, centered; and OK's mark with `continue` in a thin frame.
A name wider than 120 px SHALL be cut as `status-row` cuts a layout's.
Where it names none, no notice SHALL show.

#### Scenario: A rejected file
- **WHEN** the folder holds `openspec.txt`, which is `layout-folder`'s `05-broken`,
  and `read.txt`, the built-in layout written as its ten blocks with the `Name` `Read`,
  and the application is launched with the paired Mac in range
- **THEN** a frame equals `D_layout_error_notice` outside rows 30..47,
  which read `openspec.txt` alone, in x 37..89, on the board's upper small line

#### Scenario: No layout to open
- **WHEN** the folder holds that `openspec.txt` alone
- **THEN** the frame is that one with `Default` in the name's place, as `D_layout_default` draws it

#### Scenario: A long name
- **WHEN** that one file is named `openspec-propose-and-apply-change.txt`
- **THEN** its line reads `openspec-propose-and-ap...`, in x 4..123

#### Scenario: No notice
- **WHEN** the folder holds `read.txt` alone
- **THEN** with no tap a frame equals `D_Main` with `Read` in the name's place

### Requirement: OK's tap ends the notice
A tap of OK SHALL end the notice until the next launch,
with no key sent, no buzz and no flash, and the screen SHALL then show what it would with no notice.
Holding Back SHALL end the application, and no other tap, hold or press SHALL act or change the screen.
What `app-screen`, `main-screen`, `button-actions`, `prompt-control`, `effort-control` and `voice-control`
require of the screen and of a press, they require once the notice has ended.

#### Scenario: Continued
- **WHEN** OK is tapped on `A rejected file`'s notice
- **THEN** a frame equals `D_Main` with `Read` in the name's place

### Requirement: The notice outlasts a change of link
The notice SHALL outlast the link's coming up and its drop,
under the link's mark while the link is up and the no-link mark while it is not.
With no link the tap that ends it SHALL show `D_disconnected`,
and 60 s after the opening or a drop `D_stopped` SHALL take the notice's place until the next launch.

#### Scenario: No link
- **WHEN** the notice's board for no link is drawn under `A rejected file`'s files and read off the device
- **THEN** it equals that scenario's frame below row 11,
  and above shows the no-link mark, as `E_options_no_link` does, with `Read` from x 15
