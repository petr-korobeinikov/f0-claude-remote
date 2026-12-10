#include "feedback.h"
#include "test.h"

static const Layout feedback_test_layout = {.name = "Next"};

static const Action feedback_test_rest[] = {
    ActionNone,
    ActionVoiceStart,
    ActionVoiceStop,
    ActionExit,
    ActionGiveUp,
    ActionStartOver,
    ActionNextLayout,
    ActionPreviousLayout,
};

static const KeySequence feedback_test_arrows[] = {
    KEY_SEQUENCE(TransportKeyArrowUp),
    KEY_SEQUENCE(TransportKeyArrowDown),
    KEY_SEQUENCE(TransportKeyArrowLeft),
    KEY_SEQUENCE(TransportKeyArrowRight),
};

static const KeySequence feedback_test_pages[] = {
    KEY_SEQUENCE(TransportKeyPageUp),
    KEY_SEQUENCE(TransportKeyPageDown),
};

static const KeySequence feedback_test_others[] = {
    KEY_SEQUENCE(TransportKeyEnter),
    KEY_SEQUENCE(TransportKeyEsc),
    KEY_SEQUENCE(TransportKeyTab),
    KEY_SEQUENCE(TransportKeySpace),
    KEY_SEQUENCE(TransportKeyBackspace),
    KEY_SEQUENCE(TransportKeyDelete),
    KEY_SEQUENCE(TransportKeyHome),
    KEY_SEQUENCE(TransportKeyEnd),
    KEY_SEQUENCE(TransportKeyControlX, TransportKeyControlL),
    KEY_SEQUENCE(TransportKeyArrowUp, TransportKeyArrowDown),
    KEY_SEQUENCE(TransportKeyPageUp, TransportKeyPageDown),
    {0},
};

static void test_a_sent_action_and_voice_start_vibrate(void) {
    assert(feedback_vibrates(ActionSend, true));
    assert(feedback_vibrates(ActionVoiceStart, true));
}

static void test_the_rest_stay_silent(void) {
    assert(!feedback_vibrates(ActionNone, true));
    assert(!feedback_vibrates(ActionVoiceStop, true));
    assert(!feedback_vibrates(ActionExit, true));
    assert(!feedback_vibrates(ActionGiveUp, true));
    assert(!feedback_vibrates(ActionStartOver, true));
    assert(!feedback_vibrates(ActionNextLayout, true));
    assert(!feedback_vibrates(ActionPreviousLayout, true));
}

static void test_nothing_vibrates_with_vibration_off(void) {
    assert(!feedback_vibrates(ActionNone, false));
    assert(!feedback_vibrates(ActionSend, false));
    assert(!feedback_vibrates(ActionVoiceStart, false));
    assert(!feedback_vibrates(ActionVoiceStop, false));
    assert(!feedback_vibrates(ActionExit, false));
    assert(!feedback_vibrates(ActionGiveUp, false));
    assert(!feedback_vibrates(ActionStartOver, false));
    assert(!feedback_vibrates(ActionNextLayout, false));
    assert(!feedback_vibrates(ActionPreviousLayout, false));
}

static void assert_sent_flash_ms(const KeySequence* sequence, uint32_t ms) {
    assert(feedback_flash_ms(ActionSend, sequence) == ms);
}

static void test_an_arrow_alone_flashes_for_100_ms(void) {
    for(size_t i = 0; i < sizeof(feedback_test_arrows) / sizeof(feedback_test_arrows[0]); i++) {
        assert_sent_flash_ms(&feedback_test_arrows[i], 100);
    }
}

static void test_a_page_key_alone_flashes_for_100_ms(void) {
    for(size_t i = 0; i < sizeof(feedback_test_pages) / sizeof(feedback_test_pages[0]); i++) {
        assert_sent_flash_ms(&feedback_test_pages[i], 100);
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
    assert(feedback_sent_ms(ActionSend) == 3000);
}

static void test_the_rest_are_not_named(void) {
    assert(feedback_sent_ms(ActionNone) == 0);
    assert(feedback_sent_ms(ActionVoiceStart) == 0);
    assert(feedback_sent_ms(ActionVoiceStop) == 0);
    assert(feedback_sent_ms(ActionExit) == 0);
    assert(feedback_sent_ms(ActionGiveUp) == 0);
    assert(feedback_sent_ms(ActionStartOver) == 0);
    assert(feedback_sent_ms(ActionNextLayout) == 0);
    assert(feedback_sent_ms(ActionPreviousLayout) == 0);
}

static void test_no_next_layout_is_said_for_3_s(void) {
    assert(feedback_no_next_layout_ms(ActionNextLayout, NULL) == 3000);
    assert(feedback_no_next_layout_ms(ActionPreviousLayout, NULL) == 3000);
}

static void test_a_move_says_nothing(void) {
    assert(feedback_no_next_layout_ms(ActionNextLayout, &feedback_test_layout) == 0);
    assert(feedback_no_next_layout_ms(ActionPreviousLayout, &feedback_test_layout) == 0);
}

static void test_the_rest_never_say_it(void) {
    assert(feedback_no_next_layout_ms(ActionSend, NULL) == 0);
    assert(feedback_no_next_layout_ms(ActionSend, &feedback_test_layout) == 0);

    for(size_t i = 0; i < sizeof(feedback_test_rest) / sizeof(feedback_test_rest[0]); i++) {
        if(feedback_test_rest[i] == ActionNextLayout ||
           feedback_test_rest[i] == ActionPreviousLayout) {
            continue;
        }

        assert(feedback_no_next_layout_ms(feedback_test_rest[i], NULL) == 0);
        assert(feedback_no_next_layout_ms(feedback_test_rest[i], &feedback_test_layout) == 0);
    }
}

int main(void) {
    test_run(test_a_sent_action_and_voice_start_vibrate);
    test_run(test_the_rest_stay_silent);
    test_run(test_nothing_vibrates_with_vibration_off);
    test_run(test_an_arrow_alone_flashes_for_100_ms);
    test_run(test_a_page_key_alone_flashes_for_100_ms);
    test_run(test_other_keys_flash_for_400_ms);
    test_run(test_the_rest_do_not_flash);
    test_run(test_what_flashes_stays_named_for_3_s);
    test_run(test_the_rest_are_not_named);
    test_run(test_no_next_layout_is_said_for_3_s);
    test_run(test_a_move_says_nothing);
    test_run(test_the_rest_never_say_it);

    return 0;
}
