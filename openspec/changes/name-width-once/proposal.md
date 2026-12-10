# Proposal

## Why

At `49b3aee` the width a layout's name is cut to is written twice:
`.width = 60` in the status row (`src/ui/view_status_row.c:20`)
and `.layout_name_width = 60` in the options' `Layout` row (`src/ui/view_options.c:61`),
whose comment calls it "the status row's width, so a name reads alike on both" (`:52`).
It is one rule held by two numbers: a change to one leaves the other behind with no build or test to notice.
The comment's "alike", and both specs' prose on the cut, are false besides:
the options board cuts in its small font, so `OpenSpec review` reads `OpenSpec...` in the status row
and `OpenSpec re...` on `E_options_layout_long` (`design.md`, facts 3-5).
It is a follow-up of item 9 of the owner's cleanup of the C code before the layouts constructor, approved by the owner.

Decisions:

- **This change covers the follow-up whole.**
- **The width is one fact of the UI, `view_layout_name_width`,** in a unit of its own that both boards read (`design.md`).
- **The specs say what is shared: the width, not the text.**
  `status-row`'s `A long name is cut` says alike in every status row; `options-layout-row` cuts the name past that width in its own font.
  Every pixel stays: each board's cut is the one drawn now.
- **Relatively simple:** one new unit holding one value, two call sites, two sentences of the specs and one of the guide;
  implemented on `feature/name-width-once` on Opus 5.5 at `high`, by the owner's call that every plan of this cleanup gets its own branch.
- **It builds on the queued `option-values-once`, `battery-timers-loops-marks` and `other-link-once`, in that order:** the first changes `view_options.c:76-78`, each changes `docs/internals/architecture.md`, lines this change leaves alone, and the first and third add a test each.
- **It lands as `refactor(view): hold a layout's name to one width`.**

## What Changes

- New `src/ui/view_layout_name.h`, `.c`: `extern const size_t view_layout_name_width`, 60.
- The status row and the options' `Layout` row read it; their own fields and the options' comment go.
- `status-row` and `options-layout-row` state the shared width; `docs/guide/layouts.md` says the same.
- Nothing a user sees or presses changes.

## Capabilities

### New Capabilities

None.

### Modified Capabilities

- `status-row`: `A long name is cut` reads alike in every status row, not on every board.
- `options-layout-row`: `The options lead with the layout while a file gives it` cuts the name past the status row's width, in the options' font.

## Impact

Changed: new `src/ui/view_layout_name.h`, `.c`; `src/ui/view_status_row.c`, `src/ui/view_options.c`;
`docs/internals/architecture.md`, which names every file of `src/`; `docs/guide/layouts.md`.
