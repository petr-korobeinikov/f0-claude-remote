# Proposal

## Why

This change covers the layouts queue's `keys-of-any-length` whole:
a tap or a hold of a layout of the buttons sends as many keys as its cell holds.
Today a cell holds two at most: `KeySequence` is an array of `KEY_SEQUENCE_KEYS`, 2,
which `TransportKeyNone` ends short (`src/core/key_sequence.h:5-9`, `src/core/actions.c:11`).
`keys-from-the-layout` took two as the longest sequence sent then, and left more to a layout file's format
(`openspec/changes/archive/2026-11-29-keys-from-the-layout/proposal.md:24-26`).
On 2026-12-04 the owner settled that format: an action holds any number of keys, up to the file's size,
as the owner's example `ctrl+x ctrl+o ctrl+p` does, and as the probe's chord of three did
(`keybindings-probe/home/.claude/keybindings.json:11`, `keybindings-probe/frame-6-three.txt:31`, beside the repository).
On 2026-12-05 the owner settled the shape, a slice: a pointer to the keys with their count,
which a layout read from a file aims into a pool of its own;
and rejected the cap of two that the first plan of the file's reader kept for its budget.
So the slice lands first, and the reader is planned on it.

Decisions:

- **The slice alone,** not the pool with it: nothing reads a file yet, so no line would call one.
- **`TransportKeyNone` goes with the fixed length,** not kept as the enum's zero:
  beside a count it would say a second time where a sequence ends, and let one hold a key that is none.
  `app-build`'s `Every key has its code` then counts 32 keys where it counted 33.
- **The suites pin three keys, beside none, one and two,** not a longer run:
  three is the owner's example, and the first number an array of two cannot hold.
- **`host-tests`' `The core says how long a sent action flashes` stays as written,** not reworded for the count:
  "an arrow's key alone" and "any others" hold of a sequence of any number,
  and the two requirements, carried whole, hold 694 words, 465 and 229,
  against the 550 a spec document passes (`openspec/config.yaml:39-42`).
- **`prompt-control`'s and `effort-control`'s "two chords" stay,** not reworded either:
  each says what a hold of the built-in layout sends, which stands (`src/core/layout_builtin.c:20`, `:31`, `:42`).
- **One task takes the device, the owner's hold of Down,** not none, as `fold-the-sent-actions` took, nor a walk of the frames:
  the package then reads its keys through pointers into constant data, which the suites build for the Mac alone,
  and no frame changes.
- **Relatively simple, so implemented on `develop`:**
  one type's shape and the two rules that read it, with no call's signature changed and `app.c` as it is.
- **It builds on `develop` alone:** `openspec list` shows no queued plan.
- **It lands as `refactor(actions): send any number of keys`,** not as a `feat`:
  the Flipper Apps Catalog's changelog shows a `feat` to its readers (`.catalog/cliff.toml:32`), and no button sends a new key.

## What Changes

- A sequence of keys is a pointer to them with their count, so a cell holds any number, none included.
- `actions.c` sends every key of the sequence it is handed, and `feedback.c` tells an arrow alone by the count.
- The built-in layout's nine sequences are written through a constructor that counts their keys.
- The core names no key for none: 32 keys, each with its row of codes.
- Every button sends the keys it sends on `develop`: no key, board, buzz, flash or deed changes.

## Capabilities

### New Capabilities

None.

### Modified Capabilities

- `host-tests`: a cell holds its keys however many, and the core sends each, pinned on none, one, two and three.
- `app-build`: the core names keys alone, with none for no key.

## Impact

`src/core/key_sequence.h`, `transport_key.h`, `layout_builtin.c`, `actions.c` and `feedback.c`,
with `test/actions_test.c`, `test/feedback_test.c`, `test/keymap_test.c` and `test/layout_builtin_test.c`;
`src/platform/transport_hid.c`, one row.
The rest of `src/` and `test/`, `layout.h`, the keymap and `app.c` among it, `README.md`, `docs/` and `.catalog/` stay as they are:
`docs/internals/architecture.md:28-29` gives the two headers' tasks, naming no length and no key for none.
