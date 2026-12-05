# Design

## Context

See `proposal.md`, Why.
The change lands in the core: a sequence's shape, the nine sequences of the built-in layout of the buttons,
and the two rules that read one.
Platform-specific code loses a row, `transport_hid.c`'s for no key, as a key's code is the firmware's
(`openspec/changes/archive/2026-11-29-every-control-letter/design.md:8`);
`app.c` stands, handing both rules `&cell->keys` (`src/platform/app.c:43`, `:52`).

| Fact | Where |
|---|---|
| 1. A sequence is an array of two keys, ended short by `TransportKeyNone`, the enum's zero | `key_sequence.h:5-9`; `transport_key.h:4` |
| 2. Two rules read one: `actions_tap` up to the first `TransportKeyNone`, `feedback_arrow_alone` the first key, then whether the second is none | `actions.c:10-15`; `feedback.c:34-39` |
| 3. Outside a function a compound literal is an object of static storage, an array's size its initializers'; its address is a constant, its `sizeof` an integer constant | C11 6.5.2.5p4-5, 6.6p9, 6.5.3.4p2 |
| 4. `src/` holds no compound literal, and no array sized by its rows | `git grep -n -E '\)\{' -- src`; `app-build`'s `No table sized by its rows` |
| 5. The suites run 8, 3, 3, 4, 3, 8, 103 and 8 tests, 140 in all, under the sanitizers; the fake transport holds 8 events | `grep -c 'test_run(' test/*_test.c`; `.mise/tasks/test:29`; `test/transport_fake.c:6` |

## Goals / Non-Goals

**Goals:** the specs', every key sent as `develop` sends it,
and a sequence a file's reader can aim at keys written into its own memory.

**Non-Goals:** that reader and its pool;
`LayoutCell`, the keymap and both rules' signatures, which stand;
whether a cell that sends may hold no key, a layout file's to settle
(`openspec/changes/archive/2026-12-03-fold-the-sent-actions/design.md:25`).

## Decisions

- **A sequence's keys are written once, in `KEY_SEQUENCE(…)`, which counts them,**
  not a count written beside them, which can disagree with them,
  the reason `keys-from-the-layout` took a key that ends
  (`openspec/changes/archive/2026-11-29-keys-from-the-layout/design.md:26-27`),
  nor an array named for each cell, which its rows would size, against fact 4.
  C calls no function in a constant initializer (C11 6.6p3), so the constructor is a `#define`,
  as nginx's `ngx_string` is (`src/core/ngx_string.h`).
- **`TransportKeyNone` goes,** not kept as the enum's zero:
  the count ends a sequence, and no array is left with a key unwritten to read as zero
  (`openspec/changes/archive/2026-11-29-every-control-letter/design.md:40`).
- **No key is a zeroed sequence, which a cell that leaves `.keys` out holds,** not `KEY_SEQUENCE()` of nothing:
  C11's grammar has no empty initializer list (6.7.9p1).
- **The constructor comes first, over the array as it stands, and the slice after it,** not both in one step:
  the slice's red is then the cap itself, three keys that an array of two cannot hold.

`key_sequence.h` holds `KeySequence`, of `const TransportKey* keys` and `size_t count`,
and `KEY_SEQUENCE(…)`, an initializer of one:
`keys` is its arguments as a `const TransportKey[]` compound literal,
`count` that literal's `sizeof` over a key's (fact 3),
under a comment that says why it is a `#define`.
`KEY_SEQUENCE_KEYS` goes.
A sequence owns no key: whoever writes one keeps its keys as long as its cell,
and with a `count` of zero nothing reads `keys`.

No file is new, and each keeps the one task `docs/internals/architecture.md:28-38` and `:53` give it:

| File | What changes |
|---|---|
| `src/core/key_sequence.h` | Above |
| `src/core/transport_key.h` | `TransportKeyNone` goes (`:4`): 32 keys |
| `src/core/layout_builtin.c` | Its nine `.keys` read `KEY_SEQUENCE(…)` (`:16-61`) |
| `src/core/actions.c` | `actions_tap` taps `count` keys (`:11`) |
| `src/core/feedback.c` | `feedback_arrow_alone` asks the count before a key: one key, an arrow's (`:34-39`) |
| `src/platform/transport_hid.c` | The row for no key goes (`:15`) |

The tests, 141:

| Suite | What changes | Tests |
|---|---|---|
| `test/actions_test.c` | Sequences of three keys, `ctrl+x ctrl+o ctrl+p`, and of none join those of one and two; `test_a_sent_action_taps_three_keys_in_order` joins, six events of the fake's 8 (fact 5); `test_a_sent_action_stops_at_no_key` becomes `test_a_sent_action_handed_no_key_sends_nothing` | 9 |
| `test/feedback_test.c` | `feedback_test_others` gains a sequence of no key: all but an arrow's key alone flash 400 ms, and it has no first key to read | 8 |
| `test/layout_builtin_test.c` | `assert_keys` gives way to a helper for each count, none, one and two, which holds the cell's count, then its keys | 8 |
| `test/keymap_test.c` | Up's hold of the other layout holds three keys; `assert_keys` gives way likewise, for one key and three, and `assert_no_keys` holds a count of zero | 103 |

Test seams:

- `actions.c`, `feedback.c` and `layout_builtin.c`: their suites, where the sanitizers stop a read past a sequence's keys (fact 5).
  Red is the build, at the three keys, then the feedback's suite, at a key its sequence lacks.
- Both headers: those four suites build them in, as the package does.
- `transport_hid.c`'s row, with no host test: the build types the table, and `app-build`'s `A row for every key` counts 32 twice.
- The package's own sequences: the owner's hold of Down, two keys through the device's build.

## Risks / Trade-offs

- A sequence outlives its keys, or counts more than it holds → the built-in layout's are the package's constants, counted by the constructor; a file's reader answers for its own, by its plan.
