# Proposal

## Why

`option-changing` lets the user set `Vibration` and `Backlight`, and no spec says what either does.
Nor does any of the eleven specs written tell how the user knows that keys went:
the flash, `Sent:` in the status row and the vibration.
This is the sixth of ten changes that write the specs anew from the code.

## What Changes

- Two specs state what the code does today; no behavior changes.
- `docs/domain.md` gets two new terms.

On `feature/housekeeping-openspec` it lands as
`docs(specs): specify confirmation and the backlight`.
The branch reaches `develop` as one squash after the tenth change,
under a subject chosen at its finish.

### Settled by the owner, 2026-12-20

- The specs are written anew as 20, in ten changes, and follow the code.
- The confirmation follows the keys sent, whatever Claude Code does with them; `key-sending` holds that rule.

### Settled by the code and the sources

| Question | Answer |
| --- | --- |
| Does the device itself silence the app's vibration? | Yes, by `Vibro` at `OFF` in its settings and by stealth mode, switched in its lock menu. Firmware 1.5.1 vibrates only with `Vibro` on, [`notification_app.c:295-297`](https://github.com/flipperdevices/flipperzero-firmware/blob/1.5.1/applications/services/notification/notification_app.c#L295-L297), and out of stealth mode, [`:159-163`](https://github.com/flipperdevices/flipperzero-firmware/blob/1.5.1/applications/services/notification/notification_app.c#L159-L163), unless a message forces it. The app plays `sequence_single_vibro`, `src/platform/app.c:111`, which forces nothing, [`notification_messages.c:487-492`](https://github.com/flipperdevices/flipperzero-firmware/blob/1.5.1/applications/services/notification/notification_messages.c#L487-L492) |
| What `Sent:` reads for a cell with no label | `Sent:` alone: a layout file may give neither `mark` nor `text`, `src/core/layout_reader.c:169-179`, and then nothing is drawn after it, `src/ui/view_label.c:44-78` |
| What lights the display at a press with `Auto` | The firmware, on every event of a button, `notification_app.c:507-512`; the app only leaves the light to it, `src/platform/backlight.c:34-35` |
| How long a flash and `Sent:` last | Not in the spec: the times are the look's, `src/core/feedback.c:3`, `:61`. The spec holds their order: a lone arrow's or page key's flash is the shortest, and `Sent:` outlasts any flash |

## Capabilities

### New Capabilities

- `action-confirming`: how the screen and the vibration tell that keys went or a dictation started, and which cell sent them.
- `display-lighting`: when the app keeps the display lit, when it leaves the light to the device, and when it puts it out.

### Modified Capabilities

None.

## Impact

- **Terms**, for `docs/domain.md`: `Flash` and `Backlight` are new.
- **Actors**: none added, changed or removed.
- **Lasting decisions**: none new.
- **Code and tests**: none; the total stays 261.
- **Dependencies**: none.
