# Design

## Context

See `proposal.md`, Why. This design stands on the tree `options-layout-row` leaves.
The rules land in the core: the keymap moves the first row shown with the cursor, and `scrollbar.c` places the thumb.
The UI draws the rows shown and the scrollbar by those answers.
Platform-specific code, `app.c` alone, copies the keymap's answer into the `ViewState`,
as it copies the cursor (`src/platform/app.c:72`): the state `screen.c` holds is the firmware's to lock.

| File | Its one task |
|---|---|
| `src/core/scrollbar.h`, `src/core/scrollbar.c` | Places a scrollbar's thumb on its track |
| `src/core/option_list.h` | Names what a list of options holds |
| `src/core/keymap.c` | Maps a button event, a link change or the wait's end to an action, given the mode, by its layout |
| `src/ui/view_options.c` | Draws the options board's controls |

| Fact, on `develop` | Where |
|---|---|
| 1. Each row is drawn 15 px under the one before, from top 16 | `src/ui/view_options.c:17-19`, `:43-57` |
| 2. Up and Down step the cursor round the rows by `keymap_steps` | `src/core/keymap.c:46-51`, `:121-122` |
| 3. The scrollbar is x 127: dots on every other row of y 16..58, a thumb `box (127, 16 + offset, 1, length)`, 32 px at y 16 or 27 for three rows of four | canvas `1796752014-f08c`, `E_options_layout`, `E_options_layout_scrolled` and their note |
| 4. The cursor's frame ends at x 125 | `src/ui/view_options.c:38` |
| 5. The battery's cells: a rule of the core, the view handing its count | `src/core/charge.c:6-11`, `src/ui/view_main.c:133` |

## Goals / Non-Goals

**Goals:** the specs'.

**Non-Goals:** `Unassigned`'s row, its fills and `options.txt`; a list of four rows on the device; Left and Right, which stay as they are.

No new type plays an SDK role: `ScrollbarThumb` is the core's data, as `charge_cells`' count is.

## Decisions

- **`option_list.h`'s `OptionList` gains `size_t shown_row_count`, written in each list beside `OPTION_LIST_ROWS`,** not inside the macro,
  which counts the rows it names: how many show is no count of them.
- **`scrollbar.h` declares `ScrollbarThumb { size_t offset; size_t length; }`
  and `ScrollbarThumb scrollbar_thumb(size_t first_shown_row, size_t row_count, size_t shown_row_count, size_t track_length)`,
  a length of 0 for none,** not a `bool` beside two out-parameters: one answer, and the view draws nothing on 0.
- **`keymap_move_cursor(keymap, row)` sets the cursor and the first row shown together, from the row the step answers,**
  not a step of the cursor followed by a pass that reads it back: one function writes both fields from one value.

`scrollbar.c`: with `row_count <= shown_row_count` the thumb is `{0, 0}`;
otherwise `length = track_length * shown_row_count / row_count`, raised to 1,
and `offset = (track_length - length) * first_shown_row / (row_count - shown_row_count)`.
Of fact 3: 43 · 3 / 4 = 32, and (43 − 32) · 1 / 1 = 11.

`keymap.c`: `struct Keymap` gains `first_shown_row`, 0 at `keymap_alloc`;
`keymap_tap_options`' Up and Down branch hands `keymap_move_cursor` the row `keymap_steps` answers.
`keymap_move_cursor` keeps the first row shown where the row lies inside the rows shown,
takes the row where it lies before them, and `row + 1 - shown_row_count` where it lies past them.
`keymap.h` declares `size_t keymap_first_shown_row(const Keymap* keymap)`.

`view_state.h`: `ViewState` gains `size_t first_shown_row`, which `app_follow_keymap` sets beside the cursor.

`view_options.c`: `view_options_draw` loops over `shown_row_count` slots from fact 1's top,
row `first_shown_row + slot`, stopping at `row_count`, and draws the cursor's frame in the cursor's slot.
`view_options_draw_scrollbar(canvas, thumb)` returns on a length of 0,
else draws fact 3's dots and thumb at `view_options_scrollbar_x`, 127, clear of fact 4's frame,
on `view_options_track_length`, 43, from `view_options_first_top`.

`option_list_builtin.c`: both lists `.shown_row_count = 3`, the slots fact 1 fits above y 59.

The tests, each a seam:

- `test/scrollbar_test.c`: `options-scroll`'s three thumb scenarios, a test each; red at the build, the unit missing.
- `test/keymap_test.c`: both lists `.shown_row_count = 3`;
  `test_the_rows_shown_follow_the_cursor` on the four-row list, then the two-row one,
  and `test_the_rows_shown_outlast_the_options`; red at the build, then at Down's third tap with the answer 0; 118 tests become 120.
- `test/option_list_builtin_test.c`: each list's rows test reads its `shown_row_count`; three tests stay.
- The UI and `app.c`: the build's types, the specs' greps, and `options-layout-row`'s walk `row` with `E_options_vibration_on`,
  each frame 0 cells from its board, as the view's loop changed under them.
- `docs/internals/architecture.md`: `scrollbar.h` and `.c` in the files' table, and the first row shown among what `app.c` writes.

## Risks / Trade-offs

- A four-row frame is first drawn by `Unassigned`'s plan → its device walk holds `E_options_layout*` against the view, and a slip there is that plan's.
- A list with `shown_row_count` 0 shows no row → `option_list_builtin_test.c` pins 3 in each built-in list, the only lists the platform hands.
