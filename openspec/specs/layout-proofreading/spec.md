# layout-proofreading Specification

## Purpose

Tells the user at launch which layout file has a mistake, on which line, and what it is.

## Requirements

### Requirement: The notice at launch
Where a layout file has a mistake, the notice SHALL be the app's first screen. The notice SHALL tell of the first such file by name, whichever layout is in use.

#### Scenario: A file or a block not loaded
- **WHEN** the mistake keeps the file from being loaded, or a block alone
- **THEN** the notice reads `Layout not loaded`, or `Block not loaded`

#### Scenario: Several files with mistakes
- **WHEN** several files have mistakes, the kept one among them
- **THEN** the notice tells only of the first by name

#### Scenario: No notice
- **WHEN** no layout file has a mistake, only the kept file is gone, or a file with a mistake is read for a move
- **THEN** no notice shows

### Requirement: One mistake of a file
The notice SHALL tell of one mistake: the first that keeps the file from being loaded, its size before any field, or else the first.

#### Scenario: A block's mistake before the file's
- **WHEN** a mistake after a block not loaded keeps the file from being loaded
- **THEN** the notice tells of that mistake

#### Scenario: Several in blocks
- **WHEN** the blocks of a file loaded have several mistakes
- **THEN** the notice tells of the one nearest the start

### Requirement: Where and what
The notice SHALL give the file's own name, the mistake's line, if any, and what the mistake is.

#### Scenario: The line
- **WHEN** the mistake is a value not taken, another field where one belongs, or a `gesture` that repeats a cell
- **THEN** the line is that field's, counted from 1, every line whatever it holds

#### Scenario: No line
- **WHEN** the mistake is a file too large, ending where a field belongs, or with no field, as one that does not open
- **THEN** no line is given

#### Scenario: What it is
- **WHEN** the mistake is the size, a field of the opening, a field out of place, a second block for a cell, or a block's button, gesture, missing action, voice on a tap, key, mark or text
- **THEN** the notice names it in words of its own, an empty value as a wrong one

#### Scenario: A long file name
- **WHEN** the file's name is too wide for its place
- **THEN** it ends in `...`, and the line and the mistake show whole

### Requirement: Going on
The notice SHALL say that OK goes on. A tap of OK SHALL end it until the next launch, and send no key.

#### Scenario: Gone on
- **WHEN** the user taps OK on the notice
- **THEN** the main screen shows, or with no link the no-link screen

#### Scenario: Every other gesture
- **WHEN** the user holds OK on the notice, or taps or holds another button but for Back's hold
- **THEN** the notice stays, and no key is sent

#### Scenario: The link changes under it
- **WHEN** the link comes up or drops under the notice
- **THEN** the notice stays
