## MODIFIED Requirements

### Requirement: Dictations and /clear earn XP
With the link up, each dictation SHALL earn the device's dolphin 1 XP as voice starts,
and each `/clear` 10 XP as it acts,
as far as the firmware's daily cap allows.
A layout file's cell SHALL earn no XP for its keys, whatever they are, the built-in layout's keys for `/clear` included.

#### Scenario: Dictation
- **WHEN** OK is held with the link up
- **THEN** the dolphin's XP rises by 1

#### Scenario: Clear
- **WHEN** Left is held with the link up
- **THEN** the dolphin's XP rises by 10

#### Scenario: A file's keys for /clear
- **WHEN** the folder's only file is the built-in layout written as its ten blocks, and Left is held with the link up
- **THEN** the Mac takes Ctrl+X then Ctrl+L, and the dolphin's XP stays

#### Scenario: A dictation ends
- **WHEN** OK is released after voice started, or the link drops during voice
- **THEN** the dolphin's XP rises no further

#### Scenario: No link
- **WHEN** there is no link and OK or Left is held
- **THEN** the dolphin's XP stays
