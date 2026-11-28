#pragma once

#include "action.h"
#include "keymap_key.h"

typedef enum {
    LayoutGestureTap,
    LayoutGestureHold,
    LayoutGestureMAX,
} LayoutGesture;

typedef struct {
    Action actions[KeymapKeyMAX][LayoutGestureMAX];
} Layout;
