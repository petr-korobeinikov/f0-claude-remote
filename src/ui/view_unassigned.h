#pragma once

#include <gui/canvas.h>
#include <stddef.h>
#include <stdint.h>

typedef struct {
    int32_t x;
    int32_t y;
    size_t width;
    size_t height;
    int32_t sum_min;
    int32_t sum_max;
} ViewUnassignedHalf;

void view_unassigned_draw(Canvas* canvas, const ViewUnassignedHalf* half);
