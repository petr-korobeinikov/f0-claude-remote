# Proposal

## Why

`.claude/rules/engineering.md` gives a file one screen of code and one task,
and the cleanup's earlier pass applied it to `src/` alone
(`view-main-seams`, `view-screens-own-files`, `layout-reader-vocabulary`, `keymap-options-cursor`).
At `74b35ae` three suites outgrow a screen:
`test/keymap_test.c` holds 2279 lines, 2020 of them not blank, and 112 tests;
`test/layout_reader_test.c` 1008, 899 and 42; `test/layout_choice_test.c` 710, 639 and 24;
every other file under `test/` is under 230 lines.
Read for seams, none of the three splits (`design.md`),
and of what suites repeat, one fixture is written twice: the three lists of options
that `keymap_test.c:59-95` and `option_choice_test.c:6-42` each hold, alike but for their names.
It is an item of the owner's cleanup of the C code.

Decisions:

- **This change covers the item whole:** each suite past a screen is decided, and the one repeat is written once.
- **No suite splits:** each pins one unit of the core, by the scenarios its specs assign its suite;
  a split by group of rules would move tests with no seam behind them,
  into files named for no `src/core` unit, which `copier-f0`'s runner needs (`design.md`).
- **The three lists become a double, `test/option_list_fake.h` and `.c`,**
  which both suites ask, as `app.c` asks `option_list_builtin.c`.
- **No spec changes: `.openspec.yaml` sets `skip_specs: true`.**
  No behavior moves, and `options-list`'s "lists of its own" reads a double as `host-tests`' "a folder of its own" does.
- **Relatively simple:** one double of three lists, two suites asking it, no test and no count changed;
  implemented on `feature/test-files-by-seam`, on Opus 5.5 at `high`,
  by the owner's call that every plan of this cleanup gets its own branch.
- **Rigor:** lite - no API, contract, migration or security in it.
- **Touches no term, actor or lasting decision.**
- **It builds on the queued `notice-from-the-app`, `label-width-once`, `plate-fit-sums-once`, `voice-key-hint-once`
  and `light-and-key-room-once`, in that order, and lands last.**
  Only `notice-from-the-app` meets a file here: it edits `keymap_test.c`'s notices and openings of a keymap, none of the lines this change writes.
  The counts here take its two tests and `plate-fit-sums-once`'s one.
- **It lands as `test(option-list): write the suites' lists once`.**

## What Changes

- New `test/option_list_fake.h` and `.c`: the three lists, each behind a function.
- `test/option_choice_test.c` and `test/keymap_test.c` drop their copies and ask the double.
- `docs/development/host-tests.md` names the double beside the other three.
- `keymap_test.c`, `layout_reader_test.c` and `layout_choice_test.c` keep every test in its file;
  the 261 `ok` lines stand, expected.

## Capabilities

### New Capabilities

None.

### Modified Capabilities

None: the change sets `skip_specs: true`.

## Impact

New: `test/option_list_fake.h`, `test/option_list_fake.c`.
Changed: `test/keymap_test.c`, `test/option_choice_test.c`, `docs/development/host-tests.md`.
`src/`, the runner `.mise/tasks/test` and every other suite stay as they are.
