#include <stdbool.h>

#include "option_list_builtin.h"
#include "test.h"

static void assert_each_option_holds_two_values_and_opens_on(const OptionList* option_list) {
    for(Option option = OptionVibration; option < OptionMAX; option++) {
        assert(option_list->options[option].value_count == 2);
        assert(option_list->options[option].opening_value == true);
    }
}

static void test_each_option_holds_two_values_and_opens_on(void) {
    assert_each_option_holds_two_values_and_opens_on(option_list_builtin_for(""));
    assert_each_option_holds_two_values_and_opens_on(option_list_builtin_for("10-read"));
}

static void test_the_builtin_layout_rows_are_vibration_then_backlight(void) {
    const OptionList* option_list = option_list_builtin_for("");
    assert(option_list->row_count == 2);
    assert(option_list->shown_row_count == 3);
    assert(option_list->rows[0].kind == OptionListRowKindOption);
    assert(option_list->rows[0].option == OptionVibration);
    assert(option_list->rows[1].kind == OptionListRowKindOption);
    assert(option_list->rows[1].option == OptionBacklight);
}

static void test_a_file_rows_are_layout_vibration_then_backlight(void) {
    const OptionList* option_list = option_list_builtin_for("10-read");
    assert(option_list->row_count == 3);
    assert(option_list->shown_row_count == 3);
    assert(option_list->rows[0].kind == OptionListRowKindLayout);
    assert(option_list->rows[1].kind == OptionListRowKindOption);
    assert(option_list->rows[1].option == OptionVibration);
    assert(option_list->rows[2].kind == OptionListRowKindOption);
    assert(option_list->rows[2].option == OptionBacklight);
}

int main(void) {
    test_run(test_each_option_holds_two_values_and_opens_on);
    test_run(test_the_builtin_layout_rows_are_vibration_then_backlight);
    test_run(test_a_file_rows_are_layout_vibration_then_backlight);
    return 0;
}
