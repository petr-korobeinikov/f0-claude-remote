# layout-keys Specification

## Purpose

Says how a file that holds a layout of the buttons writes the keys an action sends:
by the names Claude Code's `keybindings.json` takes, and which keys it may not send.

## Requirements

### Requirement: An action names its keys as Claude Code does
An action's keys SHALL be one or more names with one space between,
each a name Claude Code's `keybindings.json` takes, its short one alone, in either case of its letters:
`up`, `down`, `left`, `right`, `enter`, `esc`, `tab`, `space`, `backspace`, `delete`, `home`, `end`, `pageup`, `pagedown`,
or `ctrl+` and a letter.
Its cell SHALL hold those keys in their order, however many they are.
An action that names a key any other way SHALL leave its tap or hold unassigned, with no label.

#### Scenario: A chord
- **WHEN** the block for Right's hold reads `action: ctrl+x ctrl+p ctrl+g`, and the one for Up's tap `action: esc`
- **THEN** Right's hold gives Ctrl+X, Ctrl+P, then Ctrl+G, and Up's tap Esc alone

#### Scenario: Every key by its name
- **WHEN** a block is read for each of those names, `ctrl+` with every letter but the eight of `A file sends no reserved letter`
- **THEN** each of the 32 gives its own key: the four arrows, Enter, Esc,
  Tab, Space, Backspace, Delete, Home, End, PageUp, PageDown and 18 Ctrl letters

#### Scenario: Keys in either case
- **WHEN** an action reads `CTRL+X Esc`
- **THEN** its cell gives Ctrl+X, then Esc

#### Scenario: Another name
- **WHEN** an action reads `escape`, `return`, `control+x`, `shift+tab`, `ctrl+1`, `ctrl+xy`, `ctrl+tab`, `pgup`,
  or `up` and `down` with two spaces between
- **THEN** its tap or hold is unassigned

### Requirement: A file sends no reserved letter
An action that names `ctrl+c`, `ctrl+d`, `ctrl+h`, `ctrl+i` or `ctrl+m`, which Claude Code keeps,
or `ctrl+a`, `ctrl+b` or `ctrl+z`, which a terminal takes,
SHALL leave its tap or hold unassigned, with no label.

#### Scenario: A reserved letter
- **WHEN** an action names one of those eight letters, alone, after `ctrl+x`, or as `CTRL+C`
- **THEN** its tap or hold is unassigned
