#include "option_list_builtin.h"

#include <stdbool.h>

#include "unassigned_look.h"

static const OptionList option_list_builtin_layout = {
    .options =
        {
            [OptionVibration] = {.value_count = 2, .opening_value = true},
            [OptionBacklight] = {.value_count = 2, .opening_value = true},
            [OptionUnassigned] =
                {.value_count = UnassignedLookMAX, .opening_value = UnassignedLookDots},
        },
    OPTION_LIST_ROWS({.option = OptionVibration}, {.option = OptionBacklight}),
    .shown_row_count = 3,
};

static const OptionList option_list_builtin_file = {
    .options =
        {
            [OptionVibration] = {.value_count = 2, .opening_value = true},
            [OptionBacklight] = {.value_count = 2, .opening_value = true},
            [OptionUnassigned] =
                {.value_count = UnassignedLookMAX, .opening_value = UnassignedLookDots},
        },
    OPTION_LIST_ROWS(
        {.kind = OptionListRowKindLayout},
        {.option = OptionUnassigned},
        {.option = OptionVibration},
        {.option = OptionBacklight}),
    .shown_row_count = 3,
};

const OptionList* option_list_builtin_for(const char* layout_file) {
    return layout_file[0] == '\0' ? &option_list_builtin_layout : &option_list_builtin_file;
}
