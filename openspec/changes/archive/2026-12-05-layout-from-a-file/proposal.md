# Proposal

## Why

This change covers the first piece of the layouts queue's step 3 whole:
the format of a file that holds a layout of the buttons, and its reader in the core, pinned on the host.
The device reads no file yet: the card, the folder and the built-in fallback are the next change.
Today the one layout is compiled in: `src/platform/app.c:169` hands the keymap `layout_builtin`,
so the owner's own command takes a rebuild.
Step 1 made the layout data, in ten changes ending with `ea809ed`,
and on 2026-12-04 and 2026-12-05 the owner settled the format, after Flipper's `.ir`
(`InfraredFileFormats.md`, firmware 1.5.1):
a type, a version and the layout's name, then a block of fields for each tap or hold.

Decisions:

- **The reader lands alone, the card after it,** not both as one change:
  the format fills five spec documents, 405, 366, 349, 322 and 238 words against 550 each,
  and the reader's design 874 against 880.
- **`next layout` is read and gives no action, its label standing,** not dropped as a mistake:
  one layout alone is read, and step 4 gives it its action.
- **The name is checked and kept nowhere,** not a field of `Layout`: nothing shows it before the status row does.
- **The type reads `Claude Remote Layout`,** not the discussion's `f0-claude-remote layout`:
  the options' file is `Claude Remote Options` (`src/platform/options_file.c:8`).
- **`voice` and `next layout` read in either case too,** not as written alone:
  one field would otherwise fold a key's case and not a word's.
- **A second space between two keys is a mistake, as an empty name or text is,** not skipped or read as none:
  a key has one spelling, and FlipperFormat reads no empty value (`flipper_format_stream.c:231`).
- **The cap is 4096 bytes,** the owner's "about 4 KB", left to the plan.
- **Complex, so implemented on `feature/layout-from-a-file`:**
  a format later releases and the constructor must read, in a new unit behind a new interface.
- **It builds on `keys-of-any-length`,** the one queued plan.
- **It lands as `refactor(layout): read a layout file in the core`,** not as a `feat`,
  which the Flipper Apps Catalog's changelog shows its readers (`.catalog/cliff.toml:32`): the device reads no file yet.

The rest of step 3, each planned once the one before it has landed:

1. the card: FlipperFormat in strict mode, the folder, the first valid file by name, else the built-in layout;
2. the layout's name in the status row;
3. the launch's error screen;
4. labels cut to their halves;
5. the keys the transport lacks, with their marks and voice's small microphone;
6. plates fitted to their labels;
7. an unassigned half's fill and its option;
8. the guide's page.

## What Changes

- The core gains a reader: it asks a source for a layout file's fields, by name, and builds the layout from them.
- A file broken in its frame is rejected whole; a block that names no tap or hold is skipped;
  a broken block costs its own cell, and the rest is read.
- An action holds as many keys as it names, each by its short name, in either case.
- The remote opens with the built-in layout, as before.

## Capabilities

### New Capabilities

- `layout-file`: a layout file's opening and its size.
- `layout-blocks`: a file's blocks, their fields' order, and the tap or hold each names.
- `layout-actions`: what a block's action gives, and what costs a block its cell.
- `layout-keys`: how an action names its keys, and the letters it may not send.
- `layout-labels`: the mark and the text a block may show.

### Modified Capabilities

- `host-tests`: the core reads a layout file by its fields, pinned by a suite of its own.

## Impact

New: `src/core/layout_source.h`, `src/core/layout_reader.h`, `src/core/layout_reader.c`,
`test/layout_reader_test.c`, `test/layout_source_fake.h`, `test/layout_source_fake.c`.
Changed: `docs/internals/architecture.md`, two rows; `docs/development/host-tests.md`, the second fake.
`src/platform/`, `src/ui/`, `src/core/layout.h` and `application.fam` stay as they are.
