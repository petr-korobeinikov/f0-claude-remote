# Proposal

## Why

What each button's tap and hold does is a table inside the keymap,
`keymap_actions` (`src/core/keymap.c:20-27`), which nothing outside it can replace:
a keymap opens with no argument (`src/core/keymap.h:38`).
The owner's direction is layouts, each giving every button but Back a tap and a hold of its own
(`canvas-orders/2026-11-28-layouts.md`, beside the repository; the canvas's `D_layout_*` at `1795855564-893b`),
and on 2026-11-28 the owner asked for its first step, the built-in layout as data, to build on.
Whole, that step reaches every file that names an action, 13 of `src/` and `test/`
(`git grep -l -P 'Action[A-Z]\w+' -- src test`),
where a design's 800 words held 11 files twice (`view-state`, 879; `sent-in-the-status-row`, 853).

Decisions:

- **This change takes the actions alone, and comes first:**
  the buttons' layout becomes a unit of its own, which the keymap is handed.
  Keys, labels and the rest follow as changes of their own, each planned once the one before has landed,
  not one change over the design's budget.
- **The layout is handed to the keymap,** not kept in it behind an accessor:
  `mise run test` builds a suite from one core source (`.mise/tasks/test:28-30`),
  so the keymap reaches no other unit of the core, and a suite can hand it a layout of its own.
- **Back stays the keymap's in every layout:** its tap opens the options and its hold exits,
  not a row of the table, as today's `keymap.c:26`:
  layouts leave Back as it is (the order's line 3).
- **Voice still ends on OK's release (`keymap.c:116`),** not on the release of the button that started it:
  the built-in layout holds voice on OK's hold, and both voice boards say `OK` (`src/ui/view.c:48`, `:108`).
- **Complex, so implemented on `feature/actions-from-the-layout`:**
  the keymap's opening changes its contract, the core gains a unit and a suite,
  the keymap's suite opens 31 keymaps anew, and `app.c` is rewired with no host test.
- **It builds on `develop` alone:** `openspec list` shows no queued plan.
- **It lands as `refactor(keymap): read the actions from a layout`.**

## What Changes

- The core names a layout of the buttons: an action for the tap and for the hold of each.
- The built-in layout, the table's ten cells of five buttons, becomes a unit of the core with a suite of its own.
- A keymap opens with a layout and answers a tap or hold on the main screen from it;
  Back's tap and hold stay its own.
- `app.c` hands the keymap the built-in layout, and the architecture page follows.
- Every button acts as before: no board, key, buzz, flash or deed changes.

## Capabilities

### New Capabilities

None.

### Modified Capabilities

- `host-tests`: the keymap reads each button's action from a layout it is handed,
  the built-in one pinned by a suite of its own.

## Impact

`src/core/keymap_key.h`, `layout.h`, `layout_builtin.h` and `layout_builtin.c`, new, with `test/layout_builtin_test.c`;
`src/core/keymap.h` and `keymap.c`, with `test/keymap_test.c`;
`src/platform/app.c`; `docs/internals/architecture.md`.
`action.h`, `actions.c`, `feedback.c`, `deed.c`, the transport, the UI, `screen.c`, `README.md`,
the rest of `docs/` and `.catalog/` stay as they are.
