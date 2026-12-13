## MODIFIED Requirements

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

## REMOVED Requirements

### Requirement: A dropped cell is answered with its reason
**Reason**: An answer of the core is seen by no user; the notice is where a broken block's reason shows.

**Migration**: `A broken block has its reason` states it as the notice gives it, with its four scenarios.

## ADDED Requirements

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
