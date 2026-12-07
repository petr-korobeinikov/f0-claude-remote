# Spec Delta

## MODIFIED Requirements

### Requirement: The core says how long a sent action flashes
How long the flash of `app-screen`'s `A sent action flashes its element` lasts SHALL be decided in `src/core/`,
for an action that sends its cell's keys, from those keys:
100 ms for an arrow's key, PageUp's or PageDown's alone and 400 ms for any others,
and no time for any other action.
The feedback's suite SHALL pin it,
and the platform SHALL hand the core, with the action, the keys of the cell the keymap answers.

#### Scenario: An arrow alone
- **WHEN** the core is asked of each action that sends its cell's keys, handed the key of each arrow alone
- **THEN** it answers 100 ms

#### Scenario: A page key alone
- **WHEN** it is asked of each of them, handed PageUp's key alone, then PageDown's
- **THEN** it answers 100 ms

#### Scenario: Any other keys
- **WHEN** it is asked of each of them, handed Enter's key, Esc's, Tab's, Space's, Backspace's, Delete's, Home's or End's,
  a chord of two Ctrl letters, or an arrow's key or PageUp's with a second after it
- **THEN** it answers 400 ms

#### Scenario: Any other action
- **WHEN** it is asked of no action, the start or the stop of voice, exit, giving up or starting over, handed an arrow's key alone
- **THEN** it answers none

#### Scenario: Handed the cell's keys
- **WHEN** `git grep -n 'feedback_flash_ms' -- src/platform` runs
- **THEN** it prints one line of `app.c`, which hands the core the action and the keys of the cell it came from
