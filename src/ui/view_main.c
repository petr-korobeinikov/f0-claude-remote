#include "view_main.h"

#include <f0_claude_remote_icons.h>

#include "../core/charge.h"
#include "../core/layout_cell.h"
#include "../core/plate_fit.h"
#include "view_fit.h"
#include "view_line.h"
#include "view_plate.h"
#include "view_unassigned.h"

static const uint8_t view_main_battery_cells = 20;
static const int32_t view_main_label_inset = 2;
static const int32_t view_main_line_top = 2;
/* A hold's label keeps 2 px clear before it, the inset, and 3 after it. */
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
/* The dots stay 2 px clear of the diagonal's line. */
static const int32_t view_main_ok_dots_gap = 3;

typedef struct {
    int32_t x;
    int32_t y;
} ViewMainPoint;

/* OK's middle lies on the diagonal, so each half has a middle of its own, where its cross or its
 * mark stands. */
static const ViewMainPoint view_main_ok_middles[LayoutGestureMAX] = {
    [LayoutGestureTap] = {.x = 68, .y = 42},
    [LayoutGestureHold] = {.x = 53, .y = 36},
};

typedef struct {
    int32_t x;
    size_t width;
} ViewMainHalf;

/* A hold's half here is its widest; hold_widths name the widths it may narrow to. */
typedef struct {
    KeymapKey key;
    int32_t y;
    ViewMainHalf halves[LayoutGestureMAX];
    const PlateFitRange* hold_widths;
    size_t hold_width_count;
} ViewMainPlate;

typedef struct {
    const Icon* mark;
    FuriString* text;
    size_t width;
} ViewMainLabel;

static const PlateFitRange view_main_up_hold_widths[] = {
    {.least = 11, .most = 51},
};

static const PlateFitRange view_main_down_hold_widths[] = {
    {.least = 11, .most = 52},
};

static const PlateFitRange view_main_left_hold_widths[] = {
    {.least = 9, .most = 29},
};

/* Any other right edge meets the recess's diagonal. */
static const PlateFitRange view_main_right_hold_widths[] = {
    {.least = 9, .most = 9},
    {.least = 17, .most = 17},
    {.least = 19, .most = 19},
};

static const ViewMainPlate view_main_up_plate = {
    .key = KeymapKeyUp,
    .y = 14,
    .halves =
        {
            [LayoutGestureTap] = {.x = 56, .width = 11},
            [LayoutGestureHold] = {.x = 4, .width = 51},
        },
    .hold_widths = view_main_up_hold_widths,
    .hold_width_count = COUNT_OF(view_main_up_hold_widths),
};

static const ViewMainPlate view_main_down_plate = {
    .key = KeymapKeyDown,
    .y = 52,
    .halves =
        {
            [LayoutGestureTap] = {.x = 56, .width = 11},
            [LayoutGestureHold] = {.x = 3, .width = 52},
        },
    .hold_widths = view_main_down_hold_widths,
    .hold_width_count = COUNT_OF(view_main_down_hold_widths),
};

static const ViewMainPlate view_main_left_plate = {
    .key = KeymapKeyLeft,
    .y = 33,
    .halves =
        {
            [LayoutGestureTap] = {.x = 34, .width = 8},
            [LayoutGestureHold] = {.x = 4, .width = 29},
        },
    .hold_widths = view_main_left_hold_widths,
    .hold_width_count = COUNT_OF(view_main_left_hold_widths),
};

