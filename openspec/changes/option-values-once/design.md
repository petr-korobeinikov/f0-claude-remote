# Design

## Context

See `proposal.md`, Why. The change lands in the core, `option_list` and a new header;
the UI and the platform follow, each in one table. Lines cite `ac203d3`.

| Fact | Where |
|---|---|
| 1. A list holds its options' entries by value, an array of `OptionMAX` | `option_list.h:7-10`, `:25` |
| 2. Both built-in lists write the same three entries | `option_list_builtin.c:8-14`, `:20-26` |
| 3. The choice reads an entry's count and opening value, nothing else does | `option_choice.c:37`, `:73` |
| 4. The board's words for `Vibration` and `Backlight`, unsized | `view_options.c:76-78` |
| 5. The file's words: `false`/`true` unsized, the looks' by `UnassignedLookMAX` | `options_file.c:34-40` |
| 6. `feedback_vibrates` and `display_light` take the value as a `bool` | `feedback.h:10`, `display.h:13`, `app.c:111`, `:149-150`, `:239-240` |
| 7. The suites' six lists, each with entries of its own | `option_choice_test.c:7-42`, `keymap_test.c:59-95` |

## Goals / Non-Goals

**Goals:** an option's values named once, as an enum of the core; every table over them sized by it; the built-in entries written once.

**Non-Goals:**

- The suites' `true` and `false` for a two-valued option's values (`option_choice_test.c:79-90`, `keymap_test.c:298-309`, …):
  they test the choice with lists of their own, where a value is an index; fact 7's entries keep their values.
- A host suite for `src/ui` or `src/platform`: both build for the device alone (`openspec/config.yaml`, Platform).

## Decisions

- **`src/core/option_toggle.h`,** its task: "Names the values of an option that is on or off".
  `typedef enum { OptionToggleOff, OptionToggleOn, OptionToggleMAX } OptionToggle;`, with one comment:
  Off comes first, so a value read as a `bool` is false off and true on, as fact 6's functions take it.
  One enum for both beat one per option: `Backlight` would clash with `backlight.h`'s type, and their values differ in words alone.
  Its role follows the SDK's `VariableItemList`, whose item holds a count of values and an index among them, the text set by the application
  ([`variable_item_list.h:49-58`, `:89-103`](https://github.com/flipperdevices/flipperzero-firmware/blob/1.5.1/applications/services/gui/modules/variable_item_list.h#L49-L103)).
- **Fact 6's signatures keep `bool`.** Taking `OptionToggle` would make each compare with `OptionToggleOn`,
  which `options-state`'s `By its name alone` grep, `(==|!=) Option`, refuses.
- **`OptionList.options` becomes `const OptionListEntry* options`,** a table of `OptionMAX` entries.
  It beat a pointer to the array, `const OptionListEntry (*options)[OptionMAX]`,
  which types the length but reads `(*list->options)[option]` at fact 3's two reads.
  Every table it points at is declared `[OptionMAX]`, as the config's rule on a table indexed by an enum asks,
  so an option a list leaves out reads zero, as it does now.
- **`option_list_builtin.c`** gains `option_list_builtin_options[OptionMAX]`, among the tables before the two lists, which name it:
  `Vibration` and `Backlight` `{.value_count = OptionToggleMAX, .opening_value = OptionToggleOn}`,
  `Unassigned` as now. Its `<stdbool.h>` goes.
- **The word tables:** `view_options_vibration_words[OptionToggleMAX]` `Off`, `On`, and `view_options_backlight_words` `Auto`, `On`;
  `options_file_bool_words` renamed `options_file_toggle_words[OptionToggleMAX]`, `false`, `true`, its comment kept;
  each filled by enumerator, `[OptionToggleOff] = …`, as `options_file_look_words` is.
  An extra row then stops the build, and a value added to the enum reads a null word, the config's accepted cost of such a table.
- **The suites' lists:** fact 7's `.options = {…}` becomes `.options = (const OptionListEntry[OptionMAX]){…}`,
  as `OPTION_LIST_ROWS` names its rows; the entries inside stay.
- **`option_list_builtin_test.c`:** the opening values read `OptionToggleOn` and `UnassignedLookDots` for `true` and `0`,
  the counts stay the spec's 2 and 3;
  one new test, `test_both_lists_share_one_table_of_options`, asserts `&…->options[OptionVibration]` is one address for both lists.
  Before the change it compiles and fails, two arrays at two addresses; taking an entry's address, not the arrays', keeps GCC's [`-Warray-compare`](https://gcc.gnu.org/onlinedocs/gcc/Warning-Options.html#index-Warray-compare), on in `-Wall`, out of it where `cc` is GCC.
- **The docs:** `architecture.md` gains `option_toggle.h`'s row after `unassigned_look.h`'s, with the task above.

**Test seams.** `option_list_builtin.h` for the shared table; `option_choice.h` with the suites' lists for the reads through the pointer.
The word tables have none: they render and store, and the build's `-Werror` with `[OptionToggleMAX]` is their check.

## Risks / Trade-offs

- A list's table shorter than `OptionMAX` is read past by `option_choice_alloc` → every table is declared `[OptionMAX]`; `mise run test` runs under AddressSanitizer.
- A reorder of `OptionToggle` inverts fact 6's `bool` silently → the header's comment says why the order holds.
