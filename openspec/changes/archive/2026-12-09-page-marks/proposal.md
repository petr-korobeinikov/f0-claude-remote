# Proposal

## Why

A file can send `pageup` and `pagedown` since `keys-the-transport-lacks`,
but its `mark` reads one of seven (`src/core/layout_reader.c:76-84`), so `30-read.txt:8` and `:14` label the page keys with the plain arrows `Up` and `Down`,
which the built-in layout gives the arrow keys.
The canvas draws a picture for each, `Icons`' `I_pgup` and `I_pgdn`, 7×6,
on `D_layout_read` at `1795855564-893b` and, full size in a shared plate, on `D_share_marks` at `1796811664-d426`.
It comes now as the last of `noteShare`'s rest, `tap-shares-its-plate` having landed (`56c45de`).

Decisions:

- **This change covers the item whole:** the two marks read, drawn and written down; no other key gets a mark.
- **A file names them `PageUp` and `PageDown`, in either case,** as the keys are `pageup` and `pagedown` (`layout-keys`),
  not `PgUp` and `PgDn`, the canvas's picture names, which stay unknown marks.
- **`30-read.txt`'s taps of Up and Down take the page marks and keep their texts,**
  so the guide's first block (`docs/guide/layouts.md:28-31`, lines 1 to 9) still shows all five fields.
- **`D_share_marks` becomes a scenario as drawn:** the live canvas, `1796817502-56bb`, serves it with the same sha256.
- **Relatively simple, so implemented on `develop`:** two enumerators, two rows of the reader's table, two cases of the view's `switch` and two pictures, with no signature changed.
- **It builds on `develop` alone:** `openspec list` shows no queued plan.
- **It lands as `feat(layout): mark the page keys`.**

## What Changes

- A block's `mark` may read `PageUp` or `PageDown`; the main screen and `Sent:` draw each as its own picture.
- `30-read.txt` labels its page keys with them.
- The guide lists nine marks.

## Capabilities

### New Capabilities

None.

### Modified Capabilities

- `layout-labels`: a mark reads one of nine names.
- `main-screen`: the page marks' pictures, and `D_share_marks` as a scenario.
- `app-screen`: `Named by the layout alone` counts ten pictures.
- `user-guide`: the guide names nine marks.

## Impact

Changed: `src/core/layout.h`, `src/core/layout_reader.c`, `test/layout_reader_test.c`, `src/ui/view_main.c`;
new `asset/image/page_up.png` and `page_down.png`;
`docs/guide/layouts.md`, `docs/layouts/30-read.txt`.
The platform, `README.md` and `docs/internals/` stay as they are.
