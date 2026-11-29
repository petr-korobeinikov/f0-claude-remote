# Proposal

## Why

The owner's direction is layouts of the buttons whose holds run commands of their own, as `/openspec-propose`
(`canvas-orders/2026-11-28-layouts.md:22-24`, beside the repository),
each a chord of Ctrl letters the Mac binds (`docs/internals/keys-in-claude-code.md:23-26`).
A cell holds its chord as keys the transport names (`src/core/key_sequence.h:7-9`),
and of the 26 letters the transport names four: F, L, Q and X (`src/core/transport_key.h:9-12`).
The probe's six chords followed Ctrl+X with G, N, P, U, W and Y
(`keybindings-probe/home/.claude/keybindings.json:6-11`, beside the repository), none of them named.
`keys-from-the-layout`, landed as `3817f9c`, left the other 22 letters to a change of their own
(`openspec/changes/archive/2026-11-29-keys-from-the-layout/proposal.md:20-23`):
this one, which takes them whole.

Decisions:

- **All 26 letters are named,** not the 18 left once the five Claude Code will not rebind, C, D, H, I and M,
  and the three a terminal may take, A, B and Z, are set aside
  ([Keybindings](https://code.claude.com/docs/en/keybindings), Reserved shortcuts and Terminal conflicts):
  the transport names keys, and each of the eight is one,
  as by default Ctrl+C cancels the current operation and Ctrl+D exits (App actions, there).
- **Which letters a chord may hold is not the transport's to say, and waits for the plan of a layout's file**
  (`openspec/changes/archive/2026-11-29-keys-from-the-layout/proposal.md:23`),
  not for a list written here:
  what is free is Claude Code's to change, as its default chords on Ctrl+X grew in v2.1.247, v2.1.260 and v2.1.275
  (Unbind default shortcuts, there), and no cell holds a new letter yet.
- **The requirement goes to `app-build`, beside `A table is as long as its enum`**
  (`openspec/specs/app-build/spec.md:130-136`),
  not to `host-tests`, where the chain's two stand:
  that spec proves the core's logic on the Mac (`openspec/specs/host-tests/spec.md:5-6`),
  and a letter's code is the firmware's, with no logic for a suite to pin.
- **Relatively simple, so implemented on `develop`:**
  22 names in one enum and their 22 rows in one table,
  with no call's signature, no suite and no screen changed.
- **It builds on `develop` alone:** `openspec list` shows no queued plan.
- **It lands as `refactor(transport): name every Ctrl letter`,** not as a `feat`:
  the Flipper Apps Catalog's changelog shows a `feat` to its readers (`.catalog/cliff.toml:32`),
  and no button sends a new key.

## What Changes

- `TransportKey` names the 22 Ctrl letters it lacks, 26 in all.
- `transport_hid.c`'s table gives each its code: Ctrl with the firmware's code of that letter.
- The architecture page says what `transport_key.h` then holds: the keys the core can send.
- No cell holds a new letter: every button sends the keys it sends on `develop`,
  and no board, buzz, flash or deed changes.

## Capabilities

### New Capabilities

None.

### Modified Capabilities

- `app-build`: the core names every Ctrl letter,
  and each key it names has a row of its own in the platform's table of codes.

## Impact

`src/core/transport_key.h` and `src/platform/transport_hid.c`; `docs/internals/architecture.md`.
The rest of `src/`, `test/`, `README.md`, the rest of `docs/` and `.catalog/` stay as they are:
the fake transport records whatever key it is handed (`test/transport_fake.c:14-19`),
and no `switch` is over a key.
