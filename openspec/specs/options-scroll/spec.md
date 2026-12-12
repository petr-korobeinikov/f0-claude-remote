# options-scroll Specification

## Purpose

Says which of the options' rows show when the list holds more than the board,
and where the scrollbar's thumb stands: decided in the core.

## Requirements

### Requirement: The rows shown follow the cursor
The options SHALL show as many of their rows at once as their list gives, from a first row shown,
which SHALL be the first row at the opening and SHALL move on a tap of Up or Down alone,
and only when the cursor leaves the rows shown:
to the cursor's row when it lies before them, and so that they end on it when it lies past them.
The core SHALL hold it, the suites of the options' choice and of the keymap SHALL pin it,
and the platform SHALL hand the screen the core's answer.

#### Scenario: Down and up
- **WHEN** the cursor stands on the first of four rows, three shown, and Down is tapped four times, then Up four times
- **THEN** the core answers as the first row shown the first, the first, the second and the first,
  then the second, the second, the second and the first, and no action

#### Scenario: Stayed
- **WHEN** the second of four rows is shown first, and Back is tapped twice, Left and Right are tapped,
  and the link drops and returns
- **THEN** the core answers the second row as the first shown after each

#### Scenario: A list that fits
- **WHEN** the cursor stands on the first of two rows, three shown, and Down is tapped twice, then Up twice
- **THEN** the core answers the first row as the first shown each time

#### Scenario: The platform follows
- **WHEN** `git grep -n 'option_choice_first_shown_row' -- src/platform` runs
- **THEN** it prints one line of `app.c`, which gives the screen's state the first row shown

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
