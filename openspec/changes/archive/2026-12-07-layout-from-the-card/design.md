# Design

## Context

See `proposal.md`, Why.
The rule lands in the core;
platform-specific code gains two units, as the storage and FlipperFormat exist only in the firmware, 1.5.1.

| File | Its one task |
|---|---|
| `src/core/layout_folder.h` | Names what the core needs of the folder of layout files |
| `src/core/layout_choice.h`, `.c` | Chooses the layout of the buttons the remote opens with |
| `src/platform/layout_folder_card.h`, `.c` | Reads the SD card's folder of layout files |
| `src/platform/layout_source_file.h`, `.c` | Hands the core a layout file's fields |

| Fact | Where |
|---|---|
| 1. A field is a line `name: value`, `#` opens a comment, CR is passed over, strict mode skips no field | documented: `flipper_format.h:12-26`, `:209-215` |
| 2. A strict read stops at another key's colon, or at the file's end where no key is left | `flipper_format_stream.c:76`, `:107-117` |
| 3. A read of no values answers whether its key is next | `:353-366` |
| 4. A string read fails on an empty value, at its line's end | `:197-231` |
| 5. No `storage_dir_rewind` is exported; an open folder holds its next opener; an open is closed whatever it answered | `api_symbols.csv:3348`; `storage_external_api.c:351-354`; documented: `storage.h:219` |

## Goals / Non-Goals

**Goals:** the specs'.

**Non-Goals:** why a file was rejected.

## Decisions

- **The core asks the folder for its names and for a file's layout,**
  not handed a sorted list, nor called from the platform's loop:
  the order, the first taken and the fallback are then rules the suite pins.
- **A file's layout comes through the folder,** not from the reader called by the choice:
  a suite links one core source (`.mise/tasks/test:12`, `:30`), so the platform joins the source and the reader.
  `app.c` hands the fallback in likewise.
- **The choice finds the least name past the one it last tried, a pass of the folder each,** not a sorted list:
  it keeps two names of `LAYOUT_FOLDER_NAME_SIZE`, 256 bytes, however many files, allocated for the call,
  and passes over a longer one, which the card cannot hold (`ffconf.h:118`).
- **A pass stands between `layout_folder_open` and `layout_folder_close`,** not after a rewind (fact 5):
  the folder is open for a pass alone, and closed before a read.
- **The source asks by `flipper_format_read_hex` of no bytes whether the key is next, the position saved before and restored after,**
  not one string read told apart by where it stopped:
  another key and an empty value both stop short of the end (facts 2-4).
  Not next, it answers the end where that read stopped at the file's size, else another field;
  next, it reads the string, left empty where that fails.
- **The size is the stat's 64 bits, capped at `SIZE_MAX`,** not the stream's `size_t`
  (`filesystem_api_defines.h:50`; `file_stream.c:134-136`):
  a file past 4 GB would show the reader's cap its low bits.
- **A file that does not open is a source of no byte, whose reads answer the end,** not a `NULL`:
  the reader rejects it by its own rule, and FlipperFormat is never read unopened.
- **The reader is allocated with the folder, for its life,** not at the first file:
  one path runs whatever the card holds, at 6460 bytes (`layout_reader.c:248-251`, a key being one byte).

`layout_folder.h` holds `LayoutFolder`, that size, a `#define` as it sizes arrays, `layout_folder_open`, `layout_folder_close`,
`const char* layout_folder_next(…)`, the next name, alive until the next call, `NULL` after the last,
and `const Layout* layout_folder_read(…, const char* name)`, `NULL` for a file rejected, alive until the next read.
`layout_choice.h` holds `const Layout* layout_choice_first(LayoutFolder* layout_folder, const Layout* fallback)`.
`layout_source_file_alloc(Storage* storage, const char* path)`, which sets strict mode, and `layout_folder_card_alloc(void)`
each have their `_free`.
The folder's path, `APP_DATA_PATH("layout")`, is a `static const`;
it reads a name into an array of that size, and none from a directory that did not open.
`app.c` allocates the folder before the keymap, which it opens with `layout_choice_first(…, &layout_builtin)` on one line,
and frees it after: the draw callback reads the layout's cells until the screen is freed (`screen.c:17-21`, `app.c:190`).

The tests:

- `test/layout_folder_fake.c` fulfills `layout_folder.h` from pairs of a name and a layout, `NULL` for a file rejected
  (`layout_folder_fake_alloc`, `_free`, `_read_count`, `_read_name`).
  It hands each name as a copy freed at the next call,
  and asserts that a name is asked in a pass alone, a file read outside one, and no pass left open.
- `test/layout_choice_test.c` holds five tests, one a scenario of `layout-choice` but `Listings ended`, each named for it.

Test seams: `layout_choice.c`, its suite, red at the missing `src/core/layout_choice.c`;
the two platform units and `app.c`, with no host test: the build's types, `host-tests`' two greps
and the walk's frames (`tasks.md`).

## Risks / Trade-offs

- The stack runs short under the reader's frames, a firmware call here taking 768 bytes at most (`stack-probe/depth.py`) →
  `top` after the walk: under 512 bytes never used, `stack_size` doubles.
- A firmware bump moves facts 2-4, which no suite holds → the walk meets each answer of the source:
  a value, an empty one, another field, the end.
- An editor trims `text: ` to `text:`, which takes the next line for its value (`flipper_format_stream.c:110`) →
  the reader rejects the file at the field after; the guide's page is to say so.
