#include "view.h"

#include <f0_claude_remote_icons.h>

#include "view_fit.h"
#include "view_line.h"
#include "view_main.h"
#include "view_notice.h"
#include "view_options.h"
#include "view_plate.h"
#include "view_point.h"
#include "view_rectangle.h"
#include "view_screen.h"
#include "view_segment.h"

typedef struct {
    const Icon* mark;
    const Icon* no_link_mark;
    const char* no_link_message;
    const Icon* switch_mark;
} ViewLink;

static const struct {
    ViewSegment rule;
    ViewPoint mark;
    int32_t baseline;
    int32_t gap;
    size_t width;
    /* Short of the battery, which follows the press as the legend ends (keymap.c). */
    size_t no_next_layout_width;
} view_title = {
    .rule = {.start = {.x = 0, .y = 12}, .end = {.x = 127, .y = 12}},
    .mark = {.x = 2, .y = 1},
    .baseline = 9,
    .gap = 3,
    .width = 60,
    .no_next_layout_width = 85,
};

static const int32_t view_hint_gap = 3;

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

static const struct {
    ViewPoint message;
    int32_t hint_top;
    int32_t hint_x;
} view_no_link = {
    .message = {.x = 64, .y = 28},
    .hint_top = 34,
    .hint_x = 28,
};

static const struct {
    int32_t ok_hint_x;
    int32_t hint_x;
    int32_t arrow_x;
} view_voice_cut = {
    .ok_hint_x = 11,
    .hint_x = 13,
    .arrow_x = 107,
};

static const struct {
    ViewPlate plate;
    ViewPoint arrow;
    ViewPoint text;
    ViewPoint mark;
} view_switch = {
    .plate = {.x = 32, .y = 47, .width = 64},
    .arrow = {.x = 35, .y = 49},
    .text = {.x = 42, .y = 56},
    .mark = {.x = 86, .y = 48},
};

static const struct {
    ViewPlate plate;
    ViewPoint text;
} view_hold_legend = {
    .plate = {.x = 97, .y = 0, .width = 30},
    .text = {.x = 100, .y = 9},
};

static const struct {
    ViewPlate plate;
    ViewPoint title;
    ViewPoint hint;
    ViewPoint mark;
    ViewPoint text;
} view_stopped = {
    .plate = {.x = 48, .y = 47, .width = 33},
    .title = {.x = 17, .y = 28},
    .hint = {.x = 28, .y = 41},
    .mark = {.x = 51, .y = 49},
    .text = {.x = 62, .y = 56},
};

static const ViewLink view_links[LinkMAX] = {
    [LinkBluetooth] =
        {
            .mark = &I_bluetooth,
            .no_link_mark = &I_bluetooth_off,
            .no_link_message = "Reconnecting...",
            .switch_mark = &I_usb,
        },
    [LinkUsb] =
        {
            .mark = &I_usb,
            .no_link_mark = &I_usb_off,
            .no_link_message = "Connect the cable",
            .switch_mark = &I_bluetooth,
        },
};

/* OK's row is left empty, as its hint keeps the word, and Back's, as its hold starts no voice. */
static const Icon* const view_voice_arrows[KeymapKeyMAX] = {
    [KeymapKeyUp] = &I_up,
    [KeymapKeyDown] = &I_down,
    [KeymapKeyLeft] = &I_left,
    [KeymapKeyRight] = &I_right,
};

static void
    view_draw_title_row(Canvas* canvas, const Icon* mark, size_t width, const char* title) {
    view_point_draw_icon(canvas, &view_title.mark, mark);
    canvas_set_font(canvas, FontPrimary);
    view_fit_draw_str(
        canvas,
        view_title.mark.x + icon_get_width(mark) + view_title.gap,
        view_title.baseline,
        width,
        title);
    view_segment_draw(canvas, &view_title.rule);
}

static void view_draw_main_title_row(Canvas* canvas, const ViewState* state) {
    const Icon* mark = view_links[state->link].mark;

    if(state->no_next_layout) {
        view_draw_title_row(canvas, mark, view_title.no_next_layout_width, "No next layout");
    } else if(state->sent != NULL) {
        view_draw_title_row(canvas, mark, view_title.width, "Sent:");
    } else {
        view_draw_title_row(canvas, mark, view_title.width, state->layout->name);
    }
}

