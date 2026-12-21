# Proposal

## Why

Three specs tell when the link is up, and none tells what a button then does:
when a tap or a hold acts, how its keys reach the computer, and how a dictation runs and ends.
This is the third of ten changes that write the specs anew from the code.

## What Changes

- Three specs state what the code does today; no behavior changes.
- `docs/domain.md` gets three new terms and two corrected definitions.

On `feature/housekeeping-openspec` it lands as
`docs(specs): specify buttons, keys and dictation`.
The branch reaches `develop` as one squash after the tenth change,
under a subject chosen at its finish.

### Settled by the owner, 2026-12-20

- The specs are written anew as 20, in ten changes, and follow the code.
- `key-sending` stands apart from `button-pressing`.
- What Claude Code does with the keys takes no spec:
  `dictating` names Ctrl+Q, the key the user binds, as held down while the button is,
  and `docs/internals/keys-in-claude-code.md` and `docs/guide/claude-code-setup.md` keep the rest.

### Settled by the code and the docs

| Question | Answer |
| --- | --- |
| What cancels a press | Any change of the screen, the link or the layout in use before the tap or the hold is made; Back's hold alone is exempt. It is a relation, not a list of cases: `src/core/keymap.c:67-89` and `:302-306` forget presses there and nowhere else |
| What changes inside a screen, as `Sent:` or the battery | Cancels nothing, with a scenario of its own, `The same screen` |
| XP and the vibration when Claude Code ignores the keys | Given all the same: the app reads nothing back from the computer. One rule in `key-sending`, `Sent, not applied`, beneath `action-confirming` and `xp-earning` |
| The long press's length | Not in the spec: the firmware sets it, and the domain's Long press names it |

## Capabilities

### New Capabilities

- `button-pressing`: when a tap or a hold does its cell's action, and what cancels a press.
- `key-sending`: how a cell's keys go to the computer, and that the device does not learn what became of them.
- `dictating`: the hold that dictates, what the other buttons do meanwhile, and a link lost on the way.

### Modified Capabilities

None.

## Impact

- **Terms**, for `docs/domain.md`:
  `Voice screen`, `Voice-cut screen` and `Layout in use` are new;
  `Voice` and `Dictation` stop saying that a dictation lasts until the release, since a lost link ends one too.
- **Actors**: none added, changed or removed.
- **Lasting decisions**: none new;
  `docs/internals/keys-in-claude-code.md`, `bluetooth.md` and `usb.md` beside it hold the ones the specs rest on.
- **Code and tests**: none; the total stays 261.
- **Dependencies**: none.
