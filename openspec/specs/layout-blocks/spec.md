# layout-blocks Specification

## Purpose

Says how a file that holds a layout of the buttons is cut into blocks, one for a tap or a hold,
and how a block names the tap or the hold it assigns.

## Requirements

### Requirement: A block assigns one tap or hold
After its name a layout file SHALL hold one block for each tap or hold it assigns:
the fields `button`, `gesture`, `action`, `mark` and `text`, in this order, the last two optional.
A tap or a hold that no block names SHALL have no action and no label.
The core SHALL reject a file in which a field stands out of this order or bears another name,
or two blocks name one button and gesture.

#### Scenario: Blocks
- **WHEN** the core reads a file with a block for Right's hold and a block for OK's tap
- **THEN** those two get what their blocks give, and every other tap and hold nothing

#### Scenario: Out of order
- **WHEN** `gesture` stands before `button`, or `text` before `mark`
- **THEN** the core rejects the file

#### Scenario: Another field
- **WHEN** a block reads `acton` or `Action` for `action`, or a field `color` follows the last block
- **THEN** the core rejects the file

#### Scenario: Named twice
- **WHEN** two blocks name Right's hold, the first of them whole or broken
- **THEN** the core rejects the file

### Requirement: A block names its button and its gesture
A block's `button` SHALL read `Up`, `Down`, `Left`, `Right` or `OK`, and its `gesture` `tap` or `hold`,
each in either case of its letters.
The core SHALL skip a block whose `button` or `gesture` reads anything else, `Back` included, or that holds no `gesture`,
and SHALL read the file on.

#### Scenario: Named in either case
- **WHEN** a block's `button` reads `right` and its `gesture` `HOLD`, and another's `Ok` and `Tap`
- **THEN** they assign Right's hold and OK's tap

#### Scenario: Skipped
- **WHEN** a block's `button` reads `Back` or `Top`, its `gesture` reads `press`, or it holds no `gesture`
- **THEN** that block assigns nothing, and the blocks before and after it stand

### Requirement: A skipped block is answered with its reason
For a block it skips, the core SHALL answer, as `layout-block-rejection` says, the first of these the block meets:
the button, where its `button` reads none of the five;
the gesture, where it holds no `gesture`, or one that reads neither `tap` nor `hold`.

#### Scenario: An unknown button
- **WHEN** line 4 reads `button: Back`, and again when it reads `button: Top`
- **THEN** the core answers the button, at line 4

#### Scenario: No gesture
- **WHEN** `action` stands on line 5, where `gesture` belongs, line 5 reads `gesture: press`,
  or the file ends at line 4's `button`
- **THEN** the core answers the gesture: at line 5, at line 5, and with no line
