# option-changing Specification

## Purpose

Lets the user change on the device how the app behaves.

## Requirements

### Requirement: Opening and closing
A tap of Back SHALL open the options on the main screen alone, and SHALL close them. No key SHALL be sent.

#### Scenario: Opened
- **WHEN** the user taps Back on the main screen
- **THEN** the options show, with what Back does there

#### Scenario: Closed
- **WHEN** the user taps Back on the options
- **THEN** the main screen shows, or with no link the no-link screen

#### Scenario: From another screen
- **WHEN** the user taps Back on the voice screen, the no-link screen, the voice-cut screen or the notice
- **THEN** the options do not open

### Requirement: The rows
The options SHALL list `Vibration` and `Backlight`, and before them `Layout` and `Unassigned` while a layout file gives the layout in use.

#### Scenario: The built-in layout in use
- **WHEN** the options open under the built-in layout
- **THEN** they list `Vibration` and `Backlight` alone

#### Scenario: A layout file in use
- **WHEN** the options open under a layout file
- **THEN** they list `Layout`, `Unassigned`, `Vibration` and `Backlight`, in this order

#### Scenario: More rows than show
- **WHEN** the cursor leaves the rows that show
- **THEN** they move just far enough to show its row, and a scrollbar tells where they stand

### Requirement: Moving the cursor
A tap of Down SHALL move the cursor to the next row, and of Up to the one before, round the ends.

#### Scenario: The first opening
- **WHEN** the options first open after a launch
- **THEN** the cursor is on the first row

#### Scenario: Round the ends
- **WHEN** the user taps Down on the last row, or Up on the first
- **THEN** the cursor moves to the other end

### Requirement: Changing a value
On an option's row a tap of Right SHALL set the next value at once, and of Left the one before, round the ends. `Vibration` SHALL be `On` or `Off`, `Backlight` `On` or `Auto`, and `Unassigned` the look of dots, tread or cross, each the first of these until it is changed.

#### Scenario: A value
- **WHEN** the user taps Left or Right on an option's row, its first and last value included
- **THEN** the row shows the new value, every other option keeps its own, and no key is sent

#### Scenario: Every other gesture
- **WHEN** the user taps or holds OK on the options, or holds Up, Down, Left or Right
- **THEN** nothing changes, and no key is sent

### Requirement: Staying as left
Until the app exits, only taps on the options SHALL change the values, the cursor or the rows that show.

#### Scenario: Closed and opened again
- **WHEN** the options open again after a tap of Back or the end of a wait closed them
- **THEN** the values and the cursor are as they were, and the same rows show

#### Scenario: The link changes under the options
- **WHEN** the link drops or comes back while the options are open
- **THEN** they stay open as they were, and taps on them still act
