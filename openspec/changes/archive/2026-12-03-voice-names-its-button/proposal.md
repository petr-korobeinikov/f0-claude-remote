# Proposal

## Why

This change covers the second half of the layouts chain's fifth link, whole:
the two voice boards name the button whose release stops voice.
Since `voice-follows-its-button` the keymap ends voice on the release of the button whose hold started it
(`src/core/keymap.c:133`, `:164`), any button but Back,
yet both boards say OK (`src/ui/view.c:48`, `:106`),
and the UI cannot tell which button it is: `ViewState` carries no button (`src/ui/view_state.h:11-22`),
as that change left to this one (`openspec/changes/archive/2026-12-03-voice-follows-its-button/design.md`, Non-Goals).
On the owner's sketch `D_layout_read`, voice on Down's hold, the board would tell the owner to release OK,
which ends nothing.
The owner's call of 2026-12-03 settles the look:
the arrow variant, `D_voice_down_icon` and `D_disc_voice_down_icon` at canvas version `1796306774-6cd9`, unchanged at `1796307233-ca50`,
the arrow's picture in the word's place, OK staying a word, as the word variant "breaks the alignment";
the canvas's note `noteVoiceKey` gives the rule for every arrow.

Decisions:

- **OK keeps its two strings whole,** not drawn in pieces around a word:
  `D_voice` and `D_disc_voice` stay the frames they are, with no claim on the font's space.
- **Every arrow takes one x per board, the voice line's 39 and the cut's 13,** not the cut centered per arrow
  (15 for Left's and Right's 4-px arrows): the note gives the cut x=13, and the voice line x=39, for every arrow.
- **A picture's place on a line of the small font becomes one function both boards call,** not the rule written twice:
  `Sent:` already places the same four arrows by it (`src/ui/view_main.c:93-114`).
- **Every spec and doc line that names OK stays,** as `voice-follows-its-button` decided:
  `src/platform/app.c:168` hands the keymap the built-in layout alone, which gives voice to OK's hold
  (`src/core/layout_builtin.c:63-64`); the two `app-screen` requirements this change rewrites keep OK's texts as written.
- **The arrows' frames are read off the device from temporary builds, with no press,**
  not from a layout that puts voice on an arrow, which needs a build too, and whose hold would send Ctrl+Q to the Mac:
  `options-screen` staged `main-usb.png` the same way.
- **Relatively simple, so implemented on `develop`:**
  one accessor in the keymap, one field in the state, one helper in the UI, two boards' hints.
- **It builds on `develop` alone:** `openspec list` shows no queued plan.
- **It lands as `refactor(view): name voice's button by its arrow`.**

## What Changes

- The keymap answers the button whose hold started voice, and the platform hands it to the screen.
- On the voice board and on a voice cut by the link, the hint names that button:
  OK's word as today, or the button's arrow, Up's, Down's, Left's or Right's.
- `src/ui/view_line.c` places a picture or a text on a line of the small font;
  `Sent:`'s and the ring's labels and the two hints call it.
- Every frame with voice on OK's hold, and every other frame, stays as it is.

## Capabilities

### New Capabilities

None.

### Modified Capabilities

- `app-screen`: the voice board and the board of a voice cut by the link name the button that started voice.
- `host-tests`: the keymap answers that button, pinned on the suite's layout with voice on two arrows' holds.

## Impact

`src/core/keymap.h`, `src/core/keymap.c`, with `test/keymap_test.c`;
`src/ui/view_state.h`, `src/ui/view.c`, `src/ui/view_main.c`, a new `src/ui/view_line.h` and `src/ui/view_line.c`;
`src/platform/app.c`;
`docs/internals/architecture.md`, its unit table and what `app.c` writes into the `ViewState`.
