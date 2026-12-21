# cell-labeling Specification

## Purpose

Shows the user what each tap and each hold does under the layout in use.

## Requirements

### Requirement: Labels on the ring
Each half of the ring SHALL show the label the layout in use gives its tap or hold, the mark before the text. OK SHALL show marks alone.

#### Scenario: A layout in use
- **WHEN** the main screen shows under the built-in layout or a layout file
- **THEN** every half shows its own cell's label

#### Scenario: OK
- **WHEN** a label of OK has a text
- **THEN** OK shows its mark alone, and nothing for a text with no mark

#### Scenario: Back
- **WHEN** the main screen shows under any layout
- **THEN** Back's plate shows that its hold exits and its tap opens the options

### Requirement: A label too long for its plate
Two labels their plate has room for SHALL be whole. Otherwise the narrower, or of two as wide the tap's, SHALL be whole and the other cut. Where that leaves the other too little room, each SHALL be cut to an equal share.

#### Scenario: One too long
- **WHEN** a mark alone shares a plate with a text too long for the rest of it
- **THEN** the mark is whole, and the text ends in `...`

#### Scenario: Both too long
- **WHEN** either label, left whole, leaves the other too little room
- **THEN** both texts are cut, each to an equal share of the plate

#### Scenario: No room for the text
- **WHEN** a label cut has no room for a letter and `...`
- **THEN** its mark shows alone, and a text with no mark is `...`, or nothing where even that does not fit

### Requirement: Unassigned halves
The half of an unassigned tap or hold SHALL show, in place of a label, the look `Unassigned` has on the options.

#### Scenario: Unassigned
- **WHEN** the layout in use leaves a tap or a hold unassigned
- **THEN** its half alone shows that look, and leaves the rest of its plate to the other label

#### Scenario: Changed
- **WHEN** the user changes `Unassigned` and closes the options
- **THEN** the main screen has the new look when it next shows

#### Scenario: An action with no label
- **WHEN** a layout file gives a tap or a hold an action and no label
- **THEN** its half is empty, without that look

### Requirement: Telling a hold from a tap
Back's hold and every hold with an action SHALL show in one look, Back's tap and every tap with one in another. Until the first press on the main screen, its status row SHALL end in the legend.

#### Scenario: The first press
- **WHEN** the user presses any button on the main screen, Back included
- **THEN** the legend goes at the press, and stays away until the next launch

#### Scenario: Before the first press
- **WHEN** the user has pressed buttons on the no-link screen, the stopped screen or the notice alone, whatever became of the link
- **THEN** the main screen still shows the legend, `HOLD` in the look of its holds and `TAP` in that of its taps
