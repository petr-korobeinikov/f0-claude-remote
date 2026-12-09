#pragma once

#include <gui/canvas.h>

#include "../core/unassigned_look.h"

void view_plate_draw_white_str(Canvas* canvas, int32_t x, int32_t y, const char* str);

void view_plate_draw_white_icon(Canvas* canvas, int32_t x, int32_t y, const Icon* icon);

void view_plate_draw_outline(Canvas* canvas, int32_t x, int32_t y, size_t width);

void view_plate_draw_fill(Canvas* canvas, int32_t x, int32_t y, size_t width);

void view_plate_draw_lone_mark(Canvas* canvas, int32_t x, int32_t y, size_t width, const Icon* mark);

void view_plate_draw_unassigned(
    Canvas* canvas,
    int32_t x,
    int32_t y,
    size_t width,
    UnassignedLook look);
