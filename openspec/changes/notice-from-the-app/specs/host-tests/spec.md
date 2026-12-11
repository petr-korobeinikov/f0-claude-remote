## ADDED Requirements

### Requirement: The core says whether a notice names a file
Whether `layout-notice`'s notice names a file SHALL be decided in `src/core/`, beside the notice:
it names one unless its name is empty.
A suite of its own SHALL pin it,
and the core SHALL read the empty name nowhere else.

#### Scenario: A name or none
- **WHEN** the core is asked of a notice naming `05-broken`, and of one with an empty name
- **THEN** it answers that the first names a file, and the second none

#### Scenario: Said once
- **WHEN** `git grep -n -F 'notice->file[0]' -- src` runs
- **THEN** it prints a line of `layout_notice.c`, which says whether a notice names a file,
  and one of `layout_choice.c`, which empties the name at the choice's opening
