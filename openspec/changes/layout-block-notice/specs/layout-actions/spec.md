# Spec Delta

## ADDED Requirements

### Requirement: A dropped cell is answered with its reason
For a block whose cell it drops, the core SHALL answer, as `layout-block-rejection` says, the first of these the block meets:
the action, where it holds none;
voice, where a tap's action reads `voice`;
a key, where its action names a key `layout-keys` does not allow;
the mark or the text, where `layout-labels` does not allow that one.

#### Scenario: An action left out
- **WHEN** `mark` stands on line 6, where `action` belongs, the next block's `button` stands there,
  or the file ends at line 5's `gesture`
- **THEN** the core answers the action: at line 6, at line 6, and with no line

#### Scenario: A tap that reads voice
- **WHEN** line 6 reads `action: voice`, under line 5's `gesture: tap`
- **THEN** the core answers voice, at line 6

#### Scenario: A key not allowed
- **WHEN** line 6 reads `action: pgup`, `action: ctrl+c` or `action: ctrl+x ctrl+c`
- **THEN** the core answers a key, at line 6

#### Scenario: A label not allowed
- **WHEN** line 7 reads `mark: Slash`, and again when it reads `text` with an empty value
- **THEN** the core answers the mark, then the text, each at line 7
