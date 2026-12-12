# layout-notice-state Specification

## Purpose

Decides in the core when the launch's notice of a file rejected as a layout of the buttons stands,
where the host suites pin it, with the platform only following.

## Requirements

### Requirement: The core decides when the notice stands
Whether `layout-notice`'s notice stands SHALL be decided in `src/core/` by the keymap,
which is told at its opening whether the notice names a file and answers after every event whether it stands, over the main screen or no link.
The keymap's suite SHALL pin what opens, moves and ends the notice, and the display's that both modes under it take the options' light.
The platform SHALL hand the keymap the core's word on the notice, and the screen the notice itself, naming no mode or overlay.

#### Scenario: Opened on the notice
- **WHEN** a keymap opens told that the notice names a file, and another told that it names none
- **THEN** the first answers the notice over no link, the second no link with nothing over it, and each that the count starts

#### Scenario: Ended by OK's tap
- **WHEN** OK is tapped on the notice, with the link up and with none
- **THEN** the core answers the mode under it, the main screen's or no link, with nothing over it, no action and the count as it was,
  and no link report, wait's end or press after it brings the notice back

#### Scenario: Left standing
- **WHEN** any other event of a button comes on the notice:
  a tap of Up, Down, Left, Right or Back, a press, a hold, a repeat, a release,
  or OK's tap from a press made before the link moved
- **THEN** the notice stands, and the core answers exit at Back's hold and no action at any other

#### Scenario: Moved by the link
- **WHEN** the link comes up on the notice, then drops, each reported twice
- **THEN** the core answers the notice over the main screen's mode and that the count stops,
  then over no link and that the count starts, and nothing new at a report repeated

#### Scenario: The wait's end
- **WHEN** the wait's end comes on the notice with no link, and on another with the link up
- **THEN** the core answers giving up and the stopped mode with nothing over it for the first,
  and no action for the second, whose notice stands

#### Scenario: The light
- **WHEN** the display's suite asks of the two modes the notice stands over
- **THEN** each holds the display lit with Backlight `On`, and leaves it to the device with `Auto`

#### Scenario: The platform follows
- **WHEN** `git grep -n -i 'notice' -- src/platform` runs
- **THEN** it prints five lines of `app.c`: the notice's include, the notice it keeps, the choice writing it,
  the keymap's opening, handed the core's word on it, and the screen's first state, which every later state keeps
