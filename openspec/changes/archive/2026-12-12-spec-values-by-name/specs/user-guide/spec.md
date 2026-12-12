## MODIFIED Requirements

### Requirement: The README shows every screen
`README.md` SHALL show `asset/screenshot/main.png` on top
and, in `## Screens` after `## Features`, the other seven screenshots, two to a row and the last alone, all at one width.

#### Scenario: Screens
- **WHEN** `README.md` is read
- **THEN** `## Screens` follows `## Features` and shows, row by row,
  `main-usb.png` and `voice-bt.png`, `no-link-bt.png` and `no-link-usb.png`, `voice-cut-bt.png` and `stopped-bt.png`, then `options-bt.png`,
  each `width="256"` with alt text naming its screen
