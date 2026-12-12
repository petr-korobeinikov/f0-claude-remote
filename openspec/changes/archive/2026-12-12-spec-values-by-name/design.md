# Design

## Context

See proposal.md - Why. No behavior and no file under `src/` or `test/` changes.
Each value the specs now name has one source:

| Name in the spec | Value | Source |
| --- | --- | --- |
| a label's margins: before it; after a text; after a mark alone | 2; 3; 2 | `view_ring_plate_label_spacing`, `src/ui/view_ring_plate.c:9-20` |
| the mark's gap | 1 | `view_label_mark_gap`, `src/ui/view_label.c:7` |
| the width of `...` | the font's | firmware 1.5.1 [`elements_string_fit_width`](https://github.com/flipperdevices/flipperzero-firmware/blob/1.5.1/applications/services/gui/elements.c#L634-L647) cuts to the width less it; `view_fit_str` draws nothing narrower, `src/ui/view_fit.c:8-17` |
| a hold's least | 11 for Up and Down, 9 for Left and Right | `.least` in `src/ui/view_main.c:82,95,108,121` |
| a name's room in the row | 60 | `view_layout_name_width`, `src/ui/view_layout_name.c:5` |
| the room `D_sent_long` gives the sent label | 56 from x 41 | `view_main_sent`, `src/ui/view_main.c:13-20` |
| the notice's line | 120 | `view_notice.width`, `src/ui/view_notice.c:10-26` |
| `D_layout_fill_dots`'s lattice and its inset | a dot every 4, rows 2 apart, every second shifted 2; inset 1 | `view_unassigned_dots`, `view_unassigned_inset`, `src/ui/view_unassigned.c:20-31` |
| clear of OK's diagonal, as `D_layout_fill_dots` keeps them | sums 3 off the diagonal | `view_ok_button.dots_gap`, `src/ui/view_ok_button.c:30` |
| `D_layout_fill_tread`'s lattice | 2 px dashes every 4, rows 3 apart, every second shifted 2 | `view_unassigned_tread`, `src/ui/view_unassigned.c:35-43` |
| as `D_voice_down_icon` spaces them | 3 | `view_voice_hint_gap`, `src/ui/view_voice.c:12`; on the cut, `view_no_link_voice_cut.arrow_x`, `src/ui/view_no_link.c:27` |
| the README's screens at one width | 256 | `width="256"` in `README.md:37-49` |

The scenarios of `host-tests` and `options-scroll` name test data, whose numbers stay in `test/plate_fit_test.c` and `test/scrollbar_test.c`:
each relation was checked against them and `src/core/plate_fit.c`, `src/core/scrollbar.c`.

## Goals / Non-Goals

**Goals:**

- `prek run --all-files` passes the spec hook.
- Every scenario keeps its verdict: a frame still equals its board, a suite still passes as written.

**Non-Goals:**

- Coordinates and sizes the hook does not flag, in the specs or in the archive.
- `docs/` pages, which the hook does not read.

## Decisions

- **A value is named by the board that draws it or by the requirement that defines it, the table above mapping it to its constant** -
  instead of new terms in `docs/domain.md`, as pixelwings did, since these are look, which `openspec/config.yaml` puts on boards and constants, and the fifth item of the cleanup writes `docs/domain.md`.
- **The voice hint's gap is named by `D_voice_down_icon`, not by `view_voice_hint_gap`** - instead of the constant, which the queued `voice-key-hint-once` removes.
- **An archived delta keeps its own wording; only the flagged phrase becomes the name or relation used here** -
  instead of pasting this change's text, which would misstate what the archived change said.
- **`plate-fit-sums-once`'s delta is edited with this plan** - instead of a task of that change, since its file already fails the hook and the requirement must read alike in both.

## Risks / Trade-offs

- A relation no longer pins a magnitude → the board or the suite still does, and the table names where.
- Rewriting the archive edits history → each edit touches only a flagged phrase, and `git log` keeps the original.
