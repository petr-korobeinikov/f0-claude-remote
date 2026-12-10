# Proposal

## Why

At `49b3aee` which link is the other one is written twice, once on each side of the core's boundary.
The keymap names it in `keymap_other_links` (`keymap.c:34-37`) and moves to it on Right's hold on the no-link screen (`:188`);
the no-link board names it again as its own `switch_mark` per link (`view_no_link.c:55-66`),
`I_usb` for Bluetooth and `I_bluetooth` for USB, drawn on the `Switch to` plate (`:76-83`),
while `view.c`'s `view_links` (`:20-31`) already gives each link its mark.
A third link, or a new order, changes the keymap and leaves the plate naming a link the hold no longer takes,
and no suite sees the UI's copy.
It is a follow-up of item 9 of the owner's cleanup of the C code before the layouts constructor, approved by the owner.

Decisions:

- **This change covers the follow-up whole.**
- **The keymap answers the other link,** as it answers the link, and the screen's state carries it (`design.md`).
- **The plate draws that link's mark from `view_links`;** `view_no_link.c` keeps its per-link message alone.
- **`host-tests`' `The core decides which link is in use` takes the other link,**
  and a new `The switch shows the other link the core answers` pins by two greps that the UI draws it from that answer, each mark once.
- **Relatively simple:** one getter, one field, one line of `app.c`, one call and one table of the UI;
  implemented on `feature/other-link-once`, on Opus 5.5 at `high`, by the owner's call that every plan of this cleanup gets its own branch.
- **It builds on the queued `option-values-once`, then `battery-timers-loops-marks`,**
  which touch none of this change's lines; the first adds a test, which the test total here counts.
- **It lands as `refactor(keymap): write the other link once`.**

## What Changes

- `keymap.h` gains `keymap_other_link`; Right's hold on the no-link screen moves to its answer.
- `ViewState` gains `other_link`, which `app.c` fills beside `link`.
- `view.c` hands `view_no_link_draw` the other link's mark from `view_links`; `view_no_link.c` loses `switch_mark`.
- The keymap's suite gains a test pinning the other link of each link.
- Every board stays as it is, pixel for pixel.

## Capabilities

### New Capabilities

None.

### Modified Capabilities

- `host-tests`: `The core decides which link is in use` decides the other link too;
  the added `The switch shows the other link the core answers` has the UI draw its mark from that answer.

## Impact

Changed: `src/core/keymap.h`, `keymap.c`; `src/ui/view_state.h`, `view.c`, `view_no_link.h`, `view_no_link.c`;
`src/platform/app.c`; `test/keymap_test.c`; `docs/internals/architecture.md:105`.
Outside the repository: the host trace's `driver.c` sets the field.
