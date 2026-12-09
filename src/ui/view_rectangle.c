#include "view_rectangle.h"

ViewRectangle view_rectangle_moved(const ViewRectangle* rectangle, ViewPoint by) {
    return (ViewRectangle){
        .x = rectangle->x + by.x,
        .y = rectangle->y + by.y,
        .width = rectangle->width,
        .height = rectangle->height,
    };
}

ViewRectangle view_rectangle_inside(const ViewRectangle* frame) {
    return (ViewRectangle){
        .x = frame->x + 1,
        .y = frame->y + 1,
        .width = frame->width - 2,
        .height = frame->height - 2,
    };
}

ViewRectangle view_rectangle_around(const ViewRectangle* rectangle) {
    return (ViewRectangle){
        .x = rectangle->x - 1,
        .y = rectangle->y - 1,
        .width = rectangle->width + 2,
        .height = rectangle->height + 2,
    };
}

ViewPoint view_rectangle_middle(const ViewRectangle* rectangle) {
    return (ViewPoint){
        .x = rectangle->x + (int32_t)((rectangle->width - 1) / 2),
        .y = rectangle->y + (int32_t)((rectangle->height - 1) / 2),
    };
}

int32_t view_rectangle_last_column(const ViewRectangle* rectangle) {
    return rectangle->x + (int32_t)rectangle->width - 1;
}

int32_t view_rectangle_last_row(const ViewRectangle* rectangle) {
    return rectangle->y + (int32_t)rectangle->height - 1;
}

void view_rectangle_draw_box(Canvas* canvas, const ViewRectangle* rectangle) {
    canvas_draw_box(canvas, rectangle->x, rectangle->y, rectangle->width, rectangle->height);
}

void view_rectangle_draw_rframe(Canvas* canvas, const ViewRectangle* rectangle, size_t radius) {
    canvas_draw_rframe(
        canvas, rectangle->x, rectangle->y, rectangle->width, rectangle->height, radius);
}
