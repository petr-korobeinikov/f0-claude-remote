#include <stdbool.h>

#include "option_choice.h"
#include "test.h"

static const OptionList option_choice_test_option_list = {
    .options =
        (const OptionListEntry[OptionMAX]){
            [OptionVibration] = {.value_count = 2, .opening_value = true},
            [OptionBacklight] = {.value_count = 2, .opening_value = true},
            [OptionUnassigned] = {.value_count = 2, .opening_value = true},
        },
    OPTION_LIST_ROWS({.option = OptionVibration}, {.option = OptionBacklight}),
    .shown_row_count = 3,
};

static const OptionList option_choice_test_long_option_list = {
    .options =
        (const OptionListEntry[OptionMAX]){
            [OptionVibration] = {.value_count = 3, .opening_value = 0},
            [OptionBacklight] = {.value_count = 4, .opening_value = 2},
        },
    OPTION_LIST_ROWS(
        {.option = OptionVibration},
        {.option = OptionVibration},
        {.option = OptionBacklight},
        {.option = OptionBacklight}),
    .shown_row_count = 3,
};

static const OptionList option_choice_test_layout_option_list = {
    .options =
        (const OptionListEntry[OptionMAX]){
            [OptionVibration] = {.value_count = 2, .opening_value = true},
            [OptionBacklight] = {.value_count = 2, .opening_value = true},
        },
    OPTION_LIST_ROWS(
        {.kind = OptionListRowKindLayout},
        {.option = OptionVibration},
        {.option = OptionBacklight}),
    .shown_row_count = 3,
};

static void test_fresh_choice_has_every_option_on(void) {
    OptionChoice* option_choice = option_choice_alloc(&option_choice_test_option_list);

    for(Option option = OptionVibration; option < OptionMAX; option++) {
        assert(option_choice_value(option_choice, option));
    }

    option_choice_free(option_choice);
}

static void test_fresh_choice_has_the_cursor_on_vibration(void) {
    OptionChoice* option_choice = option_choice_alloc(&option_choice_test_option_list);
    assert(option_choice_cursor(option_choice) == 0);
    option_choice_free(option_choice);
}

static void test_fresh_choice_opens_each_option_as_its_list_does(void) {
    OptionChoice* option_choice = option_choice_alloc(&option_choice_test_long_option_list);
    assert(option_choice_value(option_choice, OptionVibration) == 0);
    assert(option_choice_value(option_choice, OptionBacklight) == 2);
    option_choice_free(option_choice);
}

static void test_choice_answers_its_option_list(void) {
    OptionChoice* option_choice = option_choice_alloc(&option_choice_test_option_list);
    OptionChoice* long_list = option_choice_alloc(&option_choice_test_long_option_list);
    assert(option_choice_list(option_choice) == &option_choice_test_option_list);
    assert(option_choice_cursor(option_choice) == 0);
    assert(option_choice_list(long_list) == &option_choice_test_long_option_list);
    assert(option_choice_cursor(long_list) == 0);
    option_choice_free(long_list);
    option_choice_free(option_choice);
}

static void test_choice_takes_each_saved_option(void) {
    for(Option option = OptionVibration; option < OptionMAX; option++) {
        OptionChoice* option_choice = option_choice_alloc(&option_choice_test_option_list);
        option_choice_set_value(option_choice, option, false);

        for(Option other = OptionVibration; other < OptionMAX; other++) {
            assert(option_choice_value(option_choice, other) == (other != option));
        }

        option_choice_set_value(option_choice, option, true);

        for(Option other = OptionVibration; other < OptionMAX; other++) {
            assert(option_choice_value(option_choice, other));
        }

        assert(option_choice_cursor(option_choice) == 0);
        option_choice_free(option_choice);
    }
}

static void test_choice_takes_a_saved_value_past_two(void) {
    OptionChoice* option_choice = option_choice_alloc(&option_choice_test_long_option_list);
    option_choice_set_value(option_choice, OptionBacklight, 3);
    assert(option_choice_value(option_choice, OptionBacklight) == 3);
    option_choice_free(option_choice);
}

static void assert_side_taps_step_the_option(KeymapKey key, const size_t* values, size_t count) {
    OptionChoice* option_choice = option_choice_alloc(&option_choice_test_long_option_list);

    for(size_t k = 0; k < count; k++) {
        assert(option_choice_tap(option_choice, key) == ActionNone);
        assert(option_choice_value(option_choice, OptionVibration) == values[k]);
        assert(option_choice_value(option_choice, OptionBacklight) == 2);
        assert(option_choice_cursor(option_choice) == 0);
    }

    option_choice_free(option_choice);
}

