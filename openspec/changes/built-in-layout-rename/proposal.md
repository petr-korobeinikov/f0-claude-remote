# Proposal

## Why

This change covers the item whole.
The built-in layout and the example file `docs/layouts/10-default.txt` share the name `Default`
(`src/core/layout_builtin.c:10`, `docs/layouts/10-default.txt:3`),
so a status row that reads `Default` does not say whether the file loaded or the remote fell back to the built-in layout.
`layouts-guide` shipped the file under that name on 2026-12-08, and its proposal left this rename to a change of its own.

Decisions:

- **The built-in layout is named `Built-in`,** not `Built In`:
  the owner's pick of 2026-12-08, the adjective as American English spells it.
  It is to stand whole, under the 60 px `status-row` cuts at; task 1.1 measures it.
- **`10-default.txt` keeps `Name: Default`,** the owner's call of 2026-12-08: the row then tells the file from the fallback.
- **The board `D_layout_default` keeps its name and gets `Built-in` drawn in the name's place,**
  not a new board: the name stands for the state, no file loaded,
  and `main-screen`, `status-row` and `layout-notice` cite it.
- **`status-row`'s scenario `Default` keeps its title,** as it names the launch with no folder, not the layout's name.
- **`user-guide` stays as it is:** its `Default` in `The cells` and `On the device` is the file's `Name`.
- **Relatively simple, so implemented on `develop`:** one string, one assertion, three doc lines and one board.
- **It builds on `develop` alone.**
- **Lands as `feat(layout): name the built-in layout Built-in`.**

## What Changes

- The built-in layout's name: `Default` becomes `Built-in`, in the core and its suite.
- The status row, the voice screen's row and the notice of a rejected file read `Built-in` where the built-in layout is in use.
- `docs/guide/layouts.md:9`, `:127` and `docs/guide/using-the-remote.md:47` name the built-in layout `Built-in`.
- The canvas's `D_layout_default` reads `Built-in`.

## Capabilities

### New Capabilities

None.

### Modified Capabilities

- `status-row`: the built-in layout's name is `Built-in`.
- `layout-notice`: `No layout to open` reads `Built-in`.
- `host-tests`: the built-in layout's suite pins `Built-in`, and `"Default"` is spelled nowhere under `src/`.

## Impact

- `src/core/layout_builtin.c`, `test/layout_builtin_test.c`.
- `docs/guide/layouts.md`, `docs/guide/using-the-remote.md`.
- The Claude Design canvas, board `D_layout_default`.
- No screenshot under `asset/screenshot/` shows the name: each predates it (`8b7fd00` before `92afd46`).
