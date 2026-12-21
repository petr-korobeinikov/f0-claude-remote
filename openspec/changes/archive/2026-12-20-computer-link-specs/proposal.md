# Proposal

## Why

`openspec/specs/` has been empty since `e45c892`:
no spec holds what the app does, from pairing to the options.
This is the first of ten changes that write the specs anew from the code,
and it takes the user's first step: the link comes up, or the app stops waiting for it.

## What Changes

- Two specs state what the code does today; no behavior changes.
- `docs/domain.md` gets `Computer` in place of `Mac`, three new terms and one wider definition.
- Three comments in `src/` stop saying `Mac`.

On `feature/housekeeping-openspec` it lands as
`docs(specs): specify the link and the wait for it`.
The branch reaches `develop` as one squash after the tenth change,
under a subject chosen at its finish.

### Settled by the owner, 2026-12-20

- The specs are written anew as 20, in ten changes.
- `computer`, not `Mac`: the app will work with more than Macs.
- The specs follow the code, not the specs removed.
- The device's halt where the firmware refuses the Bluetooth keyboard takes no spec.

### Proposed, to confirm in the review

| Question | Proposal |
| --- | --- |
| The 60 s | In the spec, as a number: it is the limit itself. Its source is the firmware's fast advertising, [`gap.c:474`](https://github.com/flipperdevices/flipperzero-firmware/blob/1.5.1/targets/f7/ble_glue/gap.c#L474), and the code holds it at `src/core/keymap.c:25` |
| The keyboard's name | In the spec, as `Claude Remote`: the user picks the device by it in the computer's list. The screens' texts stay out |
| Other computers than a Mac | Not promised: the specs say `computer`, and `docs/guide/installation.md` keeps saying the app is tried only on a Mac |
| `Mac` on the site's other pages and in `SECURITY.md` | Not here: the documentation roadmap, which follows the specs, takes it page by page, since some pages mean macOS |
| `Mac` in the comments | Here: `computer` in two, `macOS` in the one about its `._` files |

## Capabilities

### New Capabilities

- `computer-connecting`: the device as a Bluetooth keyboard of its own, pairing, and what shows as the link comes and goes.
- `link-awaiting`: how long the app waits for the link, what ends the wait, and how the user starts it over.

### Modified Capabilities

None.

## Impact

- **Terms**, for `docs/domain.md`:
  `Mac` becomes `Computer`;
  `No-link screen`, `Stopped screen` and `Wait` are new;
  `Status row` is the line across the top of any screen, not of the main one alone.
- **Lasting decisions**: none new; `docs/internals/bluetooth.md` holds the ones the specs rest on.
- **Code**: comments in `src/core/keymap.c`, `src/core/layout_builtin.c` and `src/core/layout_choice.c`.
- **Tests**: none added, renamed or removed; the total stays 261.
- **Dependencies**: none.
