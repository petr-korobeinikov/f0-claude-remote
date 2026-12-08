## MODIFIED Requirements

### Requirement: The core holds the options' values
The value of each of `options`' options, and the row their cursor stands on,
SHALL be held in `src/core/` by the keymap, which answers them after every event,
and whether an action vibrates the device SHALL be decided there from Vibration's value.
The keymap's suite SHALL pin when a value or the cursor changes and when each stays,
and the feedback's suite the buzz for either value.

#### Scenario: Changed
- **WHEN** Left or Right is tapped on an option's row of the options, from a press made there
- **THEN** the core answers the other value of the option under the cursor,
  the other option and the cursor as they were, and no action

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
