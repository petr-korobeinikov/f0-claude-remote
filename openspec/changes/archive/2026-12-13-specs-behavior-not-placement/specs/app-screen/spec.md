## MODIFIED Requirements

### Requirement: A sent action flashes its element
Effort high, effort max, clear, Esc and Enter SHALL each invert the inside of their part of their element for 400 ms,
and the four arrows theirs for 100 ms,
with the element's outline unchanged.
A layout file's cell that sends keys SHALL flash for 100 ms where they are an arrow's key, PageUp's or PageDown's alone,
and for 400 ms where they are any others.

#### Scenario: The long flash
- **WHEN** one of the five acts
- **THEN** a frame read off the device equals its board,
  `D_sent_high`, `D_sent_max`, `D_sent_clear`, `D_sent_esc` or `D_sent_enter`,
  and 400 ms later one equals it with the flash gone

#### Scenario: The short flash
- **WHEN** an arrow acts
- **THEN** a frame read off the device equals `D_sent_up`, `D_sent_down`, `D_sent_left` or `D_sent_right`,
  and 100 ms later one equals it with the flash gone

#### Scenario: A file's flash by its keys
- **WHEN** the folder's only file is the built-in layout written as its ten blocks,
  but Up's tap reads `action: pageup` and Down's tap `action: down down`, and each is tapped with the link up
- **THEN** Up's tap shows its flash for 100 ms, and Down's for 400 ms

#### Scenario: Only the half that acted flashes
- **WHEN** an action of Up, Down, Left, Right or OK flashes
- **THEN** the other half of its element does not change

#### Scenario: Acting again restarts it
- **WHEN** an action flashes while a flash runs
- **THEN** that action's flash shows and lasts its own duration from then on

#### Scenario: A series of arrow taps
- **WHEN** Up is tapped 5 times a second
- **THEN** frames read off the device alternate `D_sent_up` with its flash and without it, once per tap,
  and the developer sees each flash apart

#### Scenario: Voice takes over
- **WHEN** voice starts while a flash runs and stays on past its end
- **THEN** the voice screen shows throughout

## REMOVED Requirements

### Requirement: The main screen draws the cells it is handed
**Reason**: How the UI is handed the layout and what it names in its code is the code's; four of its scenarios count identifiers in source, one asks the core.

**Migration**: `The main screen shows the layout's labels` takes what the screen shows, with `The ring` and `A label and a flash of each shape`.

## ADDED Requirements

### Requirement: The main screen shows the layout's labels
The main screen SHALL show each tap's and hold's label as the layout of the buttons in use gives it, and `Sent:` the label of the cell that acted,
and a flash SHALL cover the half that cell's label stands in.

#### Scenario: The ring
- **WHEN** the main screen is read off the device before a press, and after Back's two taps
- **THEN** the frames equal `D_Main` and, the battery's box aside, `D_main_battery`

#### Scenario: A label and a flash of each shape
- **WHEN** Up is tapped, OK tapped, Down held and Right held
- **THEN** a frame equals `D_sent_up`, `D_sent_enter`, `D_sent_max` and `D_sent_esc`, the battery's box aside,
  each with its flash and then without:
  a mark alone, a taller one alone, a mark with its text, and a text alone,
  flashed in a plate's tap, in OK's, in a hold left of its tap and in one right of it
