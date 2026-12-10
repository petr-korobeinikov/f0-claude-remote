# Proposal

## Why

`Mode` names nine screens (`src/core/mode.h:3-13`), and two of them are pairs, each split by the link alone:
`ModeOptions` and `ModeOptionsNoLink`, `ModeNotice` and `ModeNoticeNoLink`.
At `91f6568` each pair is written twice in every switch over the modes:
`keymap_handle`'s cases differ only in the mode they close to (`keymap.c:264-269` against `:282-287`, `:288-293` against `:294-299`),
so `keymap_tap_options` takes that mode as `closed` (`:164`);
four of `keymap_set_connected`'s nine cases move a pair across the link (`:337-342`, `:350-367`);
`view_draw`'s cases differ only in the title row's mark (`view.c:235-261`);
and `display.c:7-12` and `display_test.c:4-13` list all four.
The options and the notice are the same thing: a screen opened over main or no link, which closes back to the one under it.
It is item 8 of the owner's cleanup of the C code, the first of the second pass of 2026-12-10.

Decisions:

- **This change covers item 8 whole.**
- **The screen is two values:** `Mode` keeps five, `ModeMain`, `ModeVoice`, `ModeNoLink`, `ModeVoiceCut`, `ModeStopped`,
  and a new `Overlay` says what stands over it, `OverlayNone`, `OverlayOptions` or `OverlayNotice`.
  The link moves the mode and leaves the overlay; closing the overlay leaves the mode.
  This beat factoring all nine by a `connected` flag: no link and a voice cut answer other buttons than main and voice,
  so each of their cases would branch on the flag, and a link report on voice would have to tell a cut voice, which opens main, from a held one (`design.md`).
- **Nothing a user sees or does changes:** every suite's assertion keeps its meaning, and `canvas-check`'s trace stays equal at every commit.
- **Two specs follow the words:** `layout-notice-state` says the notice is one of two modes, and `host-tests`' light counts the options in six modes.
  Each is rewritten to the overlay over the mode, its scenarios kept, per the owner's rule that the specs follow every rename.
- **Complex:** the core's state machine, read by 20 of `keymap_test.c`'s tests;
  implemented on `feature/overlay-over-the-mode`, as the owner's call of 2026-12-09 puts every plan of this cleanup on its own branch.
- **It builds on `develop` alone.**
- **It lands as `refactor(keymap): open the options and the notice over the mode`.**

## What Changes

- `src/core/overlay.h` names the overlays; the keymap holds one beside the mode and answers it through `keymap_overlay`.
- `Mode` loses `ModeOptions`, `ModeOptionsNoLink`, `ModeNotice`, `ModeNoticeNoLink`.
- `keymap_set_connected`, `keymap_mode_wait_ms` and `display_light` switch over five modes; `keymap_tap_options` loses `closed`.
- `ViewState` carries the overlay; `view_draw` draws it over the title row the mode gives.
- `keymap_test.c` and `display_test.c` read the overlay beside the mode where one can stand; one test pins that no press crosses an overlay.
- `docs/internals/architecture.md` names `overlay.h` and the overlay in `ViewState`.

## Capabilities

### New Capabilities

None.

### Modified Capabilities

- `layout-notice-state`: the notice stands over the main screen's mode or no link, instead of being two modes.
- `host-tests`: the display's light is asked of four modes, the options standing over them or not.

## Impact

Changed: `src/core/mode.h`, `keymap.h`, `keymap.c`, `display.c`; new `src/core/overlay.h`;
`src/ui/view_state.h`, `view.c`; `src/platform/app.c`;
`test/keymap_test.c`, `test/display_test.c`; `docs/internals/architecture.md`.
`canvas-check/trace/driver.c`, outside the repository, draws the options and the notice by mode and overlay.