static const ViewMainPlate view_main_right_plate = {
    .key = KeymapKeyRight,
    .y = 33,
    .halves =
        {
            [LayoutGestureTap] = {.x = 81, .width = 8},
            [LayoutGestureHold] = {.x = 90, .width = 19},
        },
    .hold_widths = view_main_right_hold_widths,
    .hold_width_count = COUNT_OF(view_main_right_hold_widths),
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

static void
    view_main_label_cut(Canvas* canvas, const LayoutLabel* label, size_t room, ViewMainLabel* cut) {
    cut->mark = view_main_mark_icon(label->mark);
    cut->width = 0;
    size_t taken = 0;
    if(cut->mark != NULL) {
        cut->width = icon_get_width(cut->mark);
        taken = cut->width + 1;
    }
    furi_string_reset(cut->text);
    if(label->text != NULL && taken < room) {
        view_fit_str(canvas, room - taken, label->text, cut->text);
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
        x += icon_get_width(cut->mark) + 1;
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
    int32_t x,
    const ViewMainLabel* cut,
    Color color) {
    if(cut->mark == NULL || !furi_string_empty(cut->text)) {
        view_main_draw_line(canvas, x, plate_y + view_main_line_top, cut, color);
        return;
    }
    canvas_set_color(canvas, color);
    view_plate_draw_lone_mark(canvas, half->x, plate_y, half->width, cut->mark);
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

/* The half keeps its edge beside the tap, so a hold left of its tap gives up its left columns. */
static ViewMainHalf view_main_fit_hold(const ViewMainPlate* plate, size_t width) {
    ViewMainHalf hold = plate->halves[LayoutGestureHold];
    if(hold.x < plate->halves[LayoutGestureTap].x) {
        hold.x += (int32_t)(hold.width - width);
    }
    hold.width = width;
    return hold;
}

/* A plate stands three upright lines apart from its halves: the outline's sides, a column before
 * the left half and one after the right, and the fill's edge between the halves. */
static void view_main_draw_plate(
    Canvas* canvas,
    const ViewMainPlate* plate,
    const Layout* layout,
    const LayoutCell* flash,
    UnassignedLook look) {
    const LayoutCell* hold_cell = &layout->cells[plate->key][LayoutGestureHold];
    bool hold_assigned = layout_cell_assigned(hold_cell);
    ViewMainHalf halves[LayoutGestureMAX] = {
        [LayoutGestureTap] = plate->halves[LayoutGestureTap],
        [LayoutGestureHold] = plate->halves[LayoutGestureHold],
    };
    ViewMainLabel labels[LayoutGestureMAX] = {
        [LayoutGestureTap] = {.text = furi_string_alloc()},
        [LayoutGestureHold] = {.text = furi_string_alloc()},
    };
    view_main_label_cut(
        canvas,
        &layout->cells[plate->key][LayoutGestureTap].label,
        view_main_mark_alone,
        &labels[LayoutGestureTap]);
    view_main_label_cut(
        canvas,
        &hold_cell->label,
        halves[LayoutGestureHold].width - (size_t)view_main_label_inset - view_main_text_margin,
        &labels[LayoutGestureHold]);
    PlateFit fit = plate_fit(
        labels[LayoutGestureHold].width,
        (size_t)view_main_label_inset + view_main_text_margin,
        plate->hold_widths,
        plate->hold_width_count);
    halves[LayoutGestureHold] = view_main_fit_hold(plate, fit.width);
    const ViewMainHalf* tap = &halves[LayoutGestureTap];
    const ViewMainHalf* hold = &halves[LayoutGestureHold];
    const ViewMainHalf* left = tap->x < hold->x ? tap : hold;
    view_plate_draw_outline(canvas, left->x - 1, plate->y, tap->width + hold->width + 3);
    if(hold_assigned) {
        view_plate_draw_fill(canvas, hold->x - 1, plate->y, hold->width + 2);
    }
    for(LayoutGesture gesture = 0; gesture < LayoutGestureMAX; gesture++) {
        const ViewMainHalf* half = &halves[gesture];
        const LayoutCell* cell = &layout->cells[plate->key][gesture];
        if(!layout_cell_assigned(cell)) {
            view_plate_draw_unassigned(canvas, half->x, plate->y, half->width, look);
        }
        if(gesture == LayoutGestureHold) {
            view_main_draw_label(
                canvas,
                half,
                plate->y,
                half->x + (int32_t)fit.offset,
                &labels[gesture],
                ColorWhite);
        } else {
            view_main_draw_label(
                canvas,
                half,
                plate->y,
                half->x + view_main_label_inset,
                &labels[gesture],
                ColorBlack);
        }
        if(cell == flash) {
            canvas_set_color(canvas, ColorXOR);
            view_plate_draw_fill(canvas, half->x, plate->y, half->width);
            canvas_set_color(canvas, ColorBlack);
        }
    }
    furi_string_free(labels[LayoutGestureTap].text);
    furi_string_free(labels[LayoutGestureHold].text);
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
    half.cross_x = view_main_ok_middles[gesture].x;
    half.cross_y = view_main_ok_middles[gesture].y;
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
    const ViewMainPoint* middle = &view_main_ok_middles[gesture];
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
    view_plate_draw_outline(canvas, 78, 46, 45);
    view_plate_draw_fill(canvas, 78, 46, 33);
    view_plate_draw_white_icon(canvas, 81, 48, &I_back);
    view_plate_draw_white_str(canvas, 92, 55, "exit");
    canvas_draw_icon(canvas, 113, 48, &I_options);
}

void view_main_draw(Canvas* canvas, const ViewState* state) {
    canvas_set_font(canvas, FontSecondary);
    if(state->sent != NULL) {
        ViewMainLabel sent = {.text = furi_string_alloc()};
        view_main_label_cut(
            canvas, &state->sent->label, (size_t)(view_main_sent_end - view_main_sent_x), &sent);
        view_main_draw_line(canvas, view_main_sent_x, 2, &sent, ColorBlack);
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
