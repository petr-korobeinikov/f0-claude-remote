#include "deed.h"
#include "test.h"

static const Action deed_test_sent[] = {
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

static const Action deed_test_rest[] = {
    ActionNone,
    ActionVoiceStop,
    ActionExit,
    ActionGiveUp,
    ActionStartOver,
};

static void test_voice_start_earns_a_dictation(void) {
    assert(deed_earned(ActionVoiceStart, true) == DeedDictation);
    assert(deed_earned(ActionVoiceStart, false) == DeedDictation);
}

static void test_a_sent_action_that_clears_earns_a_clear(void) {
    for(size_t i = 0; i < sizeof(deed_test_sent) / sizeof(deed_test_sent[0]); i++) {
        assert(deed_earned(deed_test_sent[i], true) == DeedClear);
    }
}

static void test_a_sent_action_that_does_not_clear_earns_nothing(void) {
    for(size_t i = 0; i < sizeof(deed_test_sent) / sizeof(deed_test_sent[0]); i++) {
        assert(deed_earned(deed_test_sent[i], false) == DeedNone);
    }
}

static void test_the_rest_earn_nothing(void) {
    for(size_t i = 0; i < sizeof(deed_test_rest) / sizeof(deed_test_rest[0]); i++) {
        assert(deed_earned(deed_test_rest[i], true) == DeedNone);
        assert(deed_earned(deed_test_rest[i], false) == DeedNone);
    }
}

int main(void) {
    test_run(test_voice_start_earns_a_dictation);
    test_run(test_a_sent_action_that_clears_earns_a_clear);
    test_run(test_a_sent_action_that_does_not_clear_earns_nothing);
    test_run(test_the_rest_earn_nothing);
    return 0;
}
