# Design

## Context

See `proposal.md`, Why. The change lands in the UI, `src/ui/`; the core and the platform stay. Lines cite `49b3aee`.

| Fact | Where |
|---|---|
| 1. The status row sets the large font and cuts every title to `width`, 60, but `No next layout`, cut to `wide_width` | `view_status_row.c:12`, `:20-21`, `:27`, `:37-43`; `view.c:35` |
| 2. The options board sets the small font, cuts the name to `layout_name_width`, 60, and centers the cut | `view_options.c:52-53`, `:61`, `:146-153`, `:195` |
| 3. `view_fit_str` cuts in whatever font the canvas holds | `view_fit.c:8-17` |
| 4. A cut keeps the longest start within the width less `...`, which measures 8 px in the large font and 5 in the small | `openspec/changes/archive/2026-12-07-layout-name-in-the-status-row/design.md:17`, `:20` |
| 5. `OpenSpec review` reads `OpenSpec...` in the status row, `OpenSpec re...` on `E_options_layout_long` | `status-row`'s `A long name`; `canvas-check/options_layout_boards.py:30`, `:107-108`, beside the repository |
| 6. Every title of the row is cut at the name's width, by decision | `openspec/changes/archive/2026-12-07-layout-name-in-the-status-row/design.md:48-49` |
| 7. A value of a unit's own that others read is declared `extern const` in its header, defined in its `.c` | `layout_builtin.h:5`, `transport_usb.h:5` |

## Goals / Non-Goals

**Goals:** the width a layout's name is cut to written once and read by both boards; the specs' prose on the cut true to facts 4-5.

**Non-Goals:**

- One text for the name on both boards: the boards draw each font as now (fact 5), and every pixel stays.
- `wide_width`, 85: `No next layout`'s alone (fact 1).
- A host suite for `src/ui`: it builds for the device alone (`openspec/config.yaml`, Platform).

## Decisions

- **`src/ui/view_layout_name.h`, `.c`,** its task: "Gives the width a layout's name is cut to".
  The header declares `extern const size_t view_layout_name_width;`, the `.c` defines it, 60,
  with one comment on why 60: a name cut to it ends short of the status row's legend,
  a cut running up to 2 px past its width (the design fact 4 cites, `:41`).
  The name follows the prefix rule; no SDK role applies, a width being plain data.
- **`extern const` beat a function, as `view_screen()` returns its rectangle (`view_screen.h:5`):**
  a function adds a second name for one value, and fact 7 keeps a value in its `.c` the same way.
  A `static const` in the header lost too: the value would sit in the interface, copied into every includer.
- **A unit of its own beat `view_status_row.h` exposing the width:**
  that header serves the boards that draw a status row (`view.c`, `view_voice.c`);
  the options board would need a part of it, which the config's header rule answers with a second header.
- **A width beat a unit that cuts a name:**
  each board cuts in its own font and places the cut its own way, at x or centered (facts 1-2),
  and the row cuts every title, not the name alone, at it (fact 6); the number is all they share.
- **`view_status_row.c`** drops `width`; `view_status_row_draw` hands `view_layout_name_width` to `view_status_row_draw_fit`.
  `wide_width` and its comment stay.
- **`view_options.c`** drops `layout_name_width` and its comment from `view_options_row_items`;
  `view_options_draw_layout` hands `view_layout_name_width` to `view_fit_str`.
- **The specs:** `status-row`'s `A long name is cut` reads alike "in every status row", where it said "on every board";
  `options-layout-row` cuts the name "at the width of" that requirement, "in the options' smaller font",
  where it said "cut as" it, which reads as 52 px and `OpenSpec...` (fact 5). Every scenario stays as written.
- **The docs:** `architecture.md` gains `view_layout_name`'s row after `view_fit`'s, with the task above;
  `docs/guide/layouts.md:63`'s "cut as the top row cuts it" becomes "cut with `...` past the top row's 60 px, in smaller letters".

**Test seams.** None on the host, the UI having no suite.
`git grep` proves one 60 and four readers;
the host trace, `canvas-check/trace/trace.sh` in the working files folder, proves every pixel kept:
its driver draws the status row and the options' `Layout` row with a name too long for either, and builds every file of `src/ui/`, the new one included.

## Risks / Trade-offs

- `option-values-once` moves `view_options.c`'s lines below `:76` → the tasks name symbols, not lines.
