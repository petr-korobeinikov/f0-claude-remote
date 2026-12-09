## MODIFIED Requirements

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
