#pragma once

#include "action.h"
#include "key_sequence.h"
#include "keymap_key.h"

typedef enum {
    LayoutGestureTap,
    LayoutGestureHold,
    LayoutGestureMAX,
} LayoutGesture;

typedef struct {
    Action action;
    KeySequence keys;
} LayoutCell;

typedef struct {
    LayoutCell cells[KeymapKeyMAX][LayoutGestureMAX];
} Layout;
