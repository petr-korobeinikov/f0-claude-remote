# layout-switch Specification

## Purpose

Says how the app moves from one layout of the buttons to the next while it runs:
which press asks for it, what it opens, and what stays where no next one is there.

## Requirements

### Requirement: The next layout's cell opens the next file
On the main screen, a tap or a hold whose cell asks for the next layout
SHALL open the next layout of the buttons, as `layout-choice` says:
every tap and hold SHALL then act and be labeled as that file's cells give,
and the status row SHALL name it at once, in place of whatever it read.
The press SHALL send no key, buzz or flash nothing, earn no XP, and `Sent:` SHALL not name it.
A file not loaded on the way, and a block not loaded, SHALL bring no notice.

#### Scenario: Next and round
- **WHEN** the folder holds `10-read` and `30-spec`, each the built-in layout written as its ten blocks,
  named `Read` and `OpenSpec`, but Up's hold reads `action: next layout` and `text: next`,
  and `30-spec`'s Down's hold `action: ctrl+c`; and `20-broken`, which is `layout-folder`'s `05-broken`;
  the app is launched, its notice ended by a tap of OK, and Up is held twice
- **THEN** the frames after the tap and each hold equal, the status row's end aside,
  `D_Main` with `Read` in the name's place
  outside Up's plate, whose hold reads `next` whole, as `plate-fit` fits it;
  that with `OpenSpec` in the name's place and Down's hold as `main-screen`'s `The other halves` dots it;
  then the first again, and no hold brings a notice

#### Scenario: Nothing else
- **WHEN** in `Next and round`'s folder, with the link up and Vibration `On`, Up is held
- **THEN** the Mac takes no key, the device does not vibrate, no frame shows Up's hold flashed or `Sent:`, and the dolphin's XP stays

### Requirement: The layout in use stands while the next is tried
The layout of the buttons in use SHALL stand whole, on the screen and under the buttons,
while a file is read for the next, whatever that file holds.
Where `layout-choice` gives no next layout, it SHALL stay in use,
and the status row SHALL say so, as `status-row`'s `The status row reads No next layout` has it.

#### Scenario: No other layout
- **WHEN** the folder holds `Next and round`'s `10-read` alone, and again with its `20-broken` beside it,
  the app is launched, the notice `20-broken` brings ended by a tap of OK, and Up is held twice
- **THEN** the frame after each hold equals that scenario's first outside the status row,
  which reads `No next layout`, and no hold brings a notice

### Requirement: A press made under one layout does not act under the next
A tap or a hold whose press came before a move to another layout of the buttons SHALL not act,
as `button-actions`' `A tap or hold acts on the screen it began on` has a changed screen.

#### Scenario: A press before the move
- **WHEN** in `Next and round`'s folder, with the link up, Up goes down, then Down,
  Up's hold names `OpenSpec`, Down is released before its own long press, and Down is then tapped
- **THEN** the Mac takes no key at Down's first release, and the down arrow at its tap
