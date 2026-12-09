#pragma once

#include <stddef.h>

#include "option.h"

typedef struct {
    size_t value_count;
    size_t opening_value;
} OptionListEntry;

typedef enum {
    OptionListRowKindOption,
    OptionListRowKindLayout,
    OptionListRowKindMAX,
} OptionListRowKind;

/* The option is read on an option's row alone. */
typedef struct {
    OptionListRowKind kind;
    Option option;
} OptionListRow;

typedef struct {
    OptionListEntry options[OptionMAX];
    const OptionListRow* rows;
    size_t row_count;
    size_t shown_row_count;
} OptionList;

/* As KEY_SEQUENCE, a macro, so a constant initializer counts the rows it names. */
#define OPTION_LIST_ROWS(...)                     \
    .rows = (const OptionListRow[]){__VA_ARGS__}, \
    .row_count = sizeof((const OptionListRow[]){__VA_ARGS__}) / sizeof(OptionListRow)
