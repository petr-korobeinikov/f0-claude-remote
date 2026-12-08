# Design

## Context

See `proposal.md`, Why.
For how long the row says there is no next layout is the core's rule, in `feedback.c`,
which says how an action confirms itself (`docs/internals/architecture.md:43`) and gives `Sent:` its 3 s (`src/core/feedback.c:55-57`).
The UI draws the words from one field of the state.
Platform-specific code keeps the timer that clears it, as it keeps `Sent:`'s:
an event loop's timer exists only in the firmware (`src/platform/screen.c:10-11`).

| Fact | Where |
|---|---|
| 1. `app_perform` asks the choice, then has the screen confirm the cell, before any hand-over | `src/platform/app.c:99-105` |
| 2. One confirm sets the flash and the sent cell in one set, each timer started or stopped by its time | `src/platform/screen.c:104-112` |
| 3. The title row fits its words to 60 px from 3 px past the mark, x 12 under the main screen's 7 px marks | `src/ui/view.c:35`, `:50-55` |
| 4. `Sent:`'s label ends short of x 98, a column before the battery | `src/ui/view_main.c:18`; `openspec/specs/status-row/spec.md:64-69` |
| 5. `No next layout` is 73 px of `FontPrimary`, ink x 12..84 of rows 1..10 | `canvas-check/raster.py`, beside the repository, firmware 1.5.1's font |

## Goals / Non-Goals

**Goals:** the specs'.

**Non-Goals:** the two parts of item 4 still left; the voice screen's row, which reads the name alone.

## Decisions

- **`feedback_no_next_layout_ms(action, next)` takes the layout the choice answered,**
  not a third answer of `layout_choice_next`: the choice says which file, the feedback how a press confirms itself.
  A `switch` over `Action` answers 3000 for `ActionNextLayout` with `next` `NULL`, and 0 otherwise;
  `feedback_sent_ms` shares its `static const uint32_t feedback_row_ms = 3000`.
- **`ViewState` gains `bool no_next_layout`,** not the words, which are the UI's,
  nor an enum of the row's states in `sent`'s place, which would rewrite `view_main.c`'s label for one more state.
- **`screen_confirm` gains `no_next_layout_ms`, and `Screen` a third timer, `no_next_layout_timer`,**
  not `sent_timer` clearing both, whose name would then lie:
  the confirm sets the field from its time in the one set it makes (fact 2), so another cell's press ends it as it ends `Sent:`.
- **`view_draw_title_row` takes the width it fits to,** not a second drawing of the words in `view_main.c`:
  the row already draws the name and `Sent:` in that font at that place (fact 3).
  `view.c`'s main screen passes `view_no_next_layout_width`, 85, x 12..96 (fact 4), with `"No next layout"`, while `no_next_layout` is set;
  every other title keeps `view_title_width`.

`app_perform` hands the confirm `feedback_no_next_layout_ms(action, layout)`, the layout `layout_choice_next` answered (fact 1).
`app_alloc` opens the state with `.no_next_layout = false` beside `.flash` and `.sent`.
The architecture page's step after 7 adds the words to what `screen.c` shows for `feedback.c`'s time.

The tests: `feedback_test.c` gains `test_no_next_layout_is_said_for_3_s`, `test_a_move_says_nothing`
and `test_the_rest_never_say_it`, the last over `feedback_test_rest` and `ActionSend`,
with `NULL` and with a `static const Layout` of its own.
Test seams: the feedback's suite for the time;
the platform, with no host test: the build's types, the specs' greps, the walk's frames.

`layout-probe/walk.py`'s `switch` walk: the `alone` and `beside` scenarios expect, after each hold,
`read` with x 11..97 of rows 0..11 redrawn with the words by `raster.py` at (12, 9),
compared outside x 98..127 of rows 0..11, the battery's box;
the second hold a second after the first's frame;
then frames read until 3 s after the second hold, each with the words, and the next one `read`.

## Risks / Trade-offs

- A later action that both moves and is named leaves the words on the next layout → `host-tests`' `Moved` pins a move at none.
- Words reworded past 85 px would read cut → `view_fit_draw_str` keeps them short of x 98, and the walk's frames fail first.
