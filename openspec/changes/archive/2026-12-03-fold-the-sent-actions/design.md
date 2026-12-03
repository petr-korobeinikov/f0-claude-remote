# Design

## Context

See `proposal.md`, Why.
The change lands in the core: one enum's enumerators, the four switches over them, and the cells of the built-in layout of the buttons.
Platform-specific code takes no line:
`app.c` hands each rule the action the keymap answers, whatever its name (`app.c:42-52`).

| Fact | Where |
|---|---|
| 1. Each switch over an action answers the nine in one group of cases | `actions.c:19-29`; `feedback.c:5-15`, `:29-38`; `deed.c:7-16` |
| 2. The keymap answers its cell's action, and compares it with the start of voice alone | `keymap.c:159-163` |
| 3. A suite is built from one source of the core with `-Wall -Werror`, so a switch that lacks an enumerator stops it | `.mise/tasks/test:28-30`; `openspec/config.yaml:70-73` |
| 4. The keymap's suite tells its layout's ten cells apart by their ten actions | `test/keymap_test.c:4-23`, `:120-126`, `:138-145` |
| 5. It holds a cell's address for Up of its other layout alone | `test/keymap_test.c:182-196` |
| 6. The suites run 8, 3, 3, 4, 3, 8, 99 and 8 tests, 136 in all | `grep -c 'test_run(' test/*_test.c` |

## Goals / Non-Goals

**Goals:** the spec's, every key, buzz, flash, label and deed as `develop` gives it,
and each suite's count as fact 6 has it (`openspec/config.yaml:161-163`).

**Non-Goals:** voice's two actions, a later link's;
what a cell may hold, a sending cell with no key among it, a layout's file's to settle
(`openspec/changes/archive/2026-12-03-feedback-from-the-layout/design.md:23`);
`host-tests`' third requirement, the next change's (`proposal.md`, Why).

## Decisions

- **A cell still names its action beside its keys,** not left to follow from holding a key:
  the start of voice is a cell's action too, and its cell holds no key (`layout_builtin.c:63-64`).
- **Each rule keeps its `switch`, one case where it had nine,** not an `==` against `ActionSend`:
  a new action then stops the build at each rule (fact 3, `app-build`'s `A new action`).
- **`ActionSend` is named beside the nine, which go last,** not swapped for them in one step:
  each rule's test then fails and passes on its own, and each task ends green (`openspec/config.yaml:192-193`).
- **The keymap's suite holds each tap and hold against its own cell's address,**
  not against `ActionSend` alone, nor against keys given to its layout for the purpose:
  nine cells give that action (fact 4), and an address tells any two apart with nothing added.

The parts:

| File | Its one task | What changes |
|---|---|---|
| `src/core/action.h` | Names the remote's actions | `ActionSend` after `ActionNone`, where the nine stood (`:5-13`): seven enumerators |
| `src/core/actions.c` | Turns an action, with its keys, into calls on the transport | `case ActionSend:` for the nine (`:19-27`) |
| `src/core/feedback.c` | Says how an action confirms itself | The same in both switches (`:5-13`, `:29-37`) |
| `src/core/deed.c` | Says which deed an action earns | The same (`:7-15`) |
| `src/core/layout_builtin.c` | Holds the built-in layout | `.action = ActionSend` in the nine cells (`:15`, `:19`, `:26`, `:30`, `:37`, `:41`, `:49`, `:53`, `:60`) |

No other header, no call's signature and no comment changes.

The tests, as 4.1 leaves them; 1.1 names `ActionSend` beside the nine, in each list of them and in each test that names each:

| Suite | What changes | Tests |
|---|---|---|
| `test/actions_test.c` | The three tests over the nine perform `ActionSend`, as `test_a_sent_action_taps_one_key_handed`, `test_a_sent_action_taps_two_keys_in_order` and `test_a_sent_action_stops_at_no_key` | 8 |
| `test/feedback_test.c` | `test_sent_actions_vibrate` becomes `test_a_sent_action_and_voice_start_vibrate`; it and four more ask of `ActionSend` where they asked of the nine | 8 |
| `test/deed_test.c` | Its two tests over the nine ask of `ActionSend` | 4 |
| `test/layout_builtin_test.c` | `test_taps_are_sent_actions`, the five taps, and `test_holds_are_sent_actions_and_voice`, four holds and OK's start of voice, replace `test_taps_are_the_arrows_and_enter` and `test_holds_are_the_commands_esc_and_voice` | 8 |
| `test/keymap_test.c` | Both layouts' cells give `ActionSend` (`:8-20`, `:29-36`), and its 17 asserts on one of the nine compare with it; `test_tap_and_hold_answer_their_own_cell` (fact 5) holds every button but Back of `keymap_test_layout` too | 99 |

Test seams:

- `actions.c`, `feedback.c` and `deed.c`: their suites; red is the build, at `ActionSend`, undeclared, then at each switch that lacks it (fact 3).
- `layout_builtin.c`: its suite; red is `test_taps_are_sent_actions`' first assert.
- `action.h`: each of those four suites and the keymap's builds it in.
- `keymap.c` stands (fact 2), so its suite's rewrite has no red: its count and the spec's grep check it.
- The platform and the UI take no line: the package's build is their check.

## Risks / Trade-offs

- A cell sends with no key, and buzzes, flashes and is named for nothing sent →
  the built-in layout's suite pins every cell's keys (`test/layout_builtin_test.c:39-53`), and a file's cells are its plan's.
- A test goes with the nine it loops over, and a suite prints fewer lines → fact 6's counts are held at each task.
- `host-tests`' `Sent as handed` lists the nine until the next change → its list stays true of `ActionSend`, which the actions' suite performs.
