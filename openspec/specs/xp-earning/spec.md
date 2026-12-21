# xp-earning Specification

## Purpose

Feeds the device's dolphin for the work the user does through the app: dictations and `/clear`.

## Requirements

### Requirement: Deeds
Each start of a dictation, and each time the chord for `/clear` is sent from the built-in layout, SHALL be one deed. The deed of `/clear` SHALL be worth more XP than a dictation's.

#### Scenario: Dictation
- **WHEN** a dictation starts, under the built-in layout or a layout file
- **THEN** the dolphin gets one deed at the start, however long the dictation lasts and whatever ends it

#### Scenario: Clear
- **WHEN** the user sends the chord for `/clear` from the built-in layout
- **THEN** the dolphin gets one deed, worth more XP than a dictation's

#### Scenario: A layout file's chord for /clear
- **WHEN** the user sends the same chord from a layout file's cell
- **THEN** the dolphin gets no deed

#### Scenario: No XP from the firmware
- **WHEN** the firmware gives no XP for a deed, as past its daily cap
- **THEN** the dictation starts or the chord is sent all the same, and no screen of the app tells of XP

### Requirement: Nothing else
Nothing else in the app SHALL be a deed.

#### Scenario: Every other action
- **WHEN** the app opens, sends any other keys, ends a dictation, changes the layout, an option or the link, gives up, starts over or exits
- **THEN** the app gives the dolphin no deed

#### Scenario: No link
- **WHEN** the user taps or holds any button with no link
- **THEN** the dolphin gets no deed
