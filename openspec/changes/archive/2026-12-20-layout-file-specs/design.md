# Design

## Context

The code already does what the specs say; see `proposal.md` for why they are written.
The plan rests on the code at `925adea`,
on firmware 1.5.1's sources, where a half of a scenario is the firmware's,
and on what was seen on the device: in earlier changes, kept in their archived tasks, and in `spaces`, below.

## Goals / Non-Goals

**Goals:** every scenario closed by a host test, a line of code, a source or a check seen on the device.

**Non-Goals:** new behavior, new tests, and what other specs hold:

| Rule | Spec |
| --- | --- |
| What a tap or a hold does with its action | `button-pressing`, `key-sending`, `dictating` |
| How a label shows, and an unassigned half | `cell-labeling` |
| XP for a layout file's `/clear` | `xp-earning` |
| Where layout files lie, when they are read, which one opens | `layout-choosing`, change 9 |
| What `next layout` does, and how the layout's name shows | `layout-switching`, change 9 |
| The notice: its words, its line, which mistake it tells of; a listed file that does not open; the term `Mistake` | `mistake-finding`, change 10 |

## Decisions

- **The words of the form stand in the specs**, over pointing at `src/core/layout_vocabulary.c`: the user writes them by hand, and a word changed breaks the files on users' cards.
- **Each error case stands with the rule it breaks**, over one requirement on mistakes: those of the first spec cost the file, those of the second the block.
- **`One long value` names no count**, over 4,047 letters and 1,338 keys: they follow from 4096 bytes.
- **No new device walk**, over repeating the checks: host tests pin the reader's rules, and `card` and `spaces` saw the firmware's.

### Terms

They go into `docs/domain.md`, under Assignments:

| Term | After | Definition |
| --- | --- | --- |
| Field | Layout file | A line of a layout file that has a name and a value. |
| Opening | Field | The first three fields of a layout file: its type, its version and its name. |
| Key name | Block | The word by which a block names one key. |
| Loaded | Notice | Said of a layout file that gives a layout, and of a block that gives its cell. |

Two definitions change with them, as a file or a block not loaded gives nothing:
Layout file becomes "A file on the device's SD card written to give one layout.",
and Block "The lines of a layout file written to give one cell."

### What closes each scenario

No rule moves: the form's words, the order of fields, the costs and the size are the core's, in `src/core/layout_reader.c` and `layout_vocabulary.c`.
Lines are split by the firmware, through `src/platform/layout_source_file.c`, since only its calls read the card;
the seam is `LayoutSource`, which the host tests hand fields from a fake.

Tests marked `r` are in `test/layout_reader_test.c`, `v` in `test/layout_vocabulary_test.c`.
`card` is [layout-from-the-card](https://github.com/petr-korobeinikov/f0-claude-remote/blob/e8c5645f0b786e29987d6fcad5a293f8b7dc0609/openspec/changes/archive/2026-12-07-layout-from-the-card/tasks.md),
`name` [layout-name-in-the-status-row](https://github.com/petr-korobeinikov/f0-claude-remote/blob/e8c5645f0b786e29987d6fcad5a293f8b7dc0609/openspec/changes/archive/2026-12-07-layout-name-in-the-status-row/tasks.md),
`cut` [labels-cut-to-their-halves](https://github.com/petr-korobeinikov/f0-claude-remote/blob/e8c5645f0b786e29987d6fcad5a293f8b7dc0609/openspec/changes/archive/2026-12-07-labels-cut-to-their-halves/tasks.md),
each with its task.
`spaces` is the probe of 2026-12-20 on the device: twelve files, every frame as the sources give it.
`stream` is firmware 1.5.1's [`flipper_format_stream.c`](https://github.com/flipperdevices/flipperzero-firmware/blob/1.5.1/lib/flipper_format/flipper_format_stream.c).

| Scenario | Closed by |
| --- | --- |
| `Comments and line ends` | stream `:34-99`, `:197-232`; card 3.1 |
| `A space too many` | stream `:110`, `:197-232`; `layout_vocabulary.c:87-99`; r `test_the_name_kept`; spaces: `action`, `button`, `Filetype`, `Version` and `text` |
| `An empty value` | `layout_source_file.c:126-128`; r `test_a_name_outside_ascii`, `test_a_label_not_allowed`; `layout_reader.c:202-214` and `layout_vocabulary.c:87-99` for the others |
| `The opening alone` | r `test_the_opening_alone` |
| `Another opening` | r `test_another_type_or_version`, `test_no_name`, `test_a_name_outside_ascii`, `test_not_a_layout_file`, `test_another_version` |
| `Two files with one name` | `layout_reader.c:196-226` compares the name with nothing |
| `A field out of place` | r `test_out_of_order`, `test_another_field` |
| `Named twice` | r `test_named_twice` |
| `At the limit` | r `test_at_the_cap` |
| `One long value` | r `test_the_longest_name`, `test_a_long_label`, `test_a_long_action`; `view_fit.c:5-19`, `view_label.c:30-42`, `view_ring_plate.c:41-51`; name 3.1 and cut 2.1, the main screen back within 120 ms, and 115 ms with the plates shared, `layout-probe/log-labels-labels-stand-alike.txt` |
| `Assigned` | r `test_blocks`, `test_labels`; v `test_named_in_either_case` |
| `A block not whole` | r `test_skipped`, `test_no_action`, `test_an_unknown_button`, `test_no_gesture` |
| `The rest stands` | r `test_the_rest_stands`, `test_skipped`, `test_no_action` |
| `Keys in their order` | r `test_a_chord` |
| `Every key by its name` | v `test_every_key_by_its_name`, `test_keys_in_either_case`; `transport_hid.c:20`, `:48` for `delete` |
| `A name not taken` | v `test_another_name`, `test_a_reserved_letter`; r `test_a_key_not_allowed`; `layout_vocabulary.c:139-156` for an empty `action` and a `voice` beside a key |
| `Voice or the next layout` | r `test_voice`, `test_next_layout` |
| `Voice on a tap` | r `test_voice_on_a_tap` |
| `Mark, text, both or neither` | r `test_labels` |
| `Every mark by its name` | v `test_every_mark_by_its_name` |
| `A bad label` | v `test_a_bad_label`; r `test_a_label_not_allowed`, `test_past_the_room`; `layout_reader.c:169-189` |

## Risks / Trade-offs

- [Another firmware may split the lines otherwise] → `layout_source_file.c` cites the lines it rests on, and the firmware is pinned.
- [`spaces` and the log of 115 ms are kept outside the repository] → the proposal's table and the sources it links hold what `spaces` showed.
