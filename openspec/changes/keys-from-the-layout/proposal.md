# Proposal

## Why

Which keys an action sends is decided by its name:
`actions_perform` holds a case, with its keys, for each of the nine actions that tap (`src/core/actions.c:15-44`).
A layout of the buttons so gives a button an action's name, never keys of its own (`src/core/layout.h:12-14`),
while the owner's direction is layouts whose holds run commands of their own, as `/openspec-propose`
(`canvas-orders/2026-11-28-layouts.md:23`, beside the repository),
each a chord of Ctrl letters the Mac binds (`docs/internals/keys-in-claude-code.md:23-25`).
The chain that turns the built-in layout into data took the actions first, as `af39e2c`, and named the keys next
(`openspec/changes/archive/2026-11-28-actions-from-the-layout/proposal.md:17-19`).
A layout's chords will also need letters the transport does not name:
the probe's six ran on G, N, P, U, W and Y (`keybindings-probe/home/.claude/keybindings.json`, beside the repository),
where `TransportKey` names F, L, Q and X (`src/core/transport.h:8-11`).
Drafted with the other 22 letters, the design ran to 988 words against the 880 `openspec/config.yaml:39-42` passes.

Decisions:

- **This change takes the keys a cell carries, from the layout to the transport, and comes first;
  the transport's other 22 Ctrl letters follow as a change of their own,**
  not one change over the design's budget:
  no cell holds one of them before a layout's file does.
- **A cell carries two keys at most,** the longest sequence sent today (`actions.c:33-44`),
  not three, though a chord of three ran in that probe (`keybindings-probe/frame-6-three.txt`):
  no layout holds one, and the layout file's format sets what it needs.
- **Voice's key stays the remote's, not a cell's:**
  the Mac's block binds one key to voice, `ctrl+q`, as `voice:pushToTalk` takes one (`docs/guide/claude-code-setup.md:16`, `:36-37`),
  so every layout's voice sends it, and a chord has to keep clear of it (`actions.c:11-12`).
- **Complex, so implemented on `feature/keys-from-the-layout`:**
  three contracts of the core change, a layout's cell, the keymap's answer and `actions_perform`'s arguments,
  the actions' suite is rewritten around the keys it hands, and `app.c` is rewired with no host test.
- **It builds on `develop` alone:** `openspec list` shows no queued plan.
- **It lands as `refactor(actions): send the keys the layout gives`.**

## What Changes

- The keys the core sends get a header of their own, with a value for no key.
- A sequence of them, what one tap or hold sends, becomes a type in a header of its own.
- A layout's cell carries its sequence beside its action,
  and the built-in layout's ten cells carry today's keys.
- After an event the keymap answers the keys of the action it answered.
- `actions.c` taps the sequence it is handed for the nine actions that tap, and names voice's key alone.
- `app.c` hands the keys over, and the architecture page follows.
- Every button sends the keys it sends on `develop`: no key, board, buzz, flash or deed changes.

## Capabilities

### New Capabilities

None.

### Modified Capabilities

- `host-tests`: the keys a tap or a hold sends come from its layout's cell, pinned by the built-in layout's suite;
  the keymap answers them with the action, and the core sends them as handed.

## Impact

`src/core/transport_key.h` and `key_sequence.h`, new;
`src/core/transport.h`, `layout.h`, `layout_builtin.c`, `keymap.h`, `keymap.c`, `actions.h` and `actions.c`,
with `test/layout_builtin_test.c`, `test/keymap_test.c` and `test/actions_test.c`;
`src/platform/app.c` and `transport_hid.c`; `docs/internals/architecture.md`.
`action.h`, `feedback.c`, `deed.c`, both links, the fake transport, the UI, `screen.c`, `README.md`,
the rest of `docs/` and `.catalog/` stay as they are.
