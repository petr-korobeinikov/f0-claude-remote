## ADDED Requirements

### Requirement: The core takes the options the card holds
The options' choice SHALL open with each option at the value its list opens it with,
and SHALL take from the platform, once, at the opening, the value read from the SD card, moving nothing else,
whichever of its option's values it is.
The choice's suite SHALL pin both.

#### Scenario: Opened
- **WHEN** the options' choice opens with a list whose every option opens with the second of two values
- **THEN** it answers every option at its second value, and the cursor on the first row

#### Scenario: Taken from the card
- **WHEN** the options' choice, just opened, is handed a saved value of each option, its other one and then the second
- **THEN** it answers each in turn, and the other options and the cursor it opened with

#### Scenario: A value past two
- **WHEN** the options' choice, opened with `options-list`'s `Another list`, is handed the fourth value of its option of four
- **THEN** it answers that option at its fourth value

#### Scenario: Handed once
- **WHEN** `git grep -n 'option_choice_set_value' -- src/platform` runs
- **THEN** it prints one line of `app.c`
