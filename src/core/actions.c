#include "actions.h"

#include <stddef.h>

/* docs/guide/claude-code-setup.md binds Ctrl+Q to `voice:pushToTalk`: a Ctrl letter stays a
 * control code under any keyboard layout, where an Option chord arrives as a character no binding
 * matches. */
static const TransportKey actions_voice_key = TransportKeyControlQ;

static void actions_tap(Transport* transport, const KeySequence* sequence) {
    for(size_t i = 0; i < KEY_SEQUENCE_KEYS && sequence->keys[i] != TransportKeyNone; i++) {
        transport_press(transport, sequence->keys[i]);
        transport_release(transport, sequence->keys[i]);
    }
}

void actions_perform(Transport* transport, Action action, const KeySequence* sequence) {
    switch(action) {
    case ActionEnter:
    case ActionArrowUp:
    case ActionArrowDown:
    case ActionArrowLeft:
    case ActionArrowRight:
    case ActionEsc:
    case ActionEffortHigh:
    case ActionEffortMax:
    case ActionClear:
        actions_tap(transport, sequence);
        break;
    case ActionVoiceStart:
        transport_press(transport, actions_voice_key);
        break;
    case ActionVoiceStop:
        transport_release(transport, actions_voice_key);
        break;
    case ActionGiveUp:
        transport_withdraw(transport);
        break;
    case ActionStartOver:
        transport_offer(transport);
        break;
    case ActionNone:
    case ActionExit:
        break;
    }
}
