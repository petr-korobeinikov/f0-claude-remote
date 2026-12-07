#pragma once

#include "layout_folder_name.h"

/* An empty name tells of no file. */
typedef struct {
    char file[LAYOUT_FOLDER_NAME_SIZE];
} LayoutNotice;
