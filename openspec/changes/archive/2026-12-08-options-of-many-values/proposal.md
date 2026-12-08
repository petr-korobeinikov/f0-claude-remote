# Proposal

## Why

This change covers a part of its item:
an option of more than two values, and the cursor's step over as many rows as a list gives,
as `unassigned-fill` queued them (`openspec/changes/archive/2026-12-08-unassigned-fill/proposal.md:21-22`).
The scroll stays for its own plan:
drafted whole, the design ran to 941 words against the 880 `openspec/config.yaml:48-51` passes, and the tasks to 675 against 660.
No option of the remote uses the new reach yet:
each scenario closes on a host suite, the keymap's with lists of its own, or on a grep, and every frame stays.
The layouts queue's next rows, `Layout` and `Unassigned`, of Dots, Tread and Cross
(canvas `1796452723-5070`, `E_options_layout`, `E_options_unassigned_*`), make four rows and bring a value among three,
yet an option is a `bool` (`src/core/keymap.c:19`), its cursor moves by a table of two rows (`:35-38`),
and a row is drawn at a top its option fixes, as `On` or one other word (`src/ui/view_options.c:13-16`, `:29-30`):
`options-backlight` left a third of either out (`openspec/changes/archive/2026-11-15-options-backlight/design.md:22`).
It comes now that `several-layouts` has landed (`db7bd9f`), ahead of both rows.

Decisions:

- **The scroll stays whole,** not its scrollbar alone, as no board draws a scrolled list without one.
  Its plan, before the first list of four rows: the first row shown, moved only when the cursor leaves the rows shown,
  and the scrollbar, its thumb a rule of the core, as the battery's bar is
  (`openspec/changes/archive/2026-11-15-battery-in-the-status-row/design.md:31-33`).
- **`Unassigned` lands on this list, and `Layout` on its rows alone,** not on a value of the list's:
  `Layout`'s is a layout of the card's, shown by its name (`E_options_layout`'s note) and found by the choice
  (`src/core/layout_choice.h:18`): its plan says what such a row is.
- **A value steps round its option's values, the ends joined,** not stopping at them as the firmware's list does
  (`variable_item_list.c:247-277`, firmware 1.5.1): the owner's calls of 2026-12-04 and 2026-12-05,
  on the canvas in `E_options_vibration_on`'s note.
- **The cursor steps round the rows, the ends joined,** not stopping at them:
  it does so round two (`src/core/keymap.c:107-108`), as the firmware's list (`variable_item_list.c:185-226`).
- **The options become a list the keymap is handed,** not tables inside it:
  a suite builds one core source (`.mise/tasks/test:21-30`),
  so only a list of its own pins three values and four rows.
- **`options.txt` keeps its lines of `true` and `false`,** not a line for a value past two:
  its form is for the first such option's plan to choose, and no scenario of it could close here.
- **Nothing a user meets changes,** so `options`, `options-file`, `app-screen`, `user-guide`, the guide and the screenshots stand:
  of two rows or two values, the next is the other.
- **Complex, so implemented on `feature/options-of-many-values`:**
  the keymap's opening, its options' type and its cursor change across three layers, with a new unit of the core.
- **It builds on `develop` alone:** `openspec list` shows no queued plan.
- **It lands as `refactor(options): read the options from a list`,** not as a `feat`,
  which the Flipper Apps Catalog's changelog shows its readers (`.catalog/cliff.toml:32`).

## What Changes

- An option holds one of as many values as its list gives it, and Left and Right step round them.
- The options stand in as many rows as their list gives, in its order, and Up and Down step round them.
- The remote's own list, Vibration and Backlight, becomes a unit of the core.
- Every frame of the remote, `options.txt` and the buzz stay as they are.

## Capabilities

### New Capabilities

- `options-list`: the options as a list the keymap is handed, and a value's step round its option's.
- `options-rows`: the cursor's step round the list's rows.

### Modified Capabilities

- `options-state`: the keymap opens each option as its list does, and the platform follows the list.

## Impact

New: `src/core/option_list.h`, `option_list_builtin.h` and `.c`; `test/option_list_builtin_test.c`.
Changed: `src/core/keymap.h` and `keymap.c`; `src/ui/view_state.h` and `view_options.c`; `src/platform/app.c`;
`test/keymap_test.c`; `docs/internals/architecture.md`.
`option.h`, `feedback.c`, `display.c`, `options_file.c`, the guide, `README.md` and `asset/` stay as they are.
