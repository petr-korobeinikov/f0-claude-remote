# Design

## Context

See `proposal.md`, Why. The change lands in the UI, in `src/ui/view_main.c` alone. Lines cite `ac731e8`.

| Fact | Where |
|---|---|
| 1. `mark_gap` is a `size_t` of `view_main_label_spacing`, 1 | `view_main.c:36`, `:42` |
| 2. `icon_get_width` answers `uint16_t`, which a `size_t` sum promotes | SDK `icon.h:23` |
| 3. Measured, a mark alone is its width; a text adds the gap only after a mark | `view_main.c:263-273` |
| 4. Cut, the text's room starts past the mark's width, which `cut->width` holds then, and the gap | `view_main.c:285-288` |
| 5. Drawn, `x` moves past the mark by its width and the gap, cast to `int32_t` | `view_main.c:314-317` |
| 6. `view_main.c` holds 5 of the UI's casts | `coordinate-types-in-order`'s `design.md`, its count by cast |

## Goals / Non-Goals

**Goals:** the sum written once; every board as before.
**Non-Goals:** `view.c:139` and `:176` (`proposal.md`); the measuring, the cutting and the drawing otherwise.

## Decisions

```c
static size_t view_main_mark_advance(const Icon* mark);
```

It answers 0 for `NULL`, else `icon_get_width(mark) + view_main_label_spacing.mark_gap`.
It stands among the static functions after `view_main_ok_mark_icon`, before `view_main_fit_label` and its three callers.

| Site | Now | Becomes |
|---|---|---|
| `view_main_label_measure`, `:270` | `width += (mark != NULL ? … mark_gap : 0) + canvas_string_width(…)` | `width = view_main_mark_advance(mark) + canvas_string_width(…)` |
| `view_main_label_cut`, `:283-288` | `taken` 0, set in the `if` to `cut->width + … mark_gap` | `size_t taken = view_main_mark_advance(cut->mark);`, the `if` setting `cut->width` alone |
| `view_main_draw_line`, `:314-320` | `x += (int32_t)(icon_get_width(cut->mark) + … mark_gap)` in the mark's `if` | the mark's `if` draws the mark alone; the text stands at `x + (int32_t)view_main_mark_advance(cut->mark)`, and `x` is not reassigned |

Each site answers as before (facts 3 to 5): the measure's `width = ` replaces the mark's width only where the text adds to it, and the advance is 0 where no mark stands.

- **A function, not a field of `ViewMainLabel` holding the text's x:**
  the measure builds no `ViewMainLabel`, so a field would leave it writing the sum a second time.
- **Answering 0 with no mark,** not asserting one: the measure and the cut ask it with or without a mark, and the ternary at `:270` goes into it.
- **`advance`,** how far a line moves past its mark, not `offset`, which `plate_fit_offset` already gives a label's place in its half.
- **The cast stays at the line taking the advance as a position,** as `coordinate-types-in-order` keeps a scalar column for `view_line_*`: `view_main.c` keeps 5 casts (fact 6).

**Test seam.** `geometry-shapes`' trace, `canvas-check/trace/trace.sh` in the working files folder: equal traces draw equal pixels.
No host test: the function renders nothing the core decides.

## Risks / Trade-offs

- A site answers differently with a mark and no text → `driver.c` holds labels with a mark alone, a text alone and both, and the trace differs.
