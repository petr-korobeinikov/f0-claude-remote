# Proposal

## Why

Ten of the thirteen specs written name the main screen, and none says what its ring tells:
which label stands where, what becomes of one too long, and how an unassigned half looks.
`action-confirming` names a battery in the status row that no spec gives it.
This is the seventh of ten changes that write the specs anew from the code.

## What Changes

- Two specs state what the code does today; no behavior changes.
- `docs/domain.md` gets two new terms.

On `feature/housekeeping-openspec` it lands as
`docs(specs): specify labels and the battery`.
The branch reaches `develop` as one squash after the tenth change,
under a subject chosen at its finish.

### Fixed first: a short text went missing

A text narrower than `...`, 5 px, was not drawn where its half left it under 5 px, though it fitted:
`text: y` on Left's or Right's tap, or on Left's hold, left the half empty.
The owner had it fixed before the specs, as a commit of its own on `develop`, `b30a7f3`
`fix(view): show a text narrower than an ellipsis`:
a bug's fix is not planned and would lose its changelog line in this branch's squash.
The specs say that a label its plate has room for is whole.

### Settled by the owner, 2026-12-20

- The specs are written anew as 20, in ten changes, and follow the code.

### Settled by the code and the sources

| Question | Answer |
| --- | --- |
| Is every label whole, as the old `main-screen` had it? | No: one too long is cut, `src/core/plate_fit.c:35-47`, `src/ui/view_label.c:44-60` |
| Which label is cut when both are as wide? | The hold's, if the tap's whole leaves it its least width, `plate_fit.c:38` |
| What counts as too little room | Not in the spec: the least widths are the look's, `src/ui/view_main.c:73-123` |
| When does the device charge? | As its own status bar counts it: the charger charges and is not done, and the charge is under 100, [`power.c:88-115`](https://github.com/flipperdevices/flipperzero-firmware/blob/1.5.1/applications/services/power/power_service/power.c#L88-L115), `src/core/charging.c:6-8` |

## Capabilities

### New Capabilities

- `cell-labeling`: what the main screen shows for each tap and hold, a label too long and an unassigned half included, and how a hold reads apart from a tap.
- `charge-checking`: when the main screen shows the battery, and what it tells.

### Modified Capabilities

None.

## Impact

- **Terms**, for `docs/domain.md`: `Charge` and `Charging` are new.
- **Actors**: none added, changed or removed.
- **Lasting decisions**: none new.
- **Code and tests**: none in this change; the total stays 261.
- **Dependencies**: none.
