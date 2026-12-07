# Proposal

## Why

This change covers the first of the rest of the layouts queue's step 3 whole, the card:
the device reads a layout of the buttons from a file on its SD card.
Today the one layout is compiled in (`src/platform/app.c:169`),
and nothing the package runs calls the reader of `2ad25ac`
(`openspec/changes/archive/2026-12-05-layout-from-a-file/tasks.md:10`),
so the owner's own command still takes a rebuild.
It comes now as the item that plan named next (its `proposal.md:38`),
on the owner's calls of 2026-12-04 and 2026-12-05:
a folder of files, a layout each, ordered by name;
the first valid one opened, else the built-in layout, never a file itself;
FlipperFormat in strict mode;
and a rejected file passed over with no word, until the error screen's change.

Decisions:

- **The folder is `layout/` in the application's data folder, beside `options.txt`,** not one at the card's root:
  the documentation gives that folder to a user's data
  (`developer.flipper.net/flipperzero/doxygen/example_app_data.html`),
  removing the application takes it (`docs/guide/installation.md:40-41`),
  and a folder's name is in the singular (`openspec/config.yaml:120`).
- **Every file there is tried, whatever its name,** not `*.txt` alone, nor all but the hidden:
  a file's type is its `Filetype` line, which a name would say a second time.
  A file that is no layout, a hidden one among them, costs its read,
  until the error screen's change settles which files it names.
- **Files go in the order of their names' bytes,** not with case folded or numbers read:
  the order takes no rule of the application's own, and a prefix of two digits, the owner's `10-`, sets it.
- **The application makes no folder and writes nothing there,** not an empty `layout/` at the first launch:
  how a file reaches the card is the user's, by the owner's call.
- **The specs that say what each button does keep their words,**
  `button-actions`, `prompt-control`, `effort-control`, `voice-control`, `dolphin-deeds` and `app-screen`,
  which `layout-folder` scopes once to the built-in layout, not a MODIFIED block for each requirement:
  `prompt-control` alone is 541 words against a spec document's 550.
  Rewording them is a change of its own at poor payback, for the owner to strike.
- **The guide and `SECURITY.md` stay as they are:**
  the guide's page is the last of the rest (that `proposal.md:45`),
  and `SECURITY.md`'s word on a file that sets a press's keys waits for it.
- **One hold on the device is the owner's, and the session's walk presses nothing,** not a walk of every key:
  a frame shows every label a file gives, and the reader's suite pins its keys.
- **Complex, so implemented on `feature/layout-from-the-card`:**
  two platform units on FlipperFormat and the storage, which no suite builds,
  behind a new interface of the core, with `app.c`'s opening rewired.
- **It builds on `develop` alone:** `openspec list` shows no queued plan.
- **It lands as `feat(layout): read a button layout from the card`,** not a `refactor`, as the reader did:
  the device now reads a user's file,
  which the Flipper Apps Catalog's changelog shows its readers (`.catalog/cliff.toml:32`).

## What Changes

- The application opens with the layout of the first file of `apps_data/f0_claude_remote/layout/`, by name, that the core takes,
  and with the built-in layout where there is none, as now.
- A layout file is text, a field a line, read with no field skipped.

## Capabilities

### New Capabilities

- `layout-folder`: where the remote looks for layout files, and what it opens with.
- `layout-choice`: which of the folder's files the remote opens with.
- `layout-fields`: how a layout file's fields are written, and which lines are no field.

### Modified Capabilities

- `host-tests`: the core chooses the layout the remote opens with, and the platform hands the keymap that choice.

## Impact

New: `src/core/layout_folder.h`, `layout_choice.h` and `layout_choice.c`;
`src/platform/layout_source_file.h` and `.c`, `layout_folder_card.h` and `.c`;
`test/layout_folder_fake.h` and `.c`, `test/layout_choice_test.c`.
Changed: `src/platform/app.c`; `docs/internals/architecture.md` and `docs/development/host-tests.md`.
The reader, the keymap, `src/ui/`, `application.fam`, `README.md` and `.catalog/` stay as they are.
