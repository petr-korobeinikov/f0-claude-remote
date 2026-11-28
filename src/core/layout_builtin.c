#include "layout_builtin.h"

const Layout layout_builtin = {
    .actions =
        {
            [KeymapKeyUp] =
                {[LayoutGestureTap] = ActionArrowUp, [LayoutGestureHold] = ActionEffortHigh},
            [KeymapKeyDown] =
                {[LayoutGestureTap] = ActionArrowDown, [LayoutGestureHold] = ActionEffortMax},
            [KeymapKeyLeft] =
                {[LayoutGestureTap] = ActionArrowLeft, [LayoutGestureHold] = ActionClear},
            [KeymapKeyRight] =
                {[LayoutGestureTap] = ActionArrowRight, [LayoutGestureHold] = ActionEsc},
            [KeymapKeyOk] =
                {[LayoutGestureTap] = ActionEnter, [LayoutGestureHold] = ActionVoiceStart},
        },
};
