#pragma once

#include "action.h"
#include "key_sequence.h"
#include "keymap_key.h"

typedef enum {
    LayoutGestureTap,
    LayoutGestureHold,
    LayoutGestureMAX,
} LayoutGesture;

typedef enum {
    LayoutMarkNone,
    LayoutMarkArrowUp,
    LayoutMarkArrowDown,
    LayoutMarkArrowLeft,
    LayoutMarkArrowRight,
    LayoutMarkEnter,
    LayoutMarkCommand,
    LayoutMarkVoice,
} LayoutMark;

typedef struct {
    LayoutMark mark;
    const char* text;
} LayoutLabel;

typedef struct {
    Action action;
    KeySequence keys;
    LayoutLabel label;
} LayoutCell;

typedef struct {
    LayoutCell cells[KeymapKeyMAX][LayoutGestureMAX];
} Layout;
