# Design

## Context

The code already does what the specs say; see `proposal.md` for why they are written.
The plan rests on the code at `e3c7680`,
on firmware 1.5.1's sources, where a half of a scenario is the firmware's,
and on what earlier changes saw on the device, kept in their archived tasks.

## Goals / Non-Goals

**Goals:** every scenario closed by a host test, a line of code, a source or a check seen on the device.

**Non-Goals:** new behavior, new tests, and what other specs hold:

| Rule | Spec |
| --- | --- |
| The options' mark of the link | `computer-connecting` |
| The options closed by the end of a wait | `link-awaiting` |
| A tap begun before the options opened, or before the link changed under them | `button-pressing` |
| Back's hold on the options | `app-exiting` |
| What `Vibration` and `Backlight` do, and no vibration on the options | `action-confirming` and `display-lighting`, change 6 |
| What `Unassigned` does on the main screen | `cell-labeling`, change 7 |
| The kept layout's line in `options.txt` | `layout-choosing`, change 9 |
| What `Layout`'s row reads, and what Left and Right do on it | `layout-switching`, change 9 |

## Decisions

- **No device walk**, over repeating the checks: the steps are pinned by host tests, and the file's code is the one `look` saw, save for names and order; since `launches` and `table` a value became a word, and the file is opened and written the same way.
- **The values and their first ones stand in the spec**, over pointing at `src/core/option_list_builtin.c`: they are what the user picks from, and a new one is a new behavior.
- **The number of rows that show, the scrollbar's length and the file's lines stay out**: the first two are look, and the file is the app's own, so only its name and what it keeps are observed.
- **`The launch after` has a scenario of its own**, over a clause of `Not written`: it is seen in another run.

### Terms

Both go into `docs/domain.md`, under Screens, after Option:

| Term | Definition |
| --- | --- |
| Row | A line of the options: an option with its value, or the layout in use with its name. |
| Cursor | The pointer to one row of the options. |

`button-pressing`'s `The same screen` then reads "the status row's text or the cursor's row"
for "the status row's text or the option the user is on".

### What closes each scenario

No rule moves: which rows there are, what a tap does on them and what stays are the core's,
in `src/core/keymap.c`, `option_choice.c` and `option_list_builtin.c` beside it,
and the host tests reach them through `Keymap`, `OptionChoice` and `option_list_builtin_for`.
The file is platform-specific code, `src/platform/options_file.c`,
since only the firmware's calls reach the card; the seam is an option's value.

Tests marked `k` are in `test/keymap_test.c`, `c` in `test/option_choice_test.c`,
`l` in `test/option_list_builtin_test.c`, `s` in `test/scrollbar_test.c`.
`launches` is [options-across-launches](https://github.com/petr-korobeinikov/f0-claude-remote/blob/v0.4/openspec/changes/archive/2026-11-14-options-across-launches/tasks.md),
`table` [options-table](https://github.com/petr-korobeinikov/f0-claude-remote/blob/v0.4/openspec/changes/archive/2026-11-15-options-table/tasks.md),
`look` [unassigned-option](https://github.com/petr-korobeinikov/f0-claude-remote/blob/e8c5645f0b786e29987d6fcad5a293f8b7dc0609/openspec/changes/archive/2026-12-09-unassigned-option/tasks.md),
each with its task;
[`flipper_format.c`](https://github.com/flipperdevices/flipperzero-firmware/blob/1.5.1/lib/flipper_format/flipper_format.c)
and [`flipper_format_stream.c`](https://github.com/flipperdevices/flipperzero-firmware/blob/1.5.1/lib/flipper_format/flipper_format_stream.c) are firmware 1.5.1's.

| Scenario | Closed by |
| --- | --- |
| `Opened` | k `test_tap_on_back_opens_the_options`; `view_options.c:122-132` |
| `Closed` | k `test_tap_on_back_closes_the_options` |
| `From another screen` | k `test_tap_on_back_opens_nothing_elsewhere`, `test_notice_acts_only_on_held_back` |
| `The built-in layout in use` | l `test_the_builtin_layout_rows_are_vibration_then_backlight` |
| `A layout file in use` | l `test_a_file_rows_are_layout_unassigned_vibration_then_backlight`; `app.c:214-215` |
| `More rows than show` | c `test_the_rows_shown_follow_the_cursor`; s `test_three_rows_shown_of_four_place_a_thumb`, `test_a_list_that_fits_places_none` |
| `The first opening` | c `test_fresh_choice_has_the_cursor_on_vibration`; k `test_nothing_else_moves_the_cursor` |
| `Round the ends` | c `test_up_or_down_tap_steps_round_the_rows`; k `test_up_or_down_tap_on_the_options_moves_the_cursor` |
| `A value` | c `test_right_tap_steps_round_the_option_values`, `test_left_tap_steps_round_the_option_values_back`, `test_side_tap_steps_the_option_its_row_names`; k `test_side_tap_on_the_options_switches_the_option_under_the_cursor`; l `test_each_option_holds_its_values_and_opening`; `view_options.c:75-119` |
| `Every other gesture` | k `test_options_act_only_on_held_back`, `test_nothing_else_switches_an_option`, `test_nothing_else_moves_the_cursor` |
| `Closed and opened again` | k `test_every_option_outlasts_the_options`, `test_cursor_outlasts_the_options`, `test_the_rows_shown_outlast_the_options`; `option_choice.c:56-66`, the one place the rows move |
| `The link changes under the options` | k `test_link_moves_the_mode_under_the_options`, `test_the_rows_shown_outlast_the_options`, and the two taps' tests above, each with a link and with none |
| `Changed` | `app.c:141-144` writes within the tap's event, before the hold's; launches 2.2 |
| `Nothing changed` | `options_file.c:129-132`; launches 2.2 |
| `Written whole` | `flipper_format.c:94-97` empties the file, `options_file.c:67-86` writes each option's line; `app.c:86-91`; look 1.3 |
| `Opened again` | `app.c:214-228`; launches 2.2, table 3.1, look 1.3 |
| `No file, or not the app's` | `options_file.c:55-65`, `:102-125`; launches 2.2, 3.1 |
| `A line missing, or a word not its option's` | `options_file.c:111-118`; `flipper_format_stream.c:101-123` finds each line by its key; launches 3.1, look 1.3 |
| `Not written`, `The launch after` | `options_file.c:127-136` holds the value before the write, and nothing reads the write's outcome; `:152-156`, a move to another layout writes it too; launches 3.2 |

## Risks / Trade-offs

- [A write cut short leaves a file without some of its lines] → the next launch opens as `A line missing` says, and the next change writes the file whole.
- [The card was never pulled out in a check: the failed write seen was a folder in the file's place] → the app takes no other path for it, `options_file.c:70-71`.
