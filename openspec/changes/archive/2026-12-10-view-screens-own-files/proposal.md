# Proposal

## Why

`openspec/config.yaml`'s Engineering gives a file one screen of code and one task,
and at `fc61f45` `src/ui/view.c` holds 248 non-blank lines and three tasks:
it picks the board a frame shows (`:226-279`),
draws the status row every board opens with (`:23-38`, `:133-144`),
and draws three boards inline, where main's, the options' and the notice's each have a file:
voice (`:158-182`), no link with a voice cut (`:184-214`) and stopped (`:216-224`).
Each board also picks its link's mark itself (`:147`, `:161`, `:185`, `:217`),
which `view_link_mark` (`:226-238`) picks a second time for the options and the notice.
It is the part of item 9 of the owner's cleanup of the C code that falls on `view.c`.

Decisions:

- **This change covers item 9's part for `view.c` whole;** `view_main.c`, `keymap.c` and `layout_reader.c` are planned apart.
- **Five new files, each with one task, cut where `design.md` names the seams:**
  the status row, the voice board, the arrow of voice's button, the boards seeking the link and the stopped board;
  `view.c` keeps picking the board, its status row and the link's mark.
  A voice cut goes with no link, not with voice: it shares their message and hint row, and only the arrow with voice.
- **"Status row", not "title row":** the specs' word for that row on every board (`app-screen`, `status-row`, `options-layout-row`) names the new file,
  and `view_title` and `view_draw_title_row` take it as they move.
- **A board sets the font it opens with,** as `view_main_draw`, `view_options_draw` and `view_notice_draw` do,
  instead of reading the one the status row leaves from another file:
  the host trace gains 34 `set_font 0` lines, each where that font already stands, and no pixel moves.
- **No spec delta: `.openspec.yaml` sets `skip_specs: true`.**
  `source-layers`' `Drawn from one state` still finds three draw calls taking the state, as no new board takes it,
  and `app-build`'s `In CLion` still finds `view_links` in `view.c`.
- **Deferred, each to a plan of its own:**
  a name's 60 px, written for the status row (`view.c:36`) and again for the options' `Layout` row (`view_options.c:52-53`, `:61`);
  the other link, which `view.c:114`, `:121` write as a switch mark beside `keymap_other_links` (`keymap.c:41-44`),
  in a file `keymap-options-cursor` plans now.
- **Relatively simple:** drawing code moves into five files with no branch changed, and the host trace proves every board;
  implemented on `feature/view-screens-own-files`, by the owner's call that every plan of this cleanup gets its own branch.
- **It builds on `develop` alone,** queued after `view-main-seams`, which shares only `architecture.md`'s file table with it.
- **It lands as `refactor(view): give each board a file of its own`.**

## What Changes

- New `src/ui/view_status_row`, `view_voice`, `view_voice_key`, `view_no_link` and `view_stopped`, each a `.h` and a `.c`.
- `view.c` keeps the link's marks, main's status row and the two switches that pick a board.
- `view_draw` picks the link's mark once and hands it to every status row.
- The no-link and stopped boards set `FontPrimary` themselves.
- `docs/internals/architecture.md` names the five files and `view.c`'s new task.
- Every board stays as it is, pixel for pixel.

## Capabilities

### New Capabilities

None.

### Modified Capabilities

None: the change sets `skip_specs: true`.

## Impact

Changed: `src/ui/view.c`, `docs/internals/architecture.md`;
new: `src/ui/view_status_row.h`, `.c`, `view_voice.h`, `.c`, `view_voice_key.h`, `.c`, `view_no_link.h`, `.c`, `view_stopped.h`, `.c`.
`canvas-check/trace/`, outside the repository, takes the new files with no edit: `trace.sh` compiles `src/ui/*.c`, and `driver.c` calls `view_draw` alone.
