# Tasks

## 1. Moved behaviors

- [x] 1.1 For each scenario this change adds - `layout-actions`' `Keys in their order`, `app-screen`'s `A file's flash by its keys`, `button-actions`' `Its button's release` and `Another button's release`, `dolphin-deeds`' `A file's keys for /clear`, `layout-switch`'s `Nothing else` and `A press before the move`, `layout-notice`'s `A press from before the link moved` - name here the host test under `test/` that proves it, by suite and test name. Check: `mise run test` exits 0 and prints each named test's `ok` line.
  `mise run test` exits 0, 261 `ok` lines, the code untouched:
  `Keys in their order` - `actions_test`'s `a_sent_action_sends_three_keystrokes_in_order`;
  `A file's flash by its keys` - `feedback_test`'s `a_page_key_alone_flashes_for_100_ms` and `other_keys_flash_for_400_ms`;
  `Its button's release` and `Another button's release` - `keymap_test`'s `voice_ends_on_its_buttons_release` and `voice_ignores_every_event_but_its_buttons_release`;
  `A file's keys for /clear` - `layout_reader_test`'s `the_clear_chord` with `deed_test`'s `a_sent_action_that_does_not_clear_earns_nothing`;
  `Nothing else` - `actions_test`'s `a_move_of_the_layout_sends_nothing`, `feedback_test`'s `the_rest_stay_silent`, `the_rest_do_not_flash` and `the_rest_are_not_named`, `deed_test`'s `the_rest_earn_nothing`;
  `A press before the move` - `keymap_test`'s `press_before_a_layout_set_never_acts`;
  `A press from before the link moved` - `keymap_test`'s `notice_acts_only_on_held_back`.

## 2. Integration

- [x] 2.1 In a copy of the repository, run `openspec archive specs-behavior-not-placement -y`; check there: `openspec validate --specs --strict` flags no spec it did not flag before, `options-state`, `layout-switch-state` and `layout-notice-state` are gone, `openspec/specs/host-tests/spec.md` holds 2 requirements, and `rg -n "host-tests' |options-state|layout-switch-state|layout-notice-state" openspec/specs docs` prints nothing.
  57 of 57 passed before, 54 of 54 after, none flagged; the three specs gone, `host-tests` at 2, the search empty.

## Workflow follow-up

- Run `openspec-verify-change`, then `openspec-archive-change` with its sync, as the last commit on `feature/specs-behavior-not-placement`.
- Finish with `git flow feature finish specs-behavior-not-placement --squash-message "docs(specs): state behavior, not code placement"`.
- Plan the next change, the scenarios voiced through the core and their suites' clauses, from a read-only audit once this one is archived.
