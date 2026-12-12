# Spec Delta

## MODIFIED Requirements

### Requirement: The status row names the action sent
From an action's flash on, the main screen's status row SHALL read `Sent:` and the label of the cell that acted,
as `A sent label is cut to the row` draws it,
in place of the layout's name, for 3 s or until another action is sent:
one that flashes takes the row for 3 s of its own, and the start of voice leaves it to the name.

#### Scenario: Three seconds
- **WHEN** an action flashes, and no other is sent
- **THEN** the row names it for 3 s from the flash's start, and a frame then equals `D_Main`

#### Scenario: Another action
- **WHEN** Down is tapped while the row names Up's tap
- **THEN** a frame equals `D_sent_down`, and none equals `D_Main` until 3 s after Down's tap

#### Scenario: Voice
- **WHEN** voice starts while the row names an action, and stops before its 3 s pass
- **THEN** a frame equals `D_Main`

## ADDED Requirements

### Requirement: A sent label is cut to the row
Under any layout of the buttons, the status row SHALL draw the label after `Sent:` from x 41, in the room `D_sent_long` gives it:
the mark, then the text past it by the mark's gap, or in its place with no mark, in what is left,
whichever half of the ring the label stands in, and whatever that half shows of it.
A text wider than what is left SHALL be cut as `main-screen`'s `A hold's text is cut to its half` cuts one,
and whole or cut the label SHALL end short of x 98, a column before the battery.

#### Scenario: A long label named
- **WHEN** the folder's only file is the built-in layout written as its ten blocks,
  but the `text` of Up's hold reads `effortishe ultramegahigh`,
  and the row is drawn naming Up's hold and read off the device
- **THEN** the row equals `D_sent_long`'s, the battery's box aside:
  the slash at x 41 and `effortishe u...` in x 45..96,
  while Up's hold on the ring reads `effortish...` after its slash

#### Scenario: A tap's text named
- **WHEN** Up's tap of that file adds `text: scroll`, and the row is drawn naming Up's tap
- **THEN** the row equals `D_sent_up`'s with `scroll` in x 49..69 after the arrow,
  while Up's tap on the ring shows the arrow alone