static void test_right_tap_steps_round_the_option_values(void) {
    const size_t values[] = {1, 2, 0};
    assert_side_taps_step_the_option(KeymapKeyRight, values, sizeof(values) / sizeof(values[0]));
}

static void test_left_tap_steps_round_the_option_values_back(void) {
    const size_t values[] = {2, 1, 0};
    assert_side_taps_step_the_option(KeymapKeyLeft, values, sizeof(values) / sizeof(values[0]));
}

static void test_side_tap_steps_the_option_its_row_names(void) {
    OptionChoice* option_choice = option_choice_alloc(&option_choice_test_long_option_list);
    option_choice_tap(option_choice, KeymapKeyDown);
    assert(option_choice_tap(option_choice, KeymapKeyRight) == ActionNone);
    assert(option_choice_value(option_choice, OptionVibration) == 1);
    assert(option_choice_value(option_choice, OptionBacklight) == 2);
    option_choice_free(option_choice);
}

static void test_side_tap_on_the_layout_row_answers_its_step(void) {
    OptionChoice* option_choice = option_choice_alloc(&option_choice_test_layout_option_list);
    assert(option_choice_tap(option_choice, KeymapKeyRight) == ActionNextLayout);
    assert(option_choice_tap(option_choice, KeymapKeyLeft) == ActionPreviousLayout);
    assert(option_choice_value(option_choice, OptionVibration));
    assert(option_choice_value(option_choice, OptionBacklight));
    assert(option_choice_cursor(option_choice) == 0);
    option_choice_free(option_choice);
}

static void test_up_or_down_tap_steps_round_the_rows(void) {
    OptionChoice* option_choice = option_choice_alloc(&option_choice_test_long_option_list);
    const KeymapKey keys[] = {
        KeymapKeyDown,
        KeymapKeyDown,
        KeymapKeyDown,
        KeymapKeyDown,
        KeymapKeyUp,
        KeymapKeyUp,
        KeymapKeyUp,
        KeymapKeyUp,
    };
    const size_t rows[] = {1, 2, 3, 0, 3, 2, 1, 0};

    for(size_t k = 0; k < sizeof(keys) / sizeof(keys[0]); k++) {
        assert(option_choice_tap(option_choice, keys[k]) == ActionNone);
        assert(option_choice_cursor(option_choice) == rows[k]);
        assert(option_choice_value(option_choice, OptionVibration) == 0);
        assert(option_choice_value(option_choice, OptionBacklight) == 2);
    }

    option_choice_free(option_choice);
}

static void test_the_rows_shown_follow_the_cursor(void) {
    const KeymapKey keys[] = {
        KeymapKeyDown,
        KeymapKeyDown,
        KeymapKeyDown,
        KeymapKeyDown,
        KeymapKeyUp,
        KeymapKeyUp,
        KeymapKeyUp,
        KeymapKeyUp,
    };
    const size_t long_list_first_shown_rows[] = {0, 0, 1, 0, 1, 1, 1, 0};
    OptionChoice* option_choice = option_choice_alloc(&option_choice_test_long_option_list);
    assert(option_choice_first_shown_row(option_choice) == 0);

    for(size_t k = 0; k < sizeof(keys) / sizeof(keys[0]); k++) {
        assert(option_choice_tap(option_choice, keys[k]) == ActionNone);
        assert(option_choice_first_shown_row(option_choice) == long_list_first_shown_rows[k]);
    }

    option_choice_free(option_choice);

    const KeymapKey short_list_keys[] = {KeymapKeyDown, KeymapKeyDown, KeymapKeyUp, KeymapKeyUp};

    option_choice = option_choice_alloc(&option_choice_test_option_list);

    for(size_t k = 0; k < sizeof(short_list_keys) / sizeof(short_list_keys[0]); k++) {
        assert(option_choice_tap(option_choice, short_list_keys[k]) == ActionNone);
        assert(option_choice_first_shown_row(option_choice) == 0);
    }

    option_choice_free(option_choice);
}

int main(void) {
    test_run(test_fresh_choice_has_every_option_on);
    test_run(test_fresh_choice_has_the_cursor_on_vibration);
    test_run(test_fresh_choice_opens_each_option_as_its_list_does);
    test_run(test_choice_answers_its_option_list);
    test_run(test_choice_takes_each_saved_option);
    test_run(test_choice_takes_a_saved_value_past_two);
    test_run(test_right_tap_steps_round_the_option_values);
    test_run(test_left_tap_steps_round_the_option_values_back);
    test_run(test_side_tap_steps_the_option_its_row_names);
    test_run(test_side_tap_on_the_layout_row_answers_its_step);
    test_run(test_up_or_down_tap_steps_round_the_rows);
    test_run(test_the_rows_shown_follow_the_cursor);

    return 0;
}
