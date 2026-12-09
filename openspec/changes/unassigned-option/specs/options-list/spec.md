## MODIFIED Requirements

### Requirement: The keymap reads the options from a list
What the options are SHALL be data: a list, handed to the keymap at its opening,
with each option's count of values and the value it opens with, the rows in order, each an option or the layout,
and how many show at once.
The built-in lists, for the built-in layout and a file's, SHALL be a unit of `src/core/` with a suite, which pins them.
The keymap's suite SHALL pin, with lists of its own, that it answers what its list gives,
and the platform SHALL hand it the core's list for the file in use.

#### Scenario: The built-in list
- **WHEN** the built-in lists' suite reads the list for the built-in layout and the one for a file's
- **THEN** Vibration and Backlight each hold two values and open with the second, their `On`,
  and Unassigned three, opening with the first, its Dots;
  the rows are Vibration, then Backlight, for the built-in layout,
  and Layout, Unassigned, Vibration, then Backlight for a file's,
  and each shows three rows at once

#### Scenario: Another list
- **WHEN** a keymap opens with a list unlike the built-in one:
  an option of three values that opens with the first, and one of four that opens with the third
- **THEN** the core answers each option at the value it opens with

#### Scenario: Its list answered
- **WHEN** a keymap opened with that list, of four rows, and one opened with a list shaped as the built-in one
  are asked for their lists
- **THEN** each answers the list it was handed, and the cursor on its first row

#### Scenario: The platform hands it over
- **WHEN** `git grep -n 'option_list_builtin' -- src/platform` runs
- **THEN** it prints two lines of `app.c`: the include, and the one that opens the keymap with it
