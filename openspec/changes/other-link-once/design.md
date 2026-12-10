# Design

## Context

See `proposal.md`, Why. Lines cite `49b3aee`.
The answer lands in the core, `keymap`; the platform copies it, and the UI draws it.

| Fact | Where |
|---|---|
| 1. `keymap_other_links` gives each link its other; Right's hold on the no-link screen moves to it | `keymap.c:34-37`, `:186-189` |
| 2. `keymap_link` answers the link, and `app_follow_keymap` copies each answer into the state, at the opening and after an event | `keymap.c:343-345`; `app.c:66-74`, `:96`, `:243` |
| 3. The state's first group holds what the keymap answers | `view_state.h:17-21` |
| 4. `view_links` gives each link its mark, `I_bluetooth` and `I_usb` | `view.c:20-31` |
| 5. The no-link board keeps a mark per link of its own, the other's, for its plate | `view_no_link.c:10-13`, `:55-66`, `:76-83` |
| 6. A board takes its status row's mark from `view.c` | `view.c:64`; `view_voice.h:7` |
| 7. The plate shows "the USB mark" and "the Bluetooth mark", the marks the status row shows | `app-screen`'s `No link shows Right's hold for USB`, `USB has boards of its own` |
| 8. The host trace's `driver_state` sets `.link` alone, so a new field reads 0, `LinkBluetooth` | working files' `canvas-check/trace/driver.c:63-73`; `link.h:4` |

## Goals / Non-Goals

**Goals:** the other link written once, in the core; every board as before.
**Non-Goals:** the per-link message of `view_no_link.c` (`:58`, `:63`), which no other file writes.

## Decisions

| File | Change |
|---|---|
| `src/core/keymap.h` | `Link keymap_other_link(const Keymap* keymap);` after `keymap_link` |
| `src/core/keymap.c` | defined after `keymap_link`, returning `keymap_other_links[keymap->link]`; `:188` moves to `keymap_other_link(keymap)` |
| `src/ui/view_state.h` | `Link other_link;` after `link` |
| `src/platform/app.c` | `state->other_link = keymap_other_link(app->keymap);` after `:72` |
| `src/ui/view.c` | `:68` becomes `view_no_link_draw(canvas, state->link, view_links[state->other_link].mark);` |
| `src/ui/view_no_link.h` | `void view_no_link_draw(Canvas* canvas, Link link, const Icon* switch_mark);` |
| `src/ui/view_no_link.c` | `ViewNoLinkLink` goes; `static const char* const view_no_link_messages[LinkMAX]` keeps the two messages; `view_no_link_draw_switch_plate` takes the mark |

- **The keymap answers the other link,** not a `link_other` in a new `link.c`:
  the link Right's hold takes is the keymap's rule, `app.c` would have to apply it to fill the state,
  and `host-tests`' grep over `src/core` would print a third file.
- **The state carries `other_link`,** not `view.c` working it out from `link`: the UI only renders the state it is handed.
- **`view.c` hands the board the mark from `view_links`,** not the other link for a mark table of the board's own:
  the plate's mark is the status row's (fact 7), and boards take their marks from `view.c` (fact 6).
- **The hold reads the getter,** not the table beside it: the link the plate shows is the one the hold takes, by construction.
- **The messages become an array,** not a one-field struct: a table is an array.

No new type, so no role to look up; the names follow the file prefixes under Engineering.

**Test seams.**

- `test/keymap_test.c` gains `test_right_held_takes_the_other_link`:
  `keymap_other_link` answers `LinkUsb` at the opening, differs from `keymap_link` on both links,
  and each Right's hold on the no-link screen, pressed there, moves `keymap_link` to the other link answered before it.
  Before the getter exists, the suite's build stops at it.
- The UI renders only: the host trace, `canvas-check/trace/trace.sh` in the working files folder, proves every board equal,
  once `driver_state` sets `.other_link = link == LinkBluetooth ? LinkUsb : LinkBluetooth` (fact 8),
  which builds only against this change's `ViewState`.

## Risks / Trade-offs

- The trace's driver leaves `.other_link` 0, and Bluetooth's plate draws Bluetooth's mark → 2.3 sets the field before the trace is compared.
