# Design

## Context

See `proposal.md`, Why. The change lands in the UI. Lines cite `develop` at `ecb626e`.

| Fact | Where |
|---|---|
| 1. A plate is a point and a width; its height, 11, and its fill's rows live in `view_plate.c` | `src/ui/view_plate.h:12-25`, `view_plate.c:6-27` |
| 2. Three plates are filled at their own origin to a narrower hold width | `view_main.c:158-159`, `:513-514`, `view_options.c:93-94` |
| 3. `ViewRectangle` keeps `x` and `y` flat, in the canvas's types | `geometry-shapes`' `design.md`; `view_rectangle.h` |
| 4. The specs' greps over `src/ui` count calls, pictures and names, none of them a constant | `app-screen`, `host-tests`, `options-scroll`, `source-layers` |
| 5. `app-build`'s `In CLion` reads `view_links`, which stays | `app-build`, `The sources pass the checks picked for C` |

No grep of fact 4 changes its count: no call to `charge_cells`, `plate_fit`, `scrollbar_thumb`, `layout_cell_assigned`, `view_rectangle_draw_box` or a picture is added or removed.
`architecture.md` names no constant.

## Goals / Non-Goals

**Goals:** every board as before. **Non-Goals:** the values, the tables (`view_links`, `view_voice_arrows`, `view_main_*_plate`, `view_options_kinds`), lone constants, and anything the trace would see.

## Decisions

```c
typedef struct {
    int32_t x;
    int32_t y;
    size_t width;
} ViewPlate;

ViewPlate view_plate_narrowed(const ViewPlate* plate, size_t width);
void view_plate_draw_frame(Canvas* canvas, const ViewPlate* plate);
void view_plate_draw_solid(Canvas* canvas, const ViewPlate* plate);
void view_plate_draw_outline(Canvas* canvas, const ViewPlate* plate);
void view_plate_draw_fill(Canvas* canvas, const ViewPlate* plate);
void view_plate_draw_unassigned(Canvas* canvas, const ViewPlate* plate, UnassignedLook look);
```

`white_str`, `white_icon` and `lone_mark` keep their point: each places an item, not a plate.
`view_plate.c`'s static `view_plate` and `view_plate_fill` become `view_plate_area` and `view_plate_fill_area`, each taking a `ViewPlate`.
`view_main_draw_plate` builds one `ViewPlate` per half for its unassigned fill and its flash.

Each group below is a `static const struct { … } <name>`, its fields in the listed order: shapes, points, `int32_t`, `size_t`.
A field drops the group's prefix (`view_switch_plate_width` becomes `view_switch.plate.width`), and a constant's comment moves onto its field.

| Group | Fields |
|---|---|
| `view_title` | `rule`; `mark`; `baseline`, `gap`; `width`, `no_next_layout_width` |
| `view_voice` | `microphone`, `title`; `hint_top`, `arrow_x` |
| `view_no_link` | `message`; `hint_top`, `hint_x` |
| `view_voice_cut` | `ok_hint_x`, `hint_x`, `arrow_x` |
| `view_switch` | `plate`; `arrow`, `text`, `mark` |
| `view_hold_legend` | `plate`; `text` |
| `view_stopped` | `plate`; `title`, `hint`, `mark`, `text` |
| `view_main_label_spacing` | `line_top`, `mark_gap`; `before`, `text_after`, `mark_after` |
| `view_main_sent` | `line`; `width` |
| `view_main_ok` | `face`; `middles[LayoutGestureMAX]`; `diagonal`, `dots_gap` |
| `view_main_legend` | `plate`; `hold_text`, `tap_text`; `hold_width` |
| `view_main_battery` | `bar`; `icon`, `lightning` |
| `view_main_back` | `plate`; `hold_mark`, `hold_text`, `tap_mark`; `hold_width` |
| `view_options_legend` | `plate`; `hold_mark`, `hold_text`, `tap_text`; `hold_width` |
| `view_options_row_items` | `preview`, `cursor`; `name`, `word`, `layout_name`, `right_arrow`; `layout_name_width` |
| `view_options_track` | `area`; `dot_spacing` |
| `view_notice` | `plate`; `mark`, `text`; `title_baseline`, `file_baseline`, `reason_baseline`; `width` |
| `view_plate_rows` | `fill_top`; `height`, `fill_height` |
| `view_unassigned_cross` | `down`, `up`; `size` |

`view_hint_gap`, `view_main_recess`, `view_options_row_height`, `view_unassigned_inset` and the one constant of `view_line.c`, `view_rectangle.c` and `view_screen.c` stay lone.

- **An anonymous struct per group,** not a `typedef` each: a type used by one object needs no name, and 19 would crowd the files' types.
- **The group takes the prefix its constants share,** not a new name: a reader finds `view_switch.text` where `view_switch_text` stood.
  The prefixless five of `view_main.c:16-21` take `label_spacing` from their comment; `view_options.c:36-45` takes `row_items` from its comment.
- **Fields go by type, then by draw order,** not by draw order alone, which keeps the types alternating inside a group.
- **`ViewPlate` keeps `x`, `y` and `width` flat,** not a `ViewPoint` with a width: fact 3's reason, each field passing to the canvas uncast.
- **`view_plate_narrowed` cuts a plate to its hold,** not a second plate per legend, which writes its origin twice, nor a width argument to `fill`,
  which the four computed fills would pass twice.
- **`ViewPlate` lives in `view_plate.h`,** not a header of its own: the plate's functions are its only users.

**Test seam.** `geometry-shapes`' trace in `canvas-check/trace/`, its driver drawing every board as it does.

## Risks / Trade-offs

- A field left out of an initializer reads zero with no warning → the trace differs.
- A field lands in the wrong group → the trace differs, or the build stops at a missing name.
