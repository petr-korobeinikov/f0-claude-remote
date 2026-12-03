#include "feedback.h"

bool feedback_vibrates(Action action, bool vibration) {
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
    case ActionVoiceStart:
        return vibration;
    case ActionNone:
    case ActionVoiceStop:
    case ActionExit:
    case ActionGiveUp:
    case ActionStartOver:
        break;
    }
    return false;
}

/* The label names what flashed, so one list holds both. */
static bool feedback_flashes(Action action) {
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
        return true;
    case ActionNone:
    case ActionVoiceStart:
    case ActionVoiceStop:
    case ActionExit:
    case ActionGiveUp:
    case ActionStartOver:
        break;
    }
    return false;
}

static bool feedback_arrow_alone(const KeySequence* sequence) {
    TransportKey key = sequence->keys[0];
    bool arrow = key == TransportKeyArrowUp || key == TransportKeyArrowDown ||
                 key == TransportKeyArrowLeft || key == TransportKeyArrowRight;
    return arrow && sequence->keys[1] == TransportKeyNone;
}

/* Arrows come in series, and a flash longer than the gap between taps would merge them. */
uint32_t feedback_flash_ms(Action action, const KeySequence* sequence) {
    if(!feedback_flashes(action)) {
        return 0;
    }
    return feedback_arrow_alone(sequence) ? 100 : 400;
}

uint32_t feedback_sent_ms(Action action) {
    return feedback_flashes(action) ? 3000 : 0;
}
