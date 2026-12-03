# Proposal

## Why

What the main screen draws for a button is written into the view:
`view_main.c` holds the four texts (`src/ui/view_main.c:9-12`), draws each mark as a literal icon, on 17 lines,
and picks `Sent:`'s label in a switch over the action (`:23-63`).
A layout of the buttons gives a tap or a hold an action and its keys, and no label (`src/core/layout.h:13-16`),
while the owner's direction is layouts whose holds read as commands of their own, as `/openspec-propose`
(`canvas-orders/2026-11-28-layouts.md:22-29`, beside the repository),
a label being what the ring draws, not the command sent (`canvas-orders/2026-11-15-sent.md:34`).
The chain that turns the built-in layout into data took the actions and the keys (`af39e2c`, `3817f9c`, `c7306ea`),
and left the label read off the action's name
(`openspec/changes/archive/2026-11-29-keys-from-the-layout/design.md:14`).

Decisions:

- **This change takes the labels, the ring's and `Sent:`'s, and comes first;
  the flash's box follows as a change of its own,** not the chain's third link whole,
  nor the labels ahead of their view, each text standing twice (`view_main.c:9-12`):
  drafted whole, the design ran to 1103 words against the 880 `openspec/config.yaml:39-42` passes,
  and the flash reads no label, only where a cell's part stands (`view_main.c:123-164`).
- **A label is a mark, a text or both, the mark named for what it says, `command` and `voice`,**
  not for its picture, a slash and a microphone, nor called an icon, the SDK's word for the picture (`gui/icon.h:15`):
  the specs say mark (`openspec/specs/app-screen/spec.md:34`, `:45`),
  and voice's takes a smaller picture on an arrow's plate (`canvas-orders/2026-11-28-layouts.md:9`).
- **What `Sent:` names and what flashes cross as the cell that acted,
  which the keymap answers in place of its keys (`src/core/keymap.h:43`),** not as its action:
  two cells of a layout may hold one action under two labels.
- **Every label stands where `D_Main` has it, on a plate of that board's width,** not of its text's:
  how a plate grows and where a text is cut stand on sketches alone,
  as `D_layout_openspec`'s Up plate, from x 1 and reading `openspec...`
  (`canvas-check/1795855564-893b/`, beside the repository).
- **The labels' requirements go to `app-screen`,** not to `host-tests`, where the chain's two stand:
  a label is what the screen draws, the view builds on no Mac (`.mise/tasks/test:30`),
  and with the keys' requirement, modified for the keymap's wider answer,
  `host-tests`' delta would hold 942 words against the 550 passed.
- **The frames are proved on the device, by a walk of Back's taps and the owner's four presses,**
  not by taps over RPC, which send keys to the Mac's focused window and buzz.
- **Complex, so implemented on `feature/labels-from-the-layout`:**
  the cell's contract, the keymap's answer and the UI's state change,
  and `view_main.c` draws from the layout with no host test.
- **It builds on `develop` alone:** `openspec list` shows no queued plan.
- **It lands as `refactor(view): draw the labels the layout gives`.**

## What Changes

- A layout's cell carries its label, a mark, a text or both, and the built-in layout's ten cells carry today's.
- The keymap answers its layout, and after an event the cell that acted, in place of its keys.
- The screen's state carries the layout and the cell that acted, in place of its action.
- The main board draws the ring's labels and `Sent:`'s from them; the flash's box alone is still picked by the action.
- `app.c` hands them over, and the architecture page follows.
- Every frame stays: no board, key, buzz, flash or deed changes.

## Capabilities

### New Capabilities

None.

### Modified Capabilities

- `app-screen`: a button's label is data of its layout, and the main screen draws the labels it is handed.
- `host-tests`: the keymap answers the cell that acted, and the platform reads the keys off it.

## Impact

`src/core/layout.h`, `layout_builtin.c`, `keymap.h` and `keymap.c`,
with `test/layout_builtin_test.c` and `test/keymap_test.c`;
`src/ui/view_state.h`, `view.c` and `view_main.c`;
`src/platform/screen.h`, `screen.c` and `app.c`; `docs/internals/architecture.md`.
`action.h`, `actions.c`, `feedback.c`, `deed.c`, the transport, `view_options.c`, `view_plate.c`, `asset/`, `README.md`,
the rest of `docs/` and `.catalog/` stay as they are.
