#include "view_main.h"

#include <f0_claude_remote_icons.h>

#include "../core/charge.h"
#include "../core/layout_cell.h"
#include "view_line.h"
#include "view_plate.h"
#include "view_unassigned.h"

static const uint8_t view_main_battery_cells = 20;
static const int32_t view_main_label_inset = 2;
/* The canvas's noteLayoutLabels: 2 px before a hold's label and 3 after it. */
static const size_t view_main_text_margin = 3;
static const size_t view_main_mark_alone = 0;
static const int32_t view_main_sent_x = 41;
/* 2 px before the battery, which follows a press as the legend ends (keymap.c). */
static const int32_t view_main_sent_end = 97;
static const int32_t view_main_ok_left = 47;
static const int32_t view_main_ok_right = 74;
static const int32_t view_main_ok_top = 29;
static const int32_t view_main_ok_bottom = 47;
/* x + y along the diagonal, the hold's last column in each row. */
static const int32_t view_main_ok_diagonal = 101;
/* The canvas's D_layout_fill_dots: the dots 2 px clear of the diagonal's line. */
static const int32_t view_main_ok_dots_gap = 3;

typedef struct {
    int32_t x;
    int32_t y;
} ViewMainPoint;

/* The canvas's D_layout_fill_cross: OK's middle lies on the diagonal, so each half's cross stands
 * at a point of its own. */
static const ViewMainPoint view_main_ok_crosses[LayoutGestureMAX] = {
    [LayoutGestureTap] = {.x = 68, .y = 42},
    [LayoutGestureHold] = {.x = 53, .y = 36},
};

typedef struct {
    int32_t x;
    size_t width;
    int32_t label_y;
} ViewMainHalf;

typedef struct {
    KeymapKey key;
    int32_t y;
    ViewMainHalf halves[LayoutGestureMAX];
} ViewMainPlate;

static const ViewMainPlate view_main_up_plate = {
    .key = KeymapKeyUp,
    .y = 14,
    .halves =
        {
            [LayoutGestureTap] = {.x = 56, .width = 11, .label_y = 15},
            [LayoutGestureHold] = {.x = 4, .width = 51, .label_y = 15},
        },
};

static const ViewMainPlate view_main_down_plate = {
    .key = KeymapKeyDown,
    .y = 52,
    .halves =
        {
            [LayoutGestureTap] = {.x = 56, .width = 11, .label_y = 53},
            [LayoutGestureHold] = {.x = 3, .width = 52, .label_y = 54},
        },
};

static const ViewMainPlate view_main_left_plate = {
    .key = KeymapKeyLeft,
    .y = 33,
    .halves =
        {
            [LayoutGestureTap] = {.x = 34, .width = 8, .label_y = 35},
            [LayoutGestureHold] = {.x = 4, .width = 29, .label_y = 35},
        },
};

static const ViewMainPlate view_main_right_plate = {
    .key = KeymapKeyRight,
    .y = 33,
    .halves =
        {
            [LayoutGestureTap] = {.x = 81, .width = 8, .label_y = 35},
            [LayoutGestureHold] = {.x = 90, .width = 19, .label_y = 35},
        },
};

static void view_main_draw_legend(Canvas* canvas) {
    view_plate_draw_outline(canvas, 74, 0, 53);
    view_plate_draw_fill(canvas, 74, 0, 30);
    view_plate_draw_white_str(canvas, 77, 9, "HOLD");
    canvas_draw_str(canvas, 106, 9, "TAP");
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
    case LayoutMarkEnter:
        return &I_enter;
    case LayoutMarkCommand:
        return &I_slash;
    case LayoutMarkVoice:
        return &I_microphone_9x13;
    case LayoutMarkNone:
        break;
    }
    return NULL;
}

static void view_main_draw_label(
    Canvas* canvas,
    int32_t x,
    int32_t y,
    size_t width,
    const LayoutLabel* label,
    Color color) {
    canvas_set_color(canvas, color);
    const Icon* icon = view_main_mark_icon(label->mark);
    size_t taken = 0;
    if(icon != NULL) {
        view_line_draw_mark(canvas, x, y, icon);
        taken = icon_get_width(icon) + 1;
    }
    if(label->text != NULL && taken < width) {
        view_line_draw_fit_str(canvas, x + (int32_t)taken, y, width - taken, label->text);
    }
    canvas_set_color(canvas, ColorBlack);
}

/* As the firmware's status bar draws it (power.c:17-48); u8g2 draws no box of zero width
 * (u8g2_box.c:40). */
