#include "view_main.h"

#include <f0_claude_remote_icons.h>

#include "../core/charge.h"
#include "../core/layout_cell.h"
#include "../core/plate_fit.h"
#include "view_fit.h"
#include "view_line.h"
#include "view_plate.h"
#include "view_point.h"
#include "view_rectangle.h"
#include "view_segment.h"
#include "view_unassigned.h"

static const int32_t view_main_line_top = 2;
static const int32_t view_main_mark_gap = 1;
/* A label keeps 2 px clear before it, and 3 after a text or 2 after a mark alone. */
static const size_t view_main_label_before = 2;
static const size_t view_main_text_after = 3;
static const size_t view_main_mark_after = 2;
static const ViewPoint view_main_sent = {.x = 41, .y = 2};
/* Ends 2 px before the battery, which follows a press as the legend ends (keymap.c). */
static const size_t view_main_sent_width = 56;
static const ViewRectangle view_main_ok_face = {.x = 47, .y = 29, .width = 28, .height = 19};
/* x + y along the diagonal, the hold's last column in each row. */
static const int32_t view_main_ok_diagonal = 101;
/* The dots stay 2 px clear of the diagonal's line. */
static const int32_t view_main_ok_dots_gap = 3;
static const ViewPoint view_main_recess = {.x = 38, .y = 15};

static const ViewPoint view_main_legend_plate = {.x = 74, .y = 0};
static const size_t view_main_legend_plate_width = 53;
static const size_t view_main_legend_hold_width = 30;
static const ViewPoint view_main_legend_hold_text = {.x = 77, .y = 9};
static const ViewPoint view_main_legend_tap_text = {.x = 106, .y = 9};

static const ViewPoint view_main_battery = {.x = 99, .y = 2};
static const ViewRectangle view_main_battery_bar = {.x = 101, .y = 4, .width = 20, .height = 4};
static const ViewPoint view_main_battery_lightning = {.x = 107, .y = 1};

static const ViewPoint view_main_back_plate = {.x = 78, .y = 46};
static const size_t view_main_back_plate_width = 45;
static const size_t view_main_back_hold_width = 33;
static const ViewPoint view_main_back_hold_mark = {.x = 81, .y = 48};
static const ViewPoint view_main_back_hold_text = {.x = 92, .y = 55};
static const ViewPoint view_main_back_tap_mark = {.x = 113, .y = 48};

/* OK's middle lies on the diagonal, so each half has a middle of its own, where its cross or its
 * mark stands. */
static const ViewPoint view_main_ok_middles[LayoutGestureMAX] = {
    [LayoutGestureTap] = {.x = 68, .y = 42},
    [LayoutGestureHold] = {.x = 53, .y = 36},
};

typedef struct {
    int32_t x;
    size_t width;
} ViewMainHalf;

/* edge is the outline's column the plate keeps; beside it stand the tap, the joint, then the
 * hold. */
typedef struct {
    KeymapKey key;
    int32_t y;
    int32_t edge;
    bool edge_left;
    PlateFitPlate fit;
} ViewMainPlate;

typedef struct {
    const Icon* mark;
    FuriString* text;
    size_t width;
} ViewMainLabel;

static const Color view_main_label_colors[LayoutGestureMAX] = {
    [LayoutGestureTap] = ColorBlack,
    [LayoutGestureHold] = ColorWhite,
};

static const PlateFitRange view_main_up_widths[] = {
    {.least = 22, .most = 62},
};

static const PlateFitRange view_main_down_widths[] = {
    {.least = 22, .most = 63},
};

static const PlateFitRange view_main_left_widths[] = {
    {.least = 17, .most = 37},
};

/* Any other right edge meets the recess's diagonal. */
static const PlateFitRange view_main_right_widths[] = {
    {.least = 17, .most = 17},
    {.least = 25, .most = 25},
    {.least = 27, .most = 27},
    {.least = 29, .most = 29},
    {.least = 31, .most = 31},
    {.least = 33, .most = 33},
    {.least = 35, .most = 35},
};

