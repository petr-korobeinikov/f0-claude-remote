## REMOVED Requirements

### Requirement: The status row says there is no next layout
**Reason**: That a press sets the row's states at once is `.claude/rules/project-engineering.md`'s one setter; its scenario reads source.

**Migration**: `The status row reads No next layout` takes the rest, with `Three seconds`.

## ADDED Requirements

### Requirement: The status row reads No next layout
From a press of the next layout's cell that `layout-switch` finds no other layout for,
or of Left or Right on the options' `Layout` row that `options-layout-row` finds none for,
the main screen's status row SHALL read `No next layout`, whole, a column short of the battery or more,
in place of the name or of `Sent:`, for 3 s or until another cell acts,
as `The status row names the action sent` has it of `Sent:`.

#### Scenario: Three seconds
- **WHEN** the folder holds `layout-switch`'s `10-read` alone, the app is launched,
  and Up is held twice, a second apart
- **THEN** after each hold a frame equals `Next and round`'s first outside the status row past the link's mark,
  which reads `No next layout` from the name's place, and no other ink up to a column short of the battery;
  3 s after the second, not before, one equals that first again, the battery's box aside
