#pragma once

#include "layout.h"
#include "layout_folder.h"
#include "layout_notice.h"

const Layout*
    layout_choice_first(LayoutFolder* layout_folder, const Layout* fallback, LayoutNotice* notice);
