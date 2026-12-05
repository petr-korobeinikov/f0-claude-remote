#pragma once

#include <stddef.h>

typedef enum {
    LayoutSourceReadValue,
    LayoutSourceReadOther,
    LayoutSourceReadEnd,
} LayoutSourceRead;

typedef struct LayoutSource LayoutSource;

size_t layout_source_size(const LayoutSource* source);

/* Takes the next field where its key is `key` and leaves it otherwise. The value lives until the
 * next read. */
LayoutSourceRead layout_source_read(LayoutSource* source, const char* key, const char** value);
