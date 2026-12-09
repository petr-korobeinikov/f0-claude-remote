#pragma once

#include <stddef.h>

typedef struct {
    size_t least;
    size_t most;
} PlateFitRange;

typedef struct {
    size_t width;
    size_t offset;
} PlateFit;

/* The ranges ascend: the widths a button allows. */
PlateFit
    plate_fit(size_t label_width, size_t margin, const PlateFitRange* ranges, size_t range_count);
