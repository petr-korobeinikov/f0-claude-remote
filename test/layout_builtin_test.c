#include <string.h>

#include "layout_builtin.h"
#include "test.h"

static void
    assert_keys(KeymapKey key, LayoutGesture gesture, TransportKey first, TransportKey second) {
    const KeySequence* sequence = &layout_builtin.cells[key][gesture].keys;
    assert(sequence->keys[0] == first);
    assert(sequence->keys[1] == second);
}

static void assert_label(KeymapKey key, LayoutGesture gesture, LayoutMark mark, const char* text) {
    const LayoutLabel* label = &layout_builtin.cells[key][gesture].label;
    assert(label->mark == mark);
    if(text == NULL) {
        assert(label->text == NULL);
    } else {
        assert(label->text != NULL && strcmp(label->text, text) == 0);
    }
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

static void test_taps_show_a_mark_alone(void) {
    assert_label(KeymapKeyUp, LayoutGestureTap, LayoutMarkArrowUp, NULL);
    assert_label(KeymapKeyDown, LayoutGestureTap, LayoutMarkArrowDown, NULL);
    assert_label(KeymapKeyLeft, LayoutGestureTap, LayoutMarkArrowLeft, NULL);
    assert_label(KeymapKeyRight, LayoutGestureTap, LayoutMarkArrowRight, NULL);
    assert_label(KeymapKeyOk, LayoutGestureTap, LayoutMarkEnter, NULL);
}

static void test_holds_show_their_labels(void) {
    assert_label(KeymapKeyUp, LayoutGestureHold, LayoutMarkCommand, "effort high");
    assert_label(KeymapKeyDown, LayoutGestureHold, LayoutMarkCommand, "effort max");
    assert_label(KeymapKeyLeft, LayoutGestureHold, LayoutMarkCommand, "clear");
    assert_label(KeymapKeyRight, LayoutGestureHold, LayoutMarkNone, "Esc");
    assert_label(KeymapKeyOk, LayoutGestureHold, LayoutMarkVoice, NULL);
}

static void test_back_gets_nothing(void) {
    assert(layout_builtin.cells[KeymapKeyBack][LayoutGestureTap].action == ActionNone);
    assert(layout_builtin.cells[KeymapKeyBack][LayoutGestureHold].action == ActionNone);
    assert_keys(KeymapKeyBack, LayoutGestureTap, TransportKeyNone, TransportKeyNone);
    assert_keys(KeymapKeyBack, LayoutGestureHold, TransportKeyNone, TransportKeyNone);
    assert_label(KeymapKeyBack, LayoutGestureTap, LayoutMarkNone, NULL);
    assert_label(KeymapKeyBack, LayoutGestureHold, LayoutMarkNone, NULL);
}

static void test_left_hold_alone_clears(void) {
    for(KeymapKey key = KeymapKeyUp; key < KeymapKeyMAX; key++) {
        for(LayoutGesture gesture = LayoutGestureTap; gesture < LayoutGestureMAX; gesture++) {
            assert(
                layout_builtin.cells[key][gesture].clears ==
                (key == KeymapKeyLeft && gesture == LayoutGestureHold));
        }
    }
}

int main(void) {
    test_run(test_taps_are_the_arrows_and_enter);
    test_run(test_holds_are_the_commands_esc_and_voice);
    test_run(test_taps_send_one_key);
    test_run(test_holds_send_their_keys);
    test_run(test_taps_show_a_mark_alone);
    test_run(test_holds_show_their_labels);
    test_run(test_back_gets_nothing);
    test_run(test_left_hold_alone_clears);
    return 0;
}
