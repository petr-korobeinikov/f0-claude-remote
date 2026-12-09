# Proposal

## Why

This change covers the option `Unassigned` whole, the last part of its item that `unassigned-fill` queued
(`openspec/changes/archive/2026-12-08-unassigned-fill/proposal.md:23-25`):
a tread plate and a cross beside the dots, the value shown as its picture, its line in `options.txt`,
and the row under `Layout`, which makes a file's list four rows and puts `options-scroll`'s window to use.
Today every unassigned half shows dots (`src/ui/view_unassigned.c:1-46`), and an option holds a `bool` on the card
(`src/platform/options_file.h:13-15`), with no third value.
The owner chose the three on 2026-12-04 and the rows on 2026-12-05, on the canvas at `1796452723-5070`:
`D_layout_fill_{dots,tread,cross}`, `E_options_layout*`, `E_options_unassigned_{dots,tread,cross}` and `noteE`.
It comes now that the scroll has landed (`b941600`).

Decisions:

- **One change, the item whole:** measured, the artifacts keep their budgets,
  and no part shows alone: an option no screen follows, or a picture no option picks.
- **The values are a core enum, `UnassignedLook`, whose `UnassignedLookMAX` is the option's count of values,**
  not a 3 in the list and a table of three in the view, kept in step by hand.
- **`Unassigned` is the last `Option`,** so `options.txt` adds its line after Backlight's;
  the rows' order is the list's, `Layout`, `Unassigned`, `Vibration`, `Backlight`.
- **Both built-in lists give `Unassigned` three values, opening on Dots; the file's list alone shows its row,**
  the owner's call of 2026-12-05 (`noteE`): the built-in layout leaves no half unassigned.
- **`options.txt` writes each value as its option's word: `true` or `false` as now, `Dots`, `Tread` or `Cross` for Unassigned,**
  not an index for Unassigned beside the bools, two ways of reading one file.
  A word the option does not hold gives its default, where any but `true` read as `false` before
  (`openspec/changes/archive/2026-11-14-options-across-launches/design.md:15`).
- **Tread and Cross take `D_Main`'s halves,** as the dots do, not the fitted plates the boards draw:
  that is the plates' change, the queue's next.
- **A cross stands at its half's middle, but OK's at the board's two points,** not at the middle of OK's box,
  which lies on the diagonal (`canvas-check/fills.py:98-99`, beside the repository).
- **The preview is the main screen's own drawing, at true size, in a half 1 px inside its frame,** not a picture of its own.
- **No press is the owner's:** files go over the console, presses and frames over RPC (`design.md`).
- **Complex, so implemented on `feature/unassigned-option`:**
  a value past two crosses the core, the card's file and the view, with two new pictures.
- **It builds on `develop` alone:** `openspec list` shows no queued plan.
- **It lands as `feat(options): choose how an unassigned half looks`.**

## What Changes

- The options under a file's layout show `Unassigned` under `Layout`, its value a preview: Dots, Tread or Cross.
- An unassigned half on the main screen shows the look chosen; Dots until changed.
- `options.txt` keeps the choice on a line `Unassigned:`.
- Four rows under a file's layout, three shown, scroll.
- The guide tells of the option.

## Capabilities

### New Capabilities

- `unassigned-look`: an unassigned half under Tread and under Cross.

### Modified Capabilities

- `options`: the option `Unassigned` and its preview; Left and Right step among an option's values.
- `options-layout-row`: `Unassigned` follows `Layout`, four rows in all.
- `options-list`: the built-in lists hold Unassigned's three values, and a file's its row.
- `options-state`: a value stepped either way, and one past two taken from the card.
- `options-file`: the `Unassigned:` line, and each value written as its word.
- `main-screen`: the dots show while Unassigned is Dots.
- `user-guide`: the layouts page tells of the option.

## Impact

New: `src/core/unassigned_look.h`.
Changed: `src/core/option.h`, `option_list_builtin.c`, `keymap.h`, `keymap.c`;
`src/ui/view_unassigned.h` and `.c`, `view_plate.h` and `.c`, `view_main.c`, `view_options.c`;
`src/platform/options_file.h` and `.c`, `app.c`;
`test/option_list_builtin_test.c`, `keymap_test.c`;
`docs/guide/layouts.md`, `using-the-remote.md`, `docs/internals/architecture.md`.
The reader, the choice, `asset/`, `README.md` and the screenshots stay as they are.
