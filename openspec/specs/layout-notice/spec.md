# layout-notice Specification

## Purpose

Says what the app tells at its launch of a file it rejected as a layout of the buttons:
a notice that names the file and the layout opened, and what ends that notice.

## Requirements

### Requirement: The launch names a rejected layout file
Where `layout-choice` names a rejected file, the app SHALL open on a notice, before any other board:
the link's mark and the name of the layout it opens with, as `status-row` reads and cuts it, above a line across the display;
`Layout not loaded`; the two lines `The notice says where` and `The notice says why` give;
and OK's mark with `continue` in a thin outline.
Where it names no file, no notice SHALL show.

#### Scenario: A rejected file
- **WHEN** the folder holds `openspec.txt`, which is `layout-folder`'s `05-broken`,
  and `read.txt`, the built-in layout written as its ten blocks with the `Name` `Read`,
  and the app is launched with the paired Mac in range
- **THEN** a frame equals `D_layout_error_notice` but for the two lines under `Layout not loaded`,
  which read, centered, `openspec.txt, line 6:`, and under it `unexpected field`

#### Scenario: No layout to open
- **WHEN** the folder holds that `openspec.txt` alone
- **THEN** the frame is that one with `Built-in` in the name's place, as `D_layout_default` draws it

#### Scenario: A long name
- **WHEN** that one file is named `openspec-propose-and-apply-change.txt`
- **THEN** its upper line reads `openspec-propose-..., line 6:`, centered within the notice's line

#### Scenario: No notice
- **WHEN** the folder holds `read.txt` alone
- **THEN** with no tap a frame equals `D_Main` with `Read` in the name's place

### Requirement: OK's tap ends the notice
A tap of OK SHALL end the notice until the next launch,
with no key sent, no buzz and no flash, and the screen SHALL then show what it would with no notice.
Holding Back SHALL end the app, and no other tap, hold or press SHALL act or change the screen.
What `app-screen`, `main-screen`, `button-actions`, `prompt-control`, `effort-control` and `voice-control`
require of the screen and of a press, and `layout-fields` of the main screen's frame, they require once the notice has ended.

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
- **THEN** it equals that scenario's frame from the line across the display down,
  and above it the no-link mark, as `E_options_no_link` shows it, with `Read` past it as `status-row` places a name

### Requirement: The notice says where
Under `Layout not loaded` the notice SHALL read, centered in the small font, the file's name,
then `, line ` with the number of the line `layout-rejection` answers, where it answers one, then a colon.
A name wider than the notice's line less what follows it SHALL be cut to that width, as `status-row` cuts a layout's,
and what follows it SHALL stay whole.

#### Scenario: No line
- **WHEN** the folder's only file is `layout-folder`'s `07-large`
- **THEN** the line reads `07-large:`, centered

### Requirement: The notice says why
Under that line the notice SHALL read, centered in the small font,
the words of the reason `layout-rejection` answers, each within the notice's line:

| Reason | Words |
|---|---|
| The size | `file is too large` |
| The type | `not a layout file` |
| The version | `Version missing or unknown` |
| The name | `Name missing or not ASCII` |
| A field | `unexpected field` |
| A repeat | `button and gesture repeat` |

#### Scenario: Every reason's words
- **WHEN** the folder's only file is, in turn, `07-large`;
  `read.txt` with the type `Claude Remote Options`; with the version `2`; cut after its version;
  `A rejected file`'s `openspec.txt`; and `read.txt` with Up's tap named again after its last block
- **THEN** the upper lines read `07-large:`, `read.txt, line 1:`, `read.txt, line 2:`, `read.txt:`,
  `openspec.txt, line 6:` and `read.txt, line 48:`, each over its reason's words, in the table's order

### Requirement: A tap from before the link moved leaves the notice
A tap of OK whose press came before the link came up or dropped SHALL leave the notice standing.

#### Scenario: A press from before the link moved
- **WHEN** OK goes down on `A rejected file`'s notice with no link, the link comes up, and OK is released, then tapped again
- **THEN** the notice stands after the release, and the tap after it ends it
