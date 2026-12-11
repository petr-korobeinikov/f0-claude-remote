## MODIFIED Requirements

### Requirement: The core shares a plate between its halves
How wide each half of `plate-fit`'s plates stands, how far into it its label starts, and a plate's widest SHALL be decided in `src/core/`,
from each label's width and the pixels it keeps before and after it, each half's least, and the widths the plate allows both halves together;
the label centered between those pixels, a spare pixel after it.
A suite of its own SHALL pin it, and the UI SHALL size a plate's halves, and cap the labels it measures, by that answer alone.

#### Scenario: Exact
- **WHEN** the core is asked, in Up's plate, for a tap's label 7 px wide with 2 px either side
  and a hold's 46 px wide with 2 before and 3 after
- **THEN** it answers 11 and 51 px, each label 2 px in

#### Scenario: Raised to the least
- **WHEN** it is asked, in Up's plate, for two labels 0 px wide with 2 px before and 3 after
- **THEN** it answers 11 and 11 px, each label 5 px in

#### Scenario: Between Right's widths
- **WHEN** it is asked, in Right's plate, for a tap's label 4 px wide with 2 px either side,
  beside a hold's 9 px wide, then 14, with 2 before and 3 after
- **THEN** it answers 8 and 17 px, the hold's label 3 px in, then 8 and 19 px, 2 px in

#### Scenario: Past every width
- **WHEN** it is asked, in Right's plate, for a tap's label 4 px wide with 2 px either side beside a hold's 40 px wide with 2 and 3,
  then for those two labels swapped
- **THEN** it answers 8 and 27 px, then 26 and 9 px

#### Scenario: Halved
- **WHEN** it is asked, in Right's plate, for two labels 30 px wide with 2 px before and 3 after
- **THEN** it answers 17 px for the tap and 18 for the hold

#### Scenario: The widest
- **WHEN** it is asked for the widest of Up's plate, then of Right's
- **THEN** it answers 62 px, then 35

#### Scenario: By that answer alone
- **WHEN** `git grep -n 'plate_fit(' -- src/ui` runs,
  then `git grep -n -E 'plate_fit_most|width_count' -- src/ui`
- **THEN** the first prints one line of `view_ring_plate.c`;
  the second prints one line of `view_ring_plate.c`, which asks the core for the widest,
  and four of `view_main.c`, each setting a plate's count of widths
