# Design

## Context

See `proposal.md`, Why. The change lands in the UI, in `src/ui/view_label.c` alone. Lines cite `74b35ae`.

| Fact | Where |
|---|---|
| 1. The advance is a mark's width and the gap, 0 with no mark; the draw places the text by it | `view_label.c:9-15`, `:72` |
| 2. Measured, a label is its mark's width, or with a text the advance and the text cut to `most` bytes | `view_label.c:17-34` |
| 3. Cut, it is the mark's width, or with a text left the advance and that text; `cut->text` is empty for none | `view_label.c:37-59`, `view_label.h:11` |
| 4. A label's text is `NULL` or holds a byte: the reader refuses an empty one, and the built-in layout's are literals | `layout_vocabulary.c:184-187`, `layout_reader.c:171-172`, `layout_builtin.c:22-56` |
| 5. `most` is a plate's widest, 35 at least | `view_ring_plate.c:103`, `view_main.c:50-71` |
| 6. The fit measures the whole string once for each byte it drops | `view_fit.c:5-7` |
| 7. `view_ring_plate.c` calls the measure and the cut; `view_main.c` the cut and the draw | `view_ring_plate.c:48`, `:137`; `view_main.c:166-167` |

## Goals / Non-Goals

**Goals:** a label's width written once; `cut->width` set once; every board as before.

**Non-Goals:**

- `view_ring_plate.c`: its `:103` and `plate_fit.c` are left to `plate-fit-sums-once`, a later plan of this cleanup.
- The cut's room past the mark (`:40`, `:48-49`) and the draw's text position (`:72`): each reads the advance once, as `mark-advance-once` wrote it; neither sums a width.
- The ellipsis rule (`:52-55`).

## Decisions

```c
static size_t view_label_span(Canvas* canvas, const Icon* mark, const FuriString* text);
```

With `text` empty it answers the mark's width, 0 with no mark;
otherwise `view_label_mark_advance(mark)` plus `canvas_string_width` of the text.
It stands after `view_label_mark_advance`, before the public functions.

| Site | Now | Becomes |
|---|---|---|
| `view_label_width`, `:18-33` | `width` the mark's, then, in the text's `if`, the advance plus the cut text | a string allocated with or without a text, set to its first `most` bytes where one is; the width `view_label_span` answers for the mark and that string |
| `view_label_cut`, `:38`, `:42-44`, `:57-59` | `cut->width` 0, the mark's, then `taken` plus the text | `cut->width = view_label_span(canvas, cut->mark, cut->text)` after the ellipsis rule, its one write |

Each site answers as before: in the cut the span is facts 1 and 3 as written;
in the measure a text cut to `most` bytes is never empty (facts 4 and 5), so "with a text" reads alike on both sides.

- **An empty `FuriString` stands for no text, beat a `const char*` that is `NULL` for none:**
  the cut holds its text that way (fact 3), so the measure alone turns `NULL` into an empty string,
  at one allocation a frame for each label with no text, where each half already allocates its cut every frame (`view_ring_plate.c:136`).
- **Two public functions stay, beat one cut the measure calls with the plate's widest as its room:**
  that cut would measure the text again for each byte it drops (fact 6) where the measure measures once,
  and the width it answers would count a `...` the label does not hold.
- **One header stays, beat a second for the measure, which `view_main.c` does not read (fact 7):**
  the measure and the cut share the static span, which a second header would have to publish.
- **`span`,** the width a mark and a text take on a line, not `view_label_sum`: the name says what is answered, not how.

**Test seam.** `geometry-shapes`' trace, `canvas-check/trace/trace.sh` in the working files folder: equal traces draw equal pixels.
Its driver draws labels with a mark and a text, a mark alone, a text alone and neither, measured and cut in a plate's half, and each cut in the `Sent:` row (`driver.c:16-46`, `:84-98`).
No host test: the function renders nothing the core decides.

## Risks / Trade-offs

- The measure's `label->text != NULL` and the span's non-empty string part ways → facts 4 and 5 rule it out, and the trace holds every pairing.
