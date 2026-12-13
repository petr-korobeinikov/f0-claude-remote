## ADDED Requirements

### Requirement: Voice ends on its own button's release
Under any layout of the buttons, voice SHALL stop at the release of the button whose hold started it, once,
and at no other release, OK's included.

#### Scenario: Its button's release
- **WHEN** the folder's only file is the built-in layout written as its ten blocks,
  but Up's hold and Down's read `action: voice` and OK's hold has no block,
  and Up is held with the link up, then released
- **THEN** Ctrl+Q goes down at the hold and up at the release, once

#### Scenario: Another button's release
- **WHEN** under that file Down is held with the link up, then Up and OK are tapped and released
- **THEN** Ctrl+Q stays down with no other key, and goes up at Down's release