static void view_draw_voice(Canvas* canvas, Link link, const char* name, KeymapKey key) {
    view_rectangle_draw_box(canvas, view_screen());
    canvas_set_color(canvas, ColorWhite);
    view_draw_title_row(canvas, view_links[link].mark, view_title.width, name);
    view_point_draw_icon(canvas, &view_voice.microphone, &I_microphone_large);
    canvas_set_font(canvas, FontPrimary);
    view_point_draw_str(canvas, &view_voice.title, "Listening");
    canvas_set_font(canvas, FontSecondary);

    const Icon* arrow = view_voice_arrows[key];

    if(arrow == NULL) {
        view_line_draw_str(canvas, view_voice.title.x, view_voice.hint_top, "Release OK to stop");
    } else {
        view_line_draw_str(canvas, view_voice.title.x, view_voice.hint_top, "Release");
        view_line_draw_mark(canvas, view_voice.arrow_x, view_voice.hint_top, arrow);
        view_line_draw_str(
            canvas,
            view_voice.arrow_x + icon_get_width(arrow) + view_hint_gap,
            view_voice.hint_top,
            "to stop");
    }

    canvas_set_color(canvas, ColorBlack);
}

static void view_draw_no_link(Canvas* canvas, Link link, int32_t hint_x, const char* hint) {
    view_draw_title_row(canvas, view_links[link].no_link_mark, view_title.width, "No link");
    view_point_draw_str_centered(canvas, &view_no_link.message, view_links[link].no_link_message);
    canvas_set_font(canvas, FontSecondary);
    view_line_draw_str(canvas, hint_x, view_no_link.hint_top, hint);
}

static void view_draw_voice_cut(Canvas* canvas, Link link, KeymapKey key) {
    const Icon* arrow = view_voice_arrows[key];

    if(arrow == NULL) {
        view_draw_no_link(canvas, link, view_voice_cut.ok_hint_x, "Voice stopped: release OK");
    } else {
        view_draw_no_link(canvas, link, view_voice_cut.hint_x, "Voice stopped: release");
        view_line_draw_mark(canvas, view_voice_cut.arrow_x, view_no_link.hint_top, arrow);
    }
}

static void view_draw_switch_plate(Canvas* canvas, Link link) {
    view_plate_draw_solid(canvas, &view_switch.plate);
    canvas_set_color(canvas, ColorWhite);
    view_point_draw_icon(canvas, &view_switch.arrow, &I_right);
    view_point_draw_str(canvas, &view_switch.text, "Switch to");
    view_point_draw_icon(canvas, &view_switch.mark, view_links[link].switch_mark);
    canvas_set_color(canvas, ColorBlack);
}

static void view_draw_hold_legend(Canvas* canvas) {
    view_plate_draw_solid(canvas, &view_hold_legend.plate);
    view_plate_draw_white_str(canvas, &view_hold_legend.text, "HOLD");
}

static void view_draw_stopped(Canvas* canvas, Link link) {
    view_draw_title_row(canvas, view_links[link].no_link_mark, view_title.width, "No link");
    view_point_draw_str(canvas, &view_stopped.title, "Reconnect stopped");
    canvas_set_font(canvas, FontSecondary);
    view_point_draw_str(canvas, &view_stopped.hint, "Any button: retry");
    view_plate_draw_frame(canvas, &view_stopped.plate);
    view_point_draw_icon(canvas, &view_stopped.mark, &I_back);
    view_point_draw_str(canvas, &view_stopped.text, "exit");
}

static const Icon* view_link_mark(Mode mode, Link link) {
    switch(mode) {
    case ModeMain:
    case ModeVoice:
        return view_links[link].mark;
    case ModeNoLink:
    case ModeVoiceCut:
    case ModeStopped:
        break;
    }

    return view_links[link].no_link_mark;
}

static void view_draw_mode(Canvas* canvas, const ViewState* state) {
    switch(state->mode) {
    case ModeMain:
        view_draw_main_title_row(canvas, state);
        view_main_draw(canvas, state);
        break;
    case ModeVoice:
        view_draw_voice(canvas, state->link, state->layout->name, state->voice_key);
        break;
    case ModeNoLink:
        view_draw_no_link(canvas, state->link, view_no_link.hint_x, "Keys are not sent");
        view_draw_switch_plate(canvas, state->link);
        view_draw_hold_legend(canvas);
        break;
    case ModeVoiceCut:
        view_draw_voice_cut(canvas, state->link, state->voice_key);
        break;
    case ModeStopped:
        view_draw_stopped(canvas, state->link);
        break;
    }
}

void view_draw(Canvas* canvas, const ViewState* state) {
    const Icon* mark = view_link_mark(state->mode, state->link);

    switch(state->overlay) {
    case OverlayNone:
        view_draw_mode(canvas, state);
        break;
    case OverlayOptions:
        view_draw_title_row(canvas, mark, view_title.width, "Options");
        view_options_draw(canvas, state);
        break;
    case OverlayNotice:
        view_draw_title_row(canvas, mark, view_title.width, state->layout->name);
        view_notice_draw(canvas, state->notice);
        break;
    }
}
