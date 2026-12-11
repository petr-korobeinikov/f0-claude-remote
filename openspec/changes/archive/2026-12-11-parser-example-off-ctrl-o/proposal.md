# Proposal

## Why

The parser's example chord is `ctrl+x ctrl+o ctrl+p`:
`layout-actions`' scenario `Keys` (`openspec/specs/layout-actions/spec.md:17`),
`layout-keys`' scenario `A chord` (`openspec/specs/layout-keys/spec.md:19-20`)
and three tests in `test/layout_reader_test.c` (`:244`, `:311`, `:397`, with their expected keys at `:258`, `:321`, `:407`).
`openspec-chords-off-ctrl-o` (`f775559`) moved the guide and `docs/layouts/` off `ctrl+o`, herdr's prefix, and kept these as any valid action.
The owner then ruled on 2026-12-11 to drop `ctrl+o` everywhere ("надо везде отказываться от ctrl+o"),
so a reader copying a chord from a spec or a test no longer meets one their multiplexer swallows.

Decisions:

- **The chord becomes `ctrl+x ctrl+p ctrl+g`,** OpenSpec's apply chord (`docs/layouts/20-openspec.txt:23`), over propose's `ctrl+x ctrl+p ctrl+p`:
  three different keys keep proving the cell holds them in their order, which a repeated `ctrl+p` would not.
- **The parser keeps accepting `ctrl+o`** (`src/core/layout_vocabulary.c:43`, `test/layout_vocabulary_test.c:35`):
  it is one user's prefix, not a key Claude Code or a terminal keeps, and `Every key by its name` still counts 18 Ctrl letters.
- **No test is added:** three tests change their input and expected keys; the suite's count stands.
- **Relatively simple:** two scenarios and three tests take another chord; implemented on `develop`.
- **It builds on `develop` alone.** Of the queued plans, only `battery-timers-loops-marks` touches `test/layout_reader_test.c`, its enum loops (`:190`, `:254`), on lines this change leaves alone.
- **It lands as `test(layout-reader): move the example chord off ctrl+o`.**

## What Changes

- `layout-actions`' `Keys` and `layout-keys`' `A chord` read `ctrl+x ctrl+p ctrl+g`, the latter giving Ctrl+X, Ctrl+P, then Ctrl+G.
- `test/layout_reader_test.c`: `test_blocks`, `test_keys` and `test_a_chord` read and expect the same.

## Capabilities

### New Capabilities

### Modified Capabilities
- `layout-actions`: `An action sends keys, starts voice or names the next layout`, its scenario `Keys`.
- `layout-keys`: `An action names its keys as Claude Code does`, its scenario `A chord`.

## Impact

`openspec/specs/` and `test/layout_reader_test.c`; no source file, no doc, no layout file.
