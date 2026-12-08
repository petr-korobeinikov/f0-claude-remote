# Design

## Context

See `proposal.md`, Why.
The rules land in the core: which rows the options show, what Left and Right answer on each, and which file comes before.
The UI draws the row it is handed by its kind.
Platform-specific code, `app.c` alone, hands the core's list to the keymap and follows the action as it follows the cell's:
the card and the view port exist only in the firmware.

| File | Its one task |
|---|---|
| `src/core/option_list.h` | Names what a list of options holds |
| `src/core/option_list_builtin.c` | Holds the built-in lists of options |
| `src/core/layout_choice.c` | Chooses which of the folder's layouts of the buttons the remote uses |
| `src/ui/view_options.c` | Draws the options board's controls |

| Fact | Where |
|---|---|
| 1. `options.txt` writes a line `true` or `false` for every `Option`, and `Layout:` the file's name | `src/platform/options_file.c:12-15`, `:81-88` |
| 2. A move already reads the card, hands the keymap the layout, writes the name and shows the board, for any action the choice answers | `src/platform/app.c:99-110` |
| 3. The pass finds the nearest name past another in either order | `src/core/layout_choice.c:14-45` |
| 4. The choice names the file in use, empty for the fallback | `src/core/layout_choice.h:21-22` |
| 5. The name is cut by `view_fit_str` to a width, centered on x 81, ◀ at x 38 | `src/ui/view_fit.h:7`; canvas `1796752014-f08c`, `E_options_three_layout` |

## Goals / Non-Goals

**Goals:** the specs'.

**Non-Goals:** `Unassigned` and the scroll, the next plans; a mark for the row's moves; `options.txt` beyond its `Layout:` line.

No new type plays an SDK role: `OptionListRow` and its kind are the core's data.

## Decisions

- **A row is an `OptionListRow`, a kind and an `Option`; the kinds `OptionListRowKindOption`, the zero, and `OptionListRowKindLayout`,**
  not `OptionLayout` in `Option`, which fact 1 would write as `Layout: true` over the name,
  nor a flag for a first row, which the keymap and the view would branch on by number.
- **The kind indexes a table in the keymap and one in the view,** not an `if` on it:
  `config.yaml`'s Engineering rule, an enum indexes tables and ends in `…MAX`.
- **Left and Right on the layout's row answer `ActionPreviousLayout` and `ActionNextLayout`,** not a call into the choice from the keymap:
  by fact 2 `app.c` then moves with no line of its own, and the keymap stays free of the card.
- **`layout_choice_next` answers both actions, one walk with the order handed in,** not a second walk:
  by fact 3 descending is the same walk, and the choice keeps its three names.
- **`option_list_builtin_for(name)` gives the list for the file in use,** not two lists `app.c` picks between, nor a list kept by the choice:
  fact 4 hands it the name, `app.c` compares nothing, and the choice knows no options.

`action.h`: `ActionPreviousLayout` after `ActionNextLayout`, named in every `switch`:
`actions.c` sends nothing, `deed.c` earns none, `feedback.c` neither buzzes nor flashes, and its no-next-layout time is the next's.

`option_list.h`: `OptionListRowKind` and `OptionListRow { kind; option; }`; `rows` a `const OptionListRow*`;
`OPTION_LIST_ROWS` takes rows, `{.option = OptionVibration}` or `{.kind = OptionListRowKindLayout}`.
`option_list_builtin.c`: two static lists, the file's with the layout's row first;
`option_list_builtin.h` declares `option_list_builtin_for(const char* layout_file)`, an empty name the built-in's.

`keymap.c`: `keymap_tap_options` answers an `Action`, which `ModeOptions` and `ModeOptionsNoLink` return;
Up and Down step the cursor as now; Left and Right call `keymap_row_taps[row.kind](keymap, key, row.option)`:
`keymap_tap_option` steps the value and answers `ActionNone`,
`keymap_tap_layout` answers `keymap_layout_steps[key]`, a table by `KeymapKey` of Left's and Right's actions.

`layout_choice.c`: `layout_choice_read_before(choice, end)` becomes `layout_choice_read_until(choice, order, end)`,
stopping where `order(nearest, end) >= 0`; `layout_choice_after_in_use(choice)` becomes `layout_choice_past_in_use(choice, order)`;
the `switch` hands `ActionNextLayout` ascending, `ActionPreviousLayout` descending.

`view_options.c`: `view_options_kinds[OptionListRowKindMAX]`, each a value's drawer and ◀'s x:
the option's draws `view_options_rows[option]` as now, ◀ at 80;
the layout's draws `Layout` and `state->layout->name` cut to `view_options_name_width` by `view_fit_str`,
centered on `view_options_name_center`, ◀ at 38 (fact 5).

`app.c`: `layout_choice_first`'s answer is held, then the keymap opens with it
and `option_list_builtin_for(layout_choice_in_use(app->layout_choice))`.

The tests, each a seam:

- `test/option_list_builtin_test.c`: the two values of each option in both lists, and each list's rows; two tests become three.
- `test/keymap_test.c`: its lists written as rows;
  `keymap_test_layout_option_list`, rows the layout's, Vibration, Backlight, under two tests,
  Right's and Left's answers with the link and with none; 116 tests become 118.
- `test/layout_choice_test.c`: `layout-choice-previous`' four scenarios on its folder's fake, which records the reads;
  red in `test_the_one_before_by_name`, which answers none; 20 tests become 24.
- `test/feedback_test.c`, `deed_test.c`, `actions_test.c`: the new action beside the next layout's in the tests that name it.
- The UI and `app.c`: the build's types, the specs' greps and the frames.
  `layout-probe/walk.py`, beside the repository, gains `row`:
  `options-layout-row`'s four device scenarios over RPC, `options.txt` saved and put back,
  each frame held to its board at `1796752014-f08c`, `E_options_vibration_on` among them.

## Risks / Trade-offs

- The layout's row shown under the built-in layout → `app.c` hands only `option_list_builtin_for`'s list, whose suite pins the empty name's.
- Right on the row with one layout, then Back within 3 s, reads `No next layout` → the specs state it as true, `status-row` included.
- `Unassigned` lands between the layout's row and Vibration → its plan writes the file's list and moves the boards to `E_options_layout*`.
