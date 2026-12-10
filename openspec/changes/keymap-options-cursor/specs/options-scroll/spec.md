## MODIFIED Requirements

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
