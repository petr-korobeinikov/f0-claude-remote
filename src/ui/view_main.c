#include "view_main.h"

#include <f0_claude_remote_icons.h>

#include "../core/charge.h"
#include "view_plate.h"

static const uint8_t view_main_battery_cells = 20;
static const uint8_t view_main_label_rows = 7;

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

/* A text's baseline lies a label's rows below its point, and a shorter picture sits on those rows
 * with its spare row above, as the boards place the arrows. */
static void view_main_draw_label(
    Canvas* canvas,
    int32_t x,
    int32_t y,
    const LayoutLabel* label,
    Color color) {
    canvas_set_color(canvas, color);
    const Icon* icon = view_main_mark_icon(label->mark);
    int32_t text_x = x;
    if(icon != NULL) {
        uint8_t height = icon_get_height(icon);
        int32_t drop = height < view_main_label_rows ? (view_main_label_rows - height + 1) / 2 : 0;
        canvas_draw_icon(canvas, x, y + drop, icon);
        text_x = x + icon_get_width(icon) + 1;
    }
    if(label->text != NULL) {
        canvas_draw_str(canvas, text_x, y + view_main_label_rows, label->text);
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

static void view_main_draw_ring(Canvas* canvas, const Layout* layout) {
    /* Comes first: an icon paints its whole box, the clear cells too. */
    canvas_draw_icon(canvas, 38, 15, &I_recess);
    view_plate_draw_outline(canvas, 3, 14, 65);
    view_plate_draw_fill(canvas, 3, 14, 53);
    view_main_draw_label(
        canvas, 6, 15, &layout->cells[KeymapKeyUp][LayoutGestureHold].label, ColorWhite);
    view_main_draw_label(
        canvas, 58, 15, &layout->cells[KeymapKeyUp][LayoutGestureTap].label, ColorBlack);
    view_plate_draw_outline(canvas, 2, 52, 66);
    view_plate_draw_fill(canvas, 2, 52, 54);
    view_main_draw_label(
        canvas, 5, 54, &layout->cells[KeymapKeyDown][LayoutGestureHold].label, ColorWhite);
    view_main_draw_label(
        canvas, 58, 53, &layout->cells[KeymapKeyDown][LayoutGestureTap].label, ColorBlack);
}

/* The canvas fills no triangle, so both halves of the diagonal go row by row. */
static void view_main_draw_ok_button(Canvas* canvas, const Layout* layout) {
    canvas_draw_rframe(canvas, 46, 28, 30, 21, 2);
    for(int32_t y = 29; y <= 47; y++) {
        canvas_draw_line(canvas, 47, y, 101 - y, y);
    }
    view_main_draw_label(
        canvas, 49, 30, &layout->cells[KeymapKeyOk][LayoutGestureHold].label, ColorWhite);
    view_main_draw_label(
        canvas, 64, 39, &layout->cells[KeymapKeyOk][LayoutGestureTap].label, ColorBlack);
}

static void view_main_draw_side_actions(Canvas* canvas, const Layout* layout) {
    view_plate_draw_outline(canvas, 3, 33, 40);
    view_plate_draw_fill(canvas, 3, 33, 31);
    view_main_draw_label(
        canvas, 6, 35, &layout->cells[KeymapKeyLeft][LayoutGestureHold].label, ColorWhite);
    view_main_draw_label(
        canvas, 36, 35, &layout->cells[KeymapKeyLeft][LayoutGestureTap].label, ColorBlack);
    view_plate_draw_outline(canvas, 80, 33, 30);
    view_plate_draw_fill(canvas, 89, 33, 21);
    view_main_draw_label(
        canvas, 83, 35, &layout->cells[KeymapKeyRight][LayoutGestureTap].label, ColorBlack);
    view_main_draw_label(
        canvas, 92, 35, &layout->cells[KeymapKeyRight][LayoutGestureHold].label, ColorWhite);
    view_plate_draw_outline(canvas, 78, 46, 45);
    view_plate_draw_fill(canvas, 78, 46, 33);
    view_plate_draw_white_icon(canvas, 81, 48, &I_back);
    view_plate_draw_white_str(canvas, 92, 55, "exit");
    canvas_draw_icon(canvas, 113, 48, &I_options);
}

static void view_main_draw_flash(Canvas* canvas, const LayoutCell* flash) {
    canvas_set_color(canvas, ColorXOR);
    switch(flash->action) {
    case ActionArrowUp:
        canvas_draw_box(canvas, 56, 15, 11, 9);
        break;
    case ActionArrowDown:
        canvas_draw_box(canvas, 56, 53, 11, 9);
        break;
    case ActionArrowLeft:
        canvas_draw_box(canvas, 34, 34, 8, 9);
        break;
    case ActionArrowRight:
        canvas_draw_box(canvas, 81, 34, 8, 9);
        break;
    case ActionEnter:
        for(int32_t y = 29; y <= 47; y++) {
            canvas_draw_line(canvas, 102 - y, y, 74, y);
        }
        break;
    case ActionEffortHigh:
        canvas_draw_box(canvas, 4, 15, 51, 9);
        break;
    case ActionEffortMax:
        canvas_draw_box(canvas, 3, 53, 52, 9);
        break;
    case ActionClear:
        canvas_draw_box(canvas, 4, 34, 29, 9);
        break;
    case ActionEsc:
        canvas_draw_box(canvas, 90, 34, 19, 9);
        break;
    case ActionNone:
    case ActionVoiceStart:
    case ActionVoiceStop:
    case ActionExit:
    case ActionGiveUp:
    case ActionStartOver:
        break;
    }
    canvas_set_color(canvas, ColorBlack);
}

void view_main_draw(Canvas* canvas, const ViewState* state) {
    canvas_set_font(canvas, FontSecondary);
    if(state->sent != NULL) {
        view_main_draw_label(canvas, 41, 2, &state->sent->label, ColorBlack);
    }
    if(state->legend) {
        view_main_draw_legend(canvas);
    } else {
        view_main_draw_battery(canvas, state->charge, state->charging);
    }
    view_main_draw_ring(canvas, state->layout);
    view_main_draw_ok_button(canvas, state->layout);
    view_main_draw_side_actions(canvas, state->layout);
    if(state->flash != NULL) {
        view_main_draw_flash(canvas, state->flash);
    }
}
