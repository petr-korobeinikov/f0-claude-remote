# Design

## Context

See `proposal.md`, Why. The change lands in the UI, in `src/ui/` alone. Lines cite `fc61f45`, of `view.c` unless named.

| Fact | Where |
|---|---|
| 1. Main's, the options' and the notice's files draw under a status row `view.c` draws | `view.c:242-244`, `:270-277` |
| 2. Voice's status row stands white on its ground, which must be drawn first | `view.c:159-161` |
| 3. No link and a voice cut share the message and the hint's row; a voice cut and voice share only the arrows | `view.c:184-200`, `:126-131` |
| 4. The no-link and stopped boards' first text reads the font the status row sets | `view.c:136`, `:186`, `:218` |
| 5. Main's, the options' and the notice's boards set their opening font | `view_main.c:573`, `view_options.c:195`, `view_notice.c:89` |
| 6. Only main's `No next layout` reads past the status row's width, short of the battery | `view.c:29-30`, `:150` |
| 7. The trace draws no link 2 times, a voice cut 30, stopped 2 | `canvas-check/trace/driver.c`'s `main` |

## Goals / Non-Goals

**Goals:** each file one task; the link's mark picked once; every board as before.
**Non-Goals:** `proposal.md`'s deferred two; `view_main.c`, `view_options.c`, `view_notice.c`.

## Decisions

| File | Its one task | Takes from `view.c` |
|---|---|---|
| `view_status_row` | Draws a board's status row | `view_title` (`:23-38`) as `view_status_row`, `no_next_layout_width` as `wide_width`; `view_draw_title_row` (`:133-144`) |
| `view_voice` | Draws the voice board | `view_hint_gap` (`:40`) as `view_voice_hint_gap`; `view_voice` (`:42-52`); `view_draw_voice` (`:158-182`) |
| `view_voice_key` | Names the arrow of the button holding voice | `view_voice_arrows` (`:125-131`) as `view_voice_key_arrows`, its comment kept |
| `view_no_link` | Draws what a board seeking the link shows under its status row | `view_no_link` (`:54-62`); `view_voice_cut`, `view_switch`, `view_hold_legend` (`:64-92`), each prefixed `view_no_link_`; `ViewLink`'s `no_link_message` as `message` and `switch_mark` as `ViewNoLinkLink`'s; `:186-214` |
| `view_stopped` | Draws what the stopped board shows under its status row | `view_stopped` (`:94-106`); `:218-223` |
| `view.c` | Draws the frame a state names | `ViewLink` with `mark` and `no_link_mark`; `view_link_mark`; `view_draw_main_title_row` as `view_draw_main_status_row`; `view_draw_mode`; `view_draw` |

```c
void view_status_row_draw(Canvas* canvas, const Icon* mark, const char* text);
/* Cut short of the battery instead, for a row the legend has left. */
void view_status_row_draw_wide(Canvas* canvas, const Icon* mark, const char* text);

void view_voice_draw(Canvas* canvas, const Icon* mark, const char* name, KeymapKey key);

/* NULL for OK and Back. */
const Icon* view_voice_key_arrow(KeymapKey key);

void view_no_link_draw(Canvas* canvas, Link link);
void view_no_link_draw_voice_cut(Canvas* canvas, Link link, KeymapKey key);

void view_stopped_draw(Canvas* canvas);
```

- **`view.c` draws every status row but voice's,** by fact 1, not each board its own:
  `view_main_draw` and `view_options_draw` take the state alone, which `source-layers`' grep counts,
  so each would pick the mark from it again. Voice's stays in its board by fact 2.
- **`view_draw` picks the mark once** through `view_link_mark` and hands it to `view_draw_mode`, which hands it to every status row and to `view_voice_draw`,
  not each board picking `view_links[link]`'s field as `:147`, `:161`, `:185`, `:217` do.
- **Two entries to the status row,** not a width argument, which would put the row's widths in `view.c`;
  both call one static `view_status_row_draw_fit` with the width. `wide_width` drops `No next layout` from its name, as the row no longer knows the text.
- **`view.c` writes `No link` once,** as `static const char* const view_no_link_text`, for the three boards whose status row reads it.
- **A voice cut in `view_no_link`,** not `view_voice`, by fact 3; the arrows take a file of their own, as two files read them.
- **A board opens on its own font,** by facts 4 and 5: a static `view_no_link_draw_message` and `view_stopped_draw` each start with `canvas_set_font(canvas, FontPrimary)`.
- **No new type plays a platform role:** `ViewNoLinkLink` is a table's row, named by its file as `ViewOptionsRow` is (`view_options.c:18-22`);
  the SDK's roles (https://developer.flipper.net/flipperzero/doxygen/) name none of it.

**Test seam.** `canvas-check/trace/trace.sh` in the working files folder, which compiles `src/ui/*.c`:
equal traces draw equal pixels, and each added `set_font 0` follows the status row's rule, `draw_line 0 12 127 12`, after its own `set_font 0`, `FontPrimary` by the stub's `gui/canvas.h:12`.
No host test: the files render only what they are handed.

## Risks / Trade-offs

- A board draws in another order or with another mark → `diff` against the base prints more than fact 7's 34 added lines.
