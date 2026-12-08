#pragma once

#include "action.h"
#include "layout.h"
#include "layout_folder.h"
#include "layout_notice.h"

typedef struct LayoutChoice LayoutChoice;

LayoutChoice* layout_choice_alloc(LayoutFolder* layout_folder);

void layout_choice_free(LayoutChoice* layout_choice);

const Layout*
    layout_choice_first(LayoutChoice* layout_choice, const Layout* fallback, LayoutNotice* notice);

/* NULL where no file but the one in use gives a layout, and for an action that does not ask. */
const Layout* layout_choice_next(LayoutChoice* layout_choice, Action action);
