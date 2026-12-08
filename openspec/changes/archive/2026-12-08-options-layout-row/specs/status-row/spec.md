## MODIFIED Requirements

### Requirement: The status row says there is no next layout
From a press of the next layout's cell that `layout-switch` finds no other layout for,
or of Left or Right on the options' `Layout` row that `options-layout-row` finds none for,
the main screen's status row SHALL read `No next layout`, whole, short of x 98,
in place of the name or of `Sent:`, for 3 s or until another cell acts,
as `The status row names the action sent` has it of `Sent:`.
A press SHALL set every state of the row at once.

#### Scenario: Three seconds
- **WHEN** the folder holds `layout-switch`'s `10-read` alone, the application is launched,
  and Up is held twice, a second apart
- **THEN** after each hold a frame equals `Next and round`'s first outside x 11..127 of rows 0..11,
  with `No next layout` in x 12..84 and no other ink to x 97;
  3 s after the second, not before, one equals that first again, the battery's box aside

#### Scenario: Set at once
- **WHEN** `git grep -n -A10 '^void screen_confirm' -- src/platform/screen.c` runs
- **THEN** it prints the flash, the action sent and `No next layout` each set from its time, then one set of the state