static const ViewMainPlate view_main_up_plate = {
    .key = KeymapKeyUp,
    .y = 14,
    .edge = 67,
    .edge_left = false,
    .fit =
        {
            .widths = view_main_up_widths,
            .width_count = COUNT_OF(view_main_up_widths),
            .least = {[LayoutGestureTap] = 11, [LayoutGestureHold] = 11},
        },
};

static const ViewMainPlate view_main_down_plate = {
    .key = KeymapKeyDown,
    .y = 52,
    .edge = 67,
    .edge_left = false,
    .fit =
        {
            .widths = view_main_down_widths,
            .width_count = COUNT_OF(view_main_down_widths),
            .least = {[LayoutGestureTap] = 11, [LayoutGestureHold] = 11},
        },
};

static const ViewMainPlate view_main_left_plate = {
    .key = KeymapKeyLeft,
    .y = 33,
    .edge = 42,
    .edge_left = false,
    .fit =
        {
            .widths = view_main_left_widths,
            .width_count = COUNT_OF(view_main_left_widths),
            .least = {[LayoutGestureTap] = 8, [LayoutGestureHold] = 9},
        },
};

static const ViewMainPlate view_main_right_plate = {
    .key = KeymapKeyRight,
    .y = 33,
    .edge = 80,
    .edge_left = true,
    .fit =
        {
            .widths = view_main_right_widths,
            .width_count = COUNT_OF(view_main_right_widths),
            .least = {[LayoutGestureTap] = 8, [LayoutGestureHold] = 9},
        },
};

static void view_main_draw_legend(Canvas* canvas) {
    view_plate_draw_outline(canvas, &view_main_legend_plate, view_main_legend_plate_width);
    view_plate_draw_fill(canvas, &view_main_legend_plate, view_main_legend_hold_width);
    view_plate_draw_white_str(canvas, &view_main_legend_hold_text, "HOLD");
    view_point_draw_str(canvas, &view_main_legend_tap_text, "TAP");
}

static const Icon* view_main_mark_icon(LayoutMark mark) {
    switch(mark) {
    case LayoutMarkArrowUp:
        return &I_up;
    case LayoutMarkArrowDown:
        return &I_down;
    case LayoutMarkArrowLeft:
        return &I_left;
    case LayoutMarkArrowRight:
        return &I_right;
    case LayoutMarkPageUp:
        return &I_page_up;
    case LayoutMarkPageDown:
        return &I_page_down;
    case LayoutMarkEnter:
        return &I_enter;
    case LayoutMarkCommand:
        return &I_slash;
    case LayoutMarkVoice:
        return &I_microphone_small;
    case LayoutMarkNone:
        break;
    }

    return NULL;
}

/* OK's hold has the room for the large microphone, which overflows a plate. */
static const Icon* view_main_ok_mark_icon(LayoutGesture gesture, LayoutMark mark) {
    if(gesture == LayoutGestureHold && mark == LayoutMarkVoice) {
        return &I_microphone_9x13;
    }

    return view_main_mark_icon(mark);
}

static PlateFitLabel view_main_fit_label(bool has_mark, bool has_text, size_t width) {
    PlateFitLabel fit = {.width = width};

    if(has_text) {
        fit.before = view_main_label_before;
        fit.after = view_main_text_after;
    } else if(has_mark) {
        fit.before = view_main_label_before;
        fit.after = view_main_mark_after;
    }

    return fit;
}

/* A half wider than the plate's widest is never kept whole, so a text cut there in bytes, no
 * fewer than its pixels, changes no width the core answers (view_fit.c). */
static void view_main_label_measure(
    Canvas* canvas,
    const LayoutLabel* label,
    size_t most,
    PlateFitLabel* measured) {
    const Icon* mark = view_main_mark_icon(label->mark);
    size_t width = 0;

    if(mark != NULL) {
        width = icon_get_width(mark);
    }

    if(label->text != NULL) {
        FuriString* text = furi_string_alloc();
        furi_string_set_strn(text, label->text, most);
        width += (mark != NULL ? view_main_mark_gap : 0) +
                 canvas_string_width(canvas, furi_string_get_cstr(text));
        furi_string_free(text);
    }

    *measured = view_main_fit_label(mark != NULL, label->text != NULL, width);
}

