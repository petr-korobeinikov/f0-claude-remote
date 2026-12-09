# Proposal

## Why

The UI keeps shapes as loose scalars and hands them to the canvas one coordinate at a time.
OK's face is four `static const` edges with its diagonal (`src/ui/view_main.c:22-29`),
turned back into a width and a height with `+1`, `+3` and `(size_t)` casts at `:384-388` and `:421-427`;
the options' preview frame is five scalars (`src/ui/view_options.c:24-28`) unpacked twice at `:41-52`;
the scrollbar's track is three (`:68-78`), `Sent:`'s room two (`view_main.c:19-21`).
Four geometry types exist and none is shared: `ViewMainPoint`, `ViewMainHalf`,
`ViewUnassignedStroke` and `ViewUnassignedHalf`, whose builder takes a rectangle as four arguments (`src/ui/view_unassigned.h:21`).
The SDK names no point or rectangle: the canvas takes loose `int32_t` positions and `size_t` sizes
([`canvas.h`](https://developer.flipper.net/flipperzero/doxygen/canvas_8h.html), `.ufbt/current/sdk_headers/f7_sdk/applications/services/gui/canvas.h:341-447`).
It comes now, in the owner's cleanup of the C code before new work, so that `drawn-coordinates-named` can name the bare literals as shapes.

Decisions:

- **This change covers the first half of the owner's item 1:** the shared types, the `static const` groups and the helpers that take a rectangle;
  the roughly 49 draw calls with bare literals are `drawn-coordinates-named`'s, planned on top of this one.
- **Three shared types, `ViewPoint`, `ViewRectangle` and `ViewSegment`, each in a header of its own name,**
  not one `view_shape.h`: a file's name prefixes its content (`openspec/config.yaml`, Engineering), and `ViewShapeRectangle` reads worse at every use (`design.md`).
- **The rectangle and the segment draw themselves through the canvas,**
  so a shape crosses to a draw call whole, as the owner asked, rather than unpacked at every call.
- **No pixel moves, and a host trace proves it:**
  the UI built on the Mac against recording stubs of the SDK calls it makes, handed a fixed set of states,
  prints every canvas call; develop's trace and the change's are equal.
  The device is not needed: the canvas is the UI's only output (`src/platform/screen.c`'s draw callback calls `view_draw` alone).
- **No spec delta: `.openspec.yaml` sets `skip_specs: true`,**
  as no requirement changes; the greps `app-screen`, `host-tests`, `options-scroll` and `source-layers` run over `src/ui` print what they print (`design.md`, Context).
- **Complex, so implemented on `feature/geometry-shapes`:**
  five new files and five changed across the UI, an interface the next plan builds on, and the trace's instrument; read commit by commit.
- **It builds on `develop` alone:** no plan is queued.
- **It lands as `refactor(view): turn coordinate groups into shapes`.**

## What Changes

- `src/ui/view_point.h`, `view_rectangle.h`/`.c` and `view_segment.h`/`.c` hold the shared types and their functions.
- OK's face, the preview's frame, the scrollbar's track and `Sent:`'s place become shapes; the `(size_t)` casts and the `+1`, `+3` edges go.
- `view_unassigned_half` takes a `ViewRectangle`; `ViewUnassignedHalf` holds its area and its cross as shapes.
- `ViewMainPoint` and `ViewUnassignedStroke` give way to `ViewPoint` and `ViewSegment`.
- Every board stays as it is, pixel for pixel.

## Capabilities

### New Capabilities

None.

### Modified Capabilities

None: the change sets `skip_specs: true`.

## Impact

New: `src/ui/view_point.h`, `view_rectangle.h`, `view_rectangle.c`, `view_segment.h`, `view_segment.c`.
Changed: `src/ui/view_main.c`, `view_options.c`, `view_plate.c`, `view_unassigned.h`, `view_unassigned.c`;
`docs/internals/architecture.md` gains the new files' rows.
The core, the platform, the tests and `README.md` stay as they are.
The trace's instrument lives beside the repository, in `canvas-check/trace/`.
