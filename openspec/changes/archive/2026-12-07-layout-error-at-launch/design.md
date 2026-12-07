# Design

## Context

See `proposal.md`, Why.
The rule for a file rejected as a layout of the buttons lands in the core, in the choice and the keymap;
the UI draws the notice, and `app.c` hands it from the one to the other.

| File | Its one task |
|---|---|
| `src/core/layout_folder_name.h` | Names the size of a layout file's name |
| `src/core/layout_notice.h` | Names what the launch tells of a layout file |
| `src/ui/view_notice.h`, `.c` | Draws the launch's notice |

| Fact | Where |
|---|---|
| 1. A suite links one core source, so the keymap calls no other unit of the core | `.mise/tasks/test:21-30` |
| 2. In Secondary `openspec.txt` measures 53 px, and `openspec-propose-and-apply-change.txt`, 177 px, cuts at 120 to `openspec-propose-and-ap...`, 120 px | `canvas-check/raster.py`, beside the repository, on the fonts of `.ufbt/current/firmware.elf` |

## Goals / Non-Goals

**Goals:** the specs'.

**Non-Goals:** why a file was rejected, and where; a block that cost its cell; a folder among the files.

## Decisions

- **The notice is two modes of the keymap, `ModeNotice` and `ModeNoticeNoLink`,**
  not a flag over the modes, nor a view port of the platform's own:
  its mark and what its tap gives differ by the link, as the options' two modes do,
  and by fact 1 the rule sits in `keymap.c`.
- **The keymap is handed the notice at its opening,** not told after it, nor handed a flag `app.c` reads off it:
  a keymap's first mode is its opening's, and the platform keeps no rule.
- **OK's tap ends the notice, `KeymapEventShort` of `keymap_notice_key`, a `static const KeymapKey`,
  the one line of `keymap.c` that names OK,** not any button's tap, nor a press, as `D_stopped` takes:
  the board frames OK's `continue` thin, as a tap, and `host-tests`' pin is reworded to that line (`proposal.md`, Decisions).
- **`LayoutNotice` is a member of `App` that the choice writes whole, its name empty for none,**
  not memory of the choice's, nor a pointer left `NULL`:
  the draw callback reads it until the screen is freed (`src/platform/screen.c:17-21`), and `app.c` takes no `if`.
- **The name's size moves to a header of its own,** not read by the notice off `layout_folder.h`,
  whose other half is the folder's calls (`openspec/config.yaml:128-129`).
- **The name goes through `view_fit_draw_str` as it stands, at 120 px, the width `noteLayoutLabels` gives the reason's line,
  a cut one from x 4,** not centered by its cut's width, which `view_fit.h` does not answer.

`layout_folder_name.h` takes `LAYOUT_FOLDER_NAME_SIZE` with its comment, and `layout_folder.h` includes it.
`layout_notice.h` holds `LayoutNotice`, of `char file[LAYOUT_FOLDER_NAME_SIZE]`.
`layout_choice_first` takes `LayoutNotice* notice` third: it empties the name, then copies the first name whose read answers `NULL`;
`layout_choice_least_past` passes over a name whose first byte is a dot.
`keymap_alloc(const Layout* layout, const LayoutNotice* notice)` keeps the notice, which `keymap_notice` answers,
and opens on `ModeNoticeNoLink` where it names a file.
`ModeNoticeNoLink` waits as `ModeNoLink`, both light the display as the options' modes,
a link report moves one to the other, and OK's tap gives `ModeMain` or `ModeNoLink`, with no action.
`ViewState` gains `const LayoutNotice* notice`, which `app_follow_keymap` fills from the keymap.
`view_notice.h` holds `void view_notice_draw(Canvas* canvas, const LayoutNotice* notice)`,
the state left to the three draw calls `source-layers` counts (`openspec/specs/source-layers/spec.md:38-40`).
It draws the board's calls 4 and 7 to 9, and between them the name, in Secondary on the baseline 37, from `(128 - width) / 2`,
`width` the lesser of its measure and `view_notice_width`, 120, a `static const size_t`.
`view.c` draws either mode's row by its title row, the layout's name after the mark the link gives,
as the options' two (`src/ui/view.c:132-135`, `:144-147`), then calls it.
`App` holds `LayoutNotice layout_notice`,
which `app.c` hands the choice and the keymap in the statement that opens the keymap,
too long for one line: `host-tests`' two greps of `app.c` print its line that names the choice,
the line `The platform hands it over` names.
`asset/image/ok.png` is `ok` of the canvas's `Icons` board, 7×7, 17 cells black:

```
..###..
.#...#.
#.....#
#..#..#
#.....#
.#...#.
..###..
```

The tests:

- `test/layout_choice_test.c` gains `test_a_rejected_file_named`, `test_none_named` and `test_a_hidden_file`, one a scenario;
  its five hand a notice.
- `test/keymap_test.c` gains `test_fresh_keymap_with_a_notice_opens_on_it`, `test_tap_ok_ends_the_notice`,
  `test_notice_acts_only_on_held_back`, `test_link_moves_the_notice_between_its_modes` and `test_wait_ends_the_notice_with_give_up`,
  one a scenario of `layout-notice-state`'s first five; its four openings hand an empty notice.
- `test/display_test.c`'s list of modes gains the two.
- `layout-probe/walk.py`, beside the repository, gains this change's walk:
  files planted over the console, frames over RPC, each held to its board's calls as `canvas-check/raster.py` draws them;
  OK's tap, which sends no key and does not buzz, goes as Back's do (`sent-probe/walk.py`),
  only on a frame just held to the notice.
- `No link`'s frame comes from a temporary first line of `view_draw`, which gives a copy of the state `ModeNoticeNoLink`,
  as `layout-name-in-the-status-row` read its two
  (`openspec/changes/archive/2026-12-07-layout-name-in-the-status-row/design.md:69-71`).

Test seams: `layout_choice.c` and `keymap.c`, by their suites,
red at `layout_choice_first`'s third argument and at `ModeNotice`, undeclared;
the UI and `app.c`, by the build's types, the specs' greps and the walk's frames.

## Risks / Trade-offs

- A name's byte with no glyph draws nothing (`u8g2_font.c:599-617`, `:670-683`, 1.5.1) → left as the font draws it.
- A firmware bump moves the cut or a font (fact 2, read from sources) → the walk's `A long name` meets both.
