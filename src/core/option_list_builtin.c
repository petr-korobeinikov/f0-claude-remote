#include "option_list_builtin.h"

#include <stdbool.h>

const OptionList option_list_builtin = {
    .options =
        {
            [OptionVibration] = {.value_count = 2, .opening_value = true},
            [OptionBacklight] = {.value_count = 2, .opening_value = true},
        },
    OPTION_LIST_ROWS(OptionVibration, OptionBacklight),
};
