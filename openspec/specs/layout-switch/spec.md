# layout-switch Specification

## Purpose

Says how the remote moves from one layout of the buttons to the next while it runs:
which press asks for it, what it opens, and what stays where no next one is there.

## Requirements

### Requirement: The next layout's cell opens the next file
On the main screen, a tap or a hold whose cell asks for the next layout
SHALL open the layout of the buttons `layout-choice` answers for it:
every tap and hold SHALL then act and be labeled as that file's cells give,
and the status row SHALL name it at once, in place of whatever it read.
A file rejected on the way, and a block not loaded, SHALL bring no notice.

#### Scenario: Next and round
- **WHEN** the folder holds `10-read` and `30-spec`, each the built-in layout written as its ten blocks,
  named `Read` and `OpenSpec`, but Up's hold reads `action: next layout` and `text: next`,
  and `30-spec`'s Down's hold `action: ctrl+c`; and `20-broken`, which is `layout-folder`'s `05-broken`;
  the application is launched, its notice ended by a tap of OK, and Up is held twice
- **THEN** the frames after the tap and each hold equal, the status row's end aside,
  `D_Main` with `Read` in the name's place
  outside Up's plate, x 3..67 of rows 14..24, which stands in x 31..67, its hold reading `next` in x 34..51;
  that with `OpenSpec` in the name's place and Down's hold as `main-screen`'s `The other halves` dots it;
  then the first again, and no hold brings a notice

### Requirement: The layout in use stands while the next is tried
The layout of the buttons in use SHALL stand whole, on the screen and under the buttons,
while a file is read for the next, whatever that file holds.
Where `layout-choice` answers none, it SHALL stay in use,
and the status row SHALL say so, as `status-row`'s `The status row says there is no next layout` has it.

#### Scenario: No other layout
- **WHEN** the folder holds `Next and round`'s `10-read` alone, and again with its `20-broken` beside it,
  the application is launched, the notice `20-broken` brings ended by a tap of OK, and Up is held twice
- **THEN** the frame after each hold equals that scenario's first outside the status row,
  which reads `No next layout`, and no hold brings a notice
