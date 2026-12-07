# Spec Delta

## MODIFIED Requirements

### Requirement: Voice ends on the release of the button that started it
Which button's release ends voice SHALL be decided in `src/core/` by the keymap, from the hold that started it:
it is that hold's button, whichever a layout of the buttons gives the start of voice to;
the keymap SHALL name OK for the notice only.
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
- **THEN** it prints one line, which names the button whose tap ends `layout-notice`'s notice

### Requirement: The core chooses the layout the remote opens with
Which of the folder's files the remote opens with, `layout-choice`'s rule, SHALL be decided in `src/core/`,
which asks for the folder's names and for a file's layout through an interface it names,
and is handed the layout to fall back on and the notice to write.
The choice's suite SHALL pin every scenario of `layout-choice` on a folder of its own,
which frees each name at the next it hands,
and the platform SHALL open the keymap with the core's answer, comparing no names itself.

#### Scenario: Every scenario pinned
- **WHEN** `mise run test` runs
- **THEN** the choice's suite prints an `ok` line for each of `layout-choice`'s scenarios but `Listings ended`,
  which the eight close together, and the sanitizers report nothing

#### Scenario: The platform follows
- **WHEN** `git grep -n -E 'layout_choice_first|layout_reader_read|strcmp' -- src/platform` runs
- **THEN** it prints one line of `app.c`, which hands the keymap's opening the core's choice,
  and one of `layout_folder_card.c`, which hands the core's reader a file's fields
