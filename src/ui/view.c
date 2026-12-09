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

static const ViewPoint view_title_mark = {.x = 2, .y = 1};
static const int32_t view_title_gap = 3;
static const int32_t view_title_baseline = 9;
static const ViewSegment view_title_rule = {.start = {.x = 0, .y = 12}, .end = {.x = 127, .y = 12}};
static const size_t view_title_width = 60;
/* Short of the battery, which follows the press as the legend ends (keymap.c). */
static const size_t view_no_next_layout_width = 85;

static const int32_t view_hint_gap = 3;

static const ViewPoint view_voice_microphone = {.x = 13, .y = 27};
static const ViewPoint view_voice_title = {.x = 39, .y = 37};
static const int32_t view_voice_hint_top = 41;
static const int32_t view_voice_arrow_x = 73;

static const ViewPoint view_no_link_message = {.x = 64, .y = 28};
static const int32_t view_no_link_hint_top = 34;
static const int32_t view_no_link_hint_x = 28;

static const int32_t view_voice_cut_ok_hint_x = 11;
static const int32_t view_voice_cut_hint_x = 13;
static const int32_t view_voice_cut_arrow_x = 107;

static const ViewPoint view_switch_plate = {.x = 32, .y = 47};
static const size_t view_switch_plate_width = 64;
static const ViewPoint view_switch_arrow = {.x = 35, .y = 49};
static const ViewPoint view_switch_text = {.x = 42, .y = 56};
static const ViewPoint view_switch_mark = {.x = 86, .y = 48};

static const ViewPoint view_hold_legend_plate = {.x = 97, .y = 0};
static const size_t view_hold_legend_plate_width = 30;
static const ViewPoint view_hold_legend_text = {.x = 100, .y = 9};

static const ViewPoint view_stopped_title = {.x = 17, .y = 28};
static const ViewPoint view_stopped_hint = {.x = 28, .y = 41};
static const ViewPoint view_stopped_plate = {.x = 48, .y = 47};
static const size_t view_stopped_plate_width = 33;
static const ViewPoint view_stopped_mark = {.x = 51, .y = 49};
static const ViewPoint view_stopped_text = {.x = 62, .y = 56};

/* OK's row is left empty, as its hint keeps the word, and Back's, as its hold starts no voice. */
static const Icon* const view_voice_arrows[KeymapKeyMAX] = {
    [KeymapKeyUp] = &I_up,
    [KeymapKeyDown] = &I_down,
    [KeymapKeyLeft] = &I_left,
    [KeymapKeyRight] = &I_right,
};

static void
    view_draw_title_row(Canvas* canvas, const Icon* mark, size_t width, const char* title) {
    view_point_draw_icon(canvas, &view_title_mark, mark);
    canvas_set_font(canvas, FontPrimary);
    view_fit_draw_str(
        canvas,
        view_title_mark.x + icon_get_width(mark) + view_title_gap,
        view_title_baseline,
        width,
        title);
    view_segment_draw(canvas, &view_title_rule);
}

static void view_draw_main_title_row(Canvas* canvas, const ViewState* state) {
    const Icon* mark = view_links[state->link].mark;

    if(state->no_next_layout) {
        view_draw_title_row(canvas, mark, view_no_next_layout_width, "No next layout");
    } else if(state->sent != NULL) {
        view_draw_title_row(canvas, mark, view_title_width, "Sent:");
    } else {
        view_draw_title_row(canvas, mark, view_title_width, state->layout->name);
    }
}

static void view_draw_voice(Canvas* canvas, Link link, const char* name, KeymapKey key) {
    view_rectangle_draw_box(canvas, view_screen());
    canvas_set_color(canvas, ColorWhite);
    view_draw_title_row(canvas, view_links[link].mark, view_title_width, name);
    view_point_draw_icon(canvas, &view_voice_microphone, &I_microphone_large);
    canvas_set_font(canvas, FontPrimary);
    view_point_draw_str(canvas, &view_voice_title, "Listening");
    canvas_set_font(canvas, FontSecondary);

    const Icon* arrow = view_voice_arrows[key];

    if(arrow == NULL) {
        view_line_draw_str(canvas, view_voice_title.x, view_voice_hint_top, "Release OK to stop");
    } else {
        view_line_draw_str(canvas, view_voice_title.x, view_voice_hint_top, "Release");
        view_line_draw_mark(canvas, view_voice_arrow_x, view_voice_hint_top, arrow);
        view_line_draw_str(
            canvas,
            view_voice_arrow_x + icon_get_width(arrow) + view_hint_gap,
            view_voice_hint_top,
            "to stop");
    }

    canvas_set_color(canvas, ColorBlack);
}

