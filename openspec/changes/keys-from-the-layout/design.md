# Design

## Context

See `proposal.md`, Why.
The change lands in the core: a sequence of keys, a layout's cell, the keymap's answer, what `actions.c` sends.
Platform-specific code keeps `app.c`'s one call, as it alone holds both the keymap and the transport (`app.c:29`, `:32`),
and `transport_hid.c`'s row for no key, as the codes are the firmware's.

## Goals / Non-Goals

**Goals:** the spec's, every key as `develop` sends it.

**Non-Goals:** an action's label, flash and deed, still read off its name, and `Action`'s fifteen enumerators.

## Decisions

- **`TransportKey` moves to `transport_key.h` under its name,**
  not `key_sequence.h` including `transport.h`, whose four calls it has no use for (`transport.h:19-25`, `openspec/config.yaml:106-107`),
  nor renamed over the 68 lines of six files that name it (`git grep -c TransportKey -- src test`).
- **The keys one tap or hold sends are a type, `KeySequence`, in a header of its own,**
  not a bare `const TransportKey*` whose length is a number of `layout.h`:
  `actions.c` would take that number alone of the header (`openspec/config.yaml:106-107`),
  and a shorter array would be read past with no warning.
  Not `TransportKeySequence`, which reads as one of `TransportKey`'s enumerators.
- **`TransportKeyNone`, the enum's zero, ends a sequence short of its length,**
  not a count beside the keys, which can disagree with those written;
  a cell left out, as Back's, then holds no key.
- **A cell is a struct, `LayoutCell`, an action with its sequence,**
  not a table of sequences beside `actions`: one cell's facts in two places.
- **The keymap answers an action's keys beside it, `keymap_action_keys`, read after the event as the wait and the link are,**
  not a struct from `keymap_handle`, whose answer the suite compares with an `Action` on 107 lines
  (`grep -c -E '(==|!=) Action[A-Z]' test/keymap_test.c`), nor the cell, whose action would cross twice.
  With no key to send it answers an empty sequence, never `NULL`.

The parts:

| File | Its one task | What changes |
|---|---|---|
| `src/core/transport_key.h` | Names the keys the core sends | New: `TransportKey`, moved from `transport.h:3-15`, which includes it, with `TransportKeyNone` first |
| `src/core/key_sequence.h` | Names the keys a tap or a hold sends, in their order | New, included by `layout.h`, `keymap.h` and `actions.h`: `KEY_SEQUENCE_KEYS`, 2, a `#define` as an array's length (`openspec/config.yaml:81-84`); `KeySequence`, of `TransportKey keys[KEY_SEQUENCE_KEYS]` |
| `src/core/layout.h` | Names what a layout gives a button's tap or hold | `LayoutCell`, of `Action action` and `KeySequence keys`; `Layout` holds `LayoutCell cells[KeymapKeyMAX][LayoutGestureMAX]` |
| `src/core/layout_builtin.c` | Holds the built-in layout | Each cell names its `.action` and its `.keys`, by the spec's `The built-in keys` |
| `src/core/keymap.h`, `keymap.c` | Maps a button event, a link change or the wait's end to an action, given the mode, by its layout | Below |
| `src/core/actions.h`, `actions.c` | Turns an action, with its keys, into calls on the transport | Below |
| `src/platform/app.c` | Runs the application's event loop | `app_perform` hands `actions_perform` `keymap_action_keys(app->keymap)` (`:42`) |
| `src/platform/transport_hid.c` | Routes the core's keys to the link in use | A row for `TransportKeyNone`, `HID_KEYBOARD_NONE` |

`keymap.h` declares `const KeySequence* keymap_action_keys(const Keymap* keymap)`.
The keymap keeps `action_keys`; a static `keymap_no_cell` holds `ActionNone` with no key, and `keymap_alloc` points `action_keys` at its keys.
`keymap_layout_action` (`keymap.c:76-84`) becomes `keymap_layout_cell`: the layout's cell for a tap or a hold, `keymap_no_cell` for any other event.
A static `keymap_forget_answer` keeps the wait and points `action_keys` back at `keymap_no_cell`'s;
each handler opens with it, where it keeps the wait today (`:117`, `:196`, `:233`).
`ModeMain`'s case sets `action_keys` to the cell's where it returns the cell's action (`:152`).

`actions_perform` takes `const KeySequence* sequence` after the action.
The nine cases that tap (`actions.c:15-44`) become one: it taps each key of the sequence in order, up to the first `TransportKeyNone`.
Voice's two (`:45-50`) press and release `actions_voice_key`, a `static const TransportKey` of `TransportKeyControlQ`.
The comment (`:8-12`) parts, its `layout` said as `keyboard layout`:
the second sentence, on voice's binding, stays at the voice key, and the other two go above the built-in layout.

The tests:

- `test/layout_builtin_test.c`: its three tests read `.cells[…].action`;
  new `test_taps_send_one_key` and `test_holds_send_their_keys` read both keys of each cell, and `test_back_gets_nothing` Back's, each none.
- `test/keymap_test.c`: both layouts as cells, the ten with no key, the other's four with one or two;
  new `test_tap_and_hold_answer_their_cells_keys`, and for the spec's `Answered with nothing else`
  `test_keys_last_until_the_next_event`, its three events after one that acted, and `test_nothing_else_answers_keys`, its other cases.
- `test/actions_test.c`: its six one-key and three two-key tests become
  `test_sent_actions_tap_one_key_handed`, `test_sent_actions_tap_two_keys_in_order` and `test_sent_actions_stop_at_no_key`, each over the nine actions;
  the other five hand keys their action must not send.

`docs/internals/architecture.md`: `:16` names `transport_key.h`;
it and `key_sequence.h` get rows below `keymap_key.h`'s (`:27`);
`actions`' row (`:36`) takes the task above; the path's step 4 (`:60`) answers the action with its keys.

Test seams:

- `layout_builtin.c`, `keymap.c` and `actions.c`: their suites, the last on the fake transport.
- `transport_hid.c`'s row and `app.c`'s call, with no host test: the build types both, the spec's grep counts the call, and the owner's hold of Down crosses it.

## Risks / Trade-offs

- A cell is written with another's key → the built-in layout's suite pins both keys of every cell.
- The keymap answers the keys of an earlier event → `keymap_forget_answer` opens each handler, pinned by `test_keys_last_until_the_next_event`.
