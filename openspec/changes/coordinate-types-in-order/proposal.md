# Proposal

## Why

The canvas takes positions as `int32_t` and sizes as `size_t`,
and where the UI adds a size to a position it casts by hand:
at `4d4e333`, `git grep -c -E '\((int32_t|size_t|uint8_t)\)' -- src/ui` prints 14 lines over six files,
`view_main.c:5`, `view_rectangle.c:4`, `view_unassigned.c:2`, `view_notice.c:1`, `view_options.c:1`, `view_plate.c:1`.
Two values hide the same seam with no cast:
`view_line.c:3` types a line's rows `uint8_t` and `:7` cuts an icon's `uint16_t` height to it,
and `view_main.c:17` types the gap after a mark `int32_t`, which `:231` and `:248` add to sizes.
`view_main.c:314` narrows the battery's width to `uint8_t` for `charge_cells`, the one core function counting pixels in a byte.
It is item 6 of the owner's cleanup of the C code before the constructor.

Decisions:

- **This change covers item 6 whole:** every cast and silent mix of the UI's coordinates, each one going or kept with its reason (`design.md`).
- **The item ends at `src/ui/` and the core function it calls:**
  the grep's matches under `src/platform/` are no coordinate:
  `app.c:197` is `sizeof(uint8_t)`, and `layout_source_file.c:27`, `:88`, `:110` meet the storage API's `uint64_t` size and `int32_t` offset.
- **A size turns into a position inside a shape's function, or at the line taking a size from the core or the SDK:**
  `view_rectangle_point` and `view_rectangle_rows` take the casts the callers write field by field.
- **`charge_cells` counts cells in `size_t`,** as `plate_fit` and `scrollbar_thumb` count pixels;
  its suite takes a failing test first, as `config.yaml` requires of the core.
- **`ViewMainHalf` gives way to `ViewPlate`,** the type `constants-grouped-by-element` adds:
  a half is a plate on its plate's row.
- **No pixel moves:** `geometry-shapes`' host trace proves it at every commit.
- **No spec delta: `.openspec.yaml` sets `skip_specs: true`.**
  `host-tests`' requirement on the cells holds for any count of them, and no grep the specs run over `src/ui` reads a type or a cast (`design.md`, Context).
- **Complex:** a core interface, two shape functions and a type's removal across the UI, read commit by commit;
  implemented on `feature/coordinate-types-in-order`, as the owner's call of 2026-12-09 puts every plan of this cleanup on its own branch.
- **It builds on `constants-grouped-by-element`, `source-file-skeleton` and `instance-field-paragraphs`, in that order;**
  the design names constants as the first leaves them and cites lines at `4d4e333`.
- **It lands as `refactor(view): put the coordinate types in order`.**

## What Changes

- `view_rectangle.h` gains `view_rectangle_point` and `view_rectangle_rows`; the lattice of an unassigned half, the scrollbar's thumb and `view_rectangle_middle` place through them.
- `charge_cells` takes and answers `size_t` cells, and its suite pins a bar wider than a byte.
- The halves of a main-board plate are `ViewPlate`s.
- A line's rows become `int32_t`, the gap after a mark `size_t`; a cast `uint16_t`'s promotion makes redundant goes.
- Every board stays as it is, pixel for pixel.

## Capabilities

### New Capabilities

None.

### Modified Capabilities

None: the change sets `skip_specs: true`.

## Impact

Changed: `src/core/charge.h`, `charge.c`, `test/charge_test.c`;
`src/ui/view_rectangle.h`, `view_rectangle.c`, `view_main.c`, `view_options.c`, `view_unassigned.c`, `view_notice.c`, `view_line.c`.
`README.md` and `docs/` stay as they are: no row of `architecture.md` changes its truth.
