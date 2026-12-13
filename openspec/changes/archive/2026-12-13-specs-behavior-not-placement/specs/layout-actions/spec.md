## MODIFIED Requirements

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
