# Design

## Context

See `proposal.md`, Why.
Which file is next, what the press does besides the move and which presses a move forgets are the core's rules;
the UI draws the layout of the buttons it is handed, name and labels, as today (`src/ui/view.c:124-128`).
Platform-specific code keeps what exists only in the firmware:
the card's second reader, the lock a frame is drawn under and `app.c`'s hand-over.

| File | Its one task |
|---|---|
| `src/core/layout_choice.h`, `.c` | Chooses which of the folder's layouts of the buttons the remote uses |

| Fact | Where |
|---|---|
| 1. The draw callback reads the layout on the GUI thread, outside the mutex | `src/platform/screen.c:17-21`; documented: `gui/view_port.h:25-28` |
| 2. `view_port_update` waits 2 ticks for the lock the draw callback runs under, then logs a lockup | `gui/view_port.c:182-193`, `:202-220`, firmware 1.5.1 |
| 3. The firmware's locking model keeps its lock through the draw, and updates after the release | `gui/view.c:110-116`, `:135-142`; documented: `gui/view.h:87-90` |
| 4. A reader keeps 4096 bytes of text and 2048 keys | `src/core/layout_reader.c:10-13`, `:324-326` |
| 5. A suite links one core source | `.mise/tasks/test:21-30` |

## Goals / Non-Goals

**Goals:** the specs'.

**Non-Goals:** the three parts the proposal leaves; the options.

## Decisions

- **The card's folder keeps two readers, `kept` and `spare`: a read goes into `spare`, which a layout makes `kept`,**
  not one, whose read would rewrite the layout a frame is drawn from (fact 1),
  nor one with the frames held for the read, the GUI thread waiting at a lock for the card (fact 2),
  nor a reader of two layouts, the owner's call leaving it one:
  the layout in use stands while the next is tried, and every pointer into it stays good until the read after.
- **A frame is drawn under the screen's mutex, from the state itself,** not from a copy taken under it
  (`openspec/changes/archive/2026-11-15-view-state/design.md:32-36`):
  a state set then waits for the frame being drawn, so once it names the next layout no frame reads the one before;
  the firmware's own model, the update still after the release (facts 2 and 3).
- **`LayoutChoice` becomes an instance, `layout_choice_alloc(layout_folder)` and `_free`, with its three names,**
  not a name's buffer handed in by `app.c`, nor two allocated at each call (`src/core/layout_choice.c:28-29`):
  raw data stays behind the header, and a press allocates nothing.
- **`layout_choice_next(layout_choice, action)` takes the action,** not `app.c` naming `ActionNextLayout`:
  a `switch` in the core says which action moves, as `actions_perform` says which sends.
- **`app.c` hands the keymap the layout, by `keymap_set_layout`,** not the keymap asking the choice:
  by fact 5 its suite cannot link `layout_choice.c`.

`action.h` gains `ActionNextLayout`, which every `switch` over `Action` names:
`actions.c` and `deed.c` among the cases that do nothing, `feedback.c` among those that neither vibrate nor flash.
`layout_reader_take_action` gives the cell that action (`layout_reader.c:215-217`).
`keymap_set_layout(keymap, layout)` sets the layout, forgets the presses and answers no cell, `wait` left as answered.
`layout_choice_first(layout_choice, fallback, notice)` reads as today and keeps the name of the file it answers, empty for the fallback.
`layout_choice_next` copies that name to `tried`, takes `layout_choice_least_past` from it,
wraps once to the empty name, stops there at a name not before the one in use,
reads each candidate, keeps the name of the one that gives a layout, and answers `NULL` where none does.
`layout_folder.h`'s comment says a layout lives until the read after the next layout's,
and `layout_folder_card.c` swaps `kept` and `spare` at a layout.
`app.c` allocates the choice after the folder;
`app_perform` asks `layout_choice_next` after the buzz, has the screen confirm,
and on a layout hands it to the keymap and shows the keymap's state again, by `app_show_keymap`, which opens `app_settle` too.
The confirm precedes the hand-over: with no flash's time and none as sent, it ends `Sent:` and the flash, which name cells of the layout before.

The tests:

- `actions_test.c` gains `test_the_next_layout_sends_nothing`;
  the deed's, the feedback's and the cell's tests that name actions gain this one,
  and the reader's `test_next_layout` asserts it, on a tap and a hold.
- `keymap_test.c` gains `test_layout_set_is_the_one_answered` and `test_press_before_a_layout_set_never_acts`.
- `layout_choice_test.c`: the nine take an instance; six more, one a scenario of the next file,
  two on an array rewritten between askings, which the fake reads through (`test/layout_folder_fake.c:73`, `:89-93`).
- `layout-probe/walk.py` gains the walk: `layout-switch`'s files planted over the console, Up held over RPC,
  each hold's frame held to its board; then `top`.

Test seams: the fakes of `layout_folder.h` and `transport.h` and the keymap's own layouts,
red at each new name, undeclared;
the platform, with no host test: the build's types, the specs' greps, the walk's frames.

## Risks / Trade-offs

- The heap has no room for the second reader → task 1.1 reads `free` (`cli/cli_main_commands.c:426-438`) before any code.
- A move's reads hold the loop, and run deeper than the opening by its frames →
  the walk's notes give the time from a hold to its frame, and its `top` 512 bytes never used, or `stack_size` doubles.
- A later action that moves and flashes leaves `sent` on the layout before → `layout-switch-state` pins this one at no flash and no name.
- A firmware bump moves facts 2 and 3, which no suite holds → the walk meets a frame after each of six holds.
