## MODIFIED Requirements

### Requirement: The core holds the options' values
The value of each of `options`' options, and the row their cursor stands on,
SHALL be held in `src/core/` by the keymap, which answers them after every event,
and whether an action vibrates the device SHALL be decided there from Vibration's value.
The keymap's suite SHALL pin when a value or the cursor changes and when each stays,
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

### Requirement: The core takes the options the card holds
The keymap SHALL open with each option at the value its list opens it with,
and SHALL take from the platform, once, at the opening, the value read from the SD card, moving nothing else,
whichever of its option's values it is.
The keymap's suite SHALL pin both.

#### Scenario: Opened
- **WHEN** a keymap opens with a list whose every option opens with the second of two values
- **THEN** it answers every option at its second value, and the cursor on the first row

#### Scenario: Taken from the card
- **WHEN** a keymap just opened is handed a saved value of each option, its other one and then the second
- **THEN** it answers each in turn, and the other options, the cursor, the mode, the link and the wait it opened with

#### Scenario: A value past two
- **WHEN** a keymap opened with `options-list`'s `Another list` is handed the fourth value of its option of four
- **THEN** it answers that option at its fourth value

#### Scenario: Handed once
- **WHEN** `git grep -n 'keymap_set_option' -- src/platform` runs
- **THEN** it prints one line of `app.c`
