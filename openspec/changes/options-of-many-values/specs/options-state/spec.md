# Spec Delta

## MODIFIED Requirements

### Requirement: The platform follows the options
The platform SHALL show the options' list, their values and their cursor,
keep the values on the SD card and buzz by the core's answers alone, at the opening as after an event.
Every unit SHALL reach an option by its name among the options,
through no function named for one option and no comparison with an enumerator.

#### Scenario: The platform follows
- **WHEN** `git grep -n -E 'keymap_(option|cursor)' -- src/platform` runs
- **THEN** it prints eight lines of `app.c`:
  one hands the card its fallback, two give the backlight its light,
  three give the screen's state the list, the options and the cursor, one hands the card each option,
  and one asks about the buzz

#### Scenario: By its name alone
- **WHEN** `git grep -n -E '_(vibration|backlight)\(|(==|!=) Option' -- src` runs
- **THEN** it prints nothing

### Requirement: The core takes the options the card holds
The keymap SHALL open with each option at the value its list opens it with,
and SHALL take from the platform, once, at the opening, the value read from the SD card, moving nothing else.
The keymap's suite SHALL pin both.

#### Scenario: Opened
- **WHEN** a keymap opens with a list shaped as the built-in one
- **THEN** it answers every option `On`, and the cursor on `Vibration`

#### Scenario: Taken from the card
- **WHEN** a keymap just opened is handed a saved value of each option, its other one and then `On`
- **THEN** it answers each in turn, and the other option, the cursor, the mode, the link and the wait it opened with

#### Scenario: Handed once
- **WHEN** `git grep -n 'keymap_set_option' -- src/platform` runs
- **THEN** it prints one line of `app.c`
