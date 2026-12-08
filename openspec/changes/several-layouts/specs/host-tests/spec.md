# Spec Delta

## MODIFIED Requirements

### Requirement: The core chooses the layout the remote opens with
Which of the folder's files the remote opens with and moves to, `layout-choice`'s rules,
SHALL be decided in `src/core/`,
which asks for the folder's names and for a file's layout through an interface it names,
and is handed the layout to fall back on and the notice to write.
The choice's suite SHALL pin every scenario of `layout-choice` on a folder of its own,
which frees each name at the next it hands,
and the platform SHALL open the keymap with the core's answer, comparing no names itself.

#### Scenario: Every scenario pinned
- **WHEN** `mise run test` runs
- **THEN** the choice's suite prints an `ok` line for each of `layout-choice`'s scenarios but `Listings ended`,
  which the fifteen close together, and the sanitizers report nothing

#### Scenario: The platform follows
- **WHEN** `git grep -n -E 'layout_choice_(first|next)|layout_reader_read|strcmp' -- src/platform` runs
- **THEN** it prints two lines of `app.c`, which hand the keymap's opening the core's choice and ask it of an action,
  and one of `layout_folder_card.c`, which hands the core's reader a file's fields

### Requirement: The core says whether a tap or a hold is assigned
Whether a layout of the buttons assigns a tap or a hold SHALL be decided in `src/core/`:
its cell is assigned where it holds an action, a mark or a text,
and unassigned where it holds none of the three,
as `layout-blocks` leaves one no block names and `layout-actions` one whose block is broken.
A suite of its own SHALL pin it,
and the UI SHALL tell an unassigned half by that answer alone.

#### Scenario: Unassigned
- **WHEN** the core is asked of a cell with no action, no mark and no text
- **THEN** it answers that the cell is unassigned

#### Scenario: Assigned by its action
- **WHEN** it is asked of a cell that sends keys, of one that starts voice and of one that asks for the next layout,
  each with no mark and no text
- **THEN** it answers that each is assigned

#### Scenario: Assigned by its label
- **WHEN** it is asked of a cell with a mark alone, and of one with a text alone, each with no action
- **THEN** it answers that each is assigned

#### Scenario: By that answer alone
- **WHEN** `git grep -n 'layout_cell_assigned' -- src/ui src/platform` runs
- **THEN** it prints four lines of `view_main.c`: for a plate and for OK,
  the one that paints an assigned hold and the one that dots an unassigned half
