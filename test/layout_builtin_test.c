#include "layout_builtin.h"
#include "test.h"

static void
    assert_keys(KeymapKey key, LayoutGesture gesture, TransportKey first, TransportKey second) {
    const KeySequence* sequence = &layout_builtin.cells[key][gesture].keys;
    assert(sequence->keys[0] == first);
    assert(sequence->keys[1] == second);
}

static void test_taps_are_the_arrows_and_enter(void) {
    assert(layout_builtin.cells[KeymapKeyUp][LayoutGestureTap].action == ActionArrowUp);
    assert(layout_builtin.cells[KeymapKeyDown][LayoutGestureTap].action == ActionArrowDown);
    assert(layout_builtin.cells[KeymapKeyLeft][LayoutGestureTap].action == ActionArrowLeft);
    assert(layout_builtin.cells[KeymapKeyRight][LayoutGestureTap].action == ActionArrowRight);
    assert(layout_builtin.cells[KeymapKeyOk][LayoutGestureTap].action == ActionEnter);
}

static void test_holds_are_the_commands_esc_and_voice(void) {
    assert(layout_builtin.cells[KeymapKeyUp][LayoutGestureHold].action == ActionEffortHigh);
    assert(layout_builtin.cells[KeymapKeyDown][LayoutGestureHold].action == ActionEffortMax);
    assert(layout_builtin.cells[KeymapKeyLeft][LayoutGestureHold].action == ActionClear);
    assert(layout_builtin.cells[KeymapKeyRight][LayoutGestureHold].action == ActionEsc);
    assert(layout_builtin.cells[KeymapKeyOk][LayoutGestureHold].action == ActionVoiceStart);
}

static void test_taps_send_one_key(void) {
    assert_keys(KeymapKeyUp, LayoutGestureTap, TransportKeyArrowUp, TransportKeyNone);
    assert_keys(KeymapKeyDown, LayoutGestureTap, TransportKeyArrowDown, TransportKeyNone);
    assert_keys(KeymapKeyLeft, LayoutGestureTap, TransportKeyArrowLeft, TransportKeyNone);
    assert_keys(KeymapKeyRight, LayoutGestureTap, TransportKeyArrowRight, TransportKeyNone);
    assert_keys(KeymapKeyOk, LayoutGestureTap, TransportKeyEnter, TransportKeyNone);
}

static void test_holds_send_their_keys(void) {
    assert_keys(KeymapKeyUp, LayoutGestureHold, TransportKeyControlX, TransportKeyControlF);
    assert_keys(KeymapKeyDown, LayoutGestureHold, TransportKeyControlX, TransportKeyControlX);
    assert_keys(KeymapKeyLeft, LayoutGestureHold, TransportKeyControlX, TransportKeyControlL);
    assert_keys(KeymapKeyRight, LayoutGestureHold, TransportKeyEsc, TransportKeyNone);
    assert_keys(KeymapKeyOk, LayoutGestureHold, TransportKeyNone, TransportKeyNone);
}

static void test_back_gets_nothing(void) {
    assert(layout_builtin.cells[KeymapKeyBack][LayoutGestureTap].action == ActionNone);
    assert(layout_builtin.cells[KeymapKeyBack][LayoutGestureHold].action == ActionNone);
    assert_keys(KeymapKeyBack, LayoutGestureTap, TransportKeyNone, TransportKeyNone);
    assert_keys(KeymapKeyBack, LayoutGestureHold, TransportKeyNone, TransportKeyNone);
}

int main(void) {
    test_run(test_taps_are_the_arrows_and_enter);
    test_run(test_holds_are_the_commands_esc_and_voice);
    test_run(test_taps_send_one_key);
    test_run(test_holds_send_their_keys);
    test_run(test_back_gets_nothing);
    return 0;
}
