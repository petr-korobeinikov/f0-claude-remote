# Proposal

## Why

At `74b35ae` two facts of a plate's fit are written twice.
The widest both halves may take, the last width's `most`, is `plate_fit_most` in the core (`src/core/plate_fit.c:9-11`), static,
and `src/ui/view_ring_plate.c:103` reads it again out of the plate's table, across the core's boundary,
to cap the labels it measures for `plate_fit` (`:106-108`).
The room a label takes with its margins, `before + width + after`, is summed by `plate_fit_need` (`plate_fit.c:4`), which sizes the halves,
and again by `plate_fit_offset` (`:49`), which places the label in its half.
Either copy drifting from its twin, the widest read some other way or a margin counted in one sum alone,
would measure or place a label by one fact and size its half by another, and no suite reads the UI's copy.
It is a finding of the owner's cleanup of the C code.

Decisions:

- **This change covers the item whole:** each fact gets one home in `plate_fit.c`, as `design.md` gives it.
- **The core answers the widest through `plate_fit.h`,** which the ring plate calls in place of `:103`; the room stays a static function of `plate_fit.c`, which no other file sums.
- **`host-tests`' `The core shares a plate between its halves` decides the widest too:**
  the suite pins it, and the UI reads it from the core alone.
- **No pixel moves:** `geometry-shapes`' host trace proves it, with no walk on the device.
- **Relatively simple:** one function made public, one static function and its two callers, one test and one line of the UI;
  implemented on `feature/plate-fit-sums-once` all the same, by the owner's call that every plan of this cleanup gets its own branch.
- **Rigor:** lite - no API, contract, migration or security in it.
- **Touches no term, actor or lasting decision.**
- **It builds on the queued `label-width-once`,** which changes `view_label.c` alone and leaves this change's lines and the test total as they are.
- **It lands as `refactor(plate-fit): write the widest and a label's room once`.**

## What Changes

- `plate_fit.h` gains `plate_fit_most`, the widest both halves of a plate may take together.
- `plate_fit.c` sums a label and its margins in one static function, which `plate_fit_need` and `plate_fit_offset` call.
- `view_ring_plate.c` caps the labels it measures at `plate_fit_most`'s answer.
- `test/plate_fit_test.c` gains a test pinning the widest of Up's plate and Right's.
- Every board stays as it is, pixel for pixel.

## Capabilities

### New Capabilities

None.

### Modified Capabilities

- `host-tests`: `The core shares a plate between its halves` decides the widest a plate allows, which the UI reads from the core alone.

## Impact

Changed: `src/core/plate_fit.h`, `plate_fit.c`; `src/ui/view_ring_plate.c`; `test/plate_fit_test.c`.
`README.md` and `docs/` stay as they are: `docs/internals/architecture.md:54`'s row for `plate_fit` stays true.
