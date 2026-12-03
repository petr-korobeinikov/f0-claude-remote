# Design

## Context

See `proposal.md`, Why.
No layer, source file or test is in play:
the delta carries its requirement whole from `openspec/specs/host-tests/spec.md:251-293`,
and the archive writes it back.
`diff` of the block and its source prints one line alone, the spec's 276.

What closes each scenario of the delta, on the tree at `9b17a03`:

| Scenario | Closed by |
|---|---|
| `The built-in keys` | `test/layout_builtin_test.c`: `test_taps_send_one_key`, `test_holds_send_their_keys` and `test_back_gets_nothing` (`:39-53`, `:71-78`) |
| `Answered with the action` | `test/keymap_test.c`: `test_tap_and_hold_answer_their_own_cell` and `test_tap_and_hold_answer_their_cells_keys` (`:182-230`) |
| `Answered with nothing else` | `test/keymap_test.c`: `test_keys_last_until_the_next_event` and `test_nothing_else_answers_keys` (`:240-278`) |
| `Sent as handed` | `test/actions_test.c`: `test_a_sent_action_taps_one_key_handed`, `test_a_sent_action_taps_two_keys_in_order` and `test_a_sent_action_stops_at_no_key` (`:18-49`), each performing `ActionSend` |
| `Not sent by the rest` | `test/actions_test.c`: its other five tests (`:51-101`), which hand two keys to each of `Action`'s other six (`src/core/action.h:4`, `:6-10`) |
| `Keys named by the layout alone` | Its grep, which prints nothing |
| `The platform hands the keys over` | Its grep, which prints `src/platform/app.c:42` and `:43` |

The requirement's five lines rest on the same suites and greps, and on two facts of the core:
a cell of a layout of the buttons holds its keys beside its action (`src/core/layout.h:31-36`),
and voice's key is `actions.c`'s own (`src/core/actions.c:8`).

## Goals / Non-Goals

**Goals:** the delta's; with it archived, `openspec/specs/host-tests/spec.md` names no effort level.

**Non-Goals:** the lines the proposal leaves as written;
the archived changes, which keep the nine as written.

## Decisions

- **The scenario says "the action that sends its cell's keys",**
  the words the fold gave `Named` (`openspec/specs/host-tests/spec.md:205`),
  not `ActionSend` by its name, nor "each action that sends its cell's keys", as `:304` has it:
  outside its greps `host-tests` names no identifier of the code, and the one action keeps one name on the lines reworded for it.

Test seam: the table's suites and greps, which task 1.1 runs.
None goes red first, as no line of `src/` or `test/` changes.

## Risks / Trade-offs

- A plan applied before this one rewords the requirement → the archive would write this delta's older text over it; the follow-up's `git diff --numstat` then counts more than the one line, and the delta is carried anew.
