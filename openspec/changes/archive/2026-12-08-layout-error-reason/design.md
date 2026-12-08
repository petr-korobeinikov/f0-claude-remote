# Design

## Context

See `proposal.md`, Why.
Why and where a file is rejected as a layout of the buttons is the core's rule, in the reader and the choice;
the UI words it;
platform-specific code counts a line and lists the folder's files,
as the card's bytes and its `FileInfo` exist only in the firmware, 1.5.1.

| File | Its one task |
|---|---|
| `src/core/layout_rejection.h` | Names what the core says of a layout file it rejects |
| `src/ui/view_fit.h`, `.c` | Cuts a text to a width |

| Fact | Where |
|---|---|
| 1. FlipperFormat answers a position, and no line | documented: `flipper_format.h:225-241` |
| 2. A strict read that meets another key leaves the stream at that key's colon; a string read, at its line's LF or at the file's end | `flipper_format_stream.c:73-82`, `:114-117`; `:204`, `:211-218` |
| 3. A listing hands a folder as it does a file, its `FileInfo` flagged a directory | documented: `storage.h:235-247`; `filesystem_api_defines.h:39-42`, `:59-63` |
| 4. In Secondary the six reasons measure 58, 62, 113, 106, 67 and 108 px | `canvas-check/raster.py`, on the fonts of `.ufbt/current/firmware.elf` |

## Goals / Non-Goals

**Goals:** the specs'.

**Non-Goals:** a block that cost its cell or was skipped; the name of a field out of place.

## Decisions

- **The platform counts the line, and only when asked,** not at every read, nor the core over bytes handed to it:
  by fact 1 a line costs a pass over the file, which a file the core takes never pays,
  and the core reads fields, never bytes.
- **`layout_source_line` answers the line the last read stopped at,**
  not that of a place the reader saves at each block: one call, at the reader's way out.
- **A repeat is told as its `gesture` is read,** not after the whole block (`src/core/layout_reader.c:223`):
  the last read is then the mistake's own at every way out.
- **Both reads hand the rejection through an argument, written where they answer `NULL`,** not kept for a second call:
  the folder stands between the reader and the choice (`src/platform/layout_folder_card.c:55-63`),
  and one call answers whole.
- **`LayoutRejection` takes a header of its own,** not `layout_reader.h`,
  which would hand the folder's interface and the notice the reader's calls (`openspec/config.yaml:128-129`).
- **The UI words a reason by a `switch`,** not the core by strings, nor a table to a `…MAX`:
  a width in pixels is a font's, and a case left out stops the build (`openspec/config.yaml:92-101`).
- **The folder lists files alone, `layout_folder_card.c` reading on past a directory,** not the core handed each entry's kind:
  the core needs the folder's files (`docs/internals/architecture.md:35`), and by fact 3 the storage alone tells one from a folder.
- **`view_fit` answers the cut as a string,** not `view_notice.c` cutting on its own:
  the name's cut is followed by its line, and both guards stay written once (`src/ui/view_fit.c:9-18`).

`layout_rejection.h` holds `LayoutRejectionReason`, of `…Size`, `…Type`, `…Version`, `…Name`, `…Field` and `…Repeat`,
and `LayoutRejection`, of `reason` and `size_t line`, 0 for none.
`layout_source.h` gains `size_t layout_source_line(const LayoutSource* source)`, 0 before a read and at the end.
`layout_reader_read` and `layout_folder_read` take `LayoutRejection* rejection` last.
The reader names its reason at each way out,
the size's (`layout_reader.c:271`), the opening's three (`:240-245`), the repeat's and the field's (`:283`),
and asks the line there alone.
`LayoutNotice` gains `LayoutRejection rejection`, which `layout_choice_first` copies with the name (`src/core/layout_choice.c:35-37`).
`layout_source_file.c` keeps where its last read stopped, a value's end or the colon its probe met
(`src/platform/layout_source_file.c:58`);
`layout_source_line` counts the LFs before it, 1 more its line, and puts the stream back.
`layout_folder_next` reads on while its entry is a directory, and `layout_folder.h`'s comment says its names are files'.
`view_fit.h` gains `void view_fit_str(Canvas* canvas, size_t width, const char* str, FuriString* fit)`,
which `view_fit_draw_str` draws.
`view_notice.c` draws two strings, each from `(128 - width) / 2`:
on baseline 37, the name cut to `view_notice_width` less its suffix's width, with the suffix after it,
`, line `, the number and a colon, or the colon alone for line 0;
on baseline 46, the reason's words.

The tests:

- `test/layout_source_fake.c` numbers its fields a line each, from 1:
  a read's line is its field's, taken or left, and 0 at the end.
- `LayoutFolderFakeFile` gains `LayoutRejection rejection`, handed for a file with no layout;
  every row of the choice's suite names it (`-Wmissing-field-initializers`, under `.mise/tasks/test:28`'s `-Wextra`),
  and `test_a_rejected_file_named` gives its two rejected files theirs.
- `test/layout_reader_test.c` gains seven tests, one a scenario of `layout-rejection` but `Every scenario pinned`,
  each named for it.
- `layout-probe/walk.py` gains this change's walk:
  files and one folder planted over the console, frames over RPC, with no press,
  each notice held to `D_layout_error_notice` outside rows 30..47 and to `raster.py`'s two lines inside.

Test seams: `layout_source.h` and `layout_folder.h`, by their fakes, red at `layout_reader_read`'s third argument;
the two platform units and the UI, by the build's types and the walk's frames.

## Risks / Trade-offs

- A firmware bump moves fact 2, which no suite holds → the walk meets each stop: a value's, another field's, the end and no read.
- A `text:` with no space takes the next line for its value (`flipper_format_stream.c:110`), so the notice names a later line → the guide's page is to say so, as `layout-from-the-card`'s Risks have it.
