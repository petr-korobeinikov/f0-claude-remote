# Proposal

## Why

Where the main screen flashes is picked by the acting cell's action:
`view_main_draw_flash` holds a case for each of the 15 actions, nine of them with a place (`src/ui/view_main.c:130-171`).
A layout of the buttons gives a button any action (`src/core/layout.h:29-37`),
and the order for the sketch `D_layout_read` already puts Enter on Up's hold
(`canvas-orders/2026-11-28-layouts.md:32`, beside the repository):
by its action that hold would flash OK's half (`view_main.c:145-149`), not the plate held.
Each place also stands twice:
the eight boxes' 32 numbers (`:134-160`) follow from the 24 of the four plates' outlines and fills
(`:84-85`, `:90-91`, `:111-112`, `:117-118`), and OK's diagonal is written at `:102` and at `:147`.
`side-arrows` and `recess-from-the-case` left the boxes underived, each one row of its board
(`design.md:22` of each, under `openspec/changes/archive/`), which held while each action stood in one cell.
`labels-from-the-layout`, landed as `3a7e7f6` in the chain that turns the built-in layout into data,
handed the view the cell that acted (`src/ui/view_state.h:18`) and left the flash's place to this change
(`openspec/changes/archive/2026-12-03-labels-from-the-layout/proposal.md:18-22`).

Decisions:

- **This change takes the flash's place whole, and nothing else of the chain:**
  the buzz, the flash's time and the deed stay read off the action (`src/core/feedback.c`, `deed.c`),
  and voice still ends on OK's release (`src/core/keymap.c:129`, `:164-169`), each a later link's.
- **Where a half stands is the main board's to say, in the UI,** not the cell's, nor the core's:
  it is `D_Main`'s geometry, and a layout names no pixel (`layout.h:24-33`).
- **OK's hold inverts its half as the other nine cells do theirs, though no board draws it,**
  not kept dark by a rule of the UI on which cells flash:
  that is the core's to say, and it never says so of that half today,
  whose cell starts voice, with no flash time (`src/core/layout_builtin.c:62-63`, `feedback.c:41`).
- **`app-screen`'s requirement is removed and added under another name,** not modified:
  its scenario `An action read for the flash alone` goes (`openspec/specs/app-screen/spec.md:346-348`),
  and OpenSpec 2.2.0's `validate` refuses a modified requirement that `omits scenario(s) the current spec still has`,
  as `side-arrows` met (`openspec/changes/archive/2026-11-14-side-arrows/specs/button-actions/spec.md:3-5`).
- **The frames are proved on the device as `labels-from-the-layout` proved its own,
  by the walk of Back's taps and the owner's four presses,** not by all nine:
  a frame with no flash shows every half's columns, and one function inverts a half of any plate (`design.md`, Test seams).
- **Relatively simple, so implemented on `develop`:**
  one file of the UI is redrawn from one description of its plates,
  with no header, rule or suite changed.
- **It builds on `develop` alone:** `openspec list` shows no queued plan.
- **It lands as `refactor(view): flash the half the cell stands in`.**

## What Changes

- The main board holds where each half of its four plates stands once:
  the plate's outline and fill, the label's place and the flash follow from it.
- A flash inverts the half the acting cell's label stands in, whichever action that cell holds:
  the UI reads no action.
- One function paints either half of OK's diagonal, for the hold's fill as for a flash.
- Every frame stays: no board, key, buzz, flash time or deed changes.

## Capabilities

### New Capabilities

None.

### Modified Capabilities

- `app-screen`: the main screen flashes the half the acting cell stands in, and reads no action.

## Impact

`src/ui/view_main.c` alone.
`view_main.h`, `view_plate`, `view.c`, the core, the platform, `test/`, `README.md` and `docs/` stay as they are:
`docs/internals/architecture.md:42` gives the file's task and `:73` that a cell flashes, neither how its place is found.
