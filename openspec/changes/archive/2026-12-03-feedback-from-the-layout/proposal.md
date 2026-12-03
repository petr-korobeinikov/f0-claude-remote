# Proposal

## Why

This change takes the first half of the chain's fourth link, feedback and deeds reading the cell,
and leaves the fold of the nine sent actions into one to a change of its own:
whole, the link's delta to `host-tests` would also carry the three requirements that name the nine, 893 words
(`openspec/specs/host-tests/spec.md:199-287`), against the 550 a spec document passes (`openspec/config.yaml:39-42`).
How long an action flashes and what it earns are still read off its name:
`feedback_flash_ms` tells the four arrows, 100 ms, from the other five actions that send a cell's keys, 400 ms
(`src/core/feedback.c:27-49`), and `deed_earned` tells clear from the other eight (`src/core/deed.c:7-8`).
Nothing else tells one of the nine from another:
`actions_perform` taps the keys it is handed for any (`src/core/actions.c:19-29`),
all nine buzz and stay named alike (`feedback.c:5-15`, `:52-54`),
and the keymap and the UI name none
(`openspec/specs/host-tests/spec.md:237-239`, `openspec/specs/app-screen/spec.md:347-349`).
So a layout of the buttons gives a cell keys and a label of its own (`src/core/layout.h:29-33`),
but a flash's time and a deed only under one of nine names,
while the owner's direction is layouts whose holds run commands that are none of the nine, as `/openspec-propose`
(`canvas-orders/2026-11-28-layouts.md:23-24`, beside the repository).
The chain that turns the built-in layout into data left both rules to this link
(`openspec/changes/archive/2026-12-03-flash-from-the-layout/proposal.md:22-24`).

Decisions:

- **The two rules come first, and the fold is planned once they have landed,** not the fold first:
  it takes away the names both rules read.
- **The flash's time is a rule of the core on the keys an action sends, 100 ms for an arrow's alone,**
  not a time or a mark its cell carries:
  the reason is the key's, which comes in series (`feedback.c:26`),
  so a cell that sends an arrow from any button gets it, and none can state it wrong.
- **That a cell runs `/clear` is the cell's own word, and the deed stays the core's rule on it,**
  not told by its chord, as the flash is by its keys:
  what a chord runs is the Mac's to say (`docs/guide/claude-code-setup.md:18`).
- **Voice's two actions stay as they are, with the buzz and the dictation's deed on its start**
  (`feedback.c:14`, `deed.c:5-6`), not folded here:
  voice is a later link's
  (`openspec/changes/archive/2026-12-03-flash-from-the-layout/proposal.md:24`).
- **The times are proved on the device by the walk of Back's taps and the owner's three presses,**
  not by taps over RPC, which send keys to the Mac's focused window and buzz.
- **Complex, so implemented on `feature/feedback-from-the-layout`:**
  three contracts of the core change, a layout's cell, `feedback_flash_ms`'s arguments and `deed_earned`'s,
  two suites are rewritten around what they hand, and `app.c` is rewired with no host test.
- **It builds on `develop` alone:** `openspec list` shows no queued plan.
- **It lands as `refactor(feedback): time the flash and earn the deed by the cell`.**

## What Changes

- A layout's cell says whether it clears; of the built-in layout's twelve, Left's hold alone does.
- `feedback.c` times a flash by the keys the action sends: 100 ms for an arrow's alone, 400 ms for any others.
- `deed.c` earns a clear for an action that sends its cell's keys where that cell clears, whatever the action's name;
  a dictation stays the start of voice's.
- `app.c` hands each rule, with the action, the acting cell's keys or its word.
- Every frame, key, buzz, flash, label and deed stays.

## Capabilities

### New Capabilities

None.

### Modified Capabilities

- `host-tests`: the core times a flash by the keys sent, and earns a clear by a word of the cell.

## Impact

`src/core/layout.h`, `layout_builtin.c`, `feedback.h`, `feedback.c`, `deed.h` and `deed.c`,
with `test/layout_builtin_test.c`, `test/feedback_test.c` and `test/deed_test.c`;
`src/platform/app.c`.
`action.h`, `actions.c`, the keymap, the transport, the UI, `screen.c`, `README.md`, `docs/` and `.catalog/` stay as they are:
`docs/internals/architecture.md:33-34` gives each rule's task, and `:71-73` that `app.c` follows both:
neither says what the deed or the flash's time is read off.
