# Spec Delta

## MODIFIED Requirements

### Requirement: Every key has its code
The keys the core names SHALL include every Ctrl letter, A to Z, and SHALL include none that stands for no key.
The platform's table of codes SHALL hold one row for each key the core names,
a Ctrl letter's row pairing it with the code of the same letter,
so no package ships a key with no code, or a letter with another's.

#### Scenario: Every letter named
- **WHEN** `git grep -c 'TransportKeyControl[A-Z],' -- src/core/transport_key.h` runs
- **THEN** it prints `src/core/transport_key.h:26`

#### Scenario: Each letter's own code
- **WHEN** `git grep -G -h -o 'TransportKeyControl\([A-Z]\)] = KEY_MOD_LEFT_CTRL | HID_KEYBOARD_\1,' -- src/platform/transport_hid.c | sort -u | wc -l` runs
- **THEN** it prints 26

#### Scenario: A row for every key
- **WHEN** `git grep -c 'TransportKey[A-Z][a-z]' -- src/core/transport_key.h` runs,
  then `git grep -c '\[TransportKey[A-Z][a-z]' -- src/platform/transport_hid.c`
- **THEN** each prints its file with 32: the four arrows, the 26 letters, Enter and Esc
