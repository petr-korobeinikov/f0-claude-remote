# Spec Delta

## ADDED Requirements

### Requirement: The keys a tap or a hold sends come from the layout
Which keys a tap or a hold sends SHALL be data, voice's key aside: its layout's cell holds them beside the action.
The built-in layout's suite SHALL pin every cell's keys,
and the keymap's suite that the keymap answers, with an action, the keys of its cell and no others.
The actions' suite SHALL pin that the core sends the keys it is handed, naming none of its own but voice's,
and the platform SHALL hand the core the keys the keymap answers.

#### Scenario: The built-in keys
- **WHEN** the built-in layout's suite reads the keys of every cell
- **THEN** the taps of Up, Down, Left and Right give their arrow's key and OK's gives Enter,
  Up's hold gives Ctrl+X then Ctrl+F, Down's Ctrl+X twice, Left's Ctrl+X then Ctrl+L and Right's Esc,
  and OK's hold and Back give no key

#### Scenario: Answered with the action
- **WHEN** a keymap opens with a layout unlike the built-in one, whose cells hold one key or two,
  and a button is tapped and held on the main screen
- **THEN** with each action the core answers the keys of its cell, in their order

#### Scenario: Answered with nothing else
- **WHEN** a keymap has just opened, or an event comes that takes no action of the layout:
  the one after a tap or a hold that acted, be it a release, a link report or the wait's end,
  Back's tap or hold, a tap begun with no link, or a tap on the options
- **THEN** the core answers no key

#### Scenario: Sent as handed
- **WHEN** the core performs Enter, an arrow, Esc, effort high, effort max or clear,
  handed a sequence of one key, of two, or one that opens with no key
- **THEN** it presses and releases each key in order, each released before the next is pressed,
  and sends nothing for the last

#### Scenario: Not sent by the rest
- **WHEN** the core performs any other action, handed two keys
- **THEN** the start of voice presses Ctrl+Q alone, its stop releases it alone,
  and no action, exit, giving up and starting over send no key

#### Scenario: Keys named by the layout alone
- **WHEN** `git grep -n -E 'TransportKey(Arrow|Enter|Esc|Control[^Q])' -- src/core/actions.c src/core/keymap.c` runs
- **THEN** it prints nothing

#### Scenario: The platform hands the keys over
- **WHEN** `git grep -n 'keymap_action_keys' -- src/platform` runs
- **THEN** it prints one line of `app.c`, the one that performs an action
