#include "actions.h"
#include "test.h"
#include "transport_fake.h"

static const Action actions_test_sent[] = {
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

static const KeySequence actions_test_one_key = {{TransportKeyControlL}};

static const KeySequence actions_test_two_keys = {{TransportKeyControlX, TransportKeyControlF}};

static const KeySequence actions_test_no_key_first = {{TransportKeyNone, TransportKeyControlF}};

static void
    assert_event(const Transport* transport, size_t index, TransportKey key, bool pressed) {
    TransportFakeEvent event = transport_fake_event(transport, index);
    assert(event.key == key);
    assert(event.pressed == pressed);
}

static void test_sent_actions_tap_one_key_handed(void) {
    for(size_t i = 0; i < sizeof(actions_test_sent) / sizeof(actions_test_sent[0]); i++) {
        Transport* transport = transport_fake_alloc();

        actions_perform(transport, actions_test_sent[i], &actions_test_one_key);

        assert(transport_fake_count(transport) == 2);
        assert_event(transport, 0, TransportKeyControlL, true);
        assert_event(transport, 1, TransportKeyControlL, false);
        transport_fake_free(transport);
    }
}

static void test_sent_actions_tap_two_keys_in_order(void) {
    for(size_t i = 0; i < sizeof(actions_test_sent) / sizeof(actions_test_sent[0]); i++) {
        Transport* transport = transport_fake_alloc();

        actions_perform(transport, actions_test_sent[i], &actions_test_two_keys);

        assert(transport_fake_count(transport) == 4);
        assert_event(transport, 0, TransportKeyControlX, true);
        assert_event(transport, 1, TransportKeyControlX, false);
        assert_event(transport, 2, TransportKeyControlF, true);
        assert_event(transport, 3, TransportKeyControlF, false);
        transport_fake_free(transport);
    }
}

static void test_sent_actions_stop_at_no_key(void) {
    for(size_t i = 0; i < sizeof(actions_test_sent) / sizeof(actions_test_sent[0]); i++) {
        Transport* transport = transport_fake_alloc();

        actions_perform(transport, actions_test_sent[i], &actions_test_no_key_first);

        assert(transport_fake_count(transport) == 0);
        transport_fake_free(transport);
    }
}

static void test_voice_start_leaves_ctrl_q_down(void) {
    Transport* transport = transport_fake_alloc();

    actions_perform(transport, ActionVoiceStart, &actions_test_two_keys);

    assert(transport_fake_count(transport) == 1);
    assert_event(transport, 0, TransportKeyControlQ, true);
    transport_fake_free(transport);
}

static void test_voice_stop_releases_ctrl_q(void) {
    Transport* transport = transport_fake_alloc();

    actions_perform(transport, ActionVoiceStop, &actions_test_two_keys);

    assert(transport_fake_count(transport) == 1);
    assert_event(transport, 0, TransportKeyControlQ, false);
    transport_fake_free(transport);
}

static void test_none_and_exit_send_nothing(void) {
    Transport* transport = transport_fake_alloc();

    actions_perform(transport, ActionNone, &actions_test_two_keys);
    actions_perform(transport, ActionExit, &actions_test_two_keys);

    assert(transport_fake_count(transport) == 0);
    transport_fake_free(transport);
}

static void test_give_up_withdraws_sending_nothing(void) {
    Transport* transport = transport_fake_alloc();
    assert(transport_fake_offered(transport));

    actions_perform(transport, ActionGiveUp, &actions_test_two_keys);

    assert(!transport_fake_offered(transport));
    assert(transport_fake_count(transport) == 0);
    transport_fake_free(transport);
}

static void test_start_over_offers_sending_nothing(void) {
    Transport* transport = transport_fake_alloc();
    actions_perform(transport, ActionGiveUp, &actions_test_two_keys);

    actions_perform(transport, ActionStartOver, &actions_test_two_keys);

    assert(transport_fake_offered(transport));
    assert(transport_fake_count(transport) == 0);
    transport_fake_free(transport);
}

int main(void) {
    test_run(test_sent_actions_tap_one_key_handed);
    test_run(test_sent_actions_tap_two_keys_in_order);
    test_run(test_sent_actions_stop_at_no_key);
    test_run(test_voice_start_leaves_ctrl_q_down);
    test_run(test_voice_stop_releases_ctrl_q);
    test_run(test_none_and_exit_send_nothing);
    test_run(test_give_up_withdraws_sending_nothing);
    test_run(test_start_over_offers_sending_nothing);
    return 0;
}
