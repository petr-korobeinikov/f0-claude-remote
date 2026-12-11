## MODIFIED Requirements

### Requirement: The core decides when the display is lit
Whether the backlight of `app-screen`'s `The backlight follows the offer` is held on, left to the device or off
SHALL be decided in `src/core/`,
which says it of each mode, in a `switch` over the modes, given `options`' Backlight.
A suite of its own SHALL pin that answer for every mode and either value,
and the platform SHALL light and darken the display by it alone, asked in one place, at the opening as after it,
naming no action for the light.

#### Scenario: Lit
- **WHEN** the mode holds the link or offers it: main or no link, with the options, the notice or nothing over it,
  voice, or a voice cut by the link, and Backlight is `On`
- **THEN** the core answers that the display is held lit

#### Scenario: Left to the device
- **WHEN** the mode is one of those four, and Backlight is `Auto`
- **THEN** the core answers that the display is left to the device

#### Scenario: Dark
- **WHEN** the mode is the one of a stopped offer, with Backlight `On` or `Auto`
- **THEN** the core answers that the display is dark

#### Scenario: No action named for the light
- **WHEN** `git grep -n -E 'ActionGiveUp|ActionStartOver' -- src/platform` runs
- **THEN** it prints nothing

#### Scenario: The opening
- **WHEN** `git grep -n 'display_light' -- src/platform` runs
- **THEN** it prints four lines of `app.c`: the head of the one function that asks the core for the light, and its call there,
  then the one that opens the backlight and the one that sets it after an event, each with that function's answer

#### Scenario: A mode not asked
- **WHEN** an enumerator is added to the enum in `src/core/mode.h`, and to no switch, and `mise run test` runs
- **THEN** it exits non-zero and names that enumerator at the switch that says what light a mode gives the display
