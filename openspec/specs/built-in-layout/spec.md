# built-in-layout Specification

## Purpose

Gives the user Claude Code's everyday keys with no layout file: the prompt's keys, effort, `/clear` and voice.

## Requirements

### Requirement: The prompt's keys
On the main screen, under the built-in layout, a tap of Up, Down, Left or Right SHALL send that arrow, a tap of OK SHALL send Enter, and a hold of Right SHALL send Esc.

#### Scenario: An arrow
- **WHEN** the user taps Up, Down, Left or Right on the main screen
- **THEN** the computer gets one keystroke, the arrow of that button

#### Scenario: Enter
- **WHEN** the user taps OK on the main screen
- **THEN** the computer gets one keystroke, Enter

#### Scenario: Esc
- **WHEN** the user holds Right on the main screen
- **THEN** the computer gets one keystroke, Esc

### Requirement: Commands as chords
On the main screen, under the built-in layout, a hold of Up, Down or Left SHALL send the chord for its command, every keystroke of it with Ctrl, and never the command's text.

#### Scenario: Effort high
- **WHEN** the user holds Up on the main screen
- **THEN** the computer gets Ctrl+X, then Ctrl+F

#### Scenario: Effort max
- **WHEN** the user holds Down on the main screen
- **THEN** the computer gets Ctrl+X, then Ctrl+X again, and no Ctrl+Q, which is voice's

#### Scenario: Clear
- **WHEN** the user holds Left on the main screen
- **THEN** the computer gets Ctrl+X, then Ctrl+L

#### Scenario: A non-Latin keyboard layout
- **WHEN** the user holds Up, Down or Left on the main screen while the computer's keyboard layout is a non-Latin one
- **THEN** the computer gets the same keystrokes as under a Latin one

### Requirement: Voice on OK
Under the built-in layout the action of OK's hold SHALL be voice, and no other tap or hold SHALL have it.

#### Scenario: Dictating
- **WHEN** the user holds OK on the main screen
- **THEN** a dictation starts

### Requirement: A name and labels
The built-in layout SHALL have the name `Built-in`, and SHALL give each of its taps and holds a label.

#### Scenario: Named
- **WHEN** the built-in layout is in use
- **THEN** the name of the layout in use is `Built-in`

#### Scenario: Labeled
- **WHEN** the built-in layout is in use
- **THEN** the label of each tap is the mark of its key, and the label of each hold tells its command, Esc or voice
