# Spec Delta

## ADDED Requirements

### Requirement: The core answers the button that started voice
The keymap SHALL answer which button's hold started voice, through voice and through a voice cut by the link,
and the platform SHALL hand that button to the screen with the mode.
The keymap's suite SHALL pin it on its layout that gives the start of voice to the holds of two buttons and nothing to OK.

#### Scenario: Its button answered
- **WHEN** a keymap opens with that layout, either button is held on the main screen,
  and the link then drops
- **THEN** the core answers that button in voice and again in the voice cut by the link

#### Scenario: The platform hands it over
- **WHEN** `git grep -n 'keymap_voice_key' -- src/platform/app.c` runs
- **THEN** it prints one line, the one that gives the screen's state the button with the mode
