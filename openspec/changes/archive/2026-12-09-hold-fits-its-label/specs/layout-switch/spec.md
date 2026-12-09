## MODIFIED Requirements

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
