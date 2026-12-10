# Design

## Context

See `proposal.md`, Why. The change lands in the core, the `keymap` and `display`;
the UI follows in `view_state.h` and `view.c`, and the platform in one line of `app_follow_keymap`, which hands the screen what the keymap answers. Lines cite `91f6568`.

| Fact | Where |
|---|---|
| 1. Only main's Back tap opens the options; the notice opens with the keymap, over no link | `keymap.c:240-243`, `:197` |
| 2. The link moves each pair as it moves main and no link | `keymap.c:322-370` |
| 3. A pair waits as the mode it stands over: the no-link half waits, the other not | `keymap.c:65-81` |
| 4. The wait's end stops every waiting mode, the pairs' no-link halves included | `keymap.c:375-385` |
| 5. Every change of mode or link forgets the presses | `keymap.c:102-109` |
| 6. No link and a voice cut answer other buttons than main and voice | `keymap.c:235-281` |
| 7. The SDK stacks screens as scenes on a `SceneManager`, each with its handlers | SDK `scene_manager.h:47`, `:119`, `:127` |

## Goals / Non-Goals

**Goals:** each fact of the screen held once; no switch naming a pair.

**Non-Goals:** `keymap.c` and `view.c` over a screen (item 9), the options' shape (item 10).

## Decisions

- **`Overlay` beside `Mode`,** not a `connected` flag over five screens: by fact 6 each of no link's and voice cut's cases would branch on the flag,
  and a link report on voice would have to tell a cut voice, which opens main, from a held one.
- **The name `Overlay`:** no platform role fits, as the app has no `SceneManager` and an overlay has no handlers (fact 7);
  `src/core/overlay.h` holds `typedef enum { OverlayNone, OverlayOptions, OverlayNotice } Overlay;`, with no `…MAX`, as switches go over it.
  Its one task: names what stands over a mode.
- **An overlay stands over main or no link alone,** by facts 1, 2 and 4: `keymap_time_out` clears it as it sets `ModeStopped`.
  `keymap.c` alone keeps this; no state of voice, voice cut or stopped carries one.
- **The keymap's state:** `Overlay overlay;` after `Mode mode;` in `struct Keymap` and in `ViewState`;
  `keymap_alloc` opens `ModeNoLink` with `OverlayNotice` on a named file, `OverlayNone` otherwise.
  `Overlay keymap_overlay(const Keymap*)` follows `keymap_mode` in `keymap.h`.
- **`keymap_set_overlay`, static,** sets a new overlay and forgets the presses, as fact 5 did for a pair;
  it leaves the wait, which follows the mode (fact 3).
- **`keymap_handle` keeps** the answer's reset, the presses and the guard,
  then hands the event to `keymap_handle_overlay` when an overlay stands, to `keymap_handle_mode` otherwise, each taking `leaving`.
  `keymap_handle_overlay` switches over the three overlays: the options' tap, the notice's end, nothing for `OverlayNone`.
  `keymap_handle_mode` is today's switch less the four pair cases. Each ends on `leaving ? ActionExit : ActionNone`:
  voice answers no action at Back's hold, so no caller can add the exit.
- **`keymap_tap_options` loses `closed`:** Back sets `OverlayNone`. Main's Back tap sets `OverlayOptions`.
- **Five modes** in `keymap_set_connected`, `keymap_mode_wait_ms` and `display_light`, the pair cases dropped; the overlay stays across the link.
- **`view_link_mark(Mode, Link)` in `view.c`,** a switch: main and voice take `view_links[link].mark`, the rest `.no_link_mark`.
  The choice of picture was the view's before (`view.c:236`, `:249`). `view_draw` switches over the overlay:
  the options and the notice draw their title row with that mark, as `:235-261` do; `OverlayNone` calls `view_draw_mode`, today's switch over five modes.
- **The suites:** in the 20 tests of `keymap_test.c` that open an overlay, each of the 50 reads of `keymap_mode` and the 4 tests of a saved mode
  reads the overlay beside it: an enumerator by the table below, a saved mode saved and compared with its overlay; elsewhere none can stand.
  `test_press_never_crosses_an_overlay`, new and written first, green on `develop`:
  a press of Up on main, then Back's tap, then Up's tap answer no action and the cursor on the first row;
  a press of Up on the notice with the link, then OK's tap, then Up's tap answer no action.
  `test_link_moves_the_options_between_their_modes` and `…_notice_between_its_modes` become `test_link_moves_the_mode_under_the_options` and `…_under_the_notice`.
  `display_test.c` lists four modes.

| Was | Mode | Overlay |
|---|---|---|
| `ModeMain`, `ModeNoLink`, `ModeStopped` | itself | `OverlayNone` |
| `ModeOptions`, `ModeOptionsNoLink` | `ModeMain`, `ModeNoLink` | `OverlayOptions` |
| `ModeNotice`, `ModeNoticeNoLink` | `ModeMain`, `ModeNoLink` | `OverlayNotice` |

- **The docs:** `architecture.md` gains `overlay.h`'s row after `mode.h`'s, and `ViewState`'s list at `:91` the overlay after the mode;
  `view.c`'s row reads "Draws a mode's board and what stands over it".

**Test seams.** The keymap's suite through `keymap_overlay`; the display's through `display_light`;
the view through `canvas-check/trace/`, whose `driver.c` draws the options and the notice by mode and overlay.

## Risks / Trade-offs

- An assertion of main passes while the options still stand, or a Back tap that closes them reads as no change → the table pairs each read with the overlay in the 20 tests.
- A press survives an overlay's opening or closing → `keymap_set_overlay` forgets it; `test_press_never_crosses_an_overlay` pins both.