static void view_main_draw_battery(Canvas* canvas, uint8_t charge, bool charging) {
    canvas_draw_icon(canvas, 99, 2, &I_battery);
    uint8_t cells = charge_cells(charge, view_main_battery_cells);
    if(cells > 0) {
        canvas_draw_box(canvas, 101, 4, cells, 4);
    }
    if(charging) {
        canvas_set_bitmap_mode(canvas, true);
        canvas_set_color(canvas, ColorWhite);
        canvas_draw_icon(canvas, 107, 1, &I_charging_lightning_mask);
        canvas_set_color(canvas, ColorBlack);
        canvas_draw_icon(canvas, 107, 1, &I_charging_lightning);
        canvas_set_bitmap_mode(canvas, false);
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
    const ViewMainHalf* tap = &plate->halves[LayoutGestureTap];
    const ViewMainHalf* hold = &plate->halves[LayoutGestureHold];
    const ViewMainHalf* left = tap->x < hold->x ? tap : hold;
    view_plate_draw_outline(canvas, left->x - 1, plate->y, tap->width + hold->width + 3);
    if(layout_cell_assigned(&layout->cells[plate->key][LayoutGestureHold])) {
        view_plate_draw_fill(canvas, hold->x - 1, plate->y, hold->width + 2);
    }
    for(LayoutGesture gesture = 0; gesture < LayoutGestureMAX; gesture++) {
        const ViewMainHalf* half = &plate->halves[gesture];
        const LayoutCell* cell = &layout->cells[plate->key][gesture];
        if(!layout_cell_assigned(cell)) {
            view_plate_draw_unassigned(canvas, half->x, plate->y, half->width, look);
        }
        Color color = gesture == LayoutGestureHold ? ColorWhite : ColorBlack;
        size_t width = gesture == LayoutGestureHold ?
                           half->width - (size_t)view_main_label_inset - view_main_text_margin :
                           view_main_mark_alone;
        view_main_draw_label(
            canvas, half->x + view_main_label_inset, half->label_y, width, &cell->label, color);
        if(cell == flash) {
            canvas_set_color(canvas, ColorXOR);
            view_plate_draw_fill(canvas, half->x, plate->y, half->width);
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
    canvas_draw_icon(canvas, 38, 15, &I_recess);
    view_main_draw_plate(canvas, &view_main_up_plate, layout, flash, look);
    view_main_draw_plate(canvas, &view_main_down_plate, layout, flash, look);
}

/* The canvas fills no triangle, so both halves of the diagonal go row by row. */
static void view_main_draw_ok_half(Canvas* canvas, LayoutGesture gesture, Color color) {
    canvas_set_color(canvas, color);
    for(int32_t y = view_main_ok_top; y <= view_main_ok_bottom; y++) {
        if(gesture == LayoutGestureHold) {
            canvas_draw_line(canvas, view_main_ok_left, y, view_main_ok_diagonal - y, y);
        } else {
            canvas_draw_line(canvas, view_main_ok_diagonal + 1 - y, y, view_main_ok_right, y);
        }
    }
    canvas_set_color(canvas, ColorBlack);
}

static void
    view_main_draw_ok_unassigned(Canvas* canvas, LayoutGesture gesture, UnassignedLook look) {
    ViewUnassignedHalf half = view_unassigned_half(
        view_main_ok_left,
        view_main_ok_top,
        (size_t)(view_main_ok_right - view_main_ok_left + 1),
        (size_t)(view_main_ok_bottom - view_main_ok_top + 1));
    half.cross_x = view_main_ok_crosses[gesture].x;
    half.cross_y = view_main_ok_crosses[gesture].y;
    if(gesture == LayoutGestureHold) {
        half.sum_max = view_main_ok_diagonal - view_main_ok_dots_gap;
    } else {
        half.sum_min = view_main_ok_diagonal + view_main_ok_dots_gap;
    }
    view_unassigned_draw(canvas, &half, look);
}

static void view_main_draw_ok_button(
    Canvas* canvas,
    const Layout* layout,
    const LayoutCell* flash,
    UnassignedLook look) {
    canvas_draw_rframe(
        canvas,
        view_main_ok_left - 1,
        view_main_ok_top - 1,
        (size_t)(view_main_ok_right - view_main_ok_left + 3),
        (size_t)(view_main_ok_bottom - view_main_ok_top + 3),
        2);
    /* Drawn whatever the hold: an assigned hold's rows cover it. */
    canvas_draw_line(
        canvas,
        view_main_ok_diagonal - view_main_ok_top,
        view_main_ok_top,
        view_main_ok_diagonal - view_main_ok_bottom,
        view_main_ok_bottom);
    if(layout_cell_assigned(&layout->cells[KeymapKeyOk][LayoutGestureHold])) {
        view_main_draw_ok_half(canvas, LayoutGestureHold, ColorBlack);
    }
    view_main_draw_label(
        canvas,
        49,
        30,
        view_main_mark_alone,
        &layout->cells[KeymapKeyOk][LayoutGestureHold].label,
        ColorWhite);
    view_main_draw_label(
        canvas,
        64,
        39,
        view_main_mark_alone,
        &layout->cells[KeymapKeyOk][LayoutGestureTap].label,
        ColorBlack);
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
    view_plate_draw_outline(canvas, 78, 46, 45);
    view_plate_draw_fill(canvas, 78, 46, 33);
    view_plate_draw_white_icon(canvas, 81, 48, &I_back);
    view_plate_draw_white_str(canvas, 92, 55, "exit");
    canvas_draw_icon(canvas, 113, 48, &I_options);
}

void view_main_draw(Canvas* canvas, const ViewState* state) {
    canvas_set_font(canvas, FontSecondary);
    if(state->sent != NULL) {
        view_main_draw_label(
            canvas,
            view_main_sent_x,
            2,
            (size_t)(view_main_sent_end - view_main_sent_x),
            &state->sent->label,
            ColorBlack);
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
