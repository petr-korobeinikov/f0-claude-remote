# Proposal

## Why

This change covers the first part of the layouts queue's item 7, an unassigned half's fill and its option
(`openspec/changes/archive/2026-12-05-layout-from-a-file/proposal.md:44`):
the dots an unassigned half shows by default, on the main screen.
The option `Unassigned`, with the two pictures it adds, follows as changes of their own:
drafted whole, the design ran to 1797 words against the 880 `openspec/config.yaml:48-51` passes.
Today the main screen draws a tap or a hold that a file holding a layout of the buttons leaves unassigned
as an assigned one with no label, a hold on a black plate and a tap in an empty frame
(`src/ui/view_main.c:148`, `:156-157`, `:189`):
under a file of one block, nine more read as taps and holds, and do nothing.
The owner chose on 2026-12-04, on the canvas's `D_layout_fill_*` and `noteLayoutFills`, at `1796452723-5070`:
an unassigned half shows dots by default, since white reads as a tap and black as a hold.
It comes now that the card, the name, the notice and the labels' cut have landed (`8ffd07c` to `48c8d8b`).

Decisions:

- **Dots land first, alone,** not the item whole. The rest, each planned once the one before it has landed:
  1. an option of more than two values and a cursor over more than two rows, where the keymap holds two of each
     (`openspec/changes/archive/2026-11-15-options-backlight/design.md:22`);
  2. the option `Unassigned`: a tread plate and a cross beside the dots, its value shown as its picture,
     its line in `options.txt`, and its row first of three under a layout file,
     at 16, 31 and 46, until Layout's row brings the scroll.
- **Unassigned means no action and no label, as `layout-blocks` and `layout-actions` word it**
  (`openspec/specs/layout-blocks/spec.md:13`, `layout-actions/spec.md:29`),
  not no label alone, which would dot `10-first`'s Up, a hold that sets effort max
  (`openspec/specs/layout-folder/spec.md:19`, `:45`),
  nor no action alone, which would dot over `next layout`'s label, left standing (`layout-actions/spec.md:14`).
- **An unassigned hold shows no black plate, nor the column parting it from its tap, and OK's diagonal stands as a line,**
  not dots over the plate: the boards' rule, black reading as a hold.
- **The dots take the halves where `D_Main` places them,** not shrunk to their least, as the boards draw them:
  that is item 6 (that `proposal.md:43`), which moves a half and leaves the dots' code.
- **The code names the state, `unassigned`, and the specs its dots,** not a `fill`:
  `view_plate_draw_fill` names a hold's black one (`src/ui/view_plate.h:11`).
- **`layout-folder`'s `show no label where the file gives no cell` stands as written**
  (`openspec/specs/layout-folder/spec.md:37`), not pointed at the dots: `main-screen` holds them.
- **The guide, `README.md` and the screenshots stay** until the guide's page (that `proposal.md:45`).
- **No press is the owner's,** not a tap, which sends its key to the Mac and buzzes:
  files go over the console and frames over RPC (`design.md`).
- **Relatively simple, so implemented on `develop`:**
  one rule in a core unit of its own and one drawing unit of the UI,
  with no state, signature or platform line changed.
- **It builds on `develop` alone:** `openspec list` shows no queued plan.
- **It lands as `feat(view): show dots in an unassigned half`.**

## What Changes

- On the main screen an unassigned half shows dots, a hold's with no black plate, OK's up to its diagonal.
- The core says whether a layout assigns a tap or a hold.
- Every frame of the built-in layout stays, and every assigned half under a file.

## Capabilities

### New Capabilities

None.

### Modified Capabilities

- `main-screen`: an unassigned half shows dots, OK's kept off its diagonal.
- `host-tests`: the core says whether a tap or a hold is assigned.
- `layout-fields`: a field with no value leaves its hold unassigned, drawn as dots.

## Impact

New: `src/core/layout_cell.h` and `.c`, `test/layout_cell_test.c`, `src/ui/view_unassigned.h` and `.c`.
Changed: `src/ui/view_plate.h`, `view_plate.c` and `view_main.c`; `docs/internals/architecture.md`.
The keymap, the reader, the options, `src/platform/`, `asset/`, the guide and `README.md` stay as they are.
