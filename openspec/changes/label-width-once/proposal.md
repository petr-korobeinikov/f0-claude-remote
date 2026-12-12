# Proposal

## Why

A label lays out as its mark, then a gap of 1 px (`:7`), then its text,
and at `74b35ae` `src/ui/view_label.c` writes that width twice:
`view_label_width` measures it for `plate_fit` (`:17-34`),
and `view_label_cut` sums it again for the label it cuts to a half or to the `Sent:` row (`:40-44`, `:57-59`).
`view_ring_plate.c` sizes a plate's halves by the first (`:48-50`, `:111`) and places each label in its half by the second (`:59-60`, `:136-143`),
so the two sums drifting apart would place a label off the half sized for it, with no build or test to notice.
The cut also writes `cut->width` up to three times, a later line overwriting an earlier one (`:38`, `:43`, `:58`).
It is a finding of the owner's cleanup of the C code.

Decisions:

- **This change covers the item whole:** the sum becomes one static function of `view_label.c` that the measure and the cut both call; `design.md` gives its signature and each site.
- **The measure and the cut stay two public functions,**
  not one cut the measure calls with the plate's widest as its room, as `design.md` weighs it.
- **No pixel moves:** `geometry-shapes`' host trace proves it, with no walk on the device.
- **No spec delta: `.openspec.yaml` sets `skip_specs: true`.**
  `main-screen`'s `A label is cut to its half` and `status-row`'s `A sent label is cut to the row` keep "the mark, then the text past it by the mark's gap, or in its place with no mark",
  and no grep the specs run over `src/ui` reads `view_label.c`.
- **Relatively simple:** one static function and its two callers in one file, the trace checking every pixel;
  implemented on `feature/label-width-once` all the same, by the owner's call that every plan of this cleanup gets its own branch.
- **Rigor:** lite - no API, contract, migration or security in it.
- **Touches no term, actor or lasting decision.**
- **It builds on `develop` alone.**
- **It lands as `refactor(view): write a label's width once`.**

## What Changes

- `view_label.c` gains `view_label_span`, the width a mark, the gap and a text take on a line.
- `view_label_width` and `view_label_cut` answer their widths through it; the cut sets `cut->width` once.
- `view_label.h` stays as it is; every board stays as it is, pixel for pixel.

## Capabilities

### New Capabilities

None.

### Modified Capabilities

None: the change sets `skip_specs: true`.

## Impact

Changed: `src/ui/view_label.c`.
`README.md` and `docs/` stay as they are: `docs/internals/architecture.md:72`'s row for `view_label` stays true.
