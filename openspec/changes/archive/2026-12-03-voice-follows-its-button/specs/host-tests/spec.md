# Spec Delta

## ADDED Requirements

### Requirement: Voice ends on the release of the button that started it
Which button's release ends voice SHALL be decided in `src/core/` by the keymap, from the hold that started it:
it is that hold's button, whichever a layout of the buttons gives the start of voice to,
and the keymap SHALL name OK nowhere.
After a link lost during voice, the same release alone SHALL turn the mode of a voice cut by the link into no link.
The keymap's suite SHALL pin both with a layout of its own,
which gives the start of voice to the holds of two buttons and nothing to OK.

#### Scenario: Its button's release
- **WHEN** a keymap opens with a layout that gives the start of voice to the holds of two buttons and nothing to OK,
  and either button is held on the main screen, then released
- **THEN** the core answers the start of voice at the hold and its stop at the release, once

#### Scenario: Any other event
- **WHEN** the link has cut a voice one of the two started and returned with that button still down,
  the other is held, and any event of any button comes but the other's release,
  OK's release and the first's among them
- **THEN** the core answers no action and voice stays on,
  and the other's release then stops it

#### Scenario: After a link lost during voice
- **WHEN** the link drops during a voice one of the two started,
  and any event of any button comes but that button's release
- **THEN** the mode stays that of a voice cut by the link,
  and the core answers exit at Back's hold and no action at any other event;
  that button's release then gives no link, with no action

#### Scenario: OK named nowhere in the keymap
- **WHEN** `git grep -n 'KeymapKeyOk' -- src/core/keymap.c` runs
- **THEN** it prints nothing
