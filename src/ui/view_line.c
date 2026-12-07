#include "view_line.h"

#include "view_fit.h"

static const uint8_t view_line_rows = 7;

/* A shorter picture sits on the line's rows with its spare row above, as the boards place the
 * arrows. */
void view_line_draw_mark(Canvas* canvas, int32_t x, int32_t top, const Icon* mark) {
    uint8_t height = icon_get_height(mark);
    int32_t drop = height < view_line_rows ? (view_line_rows - height + 1) / 2 : 0;
    canvas_draw_icon(canvas, x, top + drop, mark);
}

void view_line_draw_str(Canvas* canvas, int32_t x, int32_t top, const char* str) {
    canvas_draw_str(canvas, x, top + view_line_rows, str);
}

void view_line_draw_fit_str(Canvas* canvas, int32_t x, int32_t top, size_t width, const char* str) {
    view_fit_draw_str(canvas, x, top + view_line_rows, width, str);
}
