# Spec Delta

## MODIFIED Requirements

### Requirement: The core chooses the layout the remote opens with
Which of the folder's files the remote opens with, `layout-choice`'s rule, SHALL be decided in `src/core/`,
which asks for the folder's names and for a file's layout through an interface it names,
and is handed the layout to fall back on and the notice to write.
The choice's suite SHALL pin every scenario of `layout-choice` on a folder of its own,
which frees each name at the next it hands,
and the platform SHALL open the keymap with the core's answer, comparing no names itself.

#### Scenario: Every scenario pinned
- **WHEN** `mise run test` runs
- **THEN** the choice's suite prints an `ok` line for each of `layout-choice`'s scenarios but `Listings ended`,
  which the nine close together, and the sanitizers report nothing

#### Scenario: The platform follows
- **WHEN** `git grep -n -E 'layout_choice_first|layout_reader_read|strcmp' -- src/platform` runs
- **THEN** it prints one line of `app.c`, which hands the keymap's opening the core's choice,
  and one of `layout_folder_card.c`, which hands the core's reader a file's fields
