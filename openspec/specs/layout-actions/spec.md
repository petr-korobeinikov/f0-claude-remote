# layout-actions Specification

## Purpose

Says what the action of a block gives its tap or hold, in a file that holds a layout of the buttons,
and which mistakes cost the file that one block's cell alone.

## Requirements

### Requirement: An action sends keys, starts voice or names the next layout
A block's `action` SHALL read `voice` or `next layout`, in either case of their letters, or the keys `layout-keys` names.
Keys SHALL give the action that sends them,
`voice` on a hold the start of voice, with no key,
and `next layout` no action, its label standing: one layout alone is read.

#### Scenario: Keys
- **WHEN** the block for Right's hold reads `action: ctrl+x ctrl+o ctrl+p`, and the one for Up's tap `action: up`
- **THEN** each gives the action that sends its keys

#### Scenario: Voice
- **WHEN** the block for Down's hold reads `action: voice`, and the one for Up's hold `action: Voice`
- **THEN** each hold gives the start of voice, and no key

#### Scenario: Next layout
- **WHEN** the block for OK's tap reads `action: Next Layout` and `text: next`
- **THEN** OK's tap gives no action and no key, and its label reads `next`

### Requirement: A broken block costs its own cell
The core SHALL drop a block's cell, leaving its tap or hold with no action and no label, and SHALL read the file on,
where the block holds no `action`, or `voice` on a tap;
where its action names a key in a way `layout-keys` does not allow;
and where the block gives a label `layout-labels` does not allow.

#### Scenario: No action
- **WHEN** a block ends at its `gesture`, or gives a `mark` and a `text` with no `action`
- **THEN** its cell is dropped

#### Scenario: Voice on a tap
- **WHEN** the block for Up's tap reads `action: voice`
- **THEN** its cell is dropped

#### Scenario: The rest stands
- **WHEN** the second of a file's three blocks is broken
- **THEN** the first and the third give their cells
