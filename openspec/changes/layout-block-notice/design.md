# Design

## Context

See `proposal.md`, Why.
Which block of a file that holds a layout of the buttons is told of, why and where, is the core's rule, in the reader and the choice;
the UI words it.
Platform-specific code changes by one comment: it counts a line as before, now in the middle of a read.

| File | Its one task |
|---|---|
| `src/core/layout_rejection.h` | Names why the core rejects a layout file or a block of one |

| Fact | Where |
|---|---|
| 1. FlipperFormat keeps a stream and a flag alone, and `layout_source_line` puts the stream back, so a read may follow it | `lib/flipper_format/flipper_format.c:17-20`, firmware 1.5.1; `src/platform/layout_source_file.c:59`, `:77` |
| 2. In Primary `Layout not loaded` measures 88 px and `Block not loaded` 81; in Secondary the seven reasons' words 67, 114, 57, 73, 104, 61 and 97 | `canvas-check/raster.py`, on the fonts of `.ufbt/current/firmware.elf` |

## Goals / Non-Goals

**Goals:** the specs'.

**Non-Goals:** the name of the key not taken; a notice for each mistake; how a half with no cell is drawn.

## Decisions

- **A block's reasons join `LayoutRejectionReason`, one closed list the UI words by one `switch`,**
  not a second type beside `LayoutRejection`:
  both reads and the notice hand this one through already
  (`src/core/layout_reader.h:15-18`, `layout_folder.h:18-19`, `layout_notice.h:9`),
  and with two the UI would take an `if` over which is live.
- **`LayoutRejectionReasonNone`, the enum's first, tells of a read with nothing to say,**
  not a `bool` beside the rejection, nor line 0, which a rejection with no line answers (`layout_rejection.h:14`):
  `ActionNone`, `DeedNone` and `LayoutMarkNone` say nothing the same way, and a zeroed rejection reads as none.
- **The notice says whether its file gave a layout, `bool loaded`, which the choice writes from what the read answered,**
  not the UI told by a second `switch` over the reasons:
  which reasons reject a file would be kept twice, in the reader's ways out and in the UI,
  and a slip would draw `Layout not loaded` over a layout in use.
- **`layout_reader_take_action` answers the reason, `…None` for an action taken,** not a `bool`:
  voice on a tap and a key not allowed leave it alike today (`src/core/layout_reader.c:212`, `:218`).
- **The message is drawn centered by its width,** not at a column each:
  by fact 2 `Layout not loaded` stays at x 20, where `src/ui/view_notice.c:51` draws it, and `Block not loaded` lands at x 23.

`LayoutRejectionReason` opens with `…None` and gains, after `…Repeat`,
`…Button`, `…Gesture`, `…Action`, `…Voice`, `…Key`, `…Mark` and `…Text`.
Both reads write the rejection every time, `…None` for a file whole,
and their comments say so (`layout_reader.h:13-14`, `layout_folder.h:16-17`);
the reader sets it before it asks the size (`layout_reader.c:318`).
`layout_reader_reject_block` writes a reason with its line only into a rejection that holds none,
so the first block is the one told of, and `layout_reader_reject` overwrites it (`:221-227`).
`layout_reader_read_block` calls it for the button before it reads `gesture`, the last read being `button`'s still (`:326-332`),
for the gesture after that read (`:238-240`),
and for the action, the mark and the text after each of theirs (`:247-256`).
By fact 1 the line is asked there, so a file with no mistake alone pays no pass,
which `layout_source_file.c`'s comment is to say (`:52-53`).
Keys or a text past the reader's room, which no file of 4096 bytes fills (`openspec/specs/host-tests/spec.md:420-421`),
answer the key's or the text's reason, as a name past it answers the name's (`layout_reader.c:287-289`).
`LayoutNotice` gains `bool loaded` after `file`;
`layout_choice_first` names the first file whose read answered a reason,
`loaded` true where it answered a layout too (`src/core/layout_choice.c:35-39`).
`view_notice.c` draws `Block not loaded` where `loaded` is true, by `view_notice_draw_centered` (`:28-30`),
and its `switch` gains the eight cases, `…None` breaking to the empty string after it (`:25`).

The tests:

- `test/layout_reader_test.c` gains nine tests,
  one a scenario: `layout-block-rejection`'s but `Every scenario pinned`, and the six `layout-blocks` and `layout-actions` gain,
  each named for it (`test_an_unknown_button`), on `assert_block_rejected`:
  as `assert_rejected` (`:67-75`), it reads from a rejection no scenario answers, and asserts a layout with the reason and the line.
- `test/layout_folder_fake.c` hands its rejection for every file (`:92-94`);
  `test/layout_choice_test.c` gains `test_a_block_named`,
  `test_a_rejected_file_named` asserts `loaded` false, and each rejected row that is read names a reason.
- `layout-probe/walk.py` gains this change's walk:
  the seven files of `layout-block-notice`'s `Every reason's words` planted in turn over the console, frames over RPC,
  each notice held to `D_layout_error_notice` outside rows 18..47 and to `raster.py`'s three lines inside.
  OK is tapped on `ctrl+c`'s notice and on the last, each just held to its frame;
  the frames after are held to `D_Main` with `Read` in the name's place outside Up's plate,
  and to the one `layout-fields`' `A field with no value` gives.

Test seams: `layout_source.h` and `layout_folder.h`, by their fakes,
red at `LayoutRejectionReasonNone`, undeclared, and at `loaded`, no member of `LayoutNotice`;
the UI, by the build's `-Wswitch` and the walk's frames.

## Risks / Trade-offs

- A firmware bump moves fact 1, which no suite holds → the frames after OK's tap hold every label read after the mistake's line.
- A firmware bump moves a font (fact 2) → the walk meets the message and all seven words.
- Centering moves `Layout not loaded` off its board → task 3.1 runs `walk.py reason` again.
