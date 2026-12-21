# layout-switching Specification

## Purpose

Lets the user move from layout to layout and tells which one is in use.

## Requirements

### Requirement: Moving to another layout
A tap or a hold whose action is the next layout, and a tap of Right on the options' `Layout` row, SHALL move to the layout of the next file by name that is loaded, round from the last to the first. A tap of Left there SHALL move to the previous one, round the other way.

#### Scenario: Next and round
- **WHEN** the user asks for the next layout repeatedly
- **THEN** every file loaded gives its layout in turn, by name, and the first follows the last

#### Scenario: Previous
- **WHEN** the user taps Left on the `Layout` row repeatedly
- **THEN** the same files do in the opposite order

#### Scenario: A file not loaded
- **WHEN** a file on the way is not loaded
- **THEN** it is passed over, the layout in use standing meanwhile

#### Scenario: The file in use renamed or removed
- **WHEN** the layout in use has its file renamed or removed
- **THEN** it stays in use, and the next move goes on from the old name; a renamed file counts as another

### Requirement: What a move changes
A move SHALL change at once every cell, the layout's name and the kept file, end a flash, `Sent:` and `No next layout`, and change nothing else.

#### Scenario: Moved
- **WHEN** the user moves to another layout
- **THEN** every tap and hold does and shows what the new layout gives it, and nothing flashes or reads `Sent:`

#### Scenario: Nothing else
- **WHEN** the user moves, with a link or, on the options, with none
- **THEN** no key is sent, and the screen, the link, the wait, the options' values and the cursor stay as they were

### Requirement: No other layout
With no other file loaded, asking for the next layout or the previous SHALL change neither the layout in use nor the kept file, and the main screen's status row SHALL read `No next layout` for a time.

#### Scenario: None to move to
- **WHEN** the user asks with no other file loaded, or the layout folder gone
- **THEN** the words show whole, in place of the name or `Sent:`, until a tap or a hold does another action or their time, from the last asking, is up

#### Scenario: From the options
- **WHEN** the user asks on the `Layout` row with no other file loaded
- **THEN** the options stay as they were, and the words show only if the main screen does in their time

### Requirement: Naming the layout in use
The status row of the main screen, the voice screen and the notice, and the `Layout` row SHALL name the layout in use, unless `Sent:` or `No next layout` stands there.

#### Scenario: Named
- **WHEN** the name shows
- **THEN** it is the built-in layout's, or the `Name` a layout file gives, not the file's own name

#### Scenario: A long name
- **WHEN** the name is too wide for its place
- **THEN** it ends in `...`, in the status row short of the legend's place
