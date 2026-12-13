# Tasks

## 1. Purpose and proofs

- [x] 1.1 Edit the Purpose of `openspec/specs/options-scroll/spec.md` by hand, a delta's being ignored for an existing spec, to `core-voice-options.md`'s Purpose row, "more than the board holds" read as "more than three". Check: `awk '/^## Purpose/,/^## Requirements/'` over it prints no `core`, `list` or `board`.
  The check prints nothing.
- [x] 1.2 Name here the host tests that prove the restated scenarios, none bearing a scenario's name: `option_choice_test.c`'s steps, rows and rows shown, `scrollbar_test.c`'s thumb, `keymap_test.c`'s two taps on the layout's row. Check: `mise run test` exits 0 with 261 `ok` lines, as before, each named test among them.
  261 `ok` lines; the nine: `option_choice_test.c`'s `right_tap_steps_round_the_option_values`, `left_tap_steps_round_the_option_values_back`, `side_tap_steps_the_option_its_row_names`, `up_or_down_tap_steps_round_the_rows`, `the_rows_shown_follow_the_cursor`; `scrollbar_test.c`'s `three_rows_shown_of_four_place_a_thumb`, `a_list_that_fits_places_none`; `keymap_test.c`'s `right_tap_on_the_layout_row_asks_for_the_next_layout`, `left_tap_on_the_layout_row_asks_for_the_layout_before`.

## 2. Integration

- [x] 2.1 In a copy of the repository, run `openspec archive options-specs-observable -y`; check there: `openspec/specs/options-list` and `openspec/specs/options-rows` are gone; `openspec validate --specs --strict` passes 52 of 52, 54 before less the two retired; `rg -n -i "the core|suite|handed|answer|git grep|platform" openspec/specs/options{,-file,-layout-row,-scroll}/spec.md` and `rg -n "options-list|options-rows" openspec/specs docs README.md` print nothing.
  Both folders gone; 52 of 52 passed; both searches printed nothing.

## Workflow follow-up

- Run `openspec-verify-change`, then `openspec-archive-change` with its sync, inside the change's one commit on `develop`: `docs(specs): state the options as observed`.
