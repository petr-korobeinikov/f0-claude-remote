# Design

## Context

See `proposal.md`, Why.
The change lands in the core, the keys' names in `transport_key.h`,
and in platform-specific code, their codes in `transport_hid.c`:
a code is the firmware's (`hid_usage_keyboard.h:31-56` and `furi_hal_usb_hid.h:26` of the SDK's headers, `1.5.1`),
and the core includes no header of the SDK (`host-tests`' `The logic needs no SDK`).

| Fact | Where |
|---|---|
| 1. `TransportKey` names 11 keys, four of them Ctrl letters, and `TransportKeyMAX`, sorted by name after `TransportKeyNone` | `src/core/transport_key.h:4-15` |
| 2. One table is indexed by a key: sized by `TransportKeyMAX`, with a row for each of the 11 | `src/platform/transport_hid.c:14-26` |
| 3. No `switch` is over a key: the 15 of `src/` are over an action, a mode, a wait, a light or the firmware's power event | `git grep -n 'switch(' -- src test` |
| 4. A sized table builds with a row left out, which reads as zero, the firmware's code for no key | `openspec/config.yaml:75-79`; `furi_hal_usb_hid.h:22` |
| 5. A `case` and its `return` take a line each | `.clang-format:48` |
| 6. No line holds a key's number: the 79 that name `TransportKey` write an enumerator or the type, and a key left out of an initializer is the zero, `TransportKeyNone` | `git grep -n 'TransportKey' -- src test`; `src/core/layout_builtin.c:12` |

## Goals / Non-Goals

**Goals:** the spec's, every key sent as `develop` sends it: the suites' 130 tests stand.

**Non-Goals:** a cell that holds a new letter;
a key that is no Ctrl letter, as the PgUp and PgDn the sketch `D_layout_read` taps
(`canvas-orders/2026-11-28-layouts.md:32-33`, beside the repository), each still to plan.

## Decisions

- **Each letter is an enumerator of its own, as the four are (fact 1),**
  not a letter carried as a value beside one Ctrl key:
  an enumerator can be no letter but one of the 26, where a value could be any character, left for the platform to refuse at a press,
  and the 79 lines that name a key stand as written (fact 6).
- **The codes stay a table, kept whole by the spec's two greps over it,**
  not a `switch` over the keys, which would stop the build at a key left out (`openspec/config.yaml:70-79`):
  a `case` stands a line above its `return` (fact 5), so no `git grep` would pair a letter with its code,
  and a letter mispaired sends another key, where a row left out holds the code for no key (fact 4).
- **The letters stand in the alphabet's order, where F, L, Q and X do (fact 1),**
  not after `TransportKeyEsc`, which would leave the 11 their values:
  no line holds a key's number, and the zero a key left out holds stays `TransportKeyNone`, first (fact 6).
- **No task takes the device,** not the walk and the owner's hold that closed `keys-from-the-layout`
  (`openspec/changes/archive/2026-11-29-keys-from-the-layout/tasks.md:38-41`):
  those crossed `app.c`'s rewired call (its `design.md:80`),
  while here no button reaches a new row, and `develop`'s 11 rows stand as written.

The parts:

| File | Its one task | What changes |
|---|---|---|
| `src/core/transport_key.h` | Names the keys the core can send | `TransportKeyControlA` to `TransportKeyControlZ`, one for each letter, between `TransportKeyArrowUp` and `TransportKeyEnter`: 22 new, around the four of `:9-12` |
| `src/platform/transport_hid.c` | Routes the core's keys to the link in use | 22 rows, each `[TransportKeyControl<letter>] = KEY_MOD_LEFT_CTRL \| HID_KEYBOARD_<letter>,` as the four of `:20-23`, in the enum's order |

`docs/internals/architecture.md`: the row of `:28` gives `transport_key.h` the task above,
as 22 of its keys are sent by no button.

Test seams:

- `transport_key.h`, names alone: both builds compile it, and the suites, which name its keys, keep their 130 tests.
- `transport_hid.c`'s rows, with no host test, as the file includes the SDK:
  the build types them, `Each letter's own code` pairs them, and `A row for every key` counts them.

## Risks / Trade-offs

- A row pairs a letter with another's code, or stands twice for a neighbor left out → `Each letter's own code` counts the distinct rows whose two letters agree, 26.
- The caller's git config sets `grep.patternType`, and the pairing grep prints 0 → its `-G` holds the pattern to basic expressions, where `\1` is the letter again (`git help grep`).
- A key added later gets no row → its plan meets `A row for every key`, whose 33 it has to change.
