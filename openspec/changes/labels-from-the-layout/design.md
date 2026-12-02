# Design

## Context

See `proposal.md`, Why.
The label lands in the core, as data of a layout of the buttons, and the UI draws it from the state it is handed.
Platform-specific code keeps `screen.c`'s two fields and `app.c`'s hand-over:
the timers are the event loop's, and `app.c` alone holds the keymap and the screen (`app.c:29`, `:31`).

## Goals / Non-Goals

**Goals:** the specs', every frame as `develop` draws it.

**Non-Goals:** the flash's box, the buzz, the flash's time and the deed, each still read off the action's name;
a frame for a label unlike the built-in ten, each waiting for its board:
a plate sized by its text, a text cut to fit, a half with no label, a mark where none stands today.

## Decisions

- **The keymap answers the cell that acted, `keymap_action_cell`, in place of `keymap_action_keys`,**
  not an accessor more for the label: each is a field of the cell again.
- **The screen's state takes its layout from the keymap, `keymap_layout`,**
  not from `app.c` naming `layout_builtin` again:
  the cell `Sent:` names lies in the keymap's layout, which the ring has to show.
- **`flash` and `sent` are the cell's address, `NULL` for none,**
  not its action and its label copied into the state:
  each would stand twice, and the layout's object outlives every frame (`layout_builtin.c:7`).
- **A mark's picture is a `switch` over the marks,** not a table, as `view_links` (`view.c:15-30`):
  a mark with no picture stops the build (`openspec/config.yaml:75-79`), so `LayoutMark` has no `…MAX`.
- **A label's text is a `const char*`, `NULL` for none,** not an array of a length the cell fixes:
  what fits is counted in pixels, by the view (`app-screen`'s `Nothing clipped`),
  and a file's text is kept where its plan says.

The parts:

| File | Its one task | What changes |
|---|---|---|
| `src/core/layout.h` | Names what a layout gives a button's tap or hold | `LayoutMark`: `None`, `ArrowUp`, `ArrowDown`, `ArrowLeft`, `ArrowRight`, `Enter`, `Command`, `Voice`; `LayoutLabel`, of `mark` and `text`, here, as no unit takes one without its layout; `LayoutCell`'s `label` |
| `src/core/layout_builtin.c` | Holds the built-in layout | Each cell's `.label`, by the spec's `The built-in labels` |
| `src/core/keymap.h`, `keymap.c` | Maps a button event, a link change or the wait's end to an action, given the mode, by its layout | `keymap_layout`; `keymap_action_cell`, its field set where `action_keys` is (`keymap.c:92`, `:118`, `:162`) |
| `src/ui/view_state.h` | Names what a frame shows | `layout`, a `const Layout*`; `flash` and `sent`, each a `const LayoutCell*` |
| `src/ui/view.c` | Draws a mode's board | The title is `Sent:` while `sent` is a cell (`:92`) |
| `src/ui/view_main.c` | Draws what only the main board shows | Below |
| `src/platform/screen.h`, `screen.c` | Keeps what the display shows | `screen_confirm` takes the cell for the action; `NULL` stands where `ActionNone` does (`screen.c:32`, `:39`, `:104-105`, `app.c:174`) |
| `src/platform/app.c` | Runs the application's event loop | `app_follow_keymap` writes `keymap_layout`; `app_perform` reads `keymap_action_cell` once, for `actions_perform`'s keys and `screen_confirm` |

`view_main.c`, its four texts (`:9-12`) and `view_main_draw_sent`'s switch gone:

- `view_main_mark_icon(mark)`: the mark's picture, `I_up`, `I_down`, `I_left`, `I_right`, `I_enter`, `I_slash` or `I_microphone_9x13`, none for `LayoutMarkNone`.
- `view_main_draw_label(canvas, x, y, label)`: the picture at the point,
  the text 1 px past it, or at the point with none (`:38`), on the baseline 7 below (`:26-27`, `:86-87`),
  by the picture's size (`gui/icon.h:17-31`, documented);
  a picture under 7 rows drops by half the rows it lacks, rounded up (`:50`, `:53`).
- The ring, OK and the side plates read `state->layout->cells`:
  each hold's label from its point, white on its fill (`:86-87`, `:91-92`, `:109-110`, `:115`),
  each tap's picture at its point (`:88`, `:93`, `:103`, `:111`, `:114`), OK's hold's too (`:102`).
- `view_main_draw` draws `sent`'s label from (41, 2) while `sent` is a cell.
- `view_main_draw_flash` takes the cell while `flash` is one, switching over its action, the cases as written (`:126-160`).
- The battery's comment (`:21-22`), which `a16107a` parted from it, returns above `view_main_draw_battery`.

The tests:

- `test/layout_builtin_test.c`: `test_taps_show_a_mark_alone`, `test_holds_show_their_labels`; `test_back_gets_nothing` reads Back's labels.
- `test/keymap_test.c`: `assert_keys` reads `keymap_action_cell`'s keys;
  `test_layout_is_the_one_handed`; `test_tap_and_hold_answer_their_own_cell`, by address.

On the device, `sent-probe/walk.py`, beside the repository: `walk` reads the ring, `log` the owner's four presses,
a label of each shape: the other five differ by a text the suite pins and a picture the ring shows.

`docs/internals/architecture.md`: step 4 (`:62`) answers the action with its cell, and step 5 (`:63`) sends that cell's keys;
`app.c` writes the layout too (`:67`), and has `screen.c` flash that cell and name it (`:73`).

Test seams:

- `layout_builtin.c` and `keymap.c`: their suites; red is the build, at `label` and `keymap_action_cell`.
- The UI, which only renders: the walk's two frames and the log's four boards, 0 cells apart.
- `screen.c` and `app.c`, with no host test: the build types the calls, the specs' greps count them, the presses cross them.

## Risks / Trade-offs

- A label lands a pixel off → every frame is held against its board, cell by cell.
- A cell that never acted is named → only the nine actions get a time, which only a layout's cell answers (`feedback.c:27-54`, `keymap.c:162-163`).
- The action crosses twice, as the keymap's answer and in its cell, which `keys-from-the-layout` avoided (its `design.md:31-33`) → one line answers both (`keymap.c:162-163`).
