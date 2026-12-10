# Design

## Context

See `proposal.md`, Why. The change lands in the UI, `src/ui/`. Lines cite `view_main.c` at `fc61f45`.

| Fact | Where |
|---|---|
| 1. The mark's switch serves OK's mark, the measure and the cut | `:236`, `:268`, `:288` |
| 2. The cut and the line serve the plate and the `Sent:` row | `:346`, `:442`, `:577-578` |
| 3. OK reads only its own cells, through `layout->cells[KeymapKeyOk]` | `:507`, `:538`, `:546`, `:550` |
| 4. The battery reads `charge` and `charging` alone | `:358-376` |
| 5. The build, `clang-tidy` and the trace take every `.c` of `src/ui/` | `application.fam`'s `sources`; `.mise/tasks/clang-tidy`; `canvas-check/trace/trace.sh` |
| 6. `architecture.md` names every file of `src/` once | `internals-guide`'s `Files` |

## Goals / Non-Goals

**Goals:** four files, each one task; `view_main.c` calling them; every board as before.
**Non-Goals:** the plate (`proposal.md`), and with it `view_main.c`'s one task; `view.c`'s title row and voice arrows; the values; items 10 and 12.

## Decisions

| File | Its one task | Takes from `view_main.c` |
|---|---|---|
| `view_mark` | Gives a label's mark its picture | `view_main_mark_icon` |
| `view_label` | Lays a label out on a line of the small font | `ViewMainLabel`, `mark_gap`, `view_main_mark_advance`, the measure's width, `view_main_label_cut`, `view_main_draw_line` |
| `view_ok_button` | Draws OK's button, halved on its diagonal | `view_main_ok`, `view_main_ok_mark_icon`, the four `view_main_draw_ok_*` |
| `view_battery` | Draws the battery as the firmware's status bar does | `view_main_battery`, `view_main_draw_battery` |

```c
/* view_mark.h */
const Icon* view_mark_icon(LayoutMark mark);

/* view_label.h */
typedef struct {
    const Icon* mark;
    /* Allocated and freed by the caller of view_label_cut. */
    FuriString* text;
    size_t width;
} ViewLabel;

size_t view_label_width(Canvas* canvas, const LayoutLabel* label, size_t most);
void view_label_cut(Canvas* canvas, const LayoutLabel* label, size_t room, ViewLabel* cut);
void view_label_draw(Canvas* canvas, int32_t x, int32_t top, const ViewLabel* cut, Color color);

/* view_ok_button.h */
void view_ok_button_draw(
    Canvas* canvas, const Layout* layout, const LayoutCell* flash, UnassignedLook look);

/* view_battery.h */
void view_battery_draw(Canvas* canvas, uint8_t charge, bool charging);
```

A moved name takes its file's prefix: `view_main_ok` becomes `view_ok_button`, `view_main_battery` `view_battery`, `mark_gap` the lone `view_label_mark_gap`,
`view_main_mark_advance` `view_label_mark_advance`, `view_main_ok_mark_icon` `view_ok_button_mark_icon`,
and `view_main_draw_ok_half`, `_unassigned` and `_mark` `view_ok_button_draw_half`, `_unassigned` and `_mark`;
its comment moves with it, and its body stays as it is but for the names it calls.
Each header includes what its declarations name: `<gui/canvas.h>`, and `../core/layout.h`, `<furi.h>` or `../core/unassigned_look.h` where one is named.
`view_label_width` is the measure's width, `:268-281`, returned;
`view_main_label_measure` keeps its signature and builds its `PlateFitLabel` from it,
asking `view_mark_icon(label->mark) != NULL` as `:283` asks `mark != NULL`.

| `view_main.c` keeps | Lines |
|---|---|
| `ViewMainPlate`; `view_main_label_spacing` without `mark_gap`; `view_main_sent`, `_recess`, `_legend`, `_back` | `:16-24`, `:32-54`, `:76-88`, `:100-112` |
| The label colors, the widths, the four plates | `:114-192` |
| The legend, the fit, the measure, the label in a half, the halves, the plate, the ring, the side actions, `view_main_draw` | `:194-201`, `:247-284`, `:336-354`, `:378-467`, `:556-593` |

- **`view_mark` apart from `view_label`,** not inside it: OK needs the picture alone, which would leave it half of `view_label.h`.
- **`view_label` lays a label on a line,** not in a plate's half:
  the half's spacing, fit and centering read `plate_fit` and go with the plate, and the `Sent:` row needs the line alone.
- **The measure asks `view_mark_icon` whether a mark stands,** not `LayoutMarkNone`: the picture stays the one answer, as the cut's fit reads `cut->mark`.
- **OK and the battery keep their positions in their files,** as `view_notice.c` does;
  the four plates' rows stay in `view_main.c`, which places four plates drawn alike.
- **The legend stays:** eight lines drawing a fixed plate, as Back's are (`:561`, `:565-569`).
- **The `most` comment, `:261-262`, stays above the measure,** which passes the plate's widest.
- **`view_ok_button`,** not `view_ok`: "ok" alone reads as success.
- **`host-tests`' assigned scenario names the plate's two lines by role,** not by `view_main.c`:
  the plate's change then rewrites `The core shares a plate between its halves` alone (`proposal.md`).

`ViewLabel` is a value, as `ViewPlate` is (`view_plate.h:10-15`), and plays none of the SDK roles `openspec/config.yaml` lists;
no SDK header under the checkout's `.ufbt/current/sdk_headers` names `view_mark`, `view_label`, `view_ok_button`, `view_battery` or `ViewLabel`.

**Test seam.** `geometry-shapes`' trace: `trace.sh` compiles every `.c` of `src/ui/` (fact 5), and equal traces draw equal pixels.
No host test: the four render what the core has decided.

## Risks / Trade-offs

- A moved function calls a name `view_main.c` keeps → the build stops at it.
- A constant moves with a value changed → the trace differs.
- A header misses an include its declarations need → `mise run clang-tidy` checks each `.h` on its own and stops at it.
