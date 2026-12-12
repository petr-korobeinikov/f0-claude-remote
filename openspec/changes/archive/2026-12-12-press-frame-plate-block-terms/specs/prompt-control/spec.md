## MODIFIED Requirements

### Requirement: Each plain action is one key
Enter, the four arrows and Esc
SHALL each send their key as one keystroke,
with no modifier.

#### Scenario: The plain keys
- **WHEN** Enter, an arrow or Esc acts
- **THEN** the keys are, in order, that key down and up, and nothing else

### Requirement: Clear is one chord and nothing more
Clear SHALL send Ctrl+X then Ctrl+L,
each key up before the next goes down,
with no Enter and no other key.

#### Scenario: Clear's keys
- **WHEN** clear acts
- **THEN** the keys are, in order, Ctrl+X down and up, Ctrl+L down and up
