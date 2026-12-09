#include "view_options.h"

#include <f0_claude_remote_icons.h>

#include "../core/scrollbar.h"
#include "view_fit.h"
#include "view_plate.h"
#include "view_unassigned.h"

typedef void (
    *ViewOptionsValueDraw)(Canvas* canvas, int32_t top, const char* const* words, size_t value);

typedef struct {
    const char* name;
    const char* const* words;
    ViewOptionsValueDraw draw_value;
} ViewOptionsRow;

static const char* const view_options_vibration_words[] = {"Off", "On"};

static const char* const view_options_backlight_words[] = {"Auto", "On"};

/* The canvas's E_options_unassigned_*: the half 1 px inside the preview's frame. */
static const int32_t view_options_preview_x = 90;
static const int32_t view_options_preview_top = 2;
static const size_t view_options_preview_width = 25;
static const size_t view_options_preview_height = 9;
static const size_t view_options_preview_radius = 2;

/* The text sits 1 px above the frame's middle, where the g of Backlight clears its bottom. */
static void
    view_options_draw_word(Canvas* canvas, int32_t top, const char* const* words, size_t value) {
    canvas_draw_str_aligned(canvas, 102, top + 9, AlignCenter, AlignBottom, words[value]);
}

/* The main screen's own drawing, at true size. */
static void
    view_options_draw_preview(Canvas* canvas, int32_t top, const char* const* words, size_t value) {
    UNUSED(words);
    int32_t frame_top = top + view_options_preview_top;
    canvas_draw_rframe(
        canvas,
        view_options_preview_x,
        frame_top,
        view_options_preview_width,
        view_options_preview_height,
        view_options_preview_radius);
    ViewUnassignedHalf half = view_unassigned_half(
        view_options_preview_x + 1,
        frame_top + 1,
        view_options_preview_width - 2,
        view_options_preview_height - 2);
    view_unassigned_draw(canvas, &half, (UnassignedLook)value);
}

static const ViewOptionsRow view_options_rows[OptionMAX] = {
    [OptionVibration] =
        {.name = "Vibration",
         .words = view_options_vibration_words,
         .draw_value = view_options_draw_word},
    [OptionBacklight] =
        {.name = "Backlight",
         .words = view_options_backlight_words,
         .draw_value = view_options_draw_word},
    [OptionUnassigned] = {.name = "Unassigned", .draw_value = view_options_draw_preview},
};

static const int32_t view_options_first_top = 16;

static const int32_t view_options_row_height = 15;

/* Clear of the cursor's frame, which ends at x 125. */
static const int32_t view_options_scrollbar_x = 127;

/* From the first row's top to y 58, the last row's bottom. */
static const size_t view_options_track_length = 43;

static const int32_t view_options_track_dot_spacing = 2;

/* The status row's width, so a name reads alike on both. */
static const size_t view_options_name_width = 60;

static const int32_t view_options_name_center = 81;

static void view_options_draw_plate(Canvas* canvas) {
    view_plate_draw_outline(canvas, 63, 0, 64);
    view_plate_draw_fill(canvas, 63, 0, 36);
    view_plate_draw_white_icon(canvas, 66, 2, &I_back);
    view_plate_draw_white_str(canvas, 77, 9, "EXIT");
    canvas_draw_str(canvas, 101, 9, "BACK");
}

static void
    view_options_draw_option(Canvas* canvas, int32_t top, const ViewState* state, Option option) {
    const ViewOptionsRow* row = &view_options_rows[option];
    canvas_draw_str(canvas, 5, top + 9, row->name);
    row->draw_value(canvas, top, row->words, state->options[option]);
}

static void
    view_options_draw_layout(Canvas* canvas, int32_t top, const ViewState* state, Option option) {
    UNUSED(option);
    FuriString* fit = furi_string_alloc();
    view_fit_str(canvas, view_options_name_width, state->layout->name, fit);
    canvas_draw_str(canvas, 5, top + 9, "Layout");
    canvas_draw_str_aligned(
        canvas,
        view_options_name_center,
        top + 9,
        AlignCenter,
        AlignBottom,
        furi_string_get_cstr(fit));
    furi_string_free(fit);
}

typedef struct {
    void (*draw)(Canvas* canvas, int32_t top, const ViewState* state, Option option);
    int32_t left_x;
} ViewOptionsKind;

static const ViewOptionsKind view_options_kinds[OptionListRowKindMAX] = {
    [OptionListRowKindOption] = {.draw = view_options_draw_option, .left_x = 80},
    [OptionListRowKindLayout] = {.draw = view_options_draw_layout, .left_x = 38},
};

static void view_options_draw_cursor(Canvas* canvas, int32_t top, int32_t left_x) {
    canvas_draw_rframe(canvas, 1, top, 125, 13, 2);
    canvas_draw_icon(canvas, left_x, top + 2, &I_left);
    canvas_draw_icon(canvas, 120, top + 2, &I_right);
}

static void view_options_draw_scrollbar(Canvas* canvas, ScrollbarThumb thumb) {
    if(thumb.length == 0) {
        return;
    }
    int32_t track_end = view_options_first_top + (int32_t)view_options_track_length;
    for(int32_t y = view_options_first_top; y < track_end; y += view_options_track_dot_spacing) {
        canvas_draw_dot(canvas, view_options_scrollbar_x, y);
    }
    canvas_draw_box(
        canvas,
        view_options_scrollbar_x,
        view_options_first_top + (int32_t)thumb.offset,
        1,
        thumb.length);
}

void view_options_draw(Canvas* canvas, const ViewState* state) {
    const OptionList* option_list = state->option_list;
    size_t shown_end = state->first_shown_row + option_list->shown_row_count;
    int32_t top = view_options_first_top;

    canvas_set_font(canvas, FontSecondary);
    view_options_draw_plate(canvas);
    for(size_t row = state->first_shown_row; row < option_list->row_count && row < shown_end;
        row++) {
        const ViewOptionsKind* kind = &view_options_kinds[option_list->rows[row].kind];
        kind->draw(canvas, top, state, option_list->rows[row].option);
        if(row == state->cursor) {
            view_options_draw_cursor(canvas, top, kind->left_x);
        }
        top += view_options_row_height;
    }
    view_options_draw_scrollbar(
        canvas,
        scrollbar_thumb(
            state->first_shown_row,
            option_list->row_count,
            option_list->shown_row_count,
            view_options_track_length));
}
