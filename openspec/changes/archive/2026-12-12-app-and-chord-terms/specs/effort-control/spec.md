# Spec Delta

## RENAMED Requirements

- FROM: `### Requirement: The Mac's layout does not matter`
- TO: `### Requirement: The Mac's keyboard layout does not matter`
- FROM: `### Requirement: Each level is two chords and nothing more`
- TO: `### Requirement: Each level is one chord and nothing more`

## MODIFIED Requirements

### Requirement: The Mac's keyboard layout does not matter
The level SHALL be set the same under a Latin and a non-Latin keyboard layout,
and no letter SHALL be typed.

#### Scenario: Non-Latin layout
- **WHEN** a non-Latin keyboard layout is active on the Mac and Up is held
- **THEN** Claude Code prints the same line, and the prompt gains no character

### Requirement: Each level is one chord and nothing more
Effort high SHALL send Ctrl+X then Ctrl+F,
and effort max Ctrl+X twice,
each released before the next is pressed,
with no Enter and no other key.

#### Scenario: Effort high's keys
- **WHEN** effort high acts
- **THEN** the keys are, in order, Ctrl+X down and up, Ctrl+F down and up

#### Scenario: Effort max's keys
- **WHEN** effort max acts
- **THEN** the keys are, in order, Ctrl+X down and up, Ctrl+X down and up
