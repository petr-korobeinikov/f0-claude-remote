#include "deed.h"

Deed deed_earned(Action action, bool clears) {
    switch(action) {
    case ActionVoiceStart:
        return DeedDictation;
    case ActionEnter:
    case ActionArrowUp:
    case ActionArrowDown:
    case ActionArrowLeft:
    case ActionArrowRight:
    case ActionEsc:
    case ActionEffortHigh:
    case ActionEffortMax:
    case ActionClear:
        return clears ? DeedClear : DeedNone;
    case ActionNone:
    case ActionVoiceStop:
    case ActionExit:
    case ActionGiveUp:
    case ActionStartOver:
        break;
    }
    return DeedNone;
}