static void
    view_main_label_cut(Canvas* canvas, const LayoutLabel* label, size_t room, ViewMainLabel* cut) {
    cut->mark = view_main_mark_icon(label->mark);
    cut->width = 0;

    size_t taken = 0;

    if(cut->mark != NULL) {
        cut->width = icon_get_width(cut->mark);
        taken = cut->width + view_main_mark_gap;
    }

    furi_string_reset(cut->text);

    if(label->text != NULL && taken < room) {
        view_fit_str(canvas, room - taken, label->text, cut->text);
    }

    /* A mark says more than an ellipsis alone. */
    if(cut->mark != NULL && furi_string_equal_str(cut->text, "...")) {
        furi_string_reset(cut->text);
    }

    if(!furi_string_empty(cut->text)) {
        cut->width = taken + canvas_string_width(canvas, furi_string_get_cstr(cut->text));
    }
}

static void view_main_draw_line(
    Canvas* canvas,
    int32_t x,
    int32_t top,
    const ViewMainLabel* cut,
    Color color) {
    canvas_set_color(canvas, color);

    if(cut->mark != NULL) {
        view_line_draw_mark(canvas, x, top, cut->mark);
        x += icon_get_width(cut->mark) + view_main_mark_gap;
    }

    if(!furi_string_empty(cut->text)) {
        view_line_draw_str(canvas, x, top, furi_string_get_cstr(cut->text));
    }

    canvas_set_color(canvas, ColorBlack);
}

static void view_main_draw_label(
    Canvas* canvas,
    const ViewMainHalf* half,
    int32_t plate_y,
    const ViewMainLabel* cut,
    Color color) {
    bool has_text = !furi_string_empty(cut->text);
    PlateFitLabel fit = view_main_fit_label(cut->mark != NULL, has_text, cut->width);
    int32_t x = half->x + (int32_t)plate_fit_offset(half->width, &fit);

    if(cut->mark == NULL || has_text) {
        view_main_draw_line(canvas, x, plate_y + view_main_line_top, cut, color);

        return;
    }

    canvas_set_color(canvas, color);
    view_plate_draw_lone_mark(canvas, &(ViewPoint){.x = x, .y = plate_y}, cut->mark);
    canvas_set_color(canvas, ColorBlack);
}

/* As the firmware's status bar draws it (power.c:17-48); u8g2 draws no box of zero width
 * (u8g2_box.c:40). */
static void view_main_draw_battery(Canvas* canvas, uint8_t charge, bool charging) {
    view_point_draw_icon(canvas, &view_main_battery, &I_battery);

    ViewRectangle bar = view_main_battery_bar;
    bar.width = charge_cells(charge, (uint8_t)view_main_battery_bar.width);

    if(bar.width > 0) {
        view_rectangle_draw_box(canvas, &bar);
    }

    if(charging) {
        canvas_set_bitmap_mode(canvas, true);
        canvas_set_color(canvas, ColorWhite);
        view_point_draw_icon(canvas, &view_main_battery_lightning, &I_charging_lightning_mask);
        canvas_set_color(canvas, ColorBlack);
        view_point_draw_icon(canvas, &view_main_battery_lightning, &I_charging_lightning);
        canvas_set_bitmap_mode(canvas, false);
    }
}

static void view_main_place_halves(
    const ViewMainPlate* plate,
    const size_t widths[LayoutGestureMAX],
    ViewMainHalf halves[LayoutGestureMAX]) {
    ViewMainHalf* tap = &halves[LayoutGestureTap];
    ViewMainHalf* hold = &halves[LayoutGestureHold];
    tap->width = widths[LayoutGestureTap];
    hold->width = widths[LayoutGestureHold];

    if(plate->edge_left) {
        tap->x = plate->edge + 1;
        hold->x = tap->x + (int32_t)tap->width + 1;
    } else {
        tap->x = plate->edge - (int32_t)tap->width;
        hold->x = tap->x - 1 - (int32_t)hold->width;
    }
}

/* A plate stands three upright lines apart from its halves: the outline's sides, a column before
 * the left half and one after the right, and the fill's edge between the halves. */
