# Proposal

## Why

`src/core/layout_reader.c` holds 337 non-blank lines at `fc61f45`, over the one screen `openspec/config.yaml`'s Engineering allows a file,
and two tasks: what a field's value may read and what it names
(the tables of buttons, gestures, keys and marks, the words `voice` and `next layout`, the text's characters, the case fold, `:38-211`),
and building a layout from the file's fields with the reader's memory and rejections (`:213-432`).
Its suite, `test/layout_reader_test.c`, pins both through a source, in 1081 non-blank lines.
It is the part of item 9 of the owner's cleanup of the C code that names `layout_reader.c`.

Decisions:

- **This change covers that part whole;** `view_main.c`, `view.c` and `keymap.c` are item 9's other plans.
- **The words go to a core unit of their own, `layout_vocabulary`,** behind a header the reader alone includes (`design.md`).
  It beat a split along the opening and the blocks, which would leave the words with whichever half reads a block.
- **The format does not change:** every value the reader took or refused, it takes or refuses as before.
- **The seven tests that pin a value's words move to `test/layout_vocabulary_test.c`,** asking the vocabulary alone;
  the 42 others stay on the reader's source, and the 255 `ok` lines stand.
  `host-tests`' `The core reads a layout file by its fields` says which suite pins which scenario.
- **Every host suite links every core source,** as it links every fake now: `mise run test` builds one source per suite, and the reader's needs two.
  `.mise/tasks/test` came from `copier-f0` unchanged; the template takes the same change in its own repository.
- **The reader names the closing of what it takes:** a cell's keys and text, written past those kept, are kept by a function of their own,
  not by bare sums in `layout_reader_read_block` (`:337-341`) and `layout_reader_read_opening` (`:373`).
- **Relatively simple:** code moves as it is behind a header of seven functions, with no rule changed;
  implemented on `feature/layout-reader-vocabulary`, by the owner's call that every plan of this cleanup gets its own branch.
- **It builds on `develop` alone,** queued after `view-main-seams` and `view-screens-own-files`, which share only `architecture.md`'s file table with it.
- **It lands as `refactor(layout): move the words to a vocabulary`.**

## What Changes

- New `src/core/layout_vocabulary.h` and `.c`: whether a value names a button, a gesture, `voice`, `next layout`, keys or a mark, and which, and whether it is a text.
- `layout_reader.c` asks the vocabulary for every value; it keeps the file's opening, its fields' keys and order, its memory and its rejections.
- New `test/layout_vocabulary_test.c` with seven tests from `test/layout_reader_test.c`, under the same names.
- `.mise/tasks/test` links every `.c` under `src/core/` into every suite.
- `docs/development/host-tests.md` and `docs/internals/architecture.md` follow.

## Capabilities

### New Capabilities

None.

### Modified Capabilities

- `host-tests`: the vocabulary's suite pins the scenarios that name a value's words; the reader's suite pins the rest.

## Impact

Changed: `src/core/layout_reader.c`, `test/layout_reader_test.c`, `.mise/tasks/test`,
`docs/development/host-tests.md`, `docs/internals/architecture.md`;
new: `src/core/layout_vocabulary.h`, `src/core/layout_vocabulary.c`, `test/layout_vocabulary_test.c`.
The device's build is untouched: `application.fam` compiles every `.c` but `test/` (`:15`).
