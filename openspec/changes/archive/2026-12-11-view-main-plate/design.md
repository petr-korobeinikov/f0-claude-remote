# Design

## Context

See `proposal.md`, Why. The change lands in the UI, `src/ui/`. Lines cite `view_main.c` at `49b3aee`;
none of the queued plans before it changes the file.

| Fact | Where |
|---|---|
| 1. The plate draws from its row, the layout of the buttons, the flash and the look, and reads nothing else of the board | `:228-284` |
| 2. The plate is the board's one flash and its one `plate_fit(` | `:244`, `:278-282` |
| 3. The board draws the four plates through two functions of its own, in its order | `:286-311` |
| 4. The build, `clang-tidy` and the trace take every `.c` of `src/ui/`; `clang-tidy` checks each `.h` on its own | `application.fam:15`; `.mise/tasks/clang-tidy:19`; `canvas-check/trace/trace.sh` |
| 5. `architecture.md` names every file of `src/` once | `internals-guide`'s `Files` |

## Goals / Non-Goals

**Goals:** `view_ring_plate`, one task; `view_main.c` calling it; every board as before.
**Non-Goals:** the `FuriString` per half per frame (`proposal.md`); `view_main.c:329`'s cast, which `option-values-once` keeps.

## Decisions

`view_ring_plate`'s one task: "Draws one of the ring's plates, halved by its labels' widths".

| `view_main.c` at `49b3aee` | In `view_ring_plate` |
|---|---|
| `ViewMainPlate`, its comment, `:14-22` | `ViewRingPlate`, in the header |
| `view_main_label_spacing`, `:24-35` | `view_ring_plate_label_spacing` |
| `view_main_label_colors`, `:74-77` | `view_ring_plate_label_colors` |
| `view_main_fit_label`, `:163-175` | `view_ring_plate_fit_label` |
| `view_main_label_measure`, its comment, `:177-187` | `view_ring_plate_label_measure` |
| `view_main_draw_label`, `:189-204` | `view_ring_plate_draw_label` |
| `view_main_place_halves`, `:206-224` | `view_ring_plate_place_halves` |
| `view_main_draw_plate`, its comment, `:226-284` | `view_ring_plate_draw`, public, the comment above it in the `.c` |

```c
/* view_ring_plate.h */
#pragma once

#include <gui/canvas.h>
#include <stdbool.h>
#include <stdint.h>

#include "../core/keymap_key.h"
#include "../core/layout.h"
#include "../core/plate_fit.h"
#include "../core/unassigned_look.h"

/* edge is the outline's column the plate keeps; beside it stand the tap, the joint, then the
 * hold. */
typedef struct {
    KeymapKey key;
    int32_t y;
    int32_t edge;
    bool edge_left;
    PlateFitPlate fit;
} ViewRingPlate;

void view_ring_plate_draw(
    Canvas* canvas,
    const ViewRingPlate* plate,
    const Layout* layout,
    const LayoutCell* flash,
    UnassignedLook look);
```

`view_ring_plate.c` keeps the source order the config gives: its header, then `../core/layout_cell.h`, `view_label.h`, `view_mark.h`, `view_plate.h`, `view_point.h`;
the spacing, the colors, the static functions in `view_main.c`'s order, `view_ring_plate_draw` last.
Each body stays as it is but for the names it calls and the type it takes.
`view_main.c` drops `../core/layout_cell.h` and `view_mark.h`, which only the plate reads, and includes `view_ring_plate.h`;
it keeps `../core/plate_fit.h` for the `PlateFitRange` its widths name.
Its four rows become `ViewRingPlate`, and the ring and the side actions call `view_ring_plate_draw` where they call `view_main_draw_plate`.

- **`view_ring_plate`,** not `view_arrow_plate`: an arrow names a mark and a key here (`layout.h:17`, `transport_key.h:7`),
  and a layout may put any label on these plates; `main-screen` calls them "the ring's four plates" (`main-screen/spec.md:35`).
- **The four rows and their widths stay on the board,** handed by pointer,
  not kept in the new file behind a key: a table by `KeymapKey` would hold empty rows for OK and Back,
  and Right's widths follow the recess the board draws (`:91`, `:292`).
  OK keeps its position in its file because it draws one button; this file draws four alike.
- **`ViewRingPlate` is a value in the header,** as `ViewPlate` (`view_plate.h:10-15`) and `PlateFitPlate` (`plate_fit.h:19-23`) are,
  not an opaque type: the board declares four constants of it.
- **The label's spacing and colors go with the plate:** the fit, the measure, the cut's room and the label's line read them (`:167-171`, `:196`, `:273`, `:275`), and nothing of the board does.
- **The legend and Back's plate stay:** fixed plates with no cells (`:154-161`, `:302`, `:306-310`).
- **`view_main`'s row keeps its task,** "Draws what only the main board shows", true of what it keeps.
- **The row of `architecture.md`** goes after `view_battery`'s, `:65` at `49b3aee` and `:66` after `option-values-once`'s row, with the main board's other parts;
  `name-width-once`'s row goes after `view_fit`'s, below it.

`ViewRingPlate` plays none of the SDK roles `openspec/config.yaml` lists;
no SDK header under the checkout's `.ufbt/current/sdk_headers` names `view_ring_plate` or `ViewRingPlate`.

**Test seam.** `geometry-shapes`' trace: `trace.sh` compiles every `.c` of `src/ui/` (fact 4), and equal traces draw equal pixels.
No host test: the plate renders what `plate_fit` and `layout_cell` decide, each pinned by its suite.

## Risks / Trade-offs

- A moved function calls a name `view_main.c` keeps → the build stops at it.
- A constant moves with a value changed → the trace differs.
- The header misses an include its declarations need → `mise run clang-tidy` checks it on its own and stops at it.
