# Design

## Context

See `proposal.md`, Why.
The change lands in the core, a layout as its data and the keymap as its reader.
Platform-specific code keeps `app.c`'s one line that opens the keymap, as it alone builds the application.

| Fact | Where |
|---|---|
| 1. A suite is built from `src/core/<unit>.c`, its `test/<unit>_test.c` and every `*_fake.c` | `.mise/tasks/test:9-10`, `:28-30` |
| 2. `keymap_actions` names 11 of its 30 cells, a tap and a hold of five buttons and Back's hold, and is read once, for every event | `keymap.c:20-27`, `:118` |
| 3. Compared with `ActionExit`, its answer passes the guard of a press made elsewhere, and leaves from every screen but voice | `keymap.c:130`, `:182` |
| 4. The keymap's suite opens a keymap on 31 lines and names an action of the ten cells on 13 | `grep -c` in `test/keymap_test.c`: `keymap_alloc()`; `-E 'Action(Enter\|Arrow\|Esc\|Effort\|Clear)'` |
| 5. `transport_usb.h` declares its link, an `extern const` object, which `transport_hid.c` points at | `transport_usb.h:5`, `transport_hid.c:27-30` |

## Goals / Non-Goals

**Goals:** the spec's, every answer of the keymap as `develop` gives it:
its 91 tests stand, but for the layout their openings hand.

**Non-Goals:** an action's keys, label, flash and deed, still read off its name, and `Action`'s fifteen enumerators;
Right's hold on `No link` (`keymap.c:162`), which asks no layout;
a second layout, a file, a layout's name.

## Decisions

- **`Layout` is indexed by `KeymapKey` and by a gesture of its own, a tap or a hold,**
  not by `KeymapEvent`, as the table is:
  press, repeat and release take 18 of its 30 cells, and are no layout's to fill.
- **The keymap tells Back's hold by its button,** not by `ActionExit` among a table's answers (fact 3):
  a layout's cell holding that action would pass the guard and leave from another screen.
  So a layout acts on the main screen alone, whatever its cells hold.
- **`KeymapKey` moves to `keymap_key.h`, which `layout.h` and `keymap.h` include,**
  not `layout.h` including `keymap.h`, which takes a `Layout` itself:
  a layout needs the buttons alone, half of that header (`openspec/config.yaml:106-107`).
- **`layout_builtin.h` declares the object,** as `transport_usb.h` its link (fact 5),
  not a function that returns it:
  a layout is data, and the keymap holds its address.
- **The keymap's suite writes the ten cells again, as a layout of its own,**
  not a suite built with two core sources (fact 1):
  the 13 lines of fact 4 stand, and the built-in layout's suite pins the real cells.

The parts:

| File | Its one task | What changes |
|---|---|---|
| `src/core/keymap_key.h` | Names the device's buttons | New: `KeymapKey`, moved from `keymap.h:11-19` as written |
| `src/core/layout.h` | Names what a layout gives a button's tap or hold | New: `LayoutGesture`, of `LayoutGestureTap`, `LayoutGestureHold` and `LayoutGestureMAX`; `Layout`, a struct of `Action actions[KeymapKeyMAX][LayoutGestureMAX]` |
| `src/core/layout_builtin.h`, `layout_builtin.c` | Holds the built-in layout | New: `extern const Layout layout_builtin`, of `keymap.c:21-25`'s ten cells, `KeymapEventShort`'s as taps and `KeymapEventLong`'s as holds, Back's row empty |
| `src/core/keymap.h`, `keymap.c` | Maps a button event, a link change or the wait's end to an action, given the mode, by its layout | Below |
| `src/platform/app.c` | Runs the application's event loop | Includes `../core/layout_builtin.h`; opens the keymap with `&layout_builtin` (`:164`) |

`keymap.h` includes `keymap_key.h` and `layout.h`, and declares `keymap_alloc(const Layout* layout)`.
In `keymap.c` the keymap keeps `layout`, and `keymap_actions` goes.
A static `keymap_layout_action(keymap, key, event)` answers the layout's tap cell for `KeymapEventShort`,
its hold cell for `KeymapEventLong`, and `ActionNone` for any other event.
`keymap_handle` names Back's hold, `leaving`, where it compares the table's answer with `ActionExit` (`:130`, `:182`).
`ModeMain`'s case answers Back first, its tap opening the options and its hold falling to the closing `return`;
for any other button it answers `keymap_layout_action`, starting voice as today (`:139-140`).
Every other case stands.

The tests:

- `test/layout_builtin_test.c`, new: `test_taps_are_the_arrows_and_enter`,
  `test_holds_are_the_commands_esc_and_voice`, `test_back_gets_nothing`.
- `test/keymap_test.c`: `keymap_test_layout`, the ten cells, handed at each of the 31 openings;
  `keymap_test_other_layout`, of `ActionEsc` and `ActionEnter` for Up's tap and hold,
  `ActionEnter` and `ActionClear` for Back's, with three tests on it:
  `test_tap_and_hold_answer_the_layout_handed`;
  `test_tap_and_hold_given_nothing_answer_nothing`, of Down and OK, the mode staying main;
  `test_back_stays_the_keymaps_in_any_layout`.

On the device, `sent-probe/walk.py`, beside the repository, as `sent-in-the-status-row`'s 2.1 and 3.1 ran it:
`walk` reads `D_Main`, then `D_main_battery` after Back's two taps, with no key sent;
`log` holds the frame after the owner's one tap of Up against `D_sent_up`.

The page, `docs/internals/architecture.md`: rows for `keymap_key.h`, `layout.h` and `layout_builtin` after `option.h`'s (`:26`);
the keymap's row (`:27`) takes the task above; the path's step 4 (`:57`) answers the action the layout gives the tap or hold;
the opening (`:86`) says first that `app.c` hands `keymap.c` the built-in layout.

Test seams:

- `layout_builtin.c` and `keymap.c`: their suites, the keymap's through the layout handed at the opening;
  red is the build, at the missing source and at `keymap_alloc`'s argument.
- `app.c`, with no host test: the build types the call, the spec's grep counts it, and the walk and the owner's tap cross it.

## Risks / Trade-offs

- A cell holds an action no tap or hold may take, as giving up → the built-in layout's suite pins every cell, and no other layout exists.
- `ModeMain`'s rewritten case answers otherwise than the table → the 91 tests pin every answer.
