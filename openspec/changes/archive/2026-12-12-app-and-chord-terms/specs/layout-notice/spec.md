# Spec Delta

## MODIFIED Requirements

### Requirement: The launch names a rejected layout file
Where `layout-choice` names a rejected file, the app SHALL open on a notice, before any other board:
the link's mark and the name of the layout it opens with, as `status-row` reads and cuts it, above a line across the display;
`Layout not loaded`; the two lines `The notice says where` and `The notice says why` give;
and OK's mark with `continue` in a thin frame.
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
