## MODIFIED Requirements

### Requirement: A sent label is cut to the row
Under any layout of the buttons, the status row SHALL draw the label after `Sent:` from x 41, in the room `D_sent_long` gives it:
the mark, then the text past it by the mark's gap, or in its place with no mark, in what is left,
whichever half of the ring the label stands in, and whatever that half shows of it.
A text wider than what is left SHALL be cut as `main-screen`'s `A label is cut to its half` cuts one,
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
  while Up's tap on the ring reads the arrow and `scroll` too, and its hold `eff...` after its slash
