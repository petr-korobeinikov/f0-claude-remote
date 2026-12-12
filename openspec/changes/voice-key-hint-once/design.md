# Design

## Context

See `proposal.md`, Why. The change lands in the UI, `src/ui/`; the core and the platform stay. Lines cite `74b35ae`.

| Fact | Where |
|---|---|
| 1. The voice board: OK draws `Release OK to stop` at its title's x; another key `Release` there, its arrow at `arrow_x`, `to stop` `view_voice_hint_gap` past the arrow | `view_voice.c:12`, `:14-24`, `:35-47` |
| 2. The cut: OK draws `Voice stopped: release OK` at `ok_hint_x`; another key `Voice stopped: release` at `hint_x`, its arrow at `arrow_x`, nothing after | `view_no_link.c:20-28`, `:83-94` |
| 3. The cut's hint stands on no link's hint row, under the message both draw | `view_no_link.c:10-18`, `:55-61`, `:77-78`; `app-screen`'s `Nothing jumps` |
| 4. `view_voice_key_arrow` has the two boards alone as callers; its table leaves OK and Back `NULL` | `view_voice_key.c:5-15`; `view_voice.c:35`, `view_no_link.c:84` |
| 5. The screen was first placed by coordinates read off its boards, not by `canvas_string_width`; the arrows' x's came from the voice boards' canvas | `archive/2026-11-04-app-screen/design.md:51-53`; `archive/2026-12-03-voice-names-its-button/design.md:14`, `:40-41` |
| 6. The trace's `canvas_string_width` counts by a formula of its own: 4 or 5 px a character, 2 for a dot or a space | `canvas-check/trace/stub/stub.c:98-105`, beside the repository |
| 7. The trace draws both boards for Up, Down, Left, Right and OK, three layouts each, on both links: 30 frames a board | `canvas-check/trace/driver.c:48`, `:50-51`, `:120-128`, `:182`, `:187` |

## Goals / Non-Goals

**Goals:** OK's words or the key's arrow chosen in one function both boards call; every board as before.

**Non-Goals:**

- Placing the arrow by the width of the words before it (see Decisions).
- The texts, rows and x's of either board, and `app-screen`.
- A host suite for `src/ui`: it runs on the device alone (`docs/development/host-tests.md`, What only the device checks).

## Decisions

```c
typedef struct {
    int32_t ok_x;
    const char* ok_text;

    int32_t x;
    const char* before;
    int32_t arrow_x;
    /* NULL where nothing follows the arrow. */
    const char* after;
} ViewVoiceKeyHint;

void view_voice_key_draw_hint(
    Canvas* canvas, int32_t top, const ViewVoiceKeyHint* hint, KeymapKey key);
```

- **`view_voice_key` draws the hint, its task "Draws the hint naming the button that holds voice",** not a new `view_voice_hint` file:
  the table by key stays its core, and the name already prefixes the new type and function.
  `view_voice_key_arrows` turns private and `view_voice_key_arrow` goes, with no caller left (fact 4); the table's comment stays.
- **The function draws `ok_text` at `ok_x` when the table has no arrow; else `before` at `x`, the arrow at `arrow_x` and, unless `after` is `NULL`, `after` `view_voice_key_gap`, 3, past the arrow,**
  each through `view_line` at `top`, in the canvas's font, in fact 1's order.
  `view_voice_hint_gap` moves here as `view_voice_key_gap`.
- **`top` is an argument, the rest the struct's:**
  the x's and texts are what the branch picks between, and the cut's top is no link's row (fact 3), which the struct would copy.
- **Each board builds its hint as a local `const` at the call, from its own coordinate table,** not a `static const ViewVoiceKeyHint`:
  the voice board's hint starts at `view_voice.title.x`, which a static initializer cannot read,
  and the texts stay inline, as each board's other texts are.
  `view_voice.arrow_x` and `view_no_link_voice_cut`'s three fields stay as they are.
- **The arrow keeps its literal x,** not `x` plus `canvas_string_width(before)` plus the gap:
  the x is the board's (fact 5), and fact 6 leaves the trace unable to prove a measured one; only a device frame could.
- **`view_no_link_draw_message` draws the message alone;** each caller sets `FontSecondary` and draws its hint,
  `view_no_link_draw` through `view_line_draw_str` as now, the cut through `view_voice_key_draw_hint`.
  The canvas sees the same calls in the same order.
- **`view_voice.c` drops its include of `view_line.h`,** no longer drawing on a line itself.
- **No new type plays a platform role:** `ViewVoiceKeyHint` is a board's data, as `ViewPlate` is; the SDK's roles (https://developer.flipper.net/flipperzero/doxygen/) name none of it.

**Test seam.** `canvas-check/trace/trace.sh` in the working files folder, which compiles `src/ui/*.c`:
equal traces draw equal pixels, and fact 7 reaches every branch of the new function on both boards.
`git grep` proves the old names gone and the function's four sites.

## Risks / Trade-offs

- `notice-from-the-app` and `label-width-once`, planned beside it, change other rows of `architecture.md` → the task names `view_voice_key`'s row, not a line.
