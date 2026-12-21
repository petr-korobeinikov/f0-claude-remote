# Design

## Context

The code already does what the specs say; see `proposal.md` for why they are written.
The plan rests on the code at `b418c11`,
on firmware 1.5.1's sources, where a half of a scenario is the firmware's,
and on what earlier changes saw on the device, kept in their archived tasks.

## Goals / Non-Goals

**Goals:** every scenario closed by a host test, a line of code, a source or a check seen on the device.

**Non-Goals:** new behavior, new tests, and what other specs hold:

| Rule | Spec |
| --- | --- |
| When a file is loaded, and a name two files share | `layout-composing` |
| Which tap or hold has the next layout for its action | `action-assigning` |
| A press made before a move | `button-pressing` |
| How a cell's label shows | `cell-labeling` |
| No vibration and no XP for a move | `action-confirming`, `xp-earning` |
| That the options list `Layout`, and under which layout | `option-changing` |
| The options' own lines in `options.txt` | `option-keeping` |
| The notice: which file it tells of, and that neither a move nor a kept file gone brings one | `mistake-finding`, change 10 |

## Decisions

- **The order of names is a requirement of its own**, over a clause in the launch's: moves go by it too.
- **`for a time` names no number**, over 3 s: the value is `feedback_row_ms`'s in `src/core/feedback.c`.
- **`Move` is for layouts alone**, over a longer phrase in every scenario; the cursor's moves are always told with the cursor.
- **No new device walk**, over repeating the checks: the host tests pin the choice, and the walks below saw the card and the screen.

### Terms

They go into `docs/domain.md`, under Assignments:

| Term | After | Definition |
| --- | --- | --- |
| Layout folder | Layout file | The folder on the device's SD card that holds the layout files. |
| Move | Layout in use | A change of the layout in use while the app runs. |
| Kept file | Move | The layout file whose name the SD card keeps from one launch to the next. |

### What closes each scenario

No rule moves: the order, the choice and the words' time are the core's, in `src/core/layout_choice.c` and `feedback.c`.
The folder, `options.txt` and the timer are platform-specific code, since only the firmware's calls reach them;
the seam is `LayoutFolder`, which the host tests fake.

Tests marked `c` are in `test/layout_choice_test.c`, `f` in `test/feedback_test.c`, `k` in `test/keymap_test.c`.
The walks on the device, each with its task:
`card` is [layout-from-the-card](https://github.com/petr-korobeinikov/f0-claude-remote/blob/e8c5645f0b786e29987d6fcad5a293f8b7dc0609/openspec/changes/archive/2026-12-07-layout-from-the-card/tasks.md),
`name` [layout-name-in-the-status-row](https://github.com/petr-korobeinikov/f0-claude-remote/blob/e8c5645f0b786e29987d6fcad5a293f8b7dc0609/openspec/changes/archive/2026-12-07-layout-name-in-the-status-row/tasks.md),
`notice` [layout-error-at-launch](https://github.com/petr-korobeinikov/f0-claude-remote/blob/e8c5645f0b786e29987d6fcad5a293f8b7dc0609/openspec/changes/archive/2026-12-07-layout-error-at-launch/tasks.md),
`several` [several-layouts](https://github.com/petr-korobeinikov/f0-claude-remote/blob/e8c5645f0b786e29987d6fcad5a293f8b7dc0609/openspec/changes/archive/2026-12-08-several-layouts/tasks.md),
`none` [no-next-layout](https://github.com/petr-korobeinikov/f0-claude-remote/blob/e8c5645f0b786e29987d6fcad5a293f8b7dc0609/openspec/changes/archive/2026-12-08-no-next-layout/tasks.md),
`kept` [layout-across-launches](https://github.com/petr-korobeinikov/f0-claude-remote/blob/e8c5645f0b786e29987d6fcad5a293f8b7dc0609/openspec/changes/archive/2026-12-08-layout-across-launches/tasks.md),
`row` [options-layout-row](https://github.com/petr-korobeinikov/f0-claude-remote/blob/e8c5645f0b786e29987d6fcad5a293f8b7dc0609/openspec/changes/archive/2026-12-08-options-layout-row/tasks.md).

| Scenario | Closed by |
| --- | --- |
| `On the card` | `layout_folder_card.c:21`, `:43-69`; `layout_choice.c:26-52`; card 3.1 |
| `Passed over` | c `test_a_hidden_file`; `layout_folder_card.c:53-69` |
| `Changed during a run` | `app.c:116`, `:209`, the two reads; `layout_choice.c:91-130`; c `test_any_other_action`, `test_no_other_layout`, `test_the_file_in_use_renamed` |
| `By name` | c `test_the_first_by_name`, `test_the_order_of_names`; `layout_folder_card.c:53-69` for the names |
| `The kept file` | c `test_the_kept_file`; kept 3.1 |
| `No kept file` | c `test_the_first_by_name`, `test_a_rejected_file`; `options_file.c:55-65`, `:138-150` |
| `The kept file gone or not loaded` | c `test_the_kept_file_gone`, `test_the_kept_file_rejected`; kept 3.1 |
| `No file loaded` | c `test_no_file`; card 3.1 |
| `Kept` | `app.c:125-129`, within the press's own event; kept 3.1 |
| `Opened with another file` | `options_file.c:72-75`, `:138-150`; kept 3.1, the file gone and back |
| `Not written` | `options_file.c:152-156`; `app.c:125-129` |
| `Next and round` | c `test_the_next_by_name`, `test_next_from_the_kept_file`; k `test_right_tap_on_the_layout_row_asks_for_the_next_layout`; several 5.1 |
| `Previous` | c `test_the_one_before_by_name`, `test_both_ways`; k `test_left_tap_on_the_layout_row_asks_for_the_layout_before`; row 4.1 |
| `A file not loaded` | c `test_a_rejected_file_passed_over`, `test_a_rejected_file_passed_over_before`; `layout_folder_card.c:16-18`, `:76-85` |
| `The file in use renamed or removed` | c `test_the_file_in_use_renamed`; `layout_choice.c:117-130` |
| `Moved` | k `test_layout_set_is_the_one_answered`; `app.c:114-129`; `screen.c:121-135`; several 5.1 |
| `Nothing else` | `actions.c:34-38`; k `test_layout_set_is_the_one_answered` and the `Layout` row's two, with a link and with none; row 4.1 |
| `None to move to` | c `test_no_other_layout`, `test_no_layout_before`; f `test_no_next_layout_is_said_for_3_s`, `test_the_rest_never_say_it`; `layout_folder_card.c:43-57`; `screen.c:56-63`, `:121-135`; none 3.1 |
| `From the options` | `view.c:33-41`, `:84-91`; row 4.1 |
| `Named` | `layout_reader.c:216-223`; `view.c:39`, `:64`, `:93`; `view_options.c:144-160`; name 3.2, notice 3.1, row 4.1 |
| `A long name` | `view_layout_name.c:3-5`; `view_status_row.c:36-38`; name 3.1, 3.2, row 4.1 |

## Risks / Trade-offs

- [The app does not check that a file's name is ASCII] → the guide will say that names are ASCII.
- [`Not written` and the layout folder gone during a run were never seen on the device] → each rests on one path of the code, cited above.
