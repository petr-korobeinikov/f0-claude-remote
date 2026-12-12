## MODIFIED Requirements

### Requirement: The core shares a plate between its halves
How wide each half of `plate-fit`'s plates stands, how far into it its label starts, and a plate's widest SHALL be decided in `src/core/`,
from each label's width and the pixels it keeps before and after it, each half's least, and the widths the plate allows both halves together;
the label centered between those pixels, a spare pixel after it.
A suite of its own SHALL pin it, and the UI SHALL size a plate's halves, and cap the labels it measures, by that answer alone.

#### Scenario: Exact
- **WHEN** the core is asked, in Up's plate, for a tap's mark alone and a hold's text
  that with their margins fill Up's widest exactly
- **THEN** it answers each half as wide as its label with its margins, each label its margin before it in

#### Scenario: Raised to the least
- **WHEN** it is asked, in Up's plate, for two texts that take no width
- **THEN** it answers each half at its least, each label centered between its margins

#### Scenario: Between Right's widths
- **WHEN** it is asked, in Right's plate, for a tap's mark alone at its least,
  beside a hold's text that with the tap needs a width between two Right allows, then one Right allows exactly
- **THEN** it answers the tap at its least and the hold taking the rest of the next width Right allows,
  the hold's label centered between its margins, then the two as their labels need

#### Scenario: Past every width
- **WHEN** it is asked, in Right's plate, for a tap's mark alone at its least beside a hold's text wider than Right's widest,
  then for those two labels swapped
- **THEN** it answers the narrower at its least and the wider taking the rest of Right's widest, then the same swapped

#### Scenario: Halved
- **WHEN** it is asked, in Right's plate, for two texts alike, each needing all of Right's widest with its margins
- **THEN** it answers Right's widest split in two, the spare pixel to the hold

#### Scenario: The widest
- **WHEN** it is asked for the widest of Up's plate, then of Right's
- **THEN** it answers the most of Up's widths, then of Right's

#### Scenario: By that answer alone
- **WHEN** `git grep -n 'plate_fit(' -- src/ui` runs,
  then `git grep -n -E 'plate_fit_most|width_count' -- src/ui`
- **THEN** the first prints one line of `view_ring_plate.c`;
  the second prints one line of `view_ring_plate.c`, which asks the core for the widest,
  and four of `view_main.c`, each setting a plate's count of widths
