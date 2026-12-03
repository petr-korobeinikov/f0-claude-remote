#include "feedback.h"
#include "test.h"

static const Action feedback_test_sent[] = {
    ActionEnter,
    ActionArrowUp,
    ActionArrowDown,
    ActionArrowLeft,
    ActionArrowRight,
    ActionEsc,
    ActionEffortHigh,
    ActionEffortMax,
    ActionClear,
};

static const Action feedback_test_rest[] = {
    ActionNone,
    ActionVoiceStart,
    ActionVoiceStop,
    ActionExit,
    ActionGiveUp,
    ActionStartOver,
};

static const KeySequence feedback_test_arrows[] = {
    {{TransportKeyArrowUp}},
    {{TransportKeyArrowDown}},
    {{TransportKeyArrowLeft}},
    {{TransportKeyArrowRight}},
};

static const KeySequence feedback_test_others[] = {
    {{TransportKeyEnter}},
    {{TransportKeyEsc}},
    {{TransportKeyControlX, TransportKeyControlL}},
    {{TransportKeyArrowUp, TransportKeyArrowDown}},
};

static void test_sent_actions_vibrate(void) {
    assert(feedback_vibrates(ActionEnter, true));
    assert(feedback_vibrates(ActionArrowUp, true));
    assert(feedback_vibrates(ActionArrowDown, true));
    assert(feedback_vibrates(ActionArrowLeft, true));
    assert(feedback_vibrates(ActionArrowRight, true));
    assert(feedback_vibrates(ActionEsc, true));
    assert(feedback_vibrates(ActionEffortHigh, true));
    assert(feedback_vibrates(ActionEffortMax, true));
    assert(feedback_vibrates(ActionClear, true));
    assert(feedback_vibrates(ActionVoiceStart, true));
}

static void test_the_rest_stay_silent(void) {
    assert(!feedback_vibrates(ActionNone, true));
    assert(!feedback_vibrates(ActionVoiceStop, true));
    assert(!feedback_vibrates(ActionExit, true));
    assert(!feedback_vibrates(ActionGiveUp, true));
    assert(!feedback_vibrates(ActionStartOver, true));
}

static void test_nothing_vibrates_with_vibration_off(void) {
    assert(!feedback_vibrates(ActionNone, false));
    assert(!feedback_vibrates(ActionEnter, false));
    assert(!feedback_vibrates(ActionArrowUp, false));
    assert(!feedback_vibrates(ActionArrowDown, false));
    assert(!feedback_vibrates(ActionArrowLeft, false));
    assert(!feedback_vibrates(ActionArrowRight, false));
    assert(!feedback_vibrates(ActionEsc, false));
    assert(!feedback_vibrates(ActionEffortHigh, false));
    assert(!feedback_vibrates(ActionEffortMax, false));
    assert(!feedback_vibrates(ActionClear, false));
    assert(!feedback_vibrates(ActionVoiceStart, false));
    assert(!feedback_vibrates(ActionVoiceStop, false));
    assert(!feedback_vibrates(ActionExit, false));
    assert(!feedback_vibrates(ActionGiveUp, false));
    assert(!feedback_vibrates(ActionStartOver, false));
}

static void assert_sent_flash_ms(const KeySequence* sequence, uint32_t ms) {
    for(size_t i = 0; i < sizeof(feedback_test_sent) / sizeof(feedback_test_sent[0]); i++) {
        assert(feedback_flash_ms(feedback_test_sent[i], sequence) == ms);
    }
}

static void test_an_arrow_alone_flashes_for_100_ms(void) {
    for(size_t i = 0; i < sizeof(feedback_test_arrows) / sizeof(feedback_test_arrows[0]); i++) {
        assert_sent_flash_ms(&feedback_test_arrows[i], 100);
    }
}

static void test_other_keys_flash_for_400_ms(void) {
    for(size_t i = 0; i < sizeof(feedback_test_others) / sizeof(feedback_test_others[0]); i++) {
        assert_sent_flash_ms(&feedback_test_others[i], 400);
    }
}

static void test_the_rest_do_not_flash(void) {
    for(size_t i = 0; i < sizeof(feedback_test_rest) / sizeof(feedback_test_rest[0]); i++) {
        assert(feedback_flash_ms(feedback_test_rest[i], &feedback_test_arrows[0]) == 0);
    }
}

static void test_what_flashes_stays_named_for_3_s(void) {
    assert(feedback_sent_ms(ActionEffortHigh) == 3000);
    assert(feedback_sent_ms(ActionEffortMax) == 3000);
    assert(feedback_sent_ms(ActionClear) == 3000);
    assert(feedback_sent_ms(ActionEsc) == 3000);
    assert(feedback_sent_ms(ActionEnter) == 3000);
    assert(feedback_sent_ms(ActionArrowUp) == 3000);
    assert(feedback_sent_ms(ActionArrowDown) == 3000);
    assert(feedback_sent_ms(ActionArrowLeft) == 3000);
    assert(feedback_sent_ms(ActionArrowRight) == 3000);
}

static void test_the_rest_are_not_named(void) {
    assert(feedback_sent_ms(ActionNone) == 0);
    assert(feedback_sent_ms(ActionVoiceStart) == 0);
    assert(feedback_sent_ms(ActionVoiceStop) == 0);
    assert(feedback_sent_ms(ActionExit) == 0);
    assert(feedback_sent_ms(ActionGiveUp) == 0);
    assert(feedback_sent_ms(ActionStartOver) == 0);
}

int main(void) {
    test_run(test_sent_actions_vibrate);
    test_run(test_the_rest_stay_silent);
    test_run(test_nothing_vibrates_with_vibration_off);
    test_run(test_an_arrow_alone_flashes_for_100_ms);
    test_run(test_other_keys_flash_for_400_ms);
    test_run(test_the_rest_do_not_flash);
    test_run(test_what_flashes_stays_named_for_3_s);
    test_run(test_the_rest_are_not_named);
    return 0;
}
