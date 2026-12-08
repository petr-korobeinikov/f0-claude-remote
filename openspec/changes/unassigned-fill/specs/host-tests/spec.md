# Spec Delta

## ADDED Requirements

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
- **WHEN** it is asked of a cell that sends keys, and of one that starts voice, each with no mark and no text
- **THEN** it answers that each is assigned

#### Scenario: Assigned by its label
- **WHEN** it is asked of a cell with a mark alone, and of one with a text alone, each with no action, as `next layout` leaves its own
- **THEN** it answers that each is assigned

#### Scenario: By that answer alone
- **WHEN** `git grep -n 'layout_cell_assigned' -- src/ui src/platform` runs
- **THEN** it prints four lines of `view_main.c`: for a plate and for OK,
  the one that paints an assigned hold and the one that dots an unassigned half
