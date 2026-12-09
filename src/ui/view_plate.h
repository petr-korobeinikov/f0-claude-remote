#pragma once

#include <gui/canvas.h>

#include "../core/unassigned_look.h"
#include "view_point.h"

void view_plate_draw_white_str(Canvas* canvas, const ViewPoint* point, const char* str);

void view_plate_draw_white_icon(Canvas* canvas, const ViewPoint* point, const Icon* icon);

void view_plate_draw_frame(Canvas* canvas, const ViewPoint* point, size_t width);

void view_plate_draw_solid(Canvas* canvas, const ViewPoint* point, size_t width);

void view_plate_draw_outline(Canvas* canvas, const ViewPoint* point, size_t width);

void view_plate_draw_fill(Canvas* canvas, const ViewPoint* point, size_t width);

void view_plate_draw_lone_mark(Canvas* canvas, const ViewPoint* point, const Icon* mark);

void view_plate_draw_unassigned(
    Canvas* canvas,
    const ViewPoint* point,
    size_t width,
    UnassignedLook look);
