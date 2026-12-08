## MODIFIED Requirements

### Requirement: The core chooses the layout the remote opens with
Which of the folder's files the remote opens with and moves to SHALL be decided in `src/core/`,
which asks for names and layouts through an interface it names, and is handed the kept name, the fallback and the notice.
The choice's suite SHALL pin `layout-choice`'s, `layout-choice-previous`' and `layout-kept-file`'s scenarios on a folder of its own,
which frees each name at the next it hands,
and the platform SHALL open the keymap with the core's answer, comparing no names itself.

#### Scenario: Every scenario pinned
- **WHEN** `mise run test` runs
- **THEN** the choice's suite prints an `ok` line for each of `layout-choice`'s, `layout-choice-previous`' and `layout-kept-file`'s scenarios
  but `Listings ended`, which the twenty-four close together, and the sanitizers report nothing

#### Scenario: The platform follows
- **WHEN** `git grep -n -E 'layout_choice_(first|next)|layout_reader_read|strcmp' -- src/platform` runs
- **THEN** it prints two lines of `app.c`, which hand the keymap's opening the core's choice and ask it of an action,
  and one of `layout_folder_card.c`, which hands the core's reader a file's fields

### Requirement: The core says how long the row says there is no next layout
For how long the status row says there is no next layout, as `status-row` has it, SHALL be decided in `src/core/`,
from the action and the layout of the buttons `layout-choice` or `layout-choice-previous` answers for it:
3 s for the action that asks for the next layout or the one before answered none, and no time otherwise.
The feedback's suite SHALL pin it, and the platform SHALL say it by that answer alone.

#### Scenario: Said
- **WHEN** the core is asked of the action that asks for the next layout, and of the one that asks for the layout before, with no layout answered
- **THEN** it answers 3000 ms

#### Scenario: Moved
- **WHEN** it is asked of either with a layout answered
- **THEN** it answers none

#### Scenario: Any other action
- **WHEN** it is asked of no action, the one that sends its cell's keys, the start or the stop of voice,
  exit, giving up or starting over, with no layout answered and with one
- **THEN** it answers none

#### Scenario: By that answer alone
- **WHEN** `git grep -n 'feedback_no_next_layout_ms' -- src/ui src/platform` runs
- **THEN** it prints one line of `app.c`
