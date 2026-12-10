# Proposal

## Why

At `ac203d3` an option's values are written in four places that nothing ties together:
their count and opening value twice, once in each built-in list (`option_list_builtin.c:10-13`, `:22-25`),
`Vibration` and `Backlight` opening with `true` stored into a `size_t`;
the words the options board shows (`view_options.c:76-78`), arrays sized by their own rows;
and the words `options.txt` holds (`options_file.c:34-40`), the two-valued ones sized the same way.
A value added to an option's count reads `words[value]` past both arrays,
and no host suite builds `src/ui` or `src/platform` to catch it.
It is item 10 of the owner's cleanup of the C code before the layouts constructor, next after item 9, which closed at `ac203d3`.

Decisions:

- **This change covers item 10 whole.**
- **Each option's values are one enum of the core,** and every table over them takes its length from its `…MAX`:
  `Unassigned` keeps `UnassignedLook`; `Vibration` and `Backlight` share a new `OptionToggle`, `Off` and `On` (`design.md`).
- **The built-in lists share one table of options;** a list points at it, so the host suite pins that both read one.
- **The values stay a `size_t` in the choice and the screen's state,**
  as `options-state`'s `The platform follows the options` has every unit reach an option through one call by its name;
  the two casts to `UnassignedLook` (`view_main.c:329`, `view_options.c:102`) are that seam and stay.
- **No spec delta: `.openspec.yaml` sets `skip_specs: true`.**
  `options-list`'s `The built-in list` still reads two values opening with `On` and three opening with Dots,
  and the greps of `options-state`, `options-file` and `options-list` print what they print now.
- **Relatively simple:** one new header, one field's type, four tables and the suites' lists;
  implemented on `feature/option-values-once`, by the owner's call that every plan of this cleanup gets its own branch.
- **It builds on `develop` alone.**
- **It lands as `refactor(options): define an option's values once`.**

## What Changes

- New `src/core/option_toggle.h`: `OptionToggle`, `OptionToggleOff`, `OptionToggleOn`, `OptionToggleMAX`.
- `OptionList.options` points at a table of `OptionMAX` entries; `option_list_builtin.c` holds one, which both lists name.
- The options board's and `options.txt`'s word tables are sized by `OptionToggleMAX` and filled by enumerator.
- `option_list_builtin_test.c` gains a test that both lists share the table; the suites' own lists point at tables of their own.
- Nothing a user sees, presses or finds in `options.txt` changes.

## Capabilities

### New Capabilities

None.

### Modified Capabilities

None: the change sets `skip_specs: true`.

## Impact

Changed: new `src/core/option_toggle.h`; `src/core/option_list.h`, `option_list_builtin.c`;
`src/ui/view_options.c`; `src/platform/options_file.c`;
`test/option_list_builtin_test.c`, `test/option_choice_test.c`, `test/keymap_test.c`;
`docs/internals/architecture.md`, which names every file of `src/`.
