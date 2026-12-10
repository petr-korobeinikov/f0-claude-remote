#include "view_main.h"

#include <f0_claude_remote_icons.h>

#include "../core/layout_cell.h"
#include "../core/plate_fit.h"
#include "view_battery.h"
#include "view_label.h"
#include "view_mark.h"
#include "view_ok_button.h"
#include "view_plate.h"
#include "view_point.h"

/* edge is the outline's column the plate keeps; beside it stand the tap, the joint, then the
 * hold. */
typedef struct {
    KeymapKey key;
    int32_t y;
    int32_t edge;
    bool edge_left;
    PlateFitPlate fit;
} ViewMainPlate;

static const struct {
    int32_t line_top;
    /* A label keeps 2 px clear before it, and 3 after a text or 2 after a mark alone. */
    size_t before;
    size_t text_after;
    size_t mark_after;
} view_main_label_spacing = {
    .line_top = 2,
    .before = 2,
    .text_after = 3,
    .mark_after = 2,
};

static const struct {
    ViewPoint line;
    /* Ends 2 px before the battery, which follows a press as the legend ends (keymap.c). */
    size_t width;
} view_main_sent = {
    .line = {.x = 41, .y = 2},
    .width = 56,
};

static const ViewPoint view_main_recess = {.x = 38, .y = 15};

static const struct {
    ViewPlate plate;
    ViewPoint hold_text;
    ViewPoint tap_text;
    size_t hold_width;
} view_main_legend = {
    .plate = {.x = 74, .y = 0, .width = 53},
    .hold_text = {.x = 77, .y = 9},
    .tap_text = {.x = 106, .y = 9},
    .hold_width = 30,
};

static const struct {
    ViewPlate plate;
    ViewPoint hold_mark;
    ViewPoint hold_text;
    ViewPoint tap_mark;
    size_t hold_width;
} view_main_back = {
    .plate = {.x = 78, .y = 46, .width = 45},
    .hold_mark = {.x = 81, .y = 48},
    .hold_text = {.x = 92, .y = 55},
    .tap_mark = {.x = 113, .y = 48},
    .hold_width = 33,
};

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
    ViewPlate hold = view_plate_narrowed(&view_main_legend.plate, view_main_legend.hold_width);

    view_plate_draw_outline(canvas, &view_main_legend.plate);
    view_plate_draw_fill(canvas, &hold);
    view_plate_draw_white_str(canvas, &view_main_legend.hold_text, "HOLD");
    view_point_draw_str(canvas, &view_main_legend.tap_text, "TAP");
}

static PlateFitLabel view_main_fit_label(bool has_mark, bool has_text, size_t width) {
    PlateFitLabel fit = {.width = width};

    if(has_text) {
        fit.before = view_main_label_spacing.before;
        fit.after = view_main_label_spacing.text_after;
    } else if(has_mark) {
        fit.before = view_main_label_spacing.before;
        fit.after = view_main_label_spacing.mark_after;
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
    size_t width = view_label_width(canvas, label, most);
    *measured =
        view_main_fit_label(view_mark_icon(label->mark) != NULL, label->text != NULL, width);
}

static void
    view_main_draw_label(Canvas* canvas, const ViewPlate* half, const ViewLabel* cut, Color color) {
    bool has_text = !furi_string_empty(cut->text);
    PlateFitLabel fit = view_main_fit_label(cut->mark != NULL, has_text, cut->width);
    int32_t x = half->x + (int32_t)plate_fit_offset(half->width, &fit);

    if(cut->mark == NULL || has_text) {
        view_label_draw(canvas, x, half->y + view_main_label_spacing.line_top, cut, color);

        return;
    }

    canvas_set_color(canvas, color);
    view_plate_draw_lone_mark(canvas, &(ViewPoint){.x = x, .y = half->y}, cut->mark);
    canvas_set_color(canvas, ColorBlack);
}

static void view_main_place_halves(
    const ViewMainPlate* plate,
    const size_t widths[LayoutGestureMAX],
    ViewPlate halves[LayoutGestureMAX]) {
    ViewPlate* tap = &halves[LayoutGestureTap];
    ViewPlate* hold = &halves[LayoutGestureHold];
    tap->y = plate->y;
    hold->y = plate->y;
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

    ViewPlate halves[LayoutGestureMAX];
    view_main_place_halves(plate, widths, halves);

    const ViewPlate* tap = &halves[LayoutGestureTap];
    const ViewPlate* hold = &halves[LayoutGestureHold];
    const ViewPlate* left = plate->edge_left ? tap : hold;
    view_plate_draw_outline(
        canvas,
        &(ViewPlate){.x = left->x - 1, .y = plate->y, .width = tap->width + hold->width + 3});

    if(hold_assigned) {
        view_plate_draw_fill(
            canvas, &(ViewPlate){.x = hold->x - 1, .y = plate->y, .width = hold->width + 2});
    }

    for(LayoutGesture gesture = 0; gesture < LayoutGestureMAX; gesture++) {
        const ViewPlate* half = &halves[gesture];
        const LayoutCell* cell = &cells[gesture];

        if(!layout_cell_assigned(cell)) {
            view_plate_draw_unassigned(canvas, half, look);
        }

        ViewLabel cut = {.text = furi_string_alloc()};
        view_label_cut(
            canvas,
            &cell->label,
            half->width - view_main_label_spacing.before - view_main_label_spacing.text_after,
            &cut);
        view_main_draw_label(canvas, half, &cut, view_main_label_colors[gesture]);
        furi_string_free(cut.text);

        if(cell == flash) {
            canvas_set_color(canvas, ColorXOR);
            view_plate_draw_fill(canvas, half);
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

static void view_main_draw_side_actions(
    Canvas* canvas,
    const Layout* layout,
    const LayoutCell* flash,
    UnassignedLook look) {
    ViewPlate hold = view_plate_narrowed(&view_main_back.plate, view_main_back.hold_width);

    view_main_draw_plate(canvas, &view_main_left_plate, layout, flash, look);
    view_main_draw_plate(canvas, &view_main_right_plate, layout, flash, look);
    view_plate_draw_outline(canvas, &view_main_back.plate);
    view_plate_draw_fill(canvas, &hold);
    view_plate_draw_white_icon(canvas, &view_main_back.hold_mark, &I_back);
    view_plate_draw_white_str(canvas, &view_main_back.hold_text, "exit");
    view_point_draw_icon(canvas, &view_main_back.tap_mark, &I_options);
}

void view_main_draw(Canvas* canvas, const ViewState* state) {
    canvas_set_font(canvas, FontSecondary);

    if(state->sent != NULL) {
        ViewLabel sent = {.text = furi_string_alloc()};
        view_label_cut(canvas, &state->sent->label, view_main_sent.width, &sent);
        view_label_draw(canvas, view_main_sent.line.x, view_main_sent.line.y, &sent, ColorBlack);
        furi_string_free(sent.text);
    }

    if(state->legend) {
        view_main_draw_legend(canvas);
    } else {
        view_battery_draw(canvas, state->charge, state->charging);
    }

    UnassignedLook look = (UnassignedLook)state->options[OptionUnassigned];
    view_main_draw_ring(canvas, state->layout, state->flash, look);
    view_ok_button_draw(canvas, state->layout, state->flash, look);
    view_main_draw_side_actions(canvas, state->layout, state->flash, look);
}
