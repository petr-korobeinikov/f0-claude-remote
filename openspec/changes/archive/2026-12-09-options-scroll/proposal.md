# Proposal

## Why

This change covers a part of item 4's rest in the layouts queue: the options' scroll, which `options-of-many-values` left for a plan of its own,
before the first list of four rows (`openspec/changes/archive/2026-12-08-options-of-many-values/proposal.md:21-24`).
The board holds three rows, at tops 16, 31 and 46 (`src/ui/view_options.c:17-19`), and `view_options_draw` draws every row of its list,
so a fourth would stand at top 61, below the screen.
`Unassigned`, the next plan, makes four rows under a file's layout of the buttons:
`E_options_layout` and `E_options_layout_scrolled` (canvas `1796752014-f08c`) show three of them, a window the cursor moves,
and a scrollbar at x 127, its thumb 32 px for three rows of four, at y 16 or 27.
It comes now that `options-layout-row` gives a file's list its third row.

Decisions:

- **The scroll lands alone, before `Unassigned`,** not with it:
  the scroll beside an option of many values ran its design to 941 words against 880 (`options-of-many-values`' proposal, `:9`),
  and `Unassigned` brings more: two fills, their preview and an option of three values to `options.txt`.
- **The first row shown moves only when the cursor leaves the rows shown,** not with the cursor at every step:
  `E_options_layout`'s note and `options-of-many-values`' proposal (`:22`) settle it;
  round the ends, Down from the last row shows the first three, Up from the first the last three.
- **The keymap holds the first row shown, beside the cursor,** not the view, which renders the state it is handed and keeps none.
- **How many rows the options show at once is the list's, three in both built-in lists,** not a constant of the keymap and another of the view:
  the keymap and the view each read the list, so the number is written once.
- **The thumb is a rule of the core, a unit of its own,** as the battery's cells are (`src/core/charge.c:6-11`), not arithmetic in the view:
  its rounding and its least length need a suite.
- **The scrollbar is drawn by the board's calls,** not by the SDK's `elements_scrollbar_pos`,
  which draws 3 px wide and sizes the thumb by one element of all (`elements.h:51-75`, SDK 1.5.1), not by the rows shown.
- **Nothing a user meets changes:** no built-in list holds more than three rows,
  so every frame stands, and `E_options_layout*` close in `Unassigned`'s plan, which first draws four rows.
- **Relatively simple, so implemented on `develop`:** one field, one small unit and a window in the view.
- **It builds on the queued `options-layout-row`:** its rows and its three-row list are what this change scrolls;
  `drop-explore-and-archive` touches none of it.
- **It lands as `refactor(options): scroll a list longer than the screen`,** not as a `feat`:
  no frame changes, and `feat` reaches the Flipper Apps Catalog's changelog (`.catalog/cliff.toml:32`).

## What Changes

- The options show as many rows as their list says at once, from a first row shown that follows the cursor.
- A list longer than that draws a scrollbar, its thumb placed by the core.
- Both built-in lists show three rows; every frame stays.

## Capabilities

### New Capabilities

- `options-scroll`: which rows the options show, and where the scrollbar's thumb stands.

### Modified Capabilities

- `options-list`: the list holds how many rows show at once.

## Impact

New: `src/core/scrollbar.h`, `scrollbar.c`; `test/scrollbar_test.c`.
Changed: `src/core/option_list.h`, `option_list_builtin.c`, `keymap.h`, `keymap.c`; `src/ui/view_state.h`, `view_options.c`;
`src/platform/app.c`; `test/keymap_test.c`, `option_list_builtin_test.c`; `docs/internals/architecture.md`.
`options_file.c`, the guide, `README.md` and `asset/` stay as they are.
