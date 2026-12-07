#pragma once

#include <stddef.h>

#include "layout_folder.h"

typedef struct {
    const char* name;
    const Layout* layout;
} LayoutFolderFakeFile;

LayoutFolder* layout_folder_fake_alloc(const LayoutFolderFakeFile* files, size_t count);

void layout_folder_fake_free(LayoutFolder* layout_folder);

size_t layout_folder_fake_read_count(const LayoutFolder* layout_folder);

const char* layout_folder_fake_read_name(const LayoutFolder* layout_folder, size_t index);
