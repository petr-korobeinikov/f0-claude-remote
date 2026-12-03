# Spec Delta

## ADDED Requirements

### Requirement: The core says how long a sent action flashes
How long the flash of `app-screen`'s `A sent action flashes its element` lasts SHALL be decided in `src/core/`,
for an action that sends its cell's keys, from those keys:
100 ms for an arrow's key alone and 400 ms for any others,
and no time for any other action.
The feedback's suite SHALL pin it,
and the platform SHALL hand the core, with the action, the keys of the cell the keymap answers.

#### Scenario: An arrow alone
- **WHEN** the core is asked of each action that sends its cell's keys, handed the key of each arrow alone
- **THEN** it answers 100 ms

#### Scenario: Any other keys
- **WHEN** it is asked of each of them, handed Enter's key, Esc's, a chord of two Ctrl letters, or an arrow's key with a second after it
- **THEN** it answers 400 ms

#### Scenario: Any other action
- **WHEN** it is asked of no action, the start or the stop of voice, exit, giving up or starting over, handed an arrow's key alone
- **THEN** it answers none

#### Scenario: Handed the cell's keys
- **WHEN** `git grep -n 'feedback_flash_ms' -- src/platform` runs
- **THEN** it prints one line of `app.c`, which hands the core the action and the keys of the cell it came from

### Requirement: A cell says whether it runs /clear
Whether a tap or a hold runs `/clear` SHALL be data:
its cell in a layout of the buttons says so, beside the action, its keys and its label.
The built-in layout's suite SHALL pin that word for every cell.

#### Scenario: Left's hold alone
- **WHEN** the built-in layout's suite reads the word of every cell
- **THEN** Left's hold runs `/clear`, and no other tap or hold does, Back's included

### Requirement: The core says which deed an action earns
Which deed of `dolphin-deeds` an action earns SHALL be decided in `src/core/`:
a clear for an action that sends its cell's keys, where that cell runs `/clear`,
a dictation for the start of voice,
and none for any other.
The deed's suite SHALL pin it,
and the platform SHALL hand the core, with the action, the word of the cell the keymap answers.

#### Scenario: A clear
- **WHEN** the core is asked of each action that sends its cell's keys
- **THEN** it answers a clear where the cell runs `/clear`, and no deed where it does not

#### Scenario: A dictation
- **WHEN** it is asked of the start of voice, whatever its cell says
- **THEN** it answers a dictation

#### Scenario: The rest
- **WHEN** it is asked of no action, the stop of voice, exit, giving up or starting over, whatever the cell says
- **THEN** it answers no deed

#### Scenario: Handed the cell's word
- **WHEN** `git grep -n 'deed_earned' -- src/platform` runs
- **THEN** it prints one line of `app.c`, which hands the core the action and the word of the cell it came from
