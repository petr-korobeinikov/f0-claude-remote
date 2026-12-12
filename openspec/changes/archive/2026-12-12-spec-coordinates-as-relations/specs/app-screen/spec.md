## MODIFIED Requirements

### Requirement: A voice cut by the link has a screen of its own
While the button whose hold started voice stays down after a link lost during voice,
the screen SHALL show `No link`, `Reconnecting...` and `Voice stopped: release OK`.
When the hold of Up, Down, Left or Right started voice,
that button's arrow SHALL take `OK`'s place past `Voice stopped: release` by the gap `Voice has a screen of its own` leaves after `Release`,
standing on the line as `Sent:` stands it.

#### Scenario: The link drops during voice
- **WHEN** the link drops during voice
- **THEN** a frame equals `D_disc_voice`

#### Scenario: OK released
- **WHEN** OK is released on that screen
- **THEN** a frame equals `D_disconnected`

#### Scenario: The link returns with OK still down
- **WHEN** the link returns on that screen
- **THEN** a frame equals `D_Main`

#### Scenario: Cut on Down's hold
- **WHEN** the board of a voice cut by the link is drawn for Down's hold and read off the device
- **THEN** it equals board `D_disc_voice_down_icon`, and on USB `D_usb_disc_voice_down_icon`

#### Scenario: Cut on another arrow's hold
- **WHEN** the board of a voice cut by the link is drawn for the hold of Up, Left or Right and read off the device
- **THEN** it equals `D_disc_voice_down_icon` but for that button's arrow in Down's

### Requirement: The battery takes the legend's place
From the first press on the main screen until the application ends,
its status row SHALL end in the battery the firmware's status bar draws, at the same place:
its bar as long as the charge, and its lightning while the device charges.
`D_Main`, `D_usb_main` and each `D_sent_*` SHALL then show it there.

#### Scenario: The first press
- **WHEN** Back is tapped on `D_Main`, then on the options
- **THEN** a frame equals, in the battery's place, the desktop's read before the launch at the same charge,
  elsewhere `D_Main` with the legend's place clear

#### Scenario: The charge
- **WHEN** the battery shows and the charge is read
- **THEN** the bar is as wide as it gives, changed since the press or not

#### Scenario: The lightning
- **WHEN** the device charges below full, plugged in before the launch or after it
- **THEN** the battery shows the lightning as the desktop does

### Requirement: The main screen draws the cells it is handed
The UI SHALL draw the ring's labels from the layout of the buttons it is handed, and `Sent:`'s from the cell that acted,
naming no text of that layout's and each mark's picture once, voice's two each once.
It SHALL flash the half that cell's label stands in, reading no action and drawing no box of the flash's own.
The keymap's suite SHALL pin that the keymap answers the layout it holds,
and the platform SHALL hand the screen that layout and the cell the keymap answers.

#### Scenario: The layout the keymap holds
- **WHEN** a keymap opens with a layout, and another with a layout unlike it
- **THEN** the core answers each the layout it was handed

#### Scenario: Named by the layout alone
- **WHEN** `git grep -n -E 'layout_builtin|"(effort high|effort max|clear|Esc)"' -- src/ui` runs,
  then `git grep -c -E '&I_(up|down|left|right|page_up|page_down|enter|slash|microphone_small|microphone_9x13)' -- src/ui/view_mark.c src/ui/view_ok_button.c`
- **THEN** the first prints nothing, and the second `src/ui/view_mark.c:9`, a picture for each mark,
  and `src/ui/view_ok_button.c:1`, voice's second

#### Scenario: No action read
- **WHEN** `git grep -c 'Action' -- src/ui` runs
- **THEN** it prints nothing

#### Scenario: No box of the flash's own
- **WHEN** `git grep -c -E '(canvas|view_rectangle)_draw_box' -- src/ui/view_ring_plate.c src/ui/view_ok_button.c` runs,
  over the files that flash a half
- **THEN** it prints nothing

#### Scenario: The platform hands them over
- **WHEN** `git grep -n -E 'keymap_layout|screen_confirm' -- src/platform/app.c` runs
- **THEN** it prints two lines: the one that gives the screen's state the layout, at the opening as after an event,
  and the one that has the screen confirm the cell of `host-tests`' `The platform hands the keys over`

#### Scenario: The ring
- **WHEN** the main screen is read off the device before a press, and after Back's two taps
- **THEN** the frames equal `D_Main` and, the battery's box aside, `D_main_battery`

#### Scenario: A label and a flash of each shape
- **WHEN** Up is tapped, OK tapped, Down held and Right held
- **THEN** a frame equals `D_sent_up`, `D_sent_enter`, `D_sent_max` and `D_sent_esc`, the battery's box aside,
  each with its flash and then without:
  a mark alone, a taller one alone, a mark with its text, and a text alone,
  flashed in a plate's tap, in OK's, in a hold left of its tap and in one right of it
