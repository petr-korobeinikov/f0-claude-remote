#include "plate_fit.h"

PlateFit
    plate_fit(size_t label_width, size_t margin, const PlateFitRange* ranges, size_t range_count) {
    size_t wanted = label_width + margin;
    PlateFit fit = {.width = ranges[range_count - 1].most};
    for(size_t i = 0; i < range_count; i++) {
        if(ranges[i].most >= wanted) {
            fit.width = ranges[i].least > wanted ? ranges[i].least : wanted;
            break;
        }
    }
    if(fit.width > label_width) {
        fit.offset = (fit.width - label_width) / 2;
    }
    return fit;
}
