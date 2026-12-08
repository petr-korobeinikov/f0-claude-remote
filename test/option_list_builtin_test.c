#include <stdbool.h>

#include "option_list_builtin.h"
#include "test.h"

static void test_each_option_holds_two_values_and_opens_on(void) {
    for(Option option = OptionVibration; option < OptionMAX; option++) {
        assert(option_list_builtin.options[option].value_count == 2);
        assert(option_list_builtin.options[option].opening_value == true);
    }
}

static void test_rows_are_vibration_then_backlight(void) {
    assert(option_list_builtin.row_count == 2);
    assert(option_list_builtin.rows[0] == OptionVibration);
    assert(option_list_builtin.rows[1] == OptionBacklight);
}

int main(void) {
    test_run(test_each_option_holds_two_values_and_opens_on);
    test_run(test_rows_are_vibration_then_backlight);
    return 0;
}
