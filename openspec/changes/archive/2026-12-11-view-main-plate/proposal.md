# Proposal

## Why

This change covers whole the follow-up `view-main-seams` named, the fifth seam of `src/ui/view_main.c`:
the plate of a ring's button (`openspec/changes/archive/2026-12-10-view-main-seams/proposal.md`, Decisions).
At `49b3aee` the file holds 287 non-blank lines and two tasks:
the plate, halved by its labels' widths (`:14-35`, `:74-77`, `:163-284`),
and the board, which places the ring's four plates beside the legend, the `Sent:` row and Back's plate (`:37-72`, `:79-161`, `:286-333`).
`openspec/config.yaml`'s Engineering gives a file one screen and one task, stated with no "and",
and the owner's cleanup of the C code runs before the constructor.

Decisions:

- **This change covers the plate whole:** its type, its label's spacing and colors, the fit, the measure, the label in a half, the halves and the plate's drawing
  move to `src/ui/view_ring_plate.c`, behind `view_ring_plate.h` (`design.md`).
- **The board keeps where each plate stands:** the four plates' rows and the widths each may take;
  the recess, the legend, Back's plate, the `Sent:` row and the order of drawing stay with them.
- **Code moves as it is,** its names but its prefix:
  the `FuriString` each half allocates every frame (`:269`, `:276`), which `view-main-seams` kept and the owner weighed and left out, stays.
- **No pixel moves:** `geometry-shapes`' host trace proves it, with no walk on the device.
- **Two scenarios follow the code to its new file;** no requirement's text changes:
  `host-tests`' `By that answer alone` of `The core shares a plate between its halves`, as `view-main-seams` worded it,
  and `app-screen`'s `No box of the flash's own`, whose grep names `view_main.c` among the files that flash a half,
  which `view-main-seams` did not count and which, left alone, would pass over a file that flashes nothing.
- **Relatively simple:** code moves across files, and the trace checks every pixel.
  It is implemented on `feature/view-main-plate` on Opus 5.5 at `high` all the same,
  by the owner's call that every plan of this cleanup gets its own branch.
- **It builds on `option-values-once`, then `battery-timers-loops-marks`:**
  the first leaves `view_main.c:329`'s cast and adds a row to `architecture.md` above this change's;
  the second leaves `src/ui/` alone, and its `No table sized by its rows` names the widths by role, "the widths an arrow's plate may take",
  which stay in `view_main.c` and stay true.
  `other-link-once` and `name-width-once`, queued before this change, touch none of its files.
- **It lands as `refactor(view): give the ring's plate a file`.**

## What Changes

- New `src/ui/view_ring_plate.h` and `view_ring_plate.c` draw one of the ring's four plates from the two cells a layout of the buttons gives its button.
- `view_main.c` keeps the four plates' rows and calls `view_ring_plate_draw` for each.
- `docs/internals/architecture.md` names the new file.
- Every board stays as it is, pixel for pixel.

## Capabilities

### New Capabilities

None.

### Modified Capabilities

- `host-tests`: `The core shares a plate between its halves` finds `plate_fit(` in `view_ring_plate.c`.
- `app-screen`: `The main screen draws the cells it is handed` greps `view_ring_plate.c` and `view_ok_button.c` for a box of the flash's own.

## Impact

New: `src/ui/view_ring_plate.h`, `src/ui/view_ring_plate.c`.
Changed: `src/ui/view_main.c`, `docs/internals/architecture.md`.
The core, the platform, the tests and `README.md` stay as they are.
