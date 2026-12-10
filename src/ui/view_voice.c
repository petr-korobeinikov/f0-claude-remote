#include "view_voice.h"

#include <f0_claude_remote_icons.h>

#include "view_line.h"
#include "view_point.h"
#include "view_rectangle.h"
#include "view_screen.h"
#include "view_status_row.h"
#include "view_voice_key.h"

static const int32_t view_voice_hint_gap = 3;

static const struct {
    ViewPoint microphone;
    ViewPoint title;
    int32_t hint_top;
    int32_t arrow_x;
} view_voice = {
    .microphone = {.x = 13, .y = 27},
    .title = {.x = 39, .y = 37},
    .hint_top = 41,
    .arrow_x = 73,
};

void view_voice_draw(Canvas* canvas, const Icon* mark, const char* name, KeymapKey key) {
    view_rectangle_draw_box(canvas, view_screen());
    canvas_set_color(canvas, ColorWhite);
    view_status_row_draw(canvas, mark, name);
    view_point_draw_icon(canvas, &view_voice.microphone, &I_microphone_large);
    canvas_set_font(canvas, FontPrimary);
    view_point_draw_str(canvas, &view_voice.title, "Listening");
    canvas_set_font(canvas, FontSecondary);

    const Icon* arrow = view_voice_key_arrow(key);

    if(arrow == NULL) {
        view_line_draw_str(canvas, view_voice.title.x, view_voice.hint_top, "Release OK to stop");
    } else {
        view_line_draw_str(canvas, view_voice.title.x, view_voice.hint_top, "Release");
        view_line_draw_mark(canvas, view_voice.arrow_x, view_voice.hint_top, arrow);
        view_line_draw_str(
            canvas,
            view_voice.arrow_x + icon_get_width(arrow) + view_voice_hint_gap,
            view_voice.hint_top,
            "to stop");
    }

    canvas_set_color(canvas, ColorBlack);
}
