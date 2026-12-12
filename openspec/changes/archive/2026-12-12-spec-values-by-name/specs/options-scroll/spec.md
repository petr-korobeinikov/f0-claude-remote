## MODIFIED Requirements

### Requirement: The core places the scrollbar's thumb
Where the options' scrollbar thumb stands on its track, and how long it is, SHALL be decided in `src/core/`:
none while the list holds no more rows than it shows;
otherwise as long as the rows shown are a part of all the rows, a part of a pixel dropped and a pixel at least,
and as far down the rest of the track as the first row shown is of the last that can stand first.
A suite of its own SHALL pin it, and the UI SHALL draw the scrollbar by that answer alone.

#### Scenario: Three of four
- **WHEN** the core is asked of a track and four rows, three shown, the first shown first, then the second
- **THEN** it answers a thumb three quarters of the track, a part of a pixel dropped, at the track's top, then at its bottom

#### Scenario: Fits
- **WHEN** it is asked of two rows, and of three, three shown
- **THEN** it answers none

#### Scenario: Many rows
- **WHEN** it is asked of a track and more rows than it has pixels, three shown, the first shown first, then the last that can stand first
- **THEN** it answers a thumb of a pixel at the track's top, then on its last pixel

#### Scenario: By that answer alone
- **WHEN** `git grep -n 'scrollbar_thumb' -- src/ui src/platform` runs
- **THEN** it prints one line of `view_options.c`
