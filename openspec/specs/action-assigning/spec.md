# action-assigning Specification

## Purpose

Lets the user give a tap or a hold its action and its label with a block of a layout file.

## Requirements

### Requirement: A block for a tap or a hold
A block SHALL be `button`, reading `Up`, `Down`, `Left`, `Right` or `OK`, `gesture`, reading `tap` or `hold`, `action`, and, where the user gives them, `mark` and `text`, in this order. Every value but `text`'s SHALL be read in either case of its letters.

#### Scenario: Assigned
- **WHEN** a layout file is loaded
- **THEN** the cell of each block loaded has the action and the label the block gives, and every other tap and hold is unassigned

#### Scenario: A block not whole
- **WHEN** a block has no `gesture` or no `action`, or names Back, another button or another gesture
- **THEN** the block is not loaded

#### Scenario: The rest stands
- **WHEN** a block is not loaded, and the file is
- **THEN** its tap or hold is unassigned, its label left out too, and every block loaded stands

### Requirement: Keys by their names
An `action` of keys SHALL be key names one space apart: `up`, `down`, `left`, `right`, `enter`, `esc`, `tab`, `space`, `backspace`, `delete`, which deletes forward, `home`, `end`, `pageup`, `pagedown`, or `ctrl+` and a letter other than `a`, `b`, `c`, `d`, `h`, `i`, `m` and `z`.

#### Scenario: Keys in their order
- **WHEN** an `action` has several key names
- **THEN** the cell's action is to send those keys, in that order

#### Scenario: Every key by its name
- **WHEN** an `action` is any one of the names
- **THEN** the cell sends the key of that name alone

#### Scenario: A name not taken
- **WHEN** an `action` is empty, or has a name that is not one of these, as `escape`, a `ctrl+` with one of the letters left out, or `voice` beside a key
- **THEN** the block is not loaded

### Requirement: Voice and the next layout
An `action` of `voice` SHALL give a hold voice, and one of `next layout` SHALL give a tap or a hold the next layout.

#### Scenario: Voice or the next layout
- **WHEN** the `action` of a hold is `voice`, or that of a tap or a hold is `next layout`
- **THEN** the cell has that action

#### Scenario: Voice on a tap
- **WHEN** the `action` of a tap is `voice`
- **THEN** the block is not loaded

### Requirement: Labels
A `mark` SHALL be `Up`, `Down`, `Left`, `Right`, `PageUp`, `PageDown`, `Enter`, `Command` or `Voice`, and a `text` printable ASCII.

#### Scenario: Mark, text, both or neither
- **WHEN** a block gives a mark, a text, both or neither
- **THEN** the cell's label is what the block gives, the text letter for letter

#### Scenario: Every mark by its name
- **WHEN** a `mark` is any one of the names
- **THEN** the label has the mark of that name

#### Scenario: A bad label
- **WHEN** a `mark` is another word, or a `text` is empty or not printable ASCII
- **THEN** the block is not loaded, its action too
