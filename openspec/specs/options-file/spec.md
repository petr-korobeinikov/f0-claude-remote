# options-file Specification

## Purpose
Keeps the options' values in a file on the SD card,
so the application opens with them at the next launch.

## Requirements

### Requirement: The options are kept on the SD card
A change of an option or a move to another layout SHALL be written at once
to `apps_data/f0_claude_remote/options.txt` on the SD card,
as text: the file's type, its version, a line `Layout:` naming the file moved to last, once there is one,
and a line for each option, its value a word.
No other event SHALL write the file.
The application SHALL open with the options a file of this type and version gives, and every other by default.
A file that cannot be written SHALL change nothing else.

#### Scenario: Written
- **WHEN** Backlight is turned `Auto` on the options, then `On`
- **THEN** the file reads `Filetype: Claude Remote Options`, `Version: 1`, `Vibration: true`, `Backlight: false`
  and `Unassigned: Dots`, a line each, then the same with `Backlight: true`

#### Scenario: Unassigned's line
- **WHEN** a file gives the layout, and Unassigned is turned `Tread` on the options
- **THEN** the file's last line reads `Unassigned: Tread`

#### Scenario: Left at once
- **WHEN** an option is changed, and Back is held at once until the application ends
- **THEN** the file holds the new value, whole

#### Scenario: Nothing to write
- **WHEN** the application opens with no file, and the options are opened, the cursor moved, and the options closed
- **THEN** they show Vibration `On` and Backlight `On`, and there is still no file

#### Scenario: Another file
- **WHEN** the application opens on a file of another type or version, on one with a line for one option alone,
  or on one whose lines read `Vibration: yes` and `Backlight: false`
- **THEN** the options show every option at its default, Vibration and Backlight `On` and Unassigned `Dots`,
  but the one a line gives with a word of its option's, Backlight `Auto` in the last,
  and the next change writes the file whole

#### Scenario: Not written
- **WHEN** a folder stands in the file's place, and Vibration is changed
- **THEN** the options show the new value, and the next launch opens with Vibration `On`

#### Scenario: The layout's line
- **WHEN** Up is held once as in `layout-switch`'s `Next and round`, then Vibration is turned `Off` on the options
- **THEN** the file reads `Filetype: Claude Remote Options`, `Version: 1`, `Layout: 30-spec`, `Vibration: true`,
  `Backlight: true` and `Unassigned: Dots`, a line each, then the same with `Vibration: false`
