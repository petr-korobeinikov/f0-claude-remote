# Design

## Context

See `proposal.md`, Why.
Everything lands in the core: the reader of a file holding a layout of the buttons names what it needs of it in a header,
which a fake fulfills here, and the platform in the next change.
Claude Code takes `esc`, `enter`, the arrows' names and `ctrl+` a letter, parses key names case-insensitively,
parts a chord's keys by spaces, and keeps Ctrl+C, D, H, I and M, while a terminal takes A, B and Z
(documented: `code.claude.com/docs/en/keybindings`, Keystroke syntax, Reserved shortcuts, Terminal conflicts).

## Goals / Non-Goals

**Goals:** the specs'.

**Non-Goals:** `Layout` and every unit that reads one, as they are;
why a file was rejected or a cell dropped, which the error screen's change names.

## Decisions

- **The reader asks for each field by its name, in the file's order,**
  not handed whole blocks by the platform's loop:
  the order, the end and the gesture named twice are then rules the suite pins, and the platform keeps FlipperFormat alone.
- **`layout_source.h` is fulfilled at link time, as `transport.h` is,**
  not a struct of functions handed in: the package links one source and a suite another.
- **A read answers the value, another field or the end,** not a `bool`:
  a field of another name after the last block rejects the file, and the end does not.
- **A value is the source's own string, alive until its next read,**
  not copied into a buffer of the reader's, as FlipperFormat reads into its caller's string (documented: `flipper_format.h:314-322`):
  the reader keeps a cell's keys and text alone, which the cell points at
  (`keys-of-any-length`'s `design.md`; `src/core/layout.h:28`).
- **It keeps them in two arrays, of `TransportKey` and of `char`, each allocated on its own,** not in one block of bytes:
  C sizes and aligns an array for its type, where bytes take on trust a key's size, its compiler's choice (C11 6.7.2.2p4),
  and the address sanitizer bounds a block at its ends alone.
- **Both are allocated with the reader, for the largest file, and held for its life,**
  not at each read for that file's size:
  no number a source gives then sizes memory,
  and the firmware stops at an allocation of no bytes (`furi/core/memmgr_heap.c:466`, 1.5.1).
- **Buttons, gestures and keys are named by tables their enums index, the marks by seven pairs, their count a `#define`,
  `voice` and `next layout` by a string each,**
  not by rows that size their table, nor by a table `LayoutMark` or `Action` indexes, as a `switch` is over each
  (`openspec/config.yaml:75-79`; `src/ui/view_main.c:71-91`).
  The eight letters a file cannot send have no row, not a table of their own: an unknown name drops the cell too.
  All stay in `layout_reader.c`, as a suite links one core source (`.mise/tasks/test:28-30`).
- **Letters fold and printable bytes are told by ranges of the reader's own,** not by `<ctype.h>`,
  undefined for a negative `char` (C11 7.4p1), which a file's byte above 0x7F is where `char` is signed.
- **`next layout` leaves the cell's action none,** not a new `Action`:
  each of four `switch`es would gain a case with nothing to do (`actions.c:18`, `deed.c:4`, `feedback.c:4`, `:20`).

`src/core/layout_source.h` names what the core needs of a layout file:
`LayoutSourceRead`, of `LayoutSourceReadValue`, `LayoutSourceReadOther` and `LayoutSourceReadEnd`;
`size_t layout_source_size(const LayoutSource* source)`, the file's bytes;
and `LayoutSourceRead layout_source_read(LayoutSource* source, const char* key, const char** value)`,
which takes the next field where its key is `key`, its value empty or not, and leaves it otherwise.

`src/core/layout_reader.h` and `layout_reader.c` read a layout file into a layout:
`layout_reader_alloc`, `layout_reader_free`,
and `const Layout* layout_reader_read(LayoutReader* layout_reader, LayoutSource* source)`,
`NULL` for a file rejected; the layout lives until the next read or free.
`texts` holds `layout_reader_size_max` bytes, 4096, and `keys` half as many keys:
a key's name is a byte at least, with a space before the next.
A read clears the layout, the pairs named and both arrays' counts, rejects a size over the cap,
reads the opening, then a block while `button` is next, and answers the layout where the source then ends.
A block takes `gesture`, `action`, `mark` and `text` where each is next,
and writes a whole cell or none, its keys a run of `keys`, its text a copy in `texts`.

The tests:

- `test/layout_source_fake.c` fulfills `layout_source.h` from the fields a test gives it
  (`layout_source_fake_alloc`, `_free`, `_set_size`), its size that of their `key: value` lines unless the test sets one.
  It hands each value as a copy it frees at its next read, so the sanitizers (`.mise/tasks/test:29`) stop a reader that kept one.
- `test/layout_reader_test.c` holds 30 tests, one a scenario of the six spec documents but `Every scenario pinned`,
  each named for it (`test_another_type_or_version`).
  A skipped or dropped cell is read beside a whole block,
  and `Every key by its name` walks `TransportKey` to its `…MAX`: each key is one of the eight, or given by its name.

Test seam: `layout_source.h`; red is the build, at the missing `src/core/layout_reader.c`.
No call of the package reaches the reader: its build is the check there.

## Risks / Trade-offs

- The package keeps the unreferenced reader's two undefined symbols; that ld's sweep and `--strip-unneeded` drop them (binutils 2.40's `elflink.c:6565`; ufbt's `fbt_extapps.py:396-399`) is an assumption → task 1.1's build stops at an import the firmware lacks (`:286-305`).
