# layout-across-launches Specification

## Purpose

Says which layout of the buttons the app opens with after a move to another,
and where the name of its file is kept between launches.

## Requirements

### Requirement: The layout moved to is kept for the next launch
A move by the next layout's cell or by the options' `Layout` row SHALL write the name of the file opened, as `options-file` says,
and the next launch SHALL open the layout whose name `options.txt` holds, as `layout-kept-file` says.
An opening on a file other than the one kept SHALL leave the name as it was.

#### Scenario: Kept
- **WHEN** the folder holds `layout-switch`'s `Next and round` files,
  the app is launched, its notice ended by a tap of OK, Up held once and Back held until the app ends,
  and it is launched again and its notice ended
- **THEN** a frame equals that scenario's second, the status row's end aside, and `options.txt` reads `Layout: 30-spec`

#### Scenario: Gone and back
- **WHEN** `30-spec` is then taken off the card and the app launched, its notice ended,
  then put back and the app launched again, its notice ended
- **THEN** the first launch opens with `Read` in the name's place and leaves `Layout: 30-spec`;
  the second opens with `OpenSpec`
