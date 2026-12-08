# Proposal

## Why

This change covers a part of item 4 of the layouts queue:
the next layout's cell, which moves the remote among the folder's layouts of the buttons while it runs.
Of the item less the options' Layout row, three parts stay for plans of their own, in this order:
the status row's `No next layout`, the launch that reads every file, and the choice kept across launches in `options.txt`.
The budgets force it: the three requirements of `layout-choice` the item rewrites hold 656 words against a spec document's 550,
and this part's design alone fills its 880 words.
Today the remote chooses among the folder's layout files at its launch, and then alone
(`openspec/specs/layout-folder/spec.md:11`):
`next layout`, which a block may name, gives its tap or hold no action
(`src/core/layout_reader.c:215-217`; `openspec/specs/layout-actions/spec.md:14`).
It comes now as the queue's next item, after `a8b240e`, its behavior the owner's calls of 2026-12-04 and 2026-12-05.

Decisions:

- **The card's folder keeps a second reader, for the file being tried,** not the one alone:
  a frame is drawn from the layout in use on the GUI thread (`src/platform/screen.c:17-21`),
  so a read into it would be drawn half done, or the frames would wait at a lock for the card.
  The owner's call stands, a reader holding one layout, overwritten by each read,
  and memory not growing with the number of files: it grows once, by 4096 bytes of text and 2048 keys
  (`src/core/layout_reader.c:324-326`).
  Whether the heap has that room is an assumption, which task 1.1 checks.
- **Each press asks the card anew for the next file by name the core takes,** not a list kept from the launch,
  which grows with the files: a file broken meanwhile is passed over, and one fixed comes back at its turn.
- **The cell neither buzzes nor flashes,** not as an action that sends keys:
  with Vibration `On` a press with no buzz was not sent (`openspec/specs/button-actions/spec.md:49`),
  and the half that would flash is another layout's by then.
- **A press made under one layout does not act under the next,** not a hold begun on one board firing on another:
  `button-actions` has it so of a changed screen (`spec.md:107-108`).
- **With no other layout a press changes nothing but a `Sent:` it ends,** until the row's words land.
- **The guide, `README.md` and the screenshots stay** until the guide's page
  (`openspec/changes/archive/2026-12-05-layout-from-a-file/proposal.md:45`).
- **Complex, so implemented on `feature/several-layouts`:**
  a new action through five units of the core, a second reader and a lock held through a frame,
  in platform code no suite builds.
- **It builds on `develop` alone:** `openspec list` shows no queued plan.
- **It lands as `feat(layout): switch layouts by a button`.**

## What Changes

- A tap or a hold whose block reads `action: next layout` opens the layout of the next file by name, the first after the last,
  and the status row names it at once.
- A file rejected on the way is passed over with no notice.
- That press sends no key, earns no XP, and neither buzzes nor flashes.

## Capabilities

### New Capabilities

- `layout-switch`: how the remote moves to the next layout while it runs, and what stays meanwhile.
- `layout-switch-state`: what the core decides of that press, and of the presses a move forgets.

### Modified Capabilities

- `layout-actions`: `next layout` gives an action.
- `layout-choice`: the next file by name; three names in memory.
- `layout-folder`: the files are read at that press too.
- `status-row`: that cell ends `Sent:`.
- `source-layers`: a frame is drawn with the screen's state held.
- `host-tests`: the core chooses the file moved to; such a cell is assigned.

## Impact

Changed: `src/core/action.h`, `actions.c`, `deed.c`, `feedback.c`, `layout_reader.c`, `keymap.h`, `keymap.c`,
`layout_choice.h`, `layout_choice.c` and `layout_folder.h`;
`src/platform/layout_folder_card.c`, `screen.c` and `app.c`;
`test/actions_test.c`, `deed_test.c`, `feedback_test.c`, `layout_reader_test.c`, `layout_cell_test.c`,
`keymap_test.c` and `layout_choice_test.c`;
`docs/internals/architecture.md`; the Purpose of `openspec/specs/layout-choice/spec.md`.
`src/ui/`, the options' file, the fakes and `asset/` stay as they are.
