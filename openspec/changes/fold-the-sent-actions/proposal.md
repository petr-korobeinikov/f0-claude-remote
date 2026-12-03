# Proposal

## Why

This change takes the second half of the chain's fourth link, the fold of the nine sent actions into one:
its code whole, and two of the three requirements of `host-tests` that name the nine.
The three hold 893 words, 136, 289 and 468 (`openspec/specs/host-tests/spec.md:199-287`),
against the 550 a spec document passes (`openspec/config.yaml:39-42`),
so the third, `The keys a tap or a hold sends come from the layout`, follows as a change of its own (`openspec/config.yaml:173`).
`Action` names nine actions that send their cell's keys (`src/core/action.h:5-13`),
on 147 lines of ten files (`git grep -c -E 'Action(Enter|Arrow|Esc|Effort|Clear)' -- src test`),
and since `f8f13f4` no rule tells one of them from another:
each of the four switches over an action answers the nine in one group
(`src/core/actions.c:19-29`, `src/core/feedback.c:5-15`, `:29-38`, `src/core/deed.c:7-16`),
and the keymap, the platform and the UI name none
(`openspec/specs/host-tests/spec.md:237-239`, `src/platform/app.c:53`, `:96`, `openspec/specs/app-screen/spec.md:347-349`).
A cell of a layout of the buttons carries its keys, its label and its word (`src/core/layout.h:31-36`),
yet its keys are sent only under one of the nine names (`src/core/layout_builtin.c:15-60`, `src/core/actions.c:19-29`),
while the owner's direction is layouts whose holds run commands that are none of the nine, as `/openspec-propose`
(`canvas-orders/2026-11-28-layouts.md:23-24`, beside the repository).
`feedback-from-the-layout` left the fold to this change
(`openspec/changes/archive/2026-12-03-feedback-from-the-layout/proposal.md:5-6`).

Decisions:

- **This change comes first, with `The core says how long a sent action stays named` and `The keymap reads each button's action from a layout`;
  the third requirement follows, the one line of its `Sent as handed` reworded (`openspec/specs/host-tests/spec.md:270`),**
  not the third with the code, nor moved to a spec of its own:
  the second's grep reads names the fold removes, and would pass any keymap (`:238`),
  where the third's list stays true of the one action,
  and the chain put a cell's keys in the spec that holds its action
  (`openspec/changes/archive/2026-11-29-keys-from-the-layout/proposal.md:55-56`).
- **The one action is `ActionSend`,** not `ActionKeys` or `ActionTap`:
  the screen's `Sent:` and `feedback_sent_ms` say so (`src/ui/view.c:90`, `src/core/feedback.h:13`),
  and a tap is a gesture (`src/core/layout.h:10`).
- **The buzz and `Sent:`'s 3 s stay rules on the action alone, one case where each held nine,**
  not rules on the keys too, as the flash's time is:
  neither answer differs by a key, and voice's start buzzes with none of its cell's
  (`src/core/feedback.c:14`, `:65-67`, `src/core/layout_builtin.c:63-64`).
- **No task takes the device,** not a walk and the owner's presses, as `feedback-from-the-layout` ran (its `tasks.md:34-39`):
  no line of `src/platform/` or `src/ui/` changes, and every source that does is built into a suite.
- **Relatively simple, so implemented on `develop`:**
  nine names of one enum become one where each switch already answers them alike,
  with no call's signature and no platform or UI line changed.
- **It builds on `develop` alone:** `openspec list` shows no queued plan.
- **It lands as `refactor(action): fold the sent actions into one`.**

## What Changes

- `Action` names one action for a tap or a hold that sends its cell's keys, `ActionSend`, where it named nine: seven in all.
- Each rule of the core answers that one where it answered the nine: the keys sent, the buzz, the flash, `Sent:`'s 3 s and the deed.
- The built-in layout's nine cells that send keys give it, each still told by its keys and its label.
- The keymap's suite tells its layouts' cells apart by their addresses.
- Every frame, key, buzz, flash, label and deed stays.

## Capabilities

### New Capabilities

None.

### Modified Capabilities

- `host-tests`: any tap or hold that sends keys gives the same action,
  which the keymap never names and `Sent:`'s time is asked of.

## Impact

`src/core/action.h`, `actions.c`, `feedback.c`, `deed.c` and `layout_builtin.c`,
with `test/actions_test.c`, `test/feedback_test.c`, `test/deed_test.c`, `test/layout_builtin_test.c` and `test/keymap_test.c`.
`keymap.c`, every header but `action.h`, the transport, the UI, the platform, `README.md`, `docs/` and `.catalog/` stay as they are:
`docs/internals/architecture.md:23` gives `action.h`'s task,
and `:62-63` and `:71-73` what a press's path does with an action, naming none of the nine.
