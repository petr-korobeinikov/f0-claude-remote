# Proposal

## Why

This change covers the last of the three parts `several-layouts` left of item 4 of the layouts queue, whole:
the layout of the buttons kept across launches in `options.txt`
(`openspec/changes/archive/2026-12-08-several-layouts/proposal.md:8`).
The options' `Layout` row stays for a plan of its own
(`openspec/changes/archive/2026-12-08-launch-reads-every-file/proposal.md:8`).
Today every launch opens the first file by name that loads (`openspec/specs/layout-choice/spec.md:11-14`),
so a move made by the next layout's cell is lost when the remote is left,
and `options.txt` holds the options alone, written by no other event (`openspec/specs/options-file/spec.md:12`).
It comes now as the queue's next item, after `d5188d1`, on the owner's calls of 2026-12-05:
the choice kept in `options.txt` by the file's name;
a file vanished or broken opens the first that loads, silently but for a broken file's notice;
and that fallback writes nothing, so a file put back or fixed opens again.

Decisions:

- **A move by the next layout's cell writes the name,** not the options' `Layout` row alone:
  the owner's call of 2026-11-25 makes both ways of choosing a layout, and the row is not there yet.
- **The name is a line `Layout:` of `options.txt`, its version still 1,** not version 2:
  a new version is `options-file`'s `Another file`, which opens every option `On` (`spec.md:31-33`).
- **The line is written only once a name is held,** not as an empty value:
  FlipperFormat reads an empty string as no string (`flipper_format_stream.c:231`, firmware 1.5.1).
- **The kept file is read last at the opening,** not at its turn by name, nor read twice:
  a layout read before the next layout's stands (`src/core/layout_folder.h:16-18`),
  so the first by name that loads is still there where the kept one is rejected.
- **The notice still names the first file by name with a mistake,** the kept one among them,
  not the last read: `layout-choice`'s `The first file with a mistake is named` stands.
- **A kept name the folder does not list is not read,** not read to learn it is gone:
  a missing file is a rejection (`src/platform/layout_source_file.c:28`), which brings a notice the owner ruled out.
- **The core answers the name in use, and the platform writes it after each move,** comparing no names:
  `host-tests`' `The platform follows` finds no `strcmp` in `src/platform` (`spec.md:459-462`).
- **Complex, so implemented on `feature/layout-across-launches`:**
  the opening's order and notice in the core, and a new line of `options.txt` in platform code no suite builds.
- **It builds on `develop` alone:** `openspec list` shows no queued plan.
- **It lands as `feat(layout): keep the layout across launches`.**

## What Changes

- A move by the next layout's cell writes the name of the file opened to `options.txt`, as `Layout:`.
- At its launch the remote opens that file's layout if it loads, and the first file by name that loads otherwise,
  with the notice of the first file by name with a mistake, as before.
- A name the folder no longer lists, or a file that no longer loads, changes nothing in `options.txt`.
- A change of an option keeps the `Layout:` line.

## Capabilities

### New Capabilities

- `layout-across-launches`: the layout the remote opens with after a move, and the name `options.txt` keeps.

### Modified Capabilities

- `layout-choice`: the first file by name opens unless the kept one loads; the suite's count of tests.
- `options-file`: a move to another layout writes the file too.
- `host-tests`: the choice's suite pins `layout-across-launches`' scenarios too.
- `user-guide`: the layouts' page says which layout a launch opens.

## Impact

Changed: `src/core/layout_choice.h` and `.c`; `src/platform/options_file.h` and `.c`, `app.c`;
`test/layout_choice_test.c`; `docs/guide/layouts.md`; `docs/internals/architecture.md`.
`layout_folder.h`, the card's folder, the keymap, the UI, the fakes and `README.md` stay as they are.
