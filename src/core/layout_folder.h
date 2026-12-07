#pragma once

#include "layout.h"

/* The card holds a name of 255 bytes at most (ffconf.h:118), and its end takes one more. */
#define LAYOUT_FOLDER_NAME_SIZE 256

typedef struct LayoutFolder LayoutFolder;

void layout_folder_open(LayoutFolder* layout_folder);

void layout_folder_close(LayoutFolder* layout_folder);

/* The name lives until the next call; NULL after the last. */
const char* layout_folder_next(LayoutFolder* layout_folder);

/* NULL for a file rejected. The layout lives until the next read. */
const Layout* layout_folder_read(LayoutFolder* layout_folder, const char* name);
