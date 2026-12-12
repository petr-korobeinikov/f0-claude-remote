# Spec Delta

## RENAMED Requirements

- FROM: `### Requirement: Clear is two chords and nothing more`
- TO: `### Requirement: Clear is one chord and nothing more`

## MODIFIED Requirements

### Requirement: The plain actions do what their keys do on the Mac's keyboard
With the link up,
Enter, the arrows and Esc SHALL act
in the Claude Code session focused on the Mac,
under a Latin and a non-Latin keyboard layout,
with nothing configured on the Mac.

#### Scenario: Enter
- **WHEN** the prompt holds text and OK is tapped
- **THEN** the message is sent

#### Scenario: The arrows
- **WHEN** the prompt is empty after a sent message, Up is tapped, then Down
- **THEN** the prompt shows that message, then is empty again

#### Scenario: A menu
- **WHEN** Claude Code shows a menu, Down is tapped, then OK
- **THEN** the next option is picked

#### Scenario: The side arrows
- **WHEN** Claude Code shows the slider of `/effort` above its lowest level, Left is tapped, then Right
- **THEN** the slider moves one level down, then back

#### Scenario: Esc
- **WHEN** Claude is working and Right is held until the long press fires
- **THEN** the turn stops

### Requirement: Holding Left runs /clear
With the link up and the keys bound as `docs/guide/claude-code-setup.md` says,
holding Left SHALL run `/clear` in the Claude Code session focused on the Mac.

#### Scenario: Clear
- **WHEN** Left is held until the long press fires
- **THEN** a new conversation starts, and `/resume` lists the previous one

#### Scenario: Non-Latin layout
- **WHEN** a non-Latin keyboard layout is active on the Mac and Left is held
- **THEN** a new conversation starts, and the prompt gains no character

#### Scenario: A draft
- **WHEN** the prompt holds text and Left is held
- **THEN** the prompt holds the same text, and no message is sent

#### Scenario: Claude working
- **WHEN** Claude is working and Left is held
- **THEN** the turn goes on, and `/clear` runs when it ends

### Requirement: Clear is one chord and nothing more
Clear SHALL send Ctrl+X then Ctrl+L,
each released before the next is pressed,
with no Enter and no other key.

#### Scenario: Clear's keys
- **WHEN** clear acts
- **THEN** the keys are, in order, Ctrl+X down and up, Ctrl+L down and up
