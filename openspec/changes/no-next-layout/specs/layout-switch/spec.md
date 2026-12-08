# Spec Delta

## MODIFIED Requirements

### Requirement: The layout in use stands while the next is tried
The layout of the buttons in use SHALL stand whole, on the screen and under the buttons,
while a file is read for the next, whatever that file holds.
Where `layout-choice` answers none, it SHALL stay in use,
and the status row SHALL say so, as `status-row`'s `The status row says there is no next layout` has it.

#### Scenario: No other layout
- **WHEN** the folder holds `Next and round`'s `10-read` alone, and again with its `20-broken` beside it,
  the application is launched, and Up is held twice
- **THEN** the frame after each hold equals that scenario's first outside the status row,
  which reads `No next layout`, and no notice shows
