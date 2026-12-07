#pragma once

#include "layout.h"
#include "layout_folder_name.h"

typedef struct LayoutFolder LayoutFolder;

void layout_folder_open(LayoutFolder* layout_folder);

void layout_folder_close(LayoutFolder* layout_folder);

/* The name lives until the next call; NULL after the last. */
const char* layout_folder_next(LayoutFolder* layout_folder);

/* NULL for a file rejected. The layout lives until the next read. */
const Layout* layout_folder_read(LayoutFolder* layout_folder, const char* name);