static void view_draw_no_link(Canvas* canvas, Link link, int32_t hint_x, const char* hint) {
    view_draw_title_row(canvas, view_links[link].no_link_mark, view_title_width, "No link");
    view_point_draw_str_centered(canvas, &view_no_link_message, view_links[link].no_link_message);
    canvas_set_font(canvas, FontSecondary);
    view_line_draw_str(canvas, hint_x, view_no_link_hint_top, hint);
}

static void view_draw_voice_cut(Canvas* canvas, Link link, KeymapKey key) {
    const Icon* arrow = view_voice_arrows[key];

    if(arrow == NULL) {
        view_draw_no_link(canvas, link, view_voice_cut_ok_hint_x, "Voice stopped: release OK");
    } else {
        view_draw_no_link(canvas, link, view_voice_cut_hint_x, "Voice stopped: release");
        view_line_draw_mark(canvas, view_voice_cut_arrow_x, view_no_link_hint_top, arrow);
    }
}

static void view_draw_switch_plate(Canvas* canvas, Link link) {
    view_plate_draw_solid(canvas, &view_switch_plate, view_switch_plate_width);
    canvas_set_color(canvas, ColorWhite);
    view_point_draw_icon(canvas, &view_switch_arrow, &I_right);
    view_point_draw_str(canvas, &view_switch_text, "Switch to");
    view_point_draw_icon(canvas, &view_switch_mark, view_links[link].switch_mark);
    canvas_set_color(canvas, ColorBlack);
}

static void view_draw_hold_legend(Canvas* canvas) {
    view_plate_draw_solid(canvas, &view_hold_legend_plate, view_hold_legend_plate_width);
    view_plate_draw_white_str(canvas, &view_hold_legend_text, "HOLD");
}

static void view_draw_stopped(Canvas* canvas, Link link) {
    view_draw_title_row(canvas, view_links[link].no_link_mark, view_title_width, "No link");
    view_point_draw_str(canvas, &view_stopped_title, "Reconnect stopped");
    canvas_set_font(canvas, FontSecondary);
    view_point_draw_str(canvas, &view_stopped_hint, "Any button: retry");
    view_plate_draw_frame(canvas, &view_stopped_plate, view_stopped_plate_width);
    view_point_draw_icon(canvas, &view_stopped_mark, &I_back);
    view_point_draw_str(canvas, &view_stopped_text, "exit");
}

void view_draw(Canvas* canvas, const ViewState* state) {
    switch(state->mode) {
    case ModeMain:
        view_draw_main_title_row(canvas, state);
        view_main_draw(canvas, state);
        break;
    case ModeVoice:
        view_draw_voice(canvas, state->link, state->layout->name, state->voice_key);
        break;
    case ModeOptions:
        view_draw_title_row(canvas, view_links[state->link].mark, view_title_width, "Options");
        view_options_draw(canvas, state);
        break;
    case ModeNoLink:
        view_draw_no_link(canvas, state->link, view_no_link_hint_x, "Keys are not sent");
        view_draw_switch_plate(canvas, state->link);
        view_draw_hold_legend(canvas);
        break;
    case ModeVoiceCut:
        view_draw_voice_cut(canvas, state->link, state->voice_key);
        break;
    case ModeOptionsNoLink:
        view_draw_title_row(
            canvas, view_links[state->link].no_link_mark, view_title_width, "Options");
        view_options_draw(canvas, state);
        break;
    case ModeNotice:
        view_draw_title_row(
            canvas, view_links[state->link].mark, view_title_width, state->layout->name);
        view_notice_draw(canvas, state->notice);
        break;
    case ModeNoticeNoLink:
        view_draw_title_row(
            canvas, view_links[state->link].no_link_mark, view_title_width, state->layout->name);
        view_notice_draw(canvas, state->notice);
        break;
    case ModeStopped:
        view_draw_stopped(canvas, state->link);
        break;
    }
}
