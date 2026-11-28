#include "layout_builtin.h"
#include "test.h"

static void test_taps_are_the_arrows_and_enter(void) {
    assert(layout_builtin.actions[KeymapKeyUp][LayoutGestureTap] == ActionArrowUp);
    assert(layout_builtin.actions[KeymapKeyDown][LayoutGestureTap] == ActionArrowDown);
    assert(layout_builtin.actions[KeymapKeyLeft][LayoutGestureTap] == ActionArrowLeft);
    assert(layout_builtin.actions[KeymapKeyRight][LayoutGestureTap] == ActionArrowRight);
    assert(layout_builtin.actions[KeymapKeyOk][LayoutGestureTap] == ActionEnter);
}

static void test_holds_are_the_commands_esc_and_voice(void) {
    assert(layout_builtin.actions[KeymapKeyUp][LayoutGestureHold] == ActionEffortHigh);
    assert(layout_builtin.actions[KeymapKeyDown][LayoutGestureHold] == ActionEffortMax);
    assert(layout_builtin.actions[KeymapKeyLeft][LayoutGestureHold] == ActionClear);
    assert(layout_builtin.actions[KeymapKeyRight][LayoutGestureHold] == ActionEsc);
    assert(layout_builtin.actions[KeymapKeyOk][LayoutGestureHold] == ActionVoiceStart);
}

static void test_back_gets_nothing(void) {
    assert(layout_builtin.actions[KeymapKeyBack][LayoutGestureTap] == ActionNone);
    assert(layout_builtin.actions[KeymapKeyBack][LayoutGestureHold] == ActionNone);
}

int main(void) {
    test_run(test_taps_are_the_arrows_and_enter);
    test_run(test_holds_are_the_commands_esc_and_voice);
    test_run(test_back_gets_nothing);
    return 0;
}
