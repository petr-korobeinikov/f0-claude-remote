# Spec Delta

## ADDED Requirements

### Requirement: The core says how long the row says there is no next layout
For how long the status row says there is no next layout, as `status-row` has it, SHALL be decided in `src/core/`,
from the action and the layout of the buttons `layout-choice` answers for it:
3 s for the action that asks for the next layout answered none, and no time otherwise.
The feedback's suite SHALL pin it, and the platform SHALL say it by that answer alone.

#### Scenario: Said
- **WHEN** the core is asked of the action that asks for the next layout, with no layout answered
- **THEN** it answers 3000 ms

#### Scenario: Moved
- **WHEN** it is asked of that action with a layout answered
- **THEN** it answers none

#### Scenario: Any other action
- **WHEN** it is asked of no action, the one that sends its cell's keys, the start or the stop of voice,
  exit, giving up or starting over, with no layout answered and with one
- **THEN** it answers none

#### Scenario: By that answer alone
- **WHEN** `git grep -n 'feedback_no_next_layout_ms' -- src/ui src/platform` runs
- **THEN** it prints one line of `app.c`
