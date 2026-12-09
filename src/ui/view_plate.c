#include "view_plate.h"

#include "view_rectangle.h"
#include "view_unassigned.h"

static const int32_t view_plate_fill_top = 1;
static const size_t view_plate_fill_height = 9;

/* Stops short of the outline's rows, where it would square the plate's corners. */
static ViewRectangle view_plate_fill(int32_t x, int32_t y, size_t width) {
    return (ViewRectangle){
        .x = x,
        .y = y + view_plate_fill_top,
        .width = width,
        .height = view_plate_fill_height,
    };
}

void view_plate_draw_white_str(Canvas* canvas, int32_t x, int32_t y, const char* str) {
    canvas_set_color(canvas, ColorWhite);
    canvas_draw_str(canvas, x, y, str);
    canvas_set_color(canvas, ColorBlack);
}

void view_plate_draw_white_icon(Canvas* canvas, int32_t x, int32_t y, const Icon* icon) {
    canvas_set_color(canvas, ColorWhite);
    canvas_draw_icon(canvas, x, y, icon);
    canvas_set_color(canvas, ColorBlack);
}

/* Clears first: the recess runs under the plates that lie on it. */
void view_plate_draw_outline(Canvas* canvas, int32_t x, int32_t y, size_t width) {
    ViewRectangle outline = {.x = x, .y = y, .width = width, .height = 11};
    canvas_set_color(canvas, ColorWhite);
    view_rectangle_draw_box(canvas, &outline);
    canvas_set_color(canvas, ColorBlack);
    view_rectangle_draw_rframe(canvas, &outline, 2);
}

void view_plate_draw_fill(Canvas* canvas, int32_t x, int32_t y, size_t width) {
    ViewRectangle fill = view_plate_fill(x, y, width);
    view_rectangle_draw_box(canvas, &fill);
}

/* An odd gap leaves its spare pixel below. */
void view_plate_draw_lone_mark(Canvas* canvas, int32_t x, int32_t y, const Icon* mark) {
    int32_t down = ((int32_t)view_plate_fill_height - icon_get_height(mark)) / 2;
    canvas_draw_icon(canvas, x, y + view_plate_fill_top + down, mark);
}

void view_plate_draw_unassigned(
    Canvas* canvas,
    int32_t x,
    int32_t y,
    size_t width,
    UnassignedLook look) {
    ViewRectangle fill = view_plate_fill(x, y, width);
    ViewUnassignedHalf half = view_unassigned_half(&fill);
    view_unassigned_draw(canvas, &half, look);
}
