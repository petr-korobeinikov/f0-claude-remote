# Spec Delta

## MODIFIED Requirements

### Requirement: Keys explains the chords
`docs/internals/keys-in-claude-code.md` SHALL explain why each command is a Ctrl chord,
how Claude Code matches Ctrl under a non-Latin keyboard layout, why voice is Ctrl+Q held with key repeat,
why effort max sits on `ctrl+x ctrl+x`, what each effort level keeps, and what the schema warns of.

#### Scenario: Marks
- **WHEN** each fact is read
- **THEN** it names its kind, documented, Claude Code 2.1.311's package or seen,
  and links its source: the documentation page or the archived change

### Requirement: USB explains the switch
`docs/internals/usb.md` SHALL explain the switch:
why it is a hold on `No link` and not a second app or the cable,
why the console goes, the keyboard's name, the order of the switch, of the return and of leaving,
why the link queue is emptied, the status callback's interrupt, and the 60 s counted afresh.

#### Scenario: Marks
- **WHEN** each fact is read
- **THEN** it names its kind, documented, firmware 1.5.1's sources or seen,
  and links its source: the documentation page, the file and line at tag `1.5.1`, or the archived task
