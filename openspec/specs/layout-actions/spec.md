# layout-actions Specification

## Purpose

Says what the action of a block gives its tap or hold, in a file that holds a layout of the buttons,
and which mistakes cost the file that one block's cell alone.

## Requirements

### Requirement: An action sends keys, starts voice or names the next layout
A block's `action` SHALL read `voice` or `next layout`, in either case of their letters, or the keys `layout-keys` names.
Keys SHALL give the action that sends them, each key down and up in their order, each up before the next goes down,
`voice` on a hold the start of voice, with no key,
and `next layout`, on a tap as on a hold, the action that asks for the next layout, as `layout-switch` has it, with no key.

#### Scenario: Keys
- **WHEN** the block for Right's hold reads `action: ctrl+x ctrl+p ctrl+g`, and the one for Up's tap `action: up`
- **THEN** each gives the action that sends its keys

#### Scenario: Keys in their order
- **WHEN** a file whose block for Right's hold reads `action: ctrl+x ctrl+p ctrl+g` is in use with the link up, and Right is held
- **THEN** the Mac takes Ctrl+X down and up, then Ctrl+P down and up, then Ctrl+G down and up, and no other key

#### Scenario: Voice
- **WHEN** the block for Down's hold reads `action: voice`, and the one for Up's hold `action: Voice`
- **THEN** each hold gives the start of voice, and no key

#### Scenario: Next layout
- **WHEN** the block for OK's tap reads `action: Next Layout` and `text: next`, and the one for OK's hold `action: next layout`
- **THEN** each gives the action that asks for the next layout, and no key, and the tap's label reads `next`

### Requirement: A broken block costs its own cell
A block SHALL leave its tap or hold unassigned, with no label, and every other block SHALL stand,
where the block holds no `action`, or `voice` on a tap;
where its action names a key in a way `layout-keys` does not allow;
and where the block gives a label `layout-labels` does not allow.

#### Scenario: No action
- **WHEN** a block ends at its `gesture`, or gives a `mark` and a `text` with no `action`
- **THEN** its tap or hold is unassigned, with no label

#### Scenario: Voice on a tap
- **WHEN** the block for Up's tap reads `action: voice`
- **THEN** Up's tap is unassigned, with no label

#### Scenario: The rest stands
- **WHEN** the second of a file's three blocks is broken
- **THEN** the first and the third give their cells

### Requirement: A broken block has its reason
For a broken block, the notice SHALL give, as `layout-block-rejection` says, the first of these the block meets:
the action, where it holds none;
voice, where a tap's action reads `voice`;
a key, where its action names a key `layout-keys` does not allow;
the mark or the text, where `layout-labels` does not allow that one.

#### Scenario: An action left out
- **WHEN** `mark` stands on line 6, where `action` belongs, the next block's `button` stands there,
  or the file ends at line 5's `gesture`
- **THEN** the notice gives the action: at line 6, at line 6, and with no line

#### Scenario: A tap that reads voice
- **WHEN** line 6 reads `action: voice`, under line 5's `gesture: tap`
- **THEN** the notice gives voice, at line 6

#### Scenario: A key not allowed
- **WHEN** line 6 reads `action: pgup`, `action: ctrl+c` or `action: ctrl+x ctrl+c`
- **THEN** the notice gives a key, at line 6

#### Scenario: A label not allowed
- **WHEN** line 7 reads `mark: Slash`, and again when it reads `text` with an empty value
- **THEN** the notice gives the mark, then the text, each at line 7
