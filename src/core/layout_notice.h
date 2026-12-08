#pragma once

#include "layout_folder_name.h"
#include "layout_rejection.h"

/* An empty name tells of no file. */
typedef struct {
    char file[LAYOUT_FOLDER_NAME_SIZE];
    LayoutRejection rejection;
} LayoutNotice;
