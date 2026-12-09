#pragma once

#include <gui/canvas.h>
#include <stddef.h>
#include <stdint.h>

#include "../core/unassigned_look.h"

typedef struct {
    int32_t x;
    int32_t y;
    size_t width;
    size_t height;
    int32_t sum_min;
    int32_t sum_max;
    int32_t cross_x;
    int32_t cross_y;
} ViewUnassignedHalf;

/* A half with every x + y inside, its cross at its middle. */
ViewUnassignedHalf view_unassigned_half(int32_t x, int32_t y, size_t width, size_t height);

void view_unassigned_draw(Canvas* canvas, const ViewUnassignedHalf* half, UnassignedLook look);
