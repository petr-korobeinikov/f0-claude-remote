# Spec Delta

## MODIFIED Requirements

### Requirement: The status row names the action sent
From an action's flash on, the main screen's status row SHALL read `Sent:` and the label of the cell that acted,
as `A sent label is cut to the row` draws it,
in place of the layout's name, for 3 s or until another cell acts:
one that flashes takes the row for 3 s of its own,
and the start of voice or the next layout's cell leaves it to the name.

#### Scenario: Three seconds
- **WHEN** an action flashes, and no other is sent
- **THEN** the row names it for 3 s from the flash's start, and a frame then equals `D_Main`

#### Scenario: Another action
- **WHEN** Down is tapped while the row names Up's tap
- **THEN** a frame equals `D_sent_down`, and none equals `D_Main` until 3 s after Down's tap

#### Scenario: Voice
- **WHEN** voice starts while the row names an action, and stops before its 3 s pass
- **THEN** a frame equals `D_Main`
