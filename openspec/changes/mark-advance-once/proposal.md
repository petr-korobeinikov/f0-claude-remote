# Proposal

## Why

A label's text stands past its mark by the mark's width and `view_main_label_spacing.mark_gap`,
and at `ac731e8` `view_main.c` writes that sum three times, once for each step a label takes:
measuring it for `plate_fit` (`:270`), cutting it to its half (`:287`) and drawing it (`:316`).
Each writes it its own way: a ternary on the mark, the cut's width with the gap, the icon's width with the gap under a cast.
`coordinate-types-in-order`'s Non-Goals deferred it to a plan of its own,
and it is item 7 of the owner's cleanup of the C code before the constructor.

Decisions:

- **This change covers item 7 whole:** the three sums become one static function of `view_main.c`, `design.md` gives its signature and each site.
- **`view.c`'s two placements past a mark stay as they are:**
  the title row's (`view.c:139`) and the voice hint's (`:176`) are written once each, with gaps of their own, `view_title.gap` and `view_hint_gap`.
- **No pixel moves:** `geometry-shapes`' host trace proves it.
- **No spec delta: `.openspec.yaml` sets `skip_specs: true`.**
  `main-screen`'s `A label is cut to its half` and `status-row`'s `A sent label is cut to the row` keep "the text 1 px past it",
  and no grep the specs run over `src/ui` reads the gap.
- **Relatively simple:** one function and its three callers in one file;
  implemented on `feature/mark-advance-once`, by the owner's call of 2026-12-09 that every plan of this cleanup gets its own branch.
- **It builds on `develop` alone.**
- **It lands as `refactor(view): write a mark's advance once`.**

## What Changes

- `view_main.c` gains `view_main_mark_advance`, a mark's width with the gap after it, 0 with no mark.
- Measuring, cutting and drawing a label take the text's place from it; the ternary at `:270` goes, and the cast at `:316` moves to the text's x.
- Every board stays as it is, pixel for pixel.

## Capabilities

### New Capabilities

None.

### Modified Capabilities

None: the change sets `skip_specs: true`.

## Impact

Changed: `src/ui/view_main.c`.
`README.md` and `docs/` stay as they are: `architecture.md:55`'s row for `view_main` stays true.
