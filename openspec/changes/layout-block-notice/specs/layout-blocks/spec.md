# Spec Delta

## ADDED Requirements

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