static void view_main_draw_plate(
    Canvas* canvas,
    const ViewMainPlate* plate,
    const Layout* layout,
    const LayoutCell* flash,
    UnassignedLook look) {
    const LayoutCell* cells = layout->cells[plate->key];
    bool hold_assigned = layout_cell_assigned(&cells[LayoutGestureHold]);
    size_t most = plate->fit.widths[plate->fit.width_count - 1].most;
    PlateFitLabel measured[LayoutGestureMAX];

    for(LayoutGesture gesture = 0; gesture < LayoutGestureMAX; gesture++) {
        view_main_label_measure(canvas, &cells[gesture].label, most, &measured[gesture]);
    }

    size_t widths[LayoutGestureMAX];
    plate_fit(&plate->fit, measured, widths);

    ViewMainHalf halves[LayoutGestureMAX];
    view_main_place_halves(plate, widths, halves);

    const ViewMainHalf* tap = &halves[LayoutGestureTap];
    const ViewMainHalf* hold = &halves[LayoutGestureHold];
    const ViewMainHalf* left = plate->edge_left ? tap : hold;
    view_plate_draw_outline(
        canvas, &(ViewPoint){.x = left->x - 1, .y = plate->y}, tap->width + hold->width + 3);

    if(hold_assigned) {
        view_plate_draw_fill(
            canvas, &(ViewPoint){.x = hold->x - 1, .y = plate->y}, hold->width + 2);
    }

    for(LayoutGesture gesture = 0; gesture < LayoutGestureMAX; gesture++) {
        const ViewMainHalf* half = &halves[gesture];
        const LayoutCell* cell = &cells[gesture];

        if(!layout_cell_assigned(cell)) {
            view_plate_draw_unassigned(
                canvas, &(ViewPoint){.x = half->x, .y = plate->y}, half->width, look);
        }

        ViewMainLabel cut = {.text = furi_string_alloc()};
        view_main_label_cut(
            canvas,
            &cell->label,
            half->width - view_main_label_before - view_main_text_after,
            &cut);
        view_main_draw_label(canvas, half, plate->y, &cut, view_main_label_colors[gesture]);
        furi_string_free(cut.text);

        if(cell == flash) {
            canvas_set_color(canvas, ColorXOR);
            view_plate_draw_fill(canvas, &(ViewPoint){.x = half->x, .y = plate->y}, half->width);
            canvas_set_color(canvas, ColorBlack);
        }
    }
}

static void view_main_draw_ring(
    Canvas* canvas,
    const Layout* layout,
    const LayoutCell* flash,
    UnassignedLook look) {
    /* Comes first: an icon paints its whole box, the clear cells too. */
    view_point_draw_icon(canvas, &view_main_recess, &I_recess);
    view_main_draw_plate(canvas, &view_main_up_plate, layout, flash, look);
    view_main_draw_plate(canvas, &view_main_down_plate, layout, flash, look);
}

/* The canvas fills no triangle, so both halves of the diagonal go row by row. */
static void view_main_draw_ok_half(Canvas* canvas, LayoutGesture gesture, Color color) {
    int32_t last_row = view_rectangle_last_row(&view_main_ok_face);
    int32_t last_column = view_rectangle_last_column(&view_main_ok_face);

    canvas_set_color(canvas, color);

    for(int32_t y = view_main_ok_face.y; y <= last_row; y++) {
        if(gesture == LayoutGestureHold) {
            canvas_draw_line(canvas, view_main_ok_face.x, y, view_main_ok_diagonal - y, y);
        } else {
            canvas_draw_line(canvas, view_main_ok_diagonal + 1 - y, y, last_column, y);
        }
    }

    canvas_set_color(canvas, ColorBlack);
}

static void
    view_main_draw_ok_unassigned(Canvas* canvas, LayoutGesture gesture, UnassignedLook look) {
    ViewUnassignedHalf half = view_unassigned_half(&view_main_ok_face);
    half.cross = view_main_ok_middles[gesture];

    if(gesture == LayoutGestureHold) {
        half.sum_max = view_main_ok_diagonal - view_main_ok_dots_gap;
    } else {
        half.sum_min = view_main_ok_diagonal + view_main_ok_dots_gap;
    }

    view_unassigned_draw(canvas, &half, look);
}

