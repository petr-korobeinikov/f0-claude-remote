# Proposal

## Why

`openspec/config.yaml`'s `rules.specs` asks a scenario's THEN for an invariant or a relation, "never a coordinate, a size in pixels",
and a requirement for a value by its key; `c5af242` brought the rule in from the copier-f0 template.
`rg -e '\b(x|rows?)\s+\d' -e '\d+\.\.\d+' openspec/specs` finds 51 lines in ten live specs
(`main-screen` 14, `status-row` 11, `layout-notice`, `plate-fit` 6 each, `layout-block-notice`, `layout-folder` 4 each, `app-screen`, `layout-fields` 2 each, `layout-switch`, `options-layout-row` 1 each),
and `main-screen` and `app-screen` give three sizes in rows: `38 rows lower`, `2 rows under the plate's top`, `a mark of 4 rows, one of 7`.
`spec-values-by-name` left them as a change of its own; this is the fifth item of the owner's spec cleanup after the template update.

- **How hard:** complex - 22 requirements in ten capabilities, each coordinate traded for the relation it measured, checked against `src/ui/` and `src/core/plate_fit.c`;
  planned and implemented on `feature/update-copier-f0`, by the owner's call that the cleanup rides on the update's branch.
- **Rigor:** lite - no API, contract, migration or security in it.
- **This change covers the item whole.**
- **Builds on `develop` and the four cleanup commits on `feature/update-copier-f0`; no queued plan changes any of the 22 requirements or names a coordinate.**
- **Lands as `docs(specs): state coordinates as relations`.**
- **A coordinate becomes the relation the requirement already states or the board the scenario already names** -
  centered, short of the legend, at its least, past the mark by the mark's gap, outside a named place -
  instead of new boards drawn for frames no board shows, since each holds for its scenario's fixture in the code as it stands: a lone mark centered by `plate_fit_offset`, a plate at its least by `view_ring_plate_place_halves`, the gaps by `view_label_mark_gap` and `view_status_row`.
- **A count stays** - `8 dots, 4 rows of 2`, `12 dots` - as `rules.specs` lets a count into a THEN.
- **Right's plate ends where it clears the recess's diagonal,** the reason `view_main_right_widths` gives at `src/ui/view_main.c:61`, in place of `x 99, or 107 to 117 by 2`.
- **The archived deltas keep their coordinates** - instead of rewriting them as `spec-values-by-name` did for its hook - since no hook reads coordinates and each was true when archived.
- **Terms and lasting decisions: none.** `the recess's diagonal`, `the name's place` and `the battery's place` are the boards' own.

## What Changes

- Each THEN that placed a label, a mark, a plate or a line of the notice by x and rows states where it stands as a relation or a board.
- Each requirement that gave an edge by x - the name's place, the legend's start, the sent label's start and end, Right's plate - names what lies there.
- No scenario's verdict changes; no file under `src/` or `test/` changes.

## Capabilities

### New Capabilities

None.

### Modified Capabilities

- `app-screen`: A voice cut by the link has a screen of its own; The battery takes the legend's place; The main screen draws the cells it is handed.
- `layout-block-notice`: The launch tells of a block not loaded.
- `layout-fields`: A layout file is text, a field a line.
- `layout-folder`: Layout files lie in one folder of the SD card.
- `layout-notice`: The launch names a rejected layout file; The notice outlasts a change of link; The notice says where.
- `layout-switch`: The next layout's cell opens the next file.
- `main-screen`: A label is cut to its half; A long text does not slow the screen; An unassigned half shows dots; OK's unassigned half keeps its dots off the diagonal; Where a label stands.
- `options-layout-row`: Left and Right on the layout's row move to another layout.
- `plate-fit`: A plate's halves fit their labels; Halves too wide for their plate.
- `status-row`: The status row names the layout; A long name is cut; A sent label is cut to the row; The status row says there is no next layout.

## Impact

- Ten main specs under `openspec/specs/` on sync.
- The device probes beside the repository keep their regions in x and rows: a probe is a check, and its numbers live in it.
- `developer-guide`'s `Development holds the moved lines`, a past move rather than behavior, stays for a change of its own.
