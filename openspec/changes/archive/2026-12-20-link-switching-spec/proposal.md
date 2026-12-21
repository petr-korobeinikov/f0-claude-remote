# Proposal

## Why

`computer-connecting` and `link-awaiting` already speak of USB and of the switch to it,
and no spec says how the user switches, what USB is to the computer, or what it takes from the device.
This is the second of ten changes that write the specs anew from the code.

## What Changes

- One spec states what the code does today; no behavior changes.
- No file outside this change is edited: the spec's terms are in `docs/domain.md` already.

On `feature/housekeeping-openspec` it lands as
`docs(specs): specify the switch to USB and back`.
The branch reaches `develop` as one squash after the tenth change,
under a subject chosen at its finish.

### Settled by the owner, 2026-12-20

- The specs are written anew as 20, in ten changes, and follow the code.
- `computer`, not `Mac`.
- The device's halt where the firmware refuses USB takes no spec.

### Proposed, to confirm in the review

| Question | Proposal |
| --- | --- |
| The keyboard's USB IDs, `046D:C529` | Not in the spec: the user picks nothing by them. `src/platform/transport_usb.c:14-18` holds them, and `docs/internals/usb.md` says why |
| A hold of Right during which another screen shows | Here, in one word of the requirement and one scenario: without it the requirement is false. `button-pressing`, in change 3, states the rule for every tap and hold |
| A keyboard the user declines | In the spec, by what reaches the computer alone: the app cannot tell a declined keyboard from an allowed one, so the main screen may show. Its source is [Apple](https://support.apple.com/en-us/102282): after `Don't Allow` the Mac "won't recognize the accessory" |
| A computer that goes to sleep with the cable in | Not in the spec: the firmware's sources read as a dropped link, and nobody has seen it on the device |

## Capabilities

### New Capabilities

- `link-switching`: the switch between Bluetooth and USB, the keyboard on the cable, what USB takes from the device and gives back, and the link a launch opens on.

### Modified Capabilities

None.

## Impact

- **Terms and actors**: none added, changed or removed; `console` is plain English here.
- **Lasting decisions**: none new; `docs/internals/usb.md` holds the ones the spec rests on.
- **Code and tests**: none; the total stays 261.
- **Dependencies**: none.
