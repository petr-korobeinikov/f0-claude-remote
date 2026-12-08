# Proposal

## Why

This change covers the last part of item 4 of the layouts queue, whole: the options' `Layout` row,
which `layout-across-launches` left for a plan of its own
(`openspec/changes/archive/2026-12-08-layout-across-launches/proposal.md:7-8`).
Today a layout of the buttons is chosen by the next layout's cell alone (`openspec/specs/layout-switch/spec.md:11-14`):
a file with no such cell traps the remote in its layout until the card changes,
while the owner's call of 2026-11-25 makes the options the second way to choose.
The options hold `Vibration` and `Backlight` (`src/core/option_list_builtin.c:5-12`), and a row is an `Option` (`src/core/option_list.h:14`),
a value the keymap keeps and `options.txt` writes as `true` or `false` (`src/platform/options_file.c:85-88`),
which a layout is not.
It comes now that `1923ba2` keeps the layout across launches, on the owner's calls of 2026-12-05:
the row first, shown only while a file gives the layout, its value the name, stepped by Left and Right, both ends joined.

Decisions:

- **Three rows, `Layout`, `Vibration` and `Backlight`, with no scroll,** as `E_options_three_layout` and `E_options_three_vibration`
  draw them (canvas `1796752014-f08c`), not `E_options_layout`'s four:
  the slots hold three (`src/ui/view_options.c:17-19`), and `Unassigned`, its plan next, brings the fourth row and the scroll.
- **Left opens the layout before by name, Right the next,** not both the next:
  the firmware's list steps a value back on Left (`variable_item_list.c:247-277`, firmware 1.5.1), as the options' other rows do.
- **The row answers the actions a cell would: the next layout's and a new one for the layout before,** not a step inside the options:
  a move then reads the card, writes `options.txt` and names the file as the cell's does, by one path in `app.c` (`:99-110`).
- **With no other layout the row stays, and the status row, back on the main screen within 3 s, reads `No next layout`,**
  not a timer kept apart for the options: the core times it by the action (`src/core/feedback.c:61-75`), and it is true.
- **Which rows the options show is the core's, by the file in use,** not chosen in `app.c`:
  the core names the file, empty for the fallback (`src/core/layout_choice.h:21-22`), and `app.c` compares nothing (`openspec/specs/host-tests/spec.md:457-460`).
- **Complex, so implemented on `feature/options-layout-row`:**
  a row kind across the options' list, the keymap, the view and a new action across the core.
- **It builds on `develop` alone:** the queued `drop-explore-and-archive` changes another `user-guide` requirement, so either order holds.
- **It lands as `feat(options): choose the layout from the options`.**

## What Changes

- With a layout from a file, the options open with `Layout`, its value the layout's name, cut as the status row cuts it.
- Right on that row opens the next layout, Left the one before, as the next layout's cell does; `options.txt` keeps it.
- With the built-in layout the options stay two rows.
- `docs/guide/layouts.md` and `using-the-remote.md` tell of the row.

## Capabilities

### New Capabilities

- `options-layout-row`: the options' `Layout` row, when it shows, what it reads, and what Left and Right on it do.
- `layout-choice-previous`: the core's choice of the layout before the one in use.

### Modified Capabilities

- `layout-choice`: the next file chosen for its action alone; the suite's count of tests.
- `options-list`: two built-in lists, chosen by the layout's file; a row that holds no option.
- `options-state`: a value changes on an option's row alone.
- `options`: the arrows step over more than two rows, and Left and Right on `Layout` move.
- `layout-folder`, `layout-across-launches`: the row reads and writes as the cell does.
- `status-row`: `No next layout` from the row too.
- `host-tests`: the no-next-layout time of both actions; the choice's suite pins `layout-choice-previous`.
- `user-guide`: the layouts' page names the row.

## Impact

Changed: `src/core/action.h`, `actions.c`, `deed.c`, `feedback.c`, `layout_choice.h` and `.c`, `keymap.c`,
`option_list.h`, `option_list_builtin.h` and `.c`; `src/ui/view_options.c`; `src/platform/app.c`;
their suites in `test/`; `docs/guide/layouts.md`, `using-the-remote.md`; `docs/internals/architecture.md`.
`options_file.c`, `screen.c`, the reader, the card's folder, `README.md` and `asset/` stay as they are.
