## MODIFIED Requirements

### Requirement: The core chooses the layout the remote opens with
Which of the folder's files the remote opens with and moves to SHALL be decided in `src/core/`,
which asks for names and layouts through an interface it names, and is handed the kept name, the fallback and the notice.
The choice's suite SHALL pin `layout-choice`'s and `layout-kept-file`'s scenarios on a folder of its own,
which frees each name at the next it hands,
and the platform SHALL open the keymap with the core's answer, comparing no names itself.

#### Scenario: Every scenario pinned
- **WHEN** `mise run test` runs
- **THEN** the choice's suite prints an `ok` line for each of `layout-choice`'s and `layout-kept-file`'s scenarios
  but `Listings ended`, which the twenty close together, and the sanitizers report nothing

#### Scenario: The platform follows
- **WHEN** `git grep -n -E 'layout_choice_(first|next)|layout_reader_read|strcmp' -- src/platform` runs
- **THEN** it prints two lines of `app.c`, which hand the keymap's opening the core's choice and ask it of an action,
  and one of `layout_folder_card.c`, which hands the core's reader a file's fields
