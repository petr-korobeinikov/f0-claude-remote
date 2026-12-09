#include "view_plate.h"

#include "view_rectangle.h"
#include "view_unassigned.h"

static const size_t view_plate_height = 11;
static const int32_t view_plate_fill_top = 1;
static const size_t view_plate_fill_height = 9;

static ViewRectangle view_plate(const ViewPoint* point, size_t width) {
    return (ViewRectangle){
        .x = point->x,
        .y = point->y,
        .width = width,
        .height = view_plate_height,
    };
}

/* Stops short of the outline's rows, where it would square the plate's corners. */
static ViewRectangle view_plate_fill(const ViewPoint* point, size_t width) {
    return (ViewRectangle){
        .x = point->x,
        .y = point->y + view_plate_fill_top,
        .width = width,
        .height = view_plate_fill_height,
    };
}

void view_plate_draw_white_str(Canvas* canvas, const ViewPoint* point, const char* str) {
    canvas_set_color(canvas, ColorWhite);
    view_point_draw_str(canvas, point, str);
    canvas_set_color(canvas, ColorBlack);
}

void view_plate_draw_white_icon(Canvas* canvas, const ViewPoint* point, const Icon* icon) {
    canvas_set_color(canvas, ColorWhite);
    view_point_draw_icon(canvas, point, icon);
    canvas_set_color(canvas, ColorBlack);
}

void view_plate_draw_frame(Canvas* canvas, const ViewPoint* point, size_t width) {
    ViewRectangle frame = view_plate(point, width);
    view_rectangle_draw_rframe(canvas, &frame);
}

void view_plate_draw_solid(Canvas* canvas, const ViewPoint* point, size_t width) {
    ViewRectangle solid = view_plate(point, width);
    view_rectangle_draw_rbox(canvas, &solid);
}

/* Clears first: the recess runs under the plates that lie on it. */
void view_plate_draw_outline(Canvas* canvas, const ViewPoint* point, size_t width) {
    ViewRectangle outline = view_plate(point, width);

    canvas_set_color(canvas, ColorWhite);
    view_rectangle_draw_box(canvas, &outline);
    canvas_set_color(canvas, ColorBlack);
    view_rectangle_draw_rframe(canvas, &outline);
}

void view_plate_draw_fill(Canvas* canvas, const ViewPoint* point, size_t width) {
    ViewRectangle fill = view_plate_fill(point, width);
    view_rectangle_draw_box(canvas, &fill);
}

/* An odd gap leaves its spare pixel below. */
void view_plate_draw_lone_mark(Canvas* canvas, const ViewPoint* point, const Icon* mark) {
    int32_t down = ((int32_t)view_plate_fill_height - icon_get_height(mark)) / 2;
    canvas_draw_icon(canvas, point->x, point->y + view_plate_fill_top + down, mark);
}

void view_plate_draw_unassigned(
    Canvas* canvas,
    const ViewPoint* point,
    size_t width,
    UnassignedLook look) {
    ViewRectangle fill = view_plate_fill(point, width);
    ViewUnassignedHalf half = view_unassigned_half(&fill);
    view_unassigned_draw(canvas, &half, look);
}
