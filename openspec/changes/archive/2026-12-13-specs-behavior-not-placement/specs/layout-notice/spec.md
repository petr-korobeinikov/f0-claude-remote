## ADDED Requirements

### Requirement: A tap from before the link moved leaves the notice
A tap of OK whose press came before the link came up or dropped SHALL leave the notice standing.

#### Scenario: A press from before the link moved
- **WHEN** OK goes down on `A rejected file`'s notice with no link, the link comes up, and OK is released, then tapped again
- **THEN** the notice stands after the release, and the tap after it ends it
