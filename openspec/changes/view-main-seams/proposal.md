# Proposal

## Why

This change covers four of the five seams of `src/ui/view_main.c`, the part of the owner's cleanup item 9 for that file;
the fifth, the plate of a ring's button, is a change of its own, forced by the spec budget:
moving the plate rewrites `host-tests`' `The core says whether a tap or a hold is assigned` and `The core shares a plate between its halves`,
244 and 352 words whole, past the 550 one spec document may hold.
At `fc61f45` `view_main.c` holds 502 non-blank lines and six tasks:
a mark's picture (`:203-228`), a label on a line of the small font (`:239-334`),
OK's button (`:56-74`, `:230-237`, `:469-554`), the battery (`:90-98`, `:356-376`),
the plate of a ring's button, and the board that places them all.
`openspec/config.yaml`'s Engineering gives a file one screen and one task, stated with no "and",
and the owner's cleanup of the C code runs before the constructor.

Decisions:

- **Four files split off, each behind a header its every consumer needs whole:**
  `view_mark`, `view_label`, `view_ok_button` and `view_battery` (`design.md`).
  `view_main.c` keeps the plates, the `Sent:` row, the legend, Back's plate and the board's order of drawing.
- **The plate follows once this change lands,** as a plan of its own:
  its `ViewMainPlate`, its halves (`:378-456`) and its label's place in a half (`:247-284`, `:336-354`).
  This change words `host-tests`' assigned scenario so that move rewrites `The core shares a plate between its halves` alone.
- **Code moves as it is:** the cast at `:589` (item 10), the loops from `0` (item 12) and a `FuriString` per half per frame stay.
- **No pixel moves:** `geometry-shapes`' host trace proves it at every commit.
- **Four scenarios of `app-screen` and `host-tests` follow the code to its new files;** no requirement's text changes.
- **Relatively simple:** code moves across files, and the trace checks every pixel.
  It is implemented on `feature/view-main-seams` all the same, by the owner's call that every plan of this cleanup gets its own branch.
- **It builds on `develop` alone,** the first of item 9's four queued plans.
- **It lands as `refactor(view): split four parts off the main board`.**

## What Changes

- `src/ui/view_mark.c` gives a label's mark its picture.
- `src/ui/view_label.c` measures, cuts and draws a label on a line; `ViewMainLabel` becomes its `ViewLabel`.
- `src/ui/view_ok_button.c` draws OK's button, with its large microphone and its constants.
- `src/ui/view_battery.c` draws the battery, with its constants.
- `view_main.c` calls the four; every board stays as it is, pixel for pixel.
- `docs/internals/architecture.md` names the four files.

## Capabilities

### New Capabilities

None.

### Modified Capabilities

- `app-screen`: `The main screen draws the cells it is handed` greps the marks' pictures in `view_mark.c` and `view_ok_button.c`, and the flash's files for a box.
- `host-tests`: `The core says how many cells a charge fills` finds `charge_cells` in `view_battery.c`;
  `The core says whether a tap or a hold is assigned` finds OK's two lines in `view_ok_button.c`.

## Impact

New: `src/ui/view_mark.h`, `view_mark.c`, `view_label.h`, `view_label.c`, `view_ok_button.h`, `view_ok_button.c`, `view_battery.h`, `view_battery.c`.
Changed: `src/ui/view_main.c`, `docs/internals/architecture.md`.
The core, the platform, the tests and `README.md` stay as they are.
