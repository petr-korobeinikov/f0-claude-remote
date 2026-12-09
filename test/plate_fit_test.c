#include "plate_fit.h"
#include "test.h"

static const PlateFitRange up_widths[] = {
    {.least = 11, .most = 51},
};

static const PlateFitRange right_widths[] = {
    {.least = 9, .most = 9},
    {.least = 17, .most = 17},
    {.least = 19, .most = 19},
};

static const size_t margin = 5;

static void test_a_label_filling_the_widest_fits_exactly(void) {
    PlateFit fit = plate_fit(46, margin, up_widths, 1);
    assert(fit.width == 51);
    assert(fit.offset == 2);
}

static void test_no_label_is_raised_to_the_least(void) {
    PlateFit fit = plate_fit(0, margin, up_widths, 1);
    assert(fit.width == 11);
    assert(fit.offset == 5);
}

static void test_a_label_between_widths_takes_the_next(void) {
    PlateFit fit = plate_fit(9, margin, right_widths, 3);
    assert(fit.width == 17);
    assert(fit.offset == 4);

    fit = plate_fit(14, margin, right_widths, 3);
    assert(fit.width == 19);
    assert(fit.offset == 2);
}

static void test_a_label_past_every_width_takes_the_widest(void) {
    PlateFit fit = plate_fit(15, margin, right_widths, 3);
    assert(fit.width == 19);
    assert(fit.offset == 2);
}

int main(void) {
    test_run(test_a_label_filling_the_widest_fits_exactly);
    test_run(test_no_label_is_raised_to_the_least);
    test_run(test_a_label_between_widths_takes_the_next);
    test_run(test_a_label_past_every_width_takes_the_widest);
    return 0;
}
