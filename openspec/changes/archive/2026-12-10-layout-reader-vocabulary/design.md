# Design

## Context

See `proposal.md`, Why. The change lands in the core and its host tests. Lines cite `fc61f45`, of `layout_reader.c` unless named.

| Fact | Where |
|---|---|
| 1. The words: tables, matchers, `voice` and `next layout` | `:38-169`, `:201-211`, `:234`, `:241` |
| 2. A chord splits at single spaces into keys written past those kept | `:171-199` |
| 3. What a take writes is kept by bare sums apart from it | `:337-341`, `:373` |
| 4. A value lives until the next read; the button is matched before the gesture's | `layout_source.h:18-19`, `:417-418` |
| 5. A suite links `src/core/<path>.c` alone and every fake | `.mise/tasks/test:21-30` |
| 6. CI's test step took 3 s for 70 compiles, 14 suites of 5 files | run `48477635493` at `91f6568` |
| 7. The runner and `host-tests.md:26-27` are `copier-f0`'s `v2026.12.1` unchanged | `.copier-answers.yml:2` |

## Goals / Non-Goals

**Goals:** each file one task; every value read as before; 255 `ok` lines; the reader about 200 non-blank lines, the vocabulary about 155, expected.

**Non-Goals:** items 12 and 13, which move as they are, found after it at
`LAYOUT_VOCABULARY_MARKS` atop `layout_vocabulary.c` and the loops from a named first enumerator in `layout_vocabulary_button`, `_gesture`, the static `_key`
and `layout_vocabulary_test.c`'s `test_every_key_by_its_name`;
`copier-f0`'s runner and `host-tests.md`, a commit in that repository.

## Decisions

```c
/* Each answers whether a value is a word of its kind, its letters in either case, and writes what it names only then. */
bool layout_vocabulary_button(const char* value, KeymapKey* button);
bool layout_vocabulary_gesture(const char* value, LayoutGesture* gesture);
bool layout_vocabulary_voice(const char* value);
bool layout_vocabulary_next_layout(const char* value);
/* Names a space apart, written from `keys` on: false at a name it does not take or past `room` keys, those before it written. */
bool layout_vocabulary_keys(const char* value, TransportKey* keys, size_t room, size_t* count);
bool layout_vocabulary_mark(const char* value, LayoutMark* mark);
/* Printable ASCII, a byte at least, its letters as written. */
bool layout_vocabulary_text(const char* value);
```

| File | Its one task |
|---|---|
| `src/core/layout_vocabulary.c` | Matches a field's value against the words a layout file of the buttons allows |
| `src/core/layout_reader.c` | Builds a layout from a layout file's fields |

| `layout_reader.c` | `layout_vocabulary.c` |
|---|---|
| `LAYOUT_READER_MARKS`, `LayoutReaderMark`, the tables `_buttons`, `_gestures`, `_keys`, `_marks` | `layout_vocabulary_…`, `LayoutVocabularyMark`, `LAYOUT_VOCABULARY_MARKS` |
| `layout_reader_voice`, `_next_layout` | `layout_vocabulary_voice_name`, `_next_layout_name` |
| `_is_printable`, `_fold`, `_names`, `_key` | static, renamed |
| `_button`, `_gesture`, `_take_mark`, `_is_text` | `_button`, `_gesture`, `_mark`, `_text` |
| `layout_reader_take_keys`' loop | `layout_vocabulary_keys` |

- **The line falls between a value and the file's structure:** the reader keeps `Filetype` and `Version` (`:352-364`), the fields' keys and order, its memory and its rejections.
  This beat moving the opening's two words too: compared whole and case-sensitive, they are no value's word.
- **Every function answers `bool`, writing only then,** as `_key` and `_take_mark` do, not `…MAX` for none:
  `layout_reader_no_button` and `_no_gesture` stay the reader's state of a block not paired, and no header states a sentinel.
- **The vocabulary splits a chord; the reader hands it room,** not one key by name and length with the reader splitting:
  the single space is `layout-keys`' notation, the room `host-tests`' memory; `layout_reader_take_keys` keeps its comment, the room and the `KeySequence`.
- **`voice` and `next layout` are two predicates,** not one `Action` answer: `layout_reader_take_action` stays as it is,
  and `ActionSend` for any other value would claim unread keys.
- **The text's characters move:** printable ASCII is a value's rule; `layout_reader_take_text` keeps the copy.
- **`layout_vocabulary`, not `layout_word`:** a value may hold several words, as a chord. No platform role fits; the header has no type, as `layout_cell.h`.
- **`layout_reader_read_block` takes the button's value and matches it first,** not `layout_reader_read`:
  a block's button and gesture are matched and told of in one function, the gesture's read and match in one `if`; fact 4 holds.
- **The keep is named** (fact 3): `layout_reader_keep_text` adds a text's size to `text_count`;
  `layout_reader_keep_cell` writes the cell into the layout, adds its keys to `key_count` and keeps its text; `layout_reader_read_opening` keeps the name.
- **Every suite links every `.c` under `src/core/` beside the fakes,** and the `cc` line drops `src/core/$unit.c`, `unit` naming the binary alone.
  This beat compiling each source once into objects, a second loop for a step of 3 s (fact 6), and a hand-kept list per suite; 15 suites of 19 files make 285 compiles.
- **The seven tests `host-tests`' delta names move with their tables,** `layout_reader_test_keys`, `_reserved`, `_reserved_keys`, `_marks` and `layout_reader_test_names`,
  renamed `layout_vocabulary_test_…`: a name answers true and its value, a value not taken false.
  `Every key by its name` keeps its 32 and its check that every key has one name or is reserved.
- **Docs:** `architecture.md` takes the vocabulary's row after the reader's; `host-tests.md:26-27` says a suite, named for `src/core/<path>.c`, links every core source and fake.

**Test seams.** The vocabulary's suite hands it values alone; the reader's hands fields through `layout_source_fake`.

## Risks / Trade-offs

- A value reads otherwise after the move → the reader's 42 tests read a word of every kind through a source, the vocabulary's seven every table whole.
- `copier update` meets the runner changed → Copier re-applies the project's own diff over the template's new version, marking a clash inline (https://copier.readthedocs.io/en/stable/updating/); `copier-f0` takes the same lines.
