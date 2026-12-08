#pragma once

#include <stddef.h>

#include "option.h"

typedef struct {
    size_t value_count;
    size_t opening_value;
} OptionListEntry;

typedef struct {
    OptionListEntry options[OptionMAX];
    const Option* rows;
    size_t row_count;
} OptionList;

/* As KEY_SEQUENCE, a macro, so a constant initializer counts the rows it names. */
#define OPTION_LIST_ROWS(...)              \
    .rows = (const Option[]){__VA_ARGS__}, \
    .row_count = sizeof((const Option[]){__VA_ARGS__}) / sizeof(Option)
