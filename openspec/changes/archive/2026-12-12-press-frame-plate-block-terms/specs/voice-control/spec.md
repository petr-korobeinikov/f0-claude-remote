## MODIFIED Requirements

### Requirement: Voice is one key held down
The start of voice SHALL send Ctrl+Q down and leave it down,
and the stop SHALL send it up,
with no other key.

#### Scenario: Start's key
- **WHEN** voice starts
- **THEN** the keys are Ctrl+Q down, and nothing else

#### Scenario: Stop's key
- **WHEN** voice stops
- **THEN** the keys are Ctrl+Q up, and nothing else
