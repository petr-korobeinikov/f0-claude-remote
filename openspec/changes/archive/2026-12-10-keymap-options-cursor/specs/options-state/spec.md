## MODIFIED Requirements

### Requirement: The core holds the options' values
The value of each of `options`' options, and the row their cursor stands on,
SHALL be held in `src/core/` by the options' choice, which answers them after every event;
the keymap SHALL move it by an arrow's tap on the options alone,
and whether an action vibrates the device SHALL be decided in the core from Vibration's value.
The choice's suite and the keymap's SHALL pin when a value or the cursor changes, the keymap's when each stays,
and the feedback's suite the buzz for either value.

#### Scenario: Changed
- **WHEN** Left or Right is tapped on an option's row of the options, from a press made there
- **THEN** the core answers the value before or the next of the option under the cursor,
  the other options and the cursor as they were, and no action

#### Scenario: The cursor
- **WHEN** Up or Down is tapped on the options, from a press made there
- **THEN** the core answers the next row or the one before, every value as it was, and no action

#### Scenario: Stayed
- **WHEN** any other event comes:
  another gesture on the options, a tap begun there before the link changed,
  a tap or hold on another screen, or a change of mode
- **THEN** the core answers the values and the row it held

#### Scenario: The buzz
- **WHEN** the core is asked whether an action vibrates the device
- **THEN** it answers yes for each action of `button-actions`' `An action confirms itself with one buzz` with Vibration `On`,
  and no for every action with it `Off`

#### Scenario: Apart from the keymap
- **WHEN** `git grep -n -E 'cursor|shown_row|OptionList' -- src/core/keymap.c src/core/keymap.h` runs
- **THEN** it prints nothing

### Requirement: The platform follows the options
The platform SHALL show the options' list, their values and their cursor,
keep the values on the SD card and buzz by the core's answers alone, at the opening as after an event.
Every unit SHALL reach an option by its name among the options,
through no function named for one option and no comparison with an enumerator.

#### Scenario: The platform follows
- **WHEN** `git grep -n -E 'option_choice_(list|value|cursor)' -- src/platform` runs
- **THEN** it prints eight lines of `app.c`:
  one hands the card its fallback, two give the backlight its light,
  three give the screen's state the list, the options and the cursor, one hands the card each option,
  and one asks about the buzz

#### Scenario: By its name alone
- **WHEN** `git grep -n -E '_(vibration|backlight)\(|(==|!=) Option' -- src` runs
- **THEN** it prints nothing

## REMOVED Requirements

### Requirement: The core takes the options the card holds
**Reason**: The options' choice takes the card's values, not the keymap, and opening with them is `options-file`'s purpose.
**Migration**: `options-file`'s `The core takes the options the card holds`, its scenarios kept.
