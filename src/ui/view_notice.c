#include "view_notice.h"

#include <f0_claude_remote_icons.h>

#include "view_fit.h"

/* The width the canvas's noteLayoutLabels gives the line under the message. */
static const size_t view_notice_width = 120;

/* Centered by its measure, as view_fit.h answers no width of the cut it draws. */
static void view_notice_draw_file(Canvas* canvas, const char* file) {
    size_t width = canvas_string_width(canvas, file);
    if(width > view_notice_width) {
        width = view_notice_width;
    }
    view_fit_draw_str(canvas, (128 - (int32_t)width) / 2, 37, view_notice_width, file);
}

void view_notice_draw(Canvas* canvas, const LayoutNotice* notice) {
    canvas_set_font(canvas, FontPrimary);
    canvas_draw_str(canvas, 20, 26, "Layout not loaded");
    canvas_set_font(canvas, FontSecondary);
    view_notice_draw_file(canvas, notice->file);
    canvas_draw_rframe(canvas, 38, 50, 52, 11, 2);
    canvas_draw_icon(canvas, 41, 52, &I_ok);
    canvas_draw_str(canvas, 51, 59, "continue");
}
