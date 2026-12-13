# Tasks

## 1. Purposes and proofs

- [x] 1.1 In `test/layout_choice_test.c`, make `the_order_of_names` compare `"a"` with `"B"` in place of `"b"` with `"B"`, the pair the card can hold (proposal). Check: `mise run test` exits 0 with 261 `ok` lines, as before.
  `mise run test` exits 0, 261 `ok` lines.
- [x] 1.2 Edit the Purposes of `openspec/specs/{layout-choice,layout-choice-previous,layout-kept-file,layout-folder,layout-notice}/spec.md` by hand, a delta's being ignored for an existing spec, to the rewrites of `core-voice-layout-choice.md`'s Purpose rows, "rejected" read as "not loaded", and `layout-notice`'s to "a file not loaded". Check: `awk '/^## Purpose/,/^## Requirements/'` over the five prints no `core`, `reject` or `answer`.
  The check prints nothing.
- [x] 1.3 Name here the host tests that prove the scenarios: each `test_<name>` of `layout_choice_test.c` bears its scenario's name, but `layout-choice-previous`'s `A rejected file passed over` (`a_rejected_file_passed_over_before`) and `No other layout` (`no_layout_before`). Check: `mise run test` prints each named test's `ok` line.
  All 21 named tests print `ok`.

## 2. Integration

- [x] 2.1 In a copy of the repository, run `openspec archive layout-choice-specs-observable -y`; check there: `openspec validate --specs --strict` passes 54 of 54, as before; `rg -n -i "the core|suite|handed|reject|answer" openspec/specs/{layout-choice,layout-choice-previous,layout-kept-file,layout-folder,layout-notice,layout-switch}/spec.md` prints only the ids `layout-rejection` and `layout-block-rejection`, the scenario names `A rejected file`, `A rejected file named`, `A rejected file passed over` and `The kept file rejected`, and `layout-notice`'s lines citing `A rejected file`.
  54 of 54 passed after; the search printed the two ids, the four scenario names and `layout-notice`'s four citing lines.

## Workflow follow-up

- Run `openspec-verify-change`, then `openspec-archive-change` with its sync, inside the change's one commit on `develop`: `docs(specs): state the layout choice as observed`.
- Plan the five `options-*` specs from `core-voice-options.md` once this one is archived; `options-layout-row`'s "`layout-choice` answers" follows this change's words there.
