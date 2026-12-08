# layout-across-launches Specification

## Purpose

Says which layout of the buttons the remote opens with after a move to another,
and where the name of its file is kept between launches.

## Requirements

### Requirement: The layout moved to opens at the next launch
A move by the next layout's cell or by the options' `Layout` row SHALL write the name of the file opened, as `options-file` says,
and the application SHALL hand the core the name `options.txt` holds at its next opening, as `layout-kept-file` says.
An opening on a file other than the one kept SHALL leave the name as it was.
The platform SHALL write the name the core answers, comparing none.

#### Scenario: Kept
- **WHEN** the folder holds `layout-switch`'s `Next and round` files,
  the application is launched, its notice ended by a tap of OK, Up held once and Back held until the application ends,
  and it is launched again and its notice ended
- **THEN** a frame equals that scenario's second, the status row's end aside, and `options.txt` reads `Layout: 30-spec`

#### Scenario: Gone and back
- **WHEN** `30-spec` is then taken off the card and the application launched, its notice ended,
  then put back and the application launched again, its notice ended
- **THEN** the first launch opens with `Read` in the name's place and leaves `Layout: 30-spec`;
  the second opens with `OpenSpec`

#### Scenario: The core's name
- **WHEN** `git grep -n -E 'options_file_(read|set)_layout' -- src/platform/app.c` runs
- **THEN** it prints two lines: one hands the core's opening the name read,
  the other hands the file the name `layout_choice_in_use` answers after a move, by the cell or by the row
