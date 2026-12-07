# Proposal

## Why

This change covers the second of the rest of the layouts queue's step 3 whole:
the name of a layout of the buttons in the status row.
The reader checks a layout file's name and keeps it nowhere
(`src/core/layout_reader.c:243-244`; `openspec/changes/archive/2026-12-05-layout-from-a-file/proposal.md:22`),
so the main screen reads `Connected` under any layout (`src/ui/view.c:121`) and names none.
It comes now as the item that plan named after the card (its `:38-39`), which landed as `8ffd07c`,
on the owner's call of 2026-12-07:
the name stands in the row for good, in place of `Connected`, which the link's mark and the ring already say.
The canvas gives the rest, at `1796452723-5070`:
`Sent:` covers the name for its 3 s (`noteLayouts`),
the built-in layout is `Default` (`D_layout_default`),
and a name is cut to 60 px, short of the legend (`noteLayoutLabels`).

Decisions:

- **The voice screen reads the name too,** not `Connected`, nor the mark alone:
  its row is the main screen's, so the title stays put when a hold starts voice.
- **The cut is the firmware's, by which the canvas draws its boards,** not one of the application's own, held to 60 px:
  a cut name may then end at x 73, past the note's 71, the legend starting at x 74 (`design.md`, Decisions).
- **`The status row names the action sent` and `The screen shows the status and every button's action`
  leave `app-screen` for `status-row` and `main-screen`,** not MODIFIED there beside the voice screen's and the link's:
  the four that read `Connected` hold 949 words against a document's 550, the second alone 391.
  `layout-folder` and `host-tests` follow the two by name.
- **A board that reads `Connected` stays as drawn,** not redrawn with `Default`:
  a file's name would part a frame from it all the same,
  so `status-row` holds a frame to such a board outside the name's place.
- **`main.png`, `main-usb.png` and `voice-bt.png` keep `Connected` until the guide's page, the last of the rest (that plan's `:45`), retakes them,**
  not retaken here: they are the owner's exports from qFlipper, one staged on a temporary build
  (`openspec/changes/archive/2026-11-14-options-screen/proposal.md:43`, `tasks.md:38-40`).
- **No press on the device is the owner's,** not a tap for `Sent:` and a hold for voice, which send keys to the Mac:
  those two frames come from temporary builds, every other over RPC with Back's taps alone.
- **Relatively simple, so implemented on `develop`:**
  one field carried from the reader to a title the UI already draws, with no platform code.
- **It builds on `develop` alone:** `openspec list` shows no queued plan.
- **It lands as `feat(view): name the layout in the status row`.**

## What Changes

- The status row of the main screen and of the voice screen reads the name of the layout in use after the link's mark:
  its file's `Name`, or `Default` for the built-in layout. `Connected` goes.
- A name wider than 60 px is cut, `...` after its start.
- `Sent:` and the action's label take the name's place for their 3 s.
- The guide's and the internals' five sentences that say `Connected` follow.

## Capabilities

### New Capabilities

- `status-row`: what the status row reads after the link's mark.
- `main-screen`: what the main screen shows while the Mac holds the link.

### Modified Capabilities

- `app-screen`: the voice screen and the link's status name the layout, and two requirements leave.
- `layout-file`: a layout carries its file's name, whole.
- `layout-folder`: the specs it scopes to the built-in layout gain the two new ones.
- `host-tests`: the reader keeps the name or rejects the file, the built-in layout's name is the core's,
  and the time a sent action stays named points at `status-row`.

## Impact

New: `src/ui/view_fit.h` and `view_fit.c`.
Changed: `src/core/layout.h`, `layout_builtin.c` and `layout_reader.c`, with `test/layout_builtin_test.c` and `layout_reader_test.c`;
`src/ui/view.c`; a comment in `src/platform/screen.c` and one in `transport_hid.c`;
`docs/guide/using-the-remote.md`, `docs/guide/usb.md`, `docs/internals/usb.md` and `docs/internals/architecture.md`.
The keymap, `app.c`, `view_main.c`, `README.md`, `.catalog/` and every screenshot stay as they are.
