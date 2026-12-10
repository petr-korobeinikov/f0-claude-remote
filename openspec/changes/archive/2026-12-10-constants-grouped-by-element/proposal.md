# Proposal

## Why

In `src/ui/`, the geometry of each drawn element is spread across loose `static const`s, one per line. Their types alternate line by line:
`view.c:40-44` names the title row in `ViewPoint`, `int32_t`, `int32_t`, `ViewSegment`, `size_t`.
The same holds for 84 such constants of 19 elements:
`view.c:40-78`, `view_main.c:16-54`, `view_options.c:28-45`, `:84-90`, `view_notice.c:10-20`, `view_plate.c:6-8` and `view_unassigned.c:45-47`.
A plate goes to `view_plate_*` as a point plus a width, two arguments, at 14 calls, four of them built from a compound literal in `view_main.c:374-402`.
The owner raised it in an Air note on `view.c:40-44` on 2026-12-09: "то один тип переменной, то другой - все пляшет. Хочу порядок".
It is item 3 of the owner's cleanup of the C code before the constructor.

Decisions:

- **This change covers item 3 whole:** every element's constants, and the plate as a shape.
- **One `static const` anonymous struct per element, named by the prefix its constants share now:**
  a `typedef` for each would add 19 types, each used by one object (`design.md`).
- **The fields keep one order:** shapes, then points, then `int32_t`, then `size_t`; within a type, in the order the element is drawn.
- **`ViewPlate` holds a plate's `x`, `y` and `width`, in `view_plate.h`,**
  and `view_plate.c` keeps its height, as it does now.
- **No pixel moves, and `geometry-shapes`' host trace proves it:** every commit's trace equals the trace of `develop` at this plan's base.
- **No spec delta: `.openspec.yaml` sets `skip_specs: true`.** No requirement changes,
  and every grep the specs run over `src/ui` prints what it printed (`design.md`, Context).
- **Relatively simple:** a mechanical regrouping, which the trace checks.
  It is implemented on `feature/constants-grouped-by-element` all the same, by the owner's call of 2026-12-09 that every plan of this cleanup gets its own branch.
- **It builds on `develop` alone:** no plan is queued.
- **It lands as `refactor(view): group each element's constants`.**

## What Changes

- Each element's loose constants become one struct named for the element, such as `view_title`, `view_main_legend` or `view_notice`.
- `ViewPlate` joins `view_plate.h`. `view_plate_draw_frame`, `solid`, `outline`, `fill` and `unassigned` take it in place of a point and a width,
  and `view_plate_narrowed` cuts a plate to its hold's width.
- Every board stays as it is, pixel for pixel.

## Capabilities

### New Capabilities

None.

### Modified Capabilities

None: the change sets `skip_specs: true`.

## Impact

Changed: `src/ui/view.c`, `view_main.c`, `view_options.c`, `view_notice.c`, `view_plate.h`, `view_plate.c`, `view_unassigned.c`.
The core, the platform, the tests, `README.md` and `docs/` stay as they are: `architecture.md`'s `view_plate` row, "Draws the parts of a plate", stays true.
