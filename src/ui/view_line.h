#pragma once

#include <gui/canvas.h>
#include <stddef.h>

void view_line_draw_mark(Canvas* canvas, int32_t x, int32_t top, const Icon* mark);

void view_line_draw_str(Canvas* canvas, int32_t x, int32_t top, const char* str);

void view_line_draw_fit_str(Canvas* canvas, int32_t x, int32_t top, size_t width, const char* str);
