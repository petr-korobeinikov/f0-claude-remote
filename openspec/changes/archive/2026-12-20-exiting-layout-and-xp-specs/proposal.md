# Proposal

## Why

Six specs tell how the link comes up and what a button does,
and none tells how the user exits the app, which keys the buttons have with no layout file,
or what earns the dolphin XP.
This is the fourth of ten changes that write the specs anew from the code.

## What Changes

- Three specs state what the code does today; no behavior changes.
- Five lines of four written specs say `exit` where they said `leave`, edited in place: no requirement changes its meaning.

On `feature/housekeeping-openspec` it lands as
`docs(specs): specify exiting, built-in keys and XP`.
The branch reaches `develop` as one squash after the tenth change,
under a subject chosen at its finish.

### Settled by the owner, 2026-12-20

- The specs are written anew as 20, in ten changes, and follow the code.
- The user exits the app, never leaves it: the screens read `exit`, and `leave` also reads as walking away from an open app.
- What Claude Code does with the keys takes no spec:
  `built-in-layout` names the chords the device sends,
  and `docs/internals/keys-in-claude-code.md` and `docs/guide/claude-code-setup.md` keep
  what they run, why each is a chord, and what comes without the binding block.

### Settled by the code and the docs

| Question | Answer |
| --- | --- |
| Where a hold of Back exits the app | Every screen but the voice screen, whichever screen its press was made on: the one exception to `button-pressing`'s rule, `src/core/keymap.c:240-246` |
| The order of the screen and the link at exiting | Not in the spec: nobody can tell the two orders apart |
| A launch over a running copy | In the spec, under the developer: `src/platform/app.c:185-192` answers the request, and without that answer the launch fails |
| How much XP a deed is worth | By a relation alone, `/clear` over a dictation: the firmware sets the numbers, and `src/platform/app.c:45-49` picks the deeds by them |
| When a deed brings no XP | Past the firmware's daily cap, and at 300 or 1800 XP until the desktop shows the new level: `dolphin_state.c:15-16`, `:135-145` and `animation_manager.c:195-200` of firmware 1.5.1. One scenario: the app does the same in both |
| XP when Claude Code ignores the keys | `key-sending` holds it: `Sent, not applied` |

## Capabilities

### New Capabilities

- `app-exiting`: how the user exits the app, and what the device has back then.
- `built-in-layout`: the keys, voice and labels the buttons have with no layout file.
- `xp-earning`: what earns the dolphin a deed, and what does not.

### Modified Capabilities

None.

## Impact

- **Terms** and **actors**: none added, changed or removed.
- **Lasting decisions**: none new;
  `docs/internals/bluetooth.md`, `usb.md` and `keys-in-claude-code.md` beside it hold the ones the specs rest on.
- **Code and tests**: none; the total stays 261.
- **Dependencies**: none.
