#include "layout_builtin.h"

/* docs/guide/claude-code-setup.md binds the Ctrl+X chords on the Mac to `command:` lines, as typed
 * text would come out garbled under a non-Latin keyboard layout, and its Enter would send the
 * draft. Effort max's chord must not end in Ctrl+Q, which starts a recording even as a chord's
 * second key. */
const Layout layout_builtin = {
    .cells =
        {
            [KeymapKeyUp] =
                {
                    [LayoutGestureTap] = {.action = ActionArrowUp, .keys = {{TransportKeyArrowUp}}},
                    [LayoutGestureHold] =
                        {.action = ActionEffortHigh,
                         .keys = {{TransportKeyControlX, TransportKeyControlF}}},
                },
            [KeymapKeyDown] =
                {
                    [LayoutGestureTap] =
                        {.action = ActionArrowDown, .keys = {{TransportKeyArrowDown}}},
                    [LayoutGestureHold] =
                        {.action = ActionEffortMax,
                         .keys = {{TransportKeyControlX, TransportKeyControlX}}},
                },
            [KeymapKeyLeft] =
                {
                    [LayoutGestureTap] =
                        {.action = ActionArrowLeft, .keys = {{TransportKeyArrowLeft}}},
                    [LayoutGestureHold] =
                        {.action = ActionClear,
                         .keys = {{TransportKeyControlX, TransportKeyControlL}}},
                },
            [KeymapKeyRight] =
                {
                    [LayoutGestureTap] =
                        {.action = ActionArrowRight, .keys = {{TransportKeyArrowRight}}},
                    [LayoutGestureHold] = {.action = ActionEsc, .keys = {{TransportKeyEsc}}},
                },
            [KeymapKeyOk] =
                {
                    [LayoutGestureTap] = {.action = ActionEnter, .keys = {{TransportKeyEnter}}},
                    [LayoutGestureHold] = {.action = ActionVoiceStart},
                },
        },
};
