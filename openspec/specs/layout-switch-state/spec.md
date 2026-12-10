# layout-switch-state Specification

## Purpose

Decides in the core what a press of the next layout's cell does besides the move to another layout of the buttons,
and which presses that move forgets, where the host suites pin it, with the platform only following.

## Requirements

### Requirement: The next layout's action sends, earns and confirms nothing
What the action that asks for the next layout does besides the move SHALL be decided in `src/core/`:
it sends no key, earns no deed, vibrates nothing, flashes nothing and is not named as sent.
The actions', the deed's and the feedback's suites SHALL pin it.

#### Scenario: Pinned
- **WHEN** the actions' suite performs that action handed two keys,
  and the deed's and the feedback's ask of it, with a cell that runs `/clear`, Vibration `On` and an arrow's key alone
- **THEN** it sends no key and calls the transport for nothing else, earns no deed, does not vibrate,
  and has no flash's time and none as a sent action's

### Requirement: A press made under one layout does not act under the next
The keymap SHALL take the layout the platform hands it after a move and answer it from then on,
with a cell that holds no key.
A tap or a hold whose press came before it SHALL not act,
as `button-actions`' `A tap or hold acts on the screen it began on` has a changed screen,
and the keymap's mode, link, wait and legend, and the options' choice, SHALL stand.
The keymap's suite SHALL pin it,
and the platform SHALL hand the keymap the layout `layout-choice` answers.

#### Scenario: Taken
- **WHEN** a keymap on the main screen is handed another layout, and Up is then tapped
- **THEN** the core answers that layout, a cell that holds no key and all else as it held it,
  then, at the tap, that layout's cell of Up's tap

#### Scenario: A press before it
- **WHEN** Up goes down, the keymap is handed another layout, and Up's hold fires, then its release comes
- **THEN** the core answers no action at either, and Up's next tap acts

#### Scenario: The platform hands it over
- **WHEN** `git grep -n 'keymap_set_layout' -- src/platform` runs
- **THEN** it prints one line of `app.c`
