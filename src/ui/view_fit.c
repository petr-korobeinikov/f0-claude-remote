#include "view_fit.h"

#include <furi.h>
#include <gui/elements.h>

/* elements_string_fit_width measures the whole string once for each byte it drops, so it gets
 * no more bytes than the width has pixels, a count no font's glyphs fit in; below the width of
 * its `...` its subtraction wraps, so nothing is drawn there. */
void view_fit_draw_str(Canvas* canvas, int32_t x, int32_t y, size_t width, const char* str) {
    if(width < canvas_string_width(canvas, "...")) {
        return;
    }
    FuriString* fit = furi_string_alloc();
    furi_string_set_strn(fit, str, width);
    elements_string_fit_width(canvas, fit, width);
    canvas_draw_str(canvas, x, y, furi_string_get_cstr(fit));
    furi_string_free(fit);
}
