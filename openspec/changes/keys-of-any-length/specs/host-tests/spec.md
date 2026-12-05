# Spec Delta

## MODIFIED Requirements

### Requirement: The keys a tap or a hold sends come from the layout
Which keys a tap or a hold sends SHALL be data, voice's key aside: its layout's cell holds them beside the action, however many.
The built-in layout's suite SHALL pin every cell's keys,
and the keymap's suite that the keymap answers, with an action, the cell that gave it, with that cell's keys and no others.
The actions' suite SHALL pin that the core sends the keys it is handed, naming none of its own but voice's,
and the platform SHALL hand the core the keys of the cell the keymap answers.

#### Scenario: The built-in keys
- **WHEN** the built-in layout's suite reads the keys of every cell
- **THEN** the taps of Up, Down, Left and Right give their arrow's key and OK's gives Enter,
  Up's hold gives Ctrl+X then Ctrl+F, Down's Ctrl+X twice, Left's Ctrl+X then Ctrl+L and Right's Esc,
  and OK's hold and Back give no key

#### Scenario: Answered with the action
- **WHEN** a keymap opens with a layout unlike the built-in one, whose cells hold one key, two or three,
  and a button is tapped and held on the main screen
- **THEN** with each action the core answers that layout's own cell of the tap or the hold, its keys in their order

#### Scenario: Answered with nothing else
- **WHEN** a keymap has just opened, or an event comes that takes no action of the layout:
  the one after a tap or a hold that acted, be it a release, a link report or the wait's end,
  Back's tap or hold, a tap begun with no link, or a tap on the options
- **THEN** the core answers a cell that holds no key

#### Scenario: Sent as handed
- **WHEN** the core performs the action that sends its cell's keys,
  handed a sequence of no key, of one, of two or of three
- **THEN** it sends nothing for the first,
  and for each of the others presses and releases each key in order, each released before the next is pressed

#### Scenario: Not sent by the rest
- **WHEN** the core performs any other action, handed two keys
- **THEN** the start of voice presses Ctrl+Q alone, its stop releases it alone,
  and no action, exit, giving up and starting over send no key

#### Scenario: Keys named by the layout alone
- **WHEN** `git grep -n -E 'TransportKey(Arrow|Enter|Esc|Control[^Q])' -- src/core/actions.c src/core/keymap.c` runs
- **THEN** it prints nothing

#### Scenario: The platform hands the keys over
- **WHEN** `git grep -n -E 'keymap_action_cell|actions_perform' -- src/platform` runs
- **THEN** it prints two lines of `app.c`: the one that reads the cell an action came from,
  and the one that hands the core that cell's keys
