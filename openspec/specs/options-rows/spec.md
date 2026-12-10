# options-rows Specification

## Purpose

Says how the options' cursor moves over their rows, however many the list holds:
decided in the core, where the host suites pin it.

## Requirements

### Requirement: The cursor steps round the rows
On the options, a tap on Down SHALL move the cursor to the next row, and a tap on Up to the one before,
the first following the last and the last coming before the first, however many rows the list holds.
The suite of the options' choice SHALL pin both ways on a list of four rows.

#### Scenario: Down and up
- **WHEN** the cursor stands on the first of four rows, and Down is tapped four times, then Up four times
- **THEN** the core answers the second row, the third, the fourth and the first,
  then the fourth, the third, the second and the first, every value as it was, and no action
