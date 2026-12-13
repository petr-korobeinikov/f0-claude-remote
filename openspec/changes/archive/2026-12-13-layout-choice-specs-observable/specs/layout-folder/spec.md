## MODIFIED Requirements

### Requirement: Layout files lie in one folder of the SD card
At its opening the app SHALL read every file of `apps_data/f0_claude_remote/layout/`
on the SD card, whatever their names, as `layout-choice` says, and SHALL open with the layout of the buttons chosen.
After it, it SHALL read them at a press of the next layout's cell or of the options' `Layout` row alone.
A file not loaded at the opening SHALL bring the notice `layout-notice` gives it and change nothing else,
and the app SHALL neither make that folder nor write to it.

#### Scenario: On the card
- **WHEN** the folder holds three files, each the built-in layout written as its ten blocks,
  but `05-broken` names the `action` of Up's tap `acton`,
  `10-first` gives Up's hold `action: ctrl+x ctrl+x` with no `mark` and no `text`,
  and `20-second` leaves Down's hold out;
  and the app is launched, and its notice ended by a tap
- **THEN** the main screen's frame equals `D_Main` outside Up's plate,
  which stands at its least, its hold black with no label and its tap as `D_Main`'s,
  and nothing stands left of it;
  and the folder still holds the three files as planted

#### Scenario: A file past the one opened
- **WHEN** the folder holds `layout-switch`'s `10-read` and `20-broken`,
  and the app is launched with the paired Mac in range
- **THEN** a frame equals `D_layout_error_notice` but for the two lines under `Layout not loaded`,
  which read, centered, `20-broken, line 6:`, and under it `unexpected field`

### Requirement: With no layout file the app opens as before
With no such folder, no file in it, or none in it that loads,
the app SHALL open with the built-in layout.

#### Scenario: As before
- **WHEN** the app is launched with no folder `layout`,
  and again with `07-large` alone in it, which is `On the card`'s `10-first` brought to 4097 bytes by a comment
- **THEN** each main screen's frame equals `D_Main`, and the first launch leaves the card with no folder `layout`
