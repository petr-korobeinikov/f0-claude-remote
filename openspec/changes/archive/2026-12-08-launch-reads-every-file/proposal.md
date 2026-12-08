# Proposal

## Why

This change covers the second of the three parts `several-layouts` left of item 4 of the layouts queue, whole:
the launch that reads every file of the folder of layouts of the buttons
(`openspec/changes/archive/2026-12-08-several-layouts/proposal.md:7-8`).
The third, the choice kept in `options.txt`, and the options' `Layout` row stay for plans of their own.
Today the launch reads no file past the one it opens
(`src/core/layout_choice.c:52`; `openspec/specs/layout-choice/spec.md:12-13`),
so a mistake past it is never told of:
a move passes a rejected file over, and opens one with a block not loaded, with no notice
(`openspec/specs/layout-switch/spec.md:15`).
`layout-error-at-launch` left it so until a carousel held those files
(`openspec/changes/archive/2026-12-07-layout-error-at-launch/proposal.md:27-28`),
which `db7bd9f` brought.
It comes now as the queue's next item, after `fc6adf2`, on the owner's calls:
the launch checks every file, its notice names the first with a mistake by name,
and memory does not grow with the files.

Decisions:

- **The launch reads the files from the last name to the first, each once,**
  not from the first, with the file opened read once more after the rest:
  the folder keeps the layout it read last (`src/core/layout_folder.h:16-18`),
  so the first by name that gives one, read last, stands when the pass ends, with memory as it is and no file read twice.
- **A move still asks the card anew,** not a list of the files the launch took, which grows with the files:
  `several-layouts`' call stands (its `proposal.md:26-27`),
  a file broken since the launch passed over at its turn, one fixed coming back.
- **The first file by name with a mistake is named, a block's before a rejected file's where its name stands first,**
  not every rejected file before any block
  (`openspec/changes/archive/2026-12-08-layout-block-notice/proposal.md:30`):
  one order, the names', as `layout-choice` words it (`openspec/specs/layout-choice/spec.md:50-52`).
- **The notice keeps its board,** not a message of its own for a file the remote did not open:
  its lines name the file, and its row the layout opened (`openspec/specs/layout-notice/spec.md:12`).
- **The launch takes a read for each file, however many,** not a cap on the files:
  the owner's call is every file, and a whole one costs about 200 ms
  (`openspec/changes/archive/2026-12-08-several-layouts/tasks.md:41`), which task 3.1 measures.
- **The guide, `README.md` and the screenshots stay** until the guide's page
  (`openspec/changes/archive/2026-12-05-layout-from-a-file/proposal.md:45`).
- **Relatively simple, so implemented on `develop`:**
  one function of `layout_choice.c` and its listing's order, under its suite's fifteen tests; no platform file changes.
- **It builds on `develop` alone:** `openspec list` shows no queued plan.
- **It lands as `feat(layout): check every layout file at launch`.**

## What Changes

- At its launch the remote reads every layout file of the folder,
  and its notice names the first by name with a mistake, wherever it stands:
  a rejected file, or a block not loaded, past the one it opens as before it.
- The layout it opens with, a move among the layouts and what a move passes over stay as they are.
- A launch takes a read longer for each file past the one it opens.

## Capabilities

### New Capabilities

None.

### Modified Capabilities

- `layout-choice`: every file is read at the opening, from the last name; the first with a mistake among them all is named.
- `layout-folder`: the opening reads every file; one rejected past the one opened brings the notice.
- `layout-switch`: its two scenarios end the launch's notice first.

## Impact

Changed: `src/core/layout_choice.c`; `test/layout_choice_test.c`;
the Purposes of `openspec/specs/layout-notice/spec.md` and `openspec/specs/layout-block-notice/spec.md`.
`layout-probe/walk.py`, beside the repository, gains the launch's notice in its `switch` walk, and a walk of `On the card`.
`layout_folder.h`, the platform, the keymap, the UI, the fakes and `docs/` stay as they are.
