## MODIFIED Requirements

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
