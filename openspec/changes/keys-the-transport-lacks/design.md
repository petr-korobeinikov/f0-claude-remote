# Design

## Context

See `proposal.md`, Why.
The keys' names land in the core: its enum, the table of the reader of a file holding a layout of the buttons,
and the flash's rule.
Their codes land in platform-specific code, `transport_hid.c`:
a code is the firmware's (fact 3), and the core includes no header of the SDK (`host-tests`' `The logic needs no SDK`).

| Fact | Where |
|---|---|
| 1. `TransportKey` names 32 keys in the alphabet's order and indexes two tables: the reader's names, 24 rows, and the codes, 32. No line holds a key's number, and no `switch` is over a key | `src/core/transport_key.h:4-35`; `src/core/layout_reader.c:33-46`; `src/platform/transport_hid.c:14-47`; `git grep -n 'TransportKey' -- src test` |
| 2. The reader's suite walks every key the core names, and stops at one its own two tables do not name | `test/layout_reader_test.c:410-425` |
| 3. The firmware's codes: `HID_KEYBOARD_DELETE`, 0x2A, which its own map gives Backspace; `_TAB`; `_SPACEBAR`; `_HOME`; `_PAGE_UP`; `_DELETE_FORWARD`, 0x4C; `_END`; `_PAGE_DOWN` | `hid_usage_keyboard.h:69-71`, `:101-105` and `furi_hal_usb_hid.h:46` of the SDK's headers, `1.5.1` |
| 4. Both links' reports take any code up to 255, the low byte of the key pressed | `furi_hal_usb_hid.c:68-76`, `:292-301`; `hid_profile.c:74-81`, `:188-206`, `1.5.1` |
| 5. On a Mac's keyboard `Fn+↑` sends PgUp and `Fn+↓` PgDn, which scroll half a screen in fullscreen rendering | [Fullscreen rendering](https://code.claude.com/docs/en/fullscreen), Scroll the conversation |

## Goals / Non-Goals

**Goals:** the specs'; under the built-in layout, every key sent and every frame drawn as on `develop`.

**Non-Goals:** a mark for a key, a key with no name, and `ctrl+` before one of the eight (`proposal.md`, the rest).

## Decisions

- **Each of the eight is an enumerator of its own, as the 32 are,** not a code the core carries in a key's place:
  an enumerator is one of the keys named and no other, as `every-control-letter` weighed for the letters (its `design.md:30-33`).
  The shape of a key with no name is its own change's to say, which finds these eight named either way.
- **The reader gains eight rows and no rule,** not a `ctrl+` parted from the key's name:
  a name is matched whole (`layout_reader.c:99-109`), so `ctrl+tab` names no key, as `ctrl+1` names none.
- **The codes are rows of the one table, held by the spec's greps,** not a `switch` over the keys,
  as `every-control-letter` settled (its `design.md:34-37`).
  The new grep closes each row at its comma, so `HID_KEYBOARD_DELETE` cannot stand for `HID_KEYBOARD_DELETE_FORWARD`.
- **The 100 ms's predicate names six keys and is renamed `feedback_step_alone`,**
  not a table of flags the keys index: six comparisons read at a glance,
  and the name says what the six share, a step, by one or by a page, which Home and End are not.
- **`The page keys` stands in `layout-folder`, beside `The file's keys`,** not in `layout-keys`:
  the reader's suite pins every scenario of that spec (`host-tests`' `Every scenario pinned`), and this one is a tap on the device.
- **Its taps are held to the Mac's own `Fn+↑` and `Fn+↓` (fact 5),** not to half a screen:
  outside fullscreen rendering what PgUp scrolls is the terminal's.

The parts:

| File | Its one task | What changes |
|---|---|---|
| `src/core/transport_key.h` | Names the keys the core can send | `TransportKeyBackspace`, `TransportKeyDelete`, `TransportKeyEnd`, `TransportKeyHome`, `TransportKeyPageDown`, `TransportKeyPageUp`, `TransportKeySpace` and `TransportKeyTab`, each at its place in the alphabet's order |
| `src/core/layout_reader.c` | Reads a layout file into a layout | `layout_reader_keys`' rows `backspace`, `delete`, `end`, `home`, `pagedown`, `pageup`, `space` and `tab` |
| `src/core/feedback.c` | Says how an action confirms itself | `feedback_arrow_alone` becomes `feedback_step_alone`, true of one key that is an arrow's, PageUp's or PageDown's; the comment of `:43` says a step comes in series |
| `src/platform/transport_hid.c` | Routes the core's keys to the link in use | Eight rows, as `Each of the eight's own code` writes them, in the enum's order; a comment above Backspace's gives fact 3's trap |

The tests:

- `test/layout_reader_test.c`: `layout_reader_test_keys` gains the eight pairs, its count 32;
  `test_another_name` gains `ctrl+tab` and `pgup`.
- `test/feedback_test.c`: `test_a_page_key_alone_flashes_for_100_ms`, over each page key alone;
  `feedback_test_others` gains the other six alone, and PageUp before PageDown.

On the device, `layout-probe/walk.py`, beside the repository, gains `plant-read`, as its `plant`:
`10-read`, the built-in ten blocks named `Read` with Up's tap `pageup` and Down's `pagedown`,
planted over the console and launched with `loader open`, no button pressed.
Its frame is held to `D_Main`, the name's place to `D_layout_read`'s:
both taps keep their arrows, so neither cell was dropped.

Test seams:

- `transport_key.h`, names alone: both builds compile it, and fact 2's walk leaves no key unnamed.
- `layout_reader.c` and `feedback.c`: their suites.
- `transport_hid.c`'s rows, with no host test, as the file includes the SDK:
  the build types them, `app-build`'s greps count and pair them, and the owner's taps cross two.

## Risks / Trade-offs

- A terminal keeps PgUp for its own scrollback → the scenario holds a tap to `Fn+↑`, whatever takes it.
- Six keys no tap crosses stand on their rows alone → `Each of the eight's own code` pairs each with fact 3's name.
- A key added later gets no row → its plan meets `A row for every key`, whose 40 it has to change.
