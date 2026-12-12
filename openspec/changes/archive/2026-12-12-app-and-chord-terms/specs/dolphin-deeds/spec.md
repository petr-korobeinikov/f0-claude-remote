# Spec Delta

## MODIFIED Requirements

### Requirement: Nothing else earns XP
The app SHALL earn the dolphin no XP of its own for any other action, nor for its launch.

#### Scenario: Every other action
- **WHEN** Enter, an arrow, Esc, effort high, effort max or exit acts
- **THEN** the dolphin's XP stays

#### Scenario: Launch
- **WHEN** `mise run launch` starts the app
- **THEN** the dolphin's XP stays
