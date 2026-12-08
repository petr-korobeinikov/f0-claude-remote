# Design

## Context

See `proposal.md`, Why.
The rules land in the core: the list is its data, and the keymap steps the values and the cursor.
The UI draws the rows it is handed.
Platform-specific code, `app.c` alone, hands the list over and copies the keymap's answers into the screen's state:
the view port exists only in the firmware.

| File | Its one task |
|---|---|
| `src/core/option_list.h` | Names what a list of options holds |
| `src/core/option_list_builtin.h`, `.c` | Holds the built-in list of options |

| Fact | Where |
|---|---|
| 1. The buzz, the light and the options' file each take a `bool`, and the file answers one | `src/core/feedback.h:9`, `display.h:13`; `src/platform/options_file.h:13-15` |
| 2. clang-tidy passes an integer read as a `bool`, and stops a `size_t` read as an `int32_t` | `cppcoreguidelines/NarrowingConversionsCheck.cpp:428-436`, `:391-426`, LLVM 18.1.8 |
| 3. A table sized by its rows is refused; `KEY_SEQUENCE` builds a slice in a constant initializer | `openspec/specs/app-build/spec.md:134-136`; `src/core/key_sequence.h:12-18` |
| 4. The options' rows stand 15 px apart from y 16, a third at 46 | `src/ui/view_options.c:14-15`; canvas `1796452723-5070`, `E_options_layout` |

## Goals / Non-Goals

**Goals:** the specs', with every frame of the remote, `options.txt` and the buzz as `develop` has them.

**Non-Goals:** the scroll, `Layout`'s row and a wider `options.txt` (`proposal.md`);
a value drawn other than as `On` or its row's other word (`view_options.c:29-30`), which the first option of three values brings;
a list that changes while the remote runs.

## Decisions

- **`OptionList` holds `options[OptionMAX]`, each an `OptionListEntry` of `value_count` and `opening_value`, then `rows` and `row_count`,**
  not a count and an opening value in each row: an option's values are its own, whichever rows name it.
- **A row is an `Option` in `rows`, and the cursor a row's number,** not an `Option`, as `keymap_cursor` answers today:
  the canvas shows `Layout` and `Unassigned` only where the card gives a layout of the buttons, and first (`E_options_layout`'s note),
  so neither the rows nor their order are the enum's.
- **A value is a `size_t` below its option's `value_count`, an on-off option's being C's `false` and `true`,**
  not an enum of each option's words: by facts 1 and 2 its consumers take it uncast.
- **`keymap_set_option` keeps its `bool`,** not a `size_t` with a refusal no path reaches, which the plan that widens `options.txt` brings:
  by fact 1 the card hands nothing else, and a `bool` is a value of every option of two values or more.
- **`keymap_steps`, a table by `KeymapKey`, gives Down and Right `keymap_next`, and Up and Left `keymap_previous`, its OK and Back rows left empty,**
  not two arms more in `keymap_tap_options` (`src/core/keymap.c:104-112`):
  which way a key steps is data, as `view_voice_arrows` is (`src/ui/view.c:42-47`),
  and `keymap.c` still names OK once (`openspec/specs/host-tests/spec.md:385-387`).
- **`OPTION_LIST_ROWS(...)` builds `rows` with `row_count`,** not a named array beside its count: fact 3.
- **The built-in list is a unit of its own, `option_list_builtin.c`, with a suite,** not data in `app.c`:
  which value an option opens with is a rule, as the built-in layout's cells are (`src/core/layout_builtin.c`).

`keymap.h`: `keymap_alloc(layout, notice, option_list)`, `const OptionList* keymap_option_list(keymap)`,
and a `size_t` from `keymap_option(keymap, option)` and from `keymap_cursor(keymap)`.
`keymap.c` loses `keymap_other_options` and `keymap_tap_options`' comment:
`keymap_next(index, count)` and `keymap_previous(index, count)` step modulo `count`,
the cursor of `row_count`, and `options[rows[cursor]]` of its `value_count`.
The keymap opens each option with its `opening_value`, the cursor on row 0.

`ViewState` holds `const OptionList* option_list`, `size_t options[OptionMAX]` and `size_t cursor`,
each written by `app_follow_keymap`; `app.c` opens the keymap with `&option_list_builtin`.

`view_options.c` keeps its components, the plate, a row and the cursor: `ViewOptionsRow` loses `top`,
and the list's rows are drawn in turn, each from `view_options_rows[rows[i]]`,
the first at y 16 and each 15 px under the one before (fact 4), by a top kept as an `int32_t` (fact 2),
the cursor's frame with row `cursor`.

The tests, each a seam:

- `test/option_list_builtin_test.c`: `test_each_option_holds_two_values_and_opens_on`
  and `test_rows_are_vibration_then_backlight`.
- `test/keymap_test.c`: every opening hands `keymap_test_option_list`, shaped as the built-in one,
  under which the tests on the options stand, the cursor's asking for a row's number from task 3.1;
  six tests more, one for each scenario `tasks.md` gives them, on `keymap_test_long_option_list`, `Another list`'s,
  its rows Vibration, Vibration, Backlight, Backlight.
- The UI and `app.c` have no host test: the build's types, the specs' greps and the frames hold them.
  `options-probe/walk.py`, beside the repository, on `usb-probe/probe.py` and `canvas-check/check.py`,
  taps Back on `D_Main`, then Right, Left, Down, Right, Left, Down and Up over RPC,
  an arrow only on a frame under the options' plate, each frame held to its board at `1796452723-5070`:
  `E_options_vibration_on`, `_off`, `_on`, `E_options_backlight_on`, `_auto`, `_on`,
  then `E_options_vibration_on` and `E_options_backlight_on`.

## Risks / Trade-offs

- A list that gives an option no value, or holds no row, divides by zero at a step → the built-in list's suite pins two of each.
- A list of four rows draws its fourth below the screen → the scroll's plan lands before the first such list (`proposal.md`).
- The first option of three values is written as `true` and drawn as `On` → the Non-Goals name both for its plan.
