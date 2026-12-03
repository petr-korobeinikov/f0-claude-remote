#include "layout_builtin.h"

#include <stddef.h>

/* docs/guide/claude-code-setup.md binds the Ctrl+X chords on the Mac to `command:` lines, as typed
 * text would come out garbled under a non-Latin keyboard layout, and its Enter would send the
 * draft. Effort max's chord must not end in Ctrl+Q, which starts a recording even as a chord's
 * second key. */
const Layout layout_builtin = {
    .cells =
        {
            [KeymapKeyUp] =
                {
                    [LayoutGestureTap] =
                        {.action = ActionSend,
                         .keys = {{TransportKeyArrowUp}},
                         .label = {LayoutMarkArrowUp, NULL}},
                    [LayoutGestureHold] =
                        {.action = ActionSend,
                         .keys = {{TransportKeyControlX, TransportKeyControlF}},
                         .label = {LayoutMarkCommand, "effort high"}},
                },
            [KeymapKeyDown] =
                {
                    [LayoutGestureTap] =
                        {.action = ActionSend,
                         .keys = {{TransportKeyArrowDown}},
                         .label = {LayoutMarkArrowDown, NULL}},
                    [LayoutGestureHold] =
                        {.action = ActionSend,
                         .keys = {{TransportKeyControlX, TransportKeyControlX}},
                         .label = {LayoutMarkCommand, "effort max"}},
                },
            [KeymapKeyLeft] =
                {
                    [LayoutGestureTap] =
                        {.action = ActionSend,
                         .keys = {{TransportKeyArrowLeft}},
                         .label = {LayoutMarkArrowLeft, NULL}},
                    [LayoutGestureHold] =
                        {.action = ActionSend,
                         .keys = {{TransportKeyControlX, TransportKeyControlL}},
                         .label = {LayoutMarkCommand, "clear"},
                         .clears = true},
                },
            [KeymapKeyRight] =
                {
                    [LayoutGestureTap] =
                        {.action = ActionSend,
                         .keys = {{TransportKeyArrowRight}},
                         .label = {LayoutMarkArrowRight, NULL}},
                    [LayoutGestureHold] =
                        {.action = ActionSend,
                         .keys = {{TransportKeyEsc}},
                         .label = {LayoutMarkNone, "Esc"}},
                },
            [KeymapKeyOk] =
                {
                    [LayoutGestureTap] =
                        {.action = ActionSend,
                         .keys = {{TransportKeyEnter}},
                         .label = {LayoutMarkEnter, NULL}},
                    [LayoutGestureHold] =
                        {.action = ActionVoiceStart, .label = {LayoutMarkVoice, NULL}},
                },
        },
};
