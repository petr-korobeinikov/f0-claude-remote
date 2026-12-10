#include "view_label.h"

#include "view_fit.h"
#include "view_line.h"
#include "view_mark.h"

static const size_t view_label_mark_gap = 1;

static size_t view_label_mark_advance(const Icon* mark) {
    if(mark == NULL) {
        return 0;
    }

    return icon_get_width(mark) + view_label_mark_gap;
}

size_t view_label_width(Canvas* canvas, const LayoutLabel* label, size_t most) {
    const Icon* mark = view_mark_icon(label->mark);
    size_t width = 0;

    if(mark != NULL) {
        width = icon_get_width(mark);
    }

    if(label->text != NULL) {
        FuriString* text = furi_string_alloc();
        furi_string_set_strn(text, label->text, most);
        width = view_label_mark_advance(mark) +
                canvas_string_width(canvas, furi_string_get_cstr(text));
        furi_string_free(text);
    }

    return width;
}

void view_label_cut(Canvas* canvas, const LayoutLabel* label, size_t room, ViewLabel* cut) {
    cut->mark = view_mark_icon(label->mark);
    cut->width = 0;

    size_t taken = view_label_mark_advance(cut->mark);

    if(cut->mark != NULL) {
        cut->width = icon_get_width(cut->mark);
    }

    furi_string_reset(cut->text);

    if(label->text != NULL && taken < room) {
        view_fit_str(canvas, room - taken, label->text, cut->text);
    }

    /* A mark says more than an ellipsis alone. */
    if(cut->mark != NULL && furi_string_equal_str(cut->text, "...")) {
        furi_string_reset(cut->text);
    }

    if(!furi_string_empty(cut->text)) {
        cut->width = taken + canvas_string_width(canvas, furi_string_get_cstr(cut->text));
    }
}

void view_label_draw(Canvas* canvas, int32_t x, int32_t top, const ViewLabel* cut, Color color) {
    canvas_set_color(canvas, color);

    if(cut->mark != NULL) {
        view_line_draw_mark(canvas, x, top, cut->mark);
    }

    if(!furi_string_empty(cut->text)) {
        view_line_draw_str(
            canvas,
            x + (int32_t)view_label_mark_advance(cut->mark),
            top,
            furi_string_get_cstr(cut->text));
    }

    canvas_set_color(canvas, ColorBlack);
}
