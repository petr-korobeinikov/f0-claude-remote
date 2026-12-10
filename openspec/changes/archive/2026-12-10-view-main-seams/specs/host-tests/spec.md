## MODIFIED Requirements

### Requirement: The core says how many cells a charge fills
How many cells of `app-screen`'s battery a charge fills SHALL be decided in `src/core/`:
as many of the cells as the charge is of full, a part of a cell counting as one,
and every cell from a full charge on.
A suite of its own SHALL pin it, and the UI SHALL size the bar by that answer alone.

#### Scenario: Rounded up
- **WHEN** the core is asked how many of 20 cells a charge of 1, 5, 6, 94 or 95 % fills
- **THEN** it answers 1, 1, 2, 19 and 19

#### Scenario: Empty and full
- **WHEN** the charge is 0 %, 96 %, 100 %, or a reading past 100
- **THEN** it answers no cell for the first, and all 20 for each of the others

#### Scenario: By that answer alone
- **WHEN** `git grep -n 'charge_cells' -- src/ui src/platform` runs
- **THEN** it prints one line of `view_battery.c`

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
- **THEN** it prints four lines, two for a plate and two of `view_ok_button.c`, for OK:
  for each, the one that paints an assigned hold and the one that dots an unassigned half