static void view_main_draw_ok_mark(
    Canvas* canvas,
    const Layout* layout,
    LayoutGesture gesture,
    Color color) {
    const Icon* mark =
        view_main_ok_mark_icon(gesture, layout->cells[KeymapKeyOk][gesture].label.mark);

    if(mark == NULL) {
        return;
    }

    const ViewPoint* middle = &view_main_ok_middles[gesture];

    canvas_set_color(canvas, color);
    canvas_draw_icon(
        canvas, middle->x - icon_get_width(mark) / 2, middle->y - icon_get_height(mark) / 2, mark);
    canvas_set_color(canvas, ColorBlack);
}

static void view_main_draw_ok_button(
    Canvas* canvas,
    const Layout* layout,
    const LayoutCell* flash,
    UnassignedLook look) {
    ViewRectangle frame = view_rectangle_around(&view_main_ok_face);
    view_rectangle_draw_rframe(canvas, &frame);

    int32_t last_row = view_rectangle_last_row(&view_main_ok_face);
    ViewSegment diagonal = {
        .start = {.x = view_main_ok_diagonal - view_main_ok_face.y, .y = view_main_ok_face.y},
        .end = {.x = view_main_ok_diagonal - last_row, .y = last_row},
    };

    /* Drawn whatever the hold: an assigned hold's rows cover it. */
    view_segment_draw(canvas, &diagonal);

    if(layout_cell_assigned(&layout->cells[KeymapKeyOk][LayoutGestureHold])) {
        view_main_draw_ok_half(canvas, LayoutGestureHold, ColorBlack);
    }

    view_main_draw_ok_mark(canvas, layout, LayoutGestureHold, ColorWhite);
    view_main_draw_ok_mark(canvas, layout, LayoutGestureTap, ColorBlack);

    for(LayoutGesture gesture = 0; gesture < LayoutGestureMAX; gesture++) {
        if(!layout_cell_assigned(&layout->cells[KeymapKeyOk][gesture])) {
            view_main_draw_ok_unassigned(canvas, gesture, look);
        }

        if(&layout->cells[KeymapKeyOk][gesture] == flash) {
            view_main_draw_ok_half(canvas, gesture, ColorXOR);
        }
    }
}

static void view_main_draw_side_actions(
    Canvas* canvas,
    const Layout* layout,
    const LayoutCell* flash,
    UnassignedLook look) {
    view_main_draw_plate(canvas, &view_main_left_plate, layout, flash, look);
    view_main_draw_plate(canvas, &view_main_right_plate, layout, flash, look);
    view_plate_draw_outline(canvas, &view_main_back_plate, view_main_back_plate_width);
    view_plate_draw_fill(canvas, &view_main_back_plate, view_main_back_hold_width);
    view_plate_draw_white_icon(canvas, &view_main_back_hold_mark, &I_back);
    view_plate_draw_white_str(canvas, &view_main_back_hold_text, "exit");
    view_point_draw_icon(canvas, &view_main_back_tap_mark, &I_options);
}

void view_main_draw(Canvas* canvas, const ViewState* state) {
    canvas_set_font(canvas, FontSecondary);

    if(state->sent != NULL) {
        ViewMainLabel sent = {.text = furi_string_alloc()};
        view_main_label_cut(canvas, &state->sent->label, view_main_sent_width, &sent);
        view_main_draw_line(canvas, view_main_sent.x, view_main_sent.y, &sent, ColorBlack);
        furi_string_free(sent.text);
    }

    if(state->legend) {
        view_main_draw_legend(canvas);
    } else {
        view_main_draw_battery(canvas, state->charge, state->charging);
    }

    UnassignedLook look = (UnassignedLook)state->options[OptionUnassigned];
    view_main_draw_ring(canvas, state->layout, state->flash, look);
    view_main_draw_ok_button(canvas, state->layout, state->flash, look);
    view_main_draw_side_actions(canvas, state->layout, state->flash, look);
}
