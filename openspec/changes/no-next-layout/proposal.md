# Proposal

## Why

This change covers a part of item 4 of the layouts queue:
the status row's `No next layout`, the first of the three parts `several-layouts` left
(`openspec/changes/archive/2026-12-08-several-layouts/proposal.md:7-8`).
Today a press of the next layout's cell that finds no other layout changes nothing on the screen
but a `Sent:` it ends (`openspec/specs/layout-switch/spec.md:27-36`),
so the press reads as lost: no key, no buzz, no flash.
The owner's call of 2026-12-05 has the row say so instead, `No next layout` or shorter.
It comes now as the queue's next item, after `6bd6e69`.

Decisions:

- **The words are `No next layout`,** not `One layout` (53 px) or `Only layout` (56 px):
  the owner's own words, whole in 73 px of the row's font, x 12..84.
- **They stand whole in the name's place and on to x 97,** not cut at the name's 60 px:
  the press that asks put the legend down (`src/core/keymap.c:182-183`), and the battery starts at x 98,
  as `Sent:` and its label run there (`openspec/specs/status-row/spec.md:64-65`).
- **For 3 s or until another cell acts, as `Sent:`,** not until the next press:
  one rule of time for the row.
- **A folder with other files, each rejected, gives the words too,** not a notice:
  the choice answers none alike (`openspec/specs/layout-choice/spec.md:101-105`).
- **The core says for how long, by the action and the layout the choice answers,**
  not `app.c` naming `ActionNextLayout`: `several-layouts` keeps that `switch` in the core
  (`openspec/changes/archive/2026-12-08-several-layouts/design.md:43-44`).
- **The device checks it by Up's holds alone,** which send no key and do not buzz;
  the end by another cell rests on one confirm setting the row's three states, held by a grep.
- **Relatively simple, so implemented on `develop`:** one time in the core, one field of the state, one timer, one title.
- **It builds on `develop` alone:** `openspec list` shows no queued plan.
- **It lands as `feat(layout): say there is no next layout`.**

## What Changes

- A press of the next layout's cell that finds no other layout makes the main screen's status row read `No next layout` for 3 s.
- Another cell acting, the start of voice or a move ends it at once.
- Nothing else of the press changes: no key, no XP, no buzz, no flash.

## Capabilities

### New Capabilities

None.

### Modified Capabilities

- `status-row`: the row says there is no next layout; the name and `Sent:` give way to it.
- `layout-switch`: with no other layout the row reads those words.
- `host-tests`: the core says for how long.

## Impact

Changed: `src/core/feedback.h`, `feedback.c`; `src/ui/view_state.h`, `view.c`;
`src/platform/screen.h`, `screen.c`, `app.c`; `test/feedback_test.c`;
`docs/internals/architecture.md`; the Purpose of `openspec/specs/status-row/spec.md`.
`layout-probe/walk.py`, beside the repository, gains the row's frames.
