# Proposal

## Why

`src/core/keymap.c` holds 339 non-blank lines at `fc61f45` and two tasks:
it maps an event to an action, and it steps the options' cursor and values,
which nothing of the mapping reads (`keymap.c:10-13`, `:27-29`, `:46-64`, `:137-182`).
Five functions of `keymap.h` exist only to pass those values to and from `app.c` (`keymap.h:47`, `:69-75`).
`openspec/config.yaml`'s Engineering asks one file, one screen, one task, stated with no "and".
It is item 9 of the owner's cleanup of the C code, planned now by the owner's call as one of four parallel plans.

Decisions:

- **This change covers item 9's part for `keymap.c`;** `view_main.c`, `view.c` and `layout_reader.c` are the sibling plans'.
- **One seam:** the options' cursor and values become `OptionChoice`, a core unit `app.c` owns and the keymap borrows (`design.md`).
  It meets the one task; `keymap.c` keeps about 270 lines of it, and the wait, its next seam, is named in `design.md`'s Non-Goals for a plan of its own.
- **Nothing a user sees or does changes:** 11 of `keymap_test.c`'s tests move to `test/option_choice_test.c`, rewritten on the unit's calls, one is added,
  and every other keeps what its assertions mean.
- **The suites already link every core unit,** by `layout-reader-vocabulary`, which `keymap.c`'s call into the choice needs.
- **The specs follow the move,** per the owner's rule that they follow every rename:
  the options' values are held by the choice, its suite pins them, and the platform's greps name its functions.
  `options-state`'s requirement on the card's values moves to `options-file`, as `options-state` would pass its budget otherwise.
- **Complex:** a new core unit and the keymap's interface; most of `keymap_test.c`'s 122 tests open the choice they hand the keymap.
  Implemented on `feature/keymap-options-cursor`, as the owner's call puts every plan of this cleanup on its own branch.
- **It builds on `layout-reader-vocabulary`,** queued before it for its test runner, and lands last of item 9's four plans.
- **It lands as `refactor(keymap): split off the options' choice`.**

## What Changes

- New `src/core/option_choice.h` and `.c`: the options' list, values, cursor and first row shown, stepped by an arrow's tap.
- `keymap.h` drops `keymap_set_option`, `keymap_option_list`, `keymap_option`, `keymap_cursor`, `keymap_first_shown_row`;
  `keymap_alloc` takes the choice in place of the list.
- `app.c` opens the choice, hands it the card's values and the keymap, and reads it.
- New `test/option_choice_test.c`; `test/keymap_test.c` opens a choice for each keymap.
- `docs/internals/architecture.md` follows.

## Capabilities

### New Capabilities

None.

### Modified Capabilities

- `options-state`: the choice holds the values; the platform's grep names it; the card's values move out.
- `options-file`: takes `options-state`'s requirement on the card's values, the choice taking them.
- `options-list`: the choice is handed the list, its requirement renamed `The options come from a list`; its suite pins it.
- `options-scroll`: the choice's suite and the keymap's pin the rows shown; the platform's grep names the choice.
- `options-rows`: the choice's suite pins the cursor's steps.
- `layout-switch-state`: the options' choice, no longer the keymap's, stands through a move.

## Impact

Changed: `src/core/keymap.h`, `keymap.c`; new `src/core/option_choice.h`, `option_choice.c`; `src/platform/app.c`;
`test/keymap_test.c`, new `test/option_choice_test.c`;
`docs/internals/architecture.md`;
`openspec/specs/options-list/spec.md`'s Purpose, which names the keymap.
