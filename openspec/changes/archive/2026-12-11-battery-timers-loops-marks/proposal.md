# Proposal

## Why

At `49b3aee` one reading of the power service crosses to `app.c` as two messages:
two queues (`app.c:27-28`, `:209-214`), two callbacks differing in one field (`:170-184`),
both handed to `battery_alloc` (`battery.c:41-44`), which puts the opening reading as two (`:51-53`), and freed (`app.c:267-270`).
`screen.c` ends its three moments with three callbacks differing in one line (`:35-54`).
Eleven loops over an enum run in two styles, eight from the first enumerator by name, three from `0`,
and the tests' 46 by name;
`layout_vocabulary.c:101` starts at `TransportKeyArrowDown`, first only alphabetically (`transport_key.h:4`),
so a key written before it would drop out of parsing with no warning.
`#define LAYOUT_VOCABULARY_MARKS 9` (`layout_vocabulary.c:6`) restates the marks' rows by hand.
These are items 11–13 of the owner's cleanup of the C code before the layouts constructor,
next after item 10, `option-values-once`.

Decisions:

- **This change covers items 11, 12 and 13 whole,** one housekeeping change by the owner's call.
- **The battery keeps its reading on the event loop's thread and hands it whole to `app.c`,**
  through one queue of its own; the power thread only queues the event (`design.md`).
- **The screen's three timers share one callback,** which ends each moment whose timer has stopped.
- **Every loop over an enum runs from `0` to its `…MAX`,** and `openspec/config.yaml`'s Engineering states it as a rule,
  not from the first enumerator by name: `0` is every table's first index, whatever enumerator stands first.
- **The marks' table is sized by its rows and counted with `sizeof`,** not with Flipper's `COUNT_OF`:
  it is `furi`'s (`core_defines.h:55`), and the core includes no SDK header (`config.yaml`, Platform).
- **`app-build`'s `A table is as long as its enum` is MODIFIED:**
  its scenario `No table sized by its rows` expects nothing, yet prints seven lines at `49b3aee`,
  four after `option-values-once`: the widths of the arrows' plates, which no enum indexes;
  the requirement gains the rule for a list no enum indexes, and a scenario that pins it.
- **Relatively simple:** no behavior changes, the existing suites and two device observations check it;
  implemented on `feature/battery-timers-loops-marks` on Opus 5.5 at `high`,
  by the owner's call that every plan of this cleanup gets its own branch.
- **It builds on `option-values-once`,** which removes `options_file.c`'s and `view_options.c`'s unsized word tables
  and adds one test; it touches none of this change's lines.
- **It lands as `refactor: one battery and timer callback, enum loops from 0`.**

## What Changes

- `battery.c` owns one queue on the event loop, keeps the charge and the charging,
  and calls a `BatteryCallback` with both; `app.c` drops two queues and two callbacks for one callback.
- `screen.c`'s three timer callbacks become `screen_timer_callback`.
- The 54 loops over an enum by name start at `0`; `config.yaml` gains the rule.
- `layout_vocabulary_marks` is sized `[]`; `LAYOUT_VOCABULARY_MARKS` goes.
- `docs/internals/architecture.md` tells the battery's path anew.
- Nothing a user sees or presses changes.

## Capabilities

### New Capabilities

None.

### Modified Capabilities

- `app-build`: `A table is as long as its enum` states how a list no enum indexes is counted, and its scenario checks what it states.

## Impact

`openspec/config.yaml`;
`src/platform/battery.h`, `battery.c`, `app.c`, `screen.c`, `options_file.c`;
`src/core/layout_vocabulary.c`, `option_choice.c`;
`test/keymap_test.c`, `layout_builtin_test.c`, `layout_reader_test.c`, `layout_vocabulary_test.c`, `option_choice_test.c`;
`docs/internals/architecture.md`.
`src/ui/` stays as it is: its three loops already start at `0`.
