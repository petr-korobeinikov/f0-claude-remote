# Design

## Context

See `proposal.md`, Why.
The change lands in the core: a word of a cell in a layout of the buttons, and what `feedback.c` and `deed.c` are handed.
Platform-specific code keeps `app.c`'s two calls,
as it alone holds the keymap, whose cell they read (`app.c:29`, `:42`).

| Fact | Where |
|---|---|
| 1. Each arrow's cell sends that arrow's key alone, and no other cell's keys open with an arrow's | `layout_builtin.c:16`, `:27`, `:38`, `:49`; `:20`, `:31`, `:42`, `:53`, `:60` |
| 2. `TransportKey` has a `…MAX` and indexes a table, so it takes no `switch`, and no line holds a key's number | `transport_key.h:37`; `transport_hid.c:14`; `openspec/config.yaml:75-79`; `openspec/changes/archive/2026-11-29-every-control-letter/design.md:18` |
| 3. The keymap answers a layout's action with its cell, and an action of its own, as exit, with a cell of no action | `keymap.c:22`, `:90-93`, `:162-163` |
| 4. `app_perform` reads that cell once, and hands `actions_perform` the action with the cell's keys | `app.c:42-43` |

## Goals / Non-Goals

**Goals:** the spec's, every buzz, flash and deed as `develop` gives it.

**Non-Goals:** the fold, so `Action`'s fifteen enumerators and each switch's nine cases stand;
voice's two actions;
which actions a cell may hold, exit among them (`layout.h:30`), a layout's file's to settle.

## Decisions

- **Each rule is still asked of the action the keymap answers, and handed the one fact of the cell it lacks,
  as `actions_perform` is its keys (fact 4),** not the cell whole:
  the cell's action would cross a second time, and beside an answer of the keymap's own it is none (fact 3).
- **The buzz and `Sent:`'s 3 s stay rules on the action alone, `feedback_vibrates` and `feedback_sent_ms` keeping their arguments,**
  not words of the cell, nor rules on its keys:
  neither tells one of the nine from another (`feedback.c:5-15`, `:52-54`).
- **An arrow's key is told by four comparisons,** not by a `switch` over the keys, nor by its place among them (fact 2).
- **Alone means no second key,** not any keys that open with an arrow's:
  what comes in series is the arrow, as each of the four sends (fact 1), not a chord begun with one.
- **The cell's word is a `bool`, `clears`,** not a `Deed`:
  `layout.h` would take half of `deed.h`, the enum without `deed_earned` (`deed.h:5-12`, `openspec/config.yaml:106-107`),
  and a cell could then name a dictation.

The parts:

| File | Its one task | What changes |
|---|---|---|
| `src/core/layout.h` | Names what a layout gives a button's tap or hold | `LayoutCell`'s `clears`, a `bool`, after `label` |
| `src/core/layout_builtin.c` | Holds the built-in layout | Left's hold names `.clears = true` (`:40-43`) |
| `src/core/feedback.h`, `feedback.c` | Says how an action confirms itself | Below |
| `src/core/deed.h`, `deed.c` | Says which deed an action earns | `deed_earned(Action action, bool clears)`: for each of the nine, `ActionClear` among them (`deed.c:7-8`), `DeedClear` where `clears` and `DeedNone` otherwise; the other six cases stand |
| `src/platform/app.c` | Runs the application's event loop | `app_perform` hands `deed_earned` `cell->clears` (`:44`), and `feedback_flash_ms` `&cell->keys` (`:51`) |

`feedback.h` includes `key_sequence.h`, and declares `feedback_flash_ms(Action action, const KeySequence* sequence)`.
In `feedback.c`:

- a static `feedback_flashes(action)` answers whether the action is one of the nine,
  in the switch of `:28-47`, under the comment of `:51`;
- a static `feedback_arrow_alone(sequence)`: the first key is one of the four arrows', and the second `TransportKeyNone`;
- `feedback_flash_ms` answers 0 unless the action flashes, then 100 for an arrow alone and 400 otherwise,
  under the comment of `:26`;
- `feedback_sent_ms` answers 3000 where the action flashes, asking `feedback_flashes` where it asks `feedback_flash_ms` (`:53`).

The tests:

- `test/feedback_test.c`, over a list of the nine:
  `test_arrows_flash_for_100_ms` becomes `test_an_arrow_alone_flashes_for_100_ms`, each handed each arrow's key;
  `test_enter_and_commands_flash_for_400_ms` becomes `test_other_keys_flash_for_400_ms`,
  each handed Enter, Esc, Ctrl+X then Ctrl+L, and the up arrow then the down;
  `test_the_rest_do_not_flash` hands the six an arrow alone.
  The other five tests stand.
- `test/layout_builtin_test.c`: `test_left_hold_alone_clears`, over the twelve cells.
- `test/deed_test.c`: `test_voice_start_earns_a_dictation`, with either word;
  `test_a_sent_action_that_clears_earns_a_clear` and `test_a_sent_action_that_does_not_clear_earns_nothing`, each over the nine;
  `test_the_rest_earn_nothing`, the other five with either word.

Test seams:

- `feedback.c`, `layout_builtin.c` and `deed.c`: their suites, the first and the last on keys and words of their own,
  as a suite is built from one source of the core (`.mise/tasks/test:28-30`);
  red is the build, at each second argument and at `clears`.
- `app.c`'s two calls, with no host test: the build types the keys, the spec's two greps read both lines,
  and the owner's three presses cross them, logged by `sent-probe/walk.py`, beside the repository:
  an arrow's tap, Enter's, and the hold whose cell clears.
  The dolphin's XP is not read: two `/clear`s spend the day's 20 (`docs/guide/using-the-remote.md:113-121`),
  so it proves the call only on a day with room.

## Risks / Trade-offs

- `feedback.c` names the four arrows' keys, and a key in series that is no arrow,
  as the sketches' PgUp (`canvas-orders/2026-11-28-layouts.md:32`), flashes 400 ms →
  the key's own plan meets the spec's `any others`.
- A `bool` takes any scalar, a cell's address included (C11 6.3.1.2), so a wrong argument to `deed_earned` builds →
  the spec's `Handed the cell's word` reads that line.
- The stream's lag moves a time read off the log, 82 ms for 100
  (`openspec/changes/archive/2026-12-03-labels-from-the-layout/tasks.md:43`) → a time holds within 50 ms.
