# Proposal

## Why

At `74b35ae` the hint naming the button that holds voice is built twice:
`src/ui/view_voice.c:35-47` and `src/ui/view_no_link.c:84-93` each ask `view_voice_key_arrow` for the key's arrow
and branch the same way: no arrow, OK's words drawn whole; an arrow, the words before it, the arrow, and on the voice board `to stop` past it.
It is one rule, which `app-screen` gives both boards
(`Voice has a screen of its own`, `A voice cut by the link has a screen of its own`: the arrow takes `OK`'s place, past the words before it by the voice board's gap),
held by two branches: a change to it, or a third board naming the key, has two places to follow with no build or test to notice.
It is part of the owner's cleanup of the C code.

Decisions:

- **This change covers the item whole.**
- **One rule, not two:** the voice board's `to stop` and the cut's two starting x's are each board's data, not a second rule (`design.md`, facts 1-2).
- **`view_voice_key` draws the hint, and its table of arrows becomes private;** each board hands it its words and coordinates (`design.md`).
- **Every pixel stays,** and the host trace proves it: no spec delta, `.openspec.yaml` sets `skip_specs: true`.
- **The cost:** a type of six fields in `view_voice_key.h` for two callers, against two branches of 13 and 10 lines; weighed and kept, as the owner's bar puts one rule in one place.
- **Relatively simple:** drawing code moves into one function with no branch changed;
  implemented on `feature/voice-key-hint-once` on Opus 5.5 at `high`, by the owner's call that every plan of this cleanup gets its own branch.
- **Rigor:** lite - no API, contract, migration or security in it.
- **Touches no term, actor or lasting decision.**
- **It builds on `develop` alone.**
- **It lands as `refactor(view): write the voice key's hint once`.**

## What Changes

- `src/ui/view_voice_key.h` declares `ViewVoiceKeyHint` and `view_voice_key_draw_hint`, in place of `view_voice_key_arrow`.
- `view_voice.c` and `view_no_link.c` call it; their branches and `view_voice_hint_gap` go.
- `docs/internals/architecture.md` names `view_voice_key`'s new task.
- Nothing a user sees or presses changes.

## Capabilities

### New Capabilities

None.

### Modified Capabilities

None: the change sets `skip_specs: true`.

## Impact

Changed: `src/ui/view_voice_key.h`, `.c`, `src/ui/view_voice.c`, `src/ui/view_no_link.c`, `docs/internals/architecture.md`.
`canvas-check/trace/`, beside the repository, takes them with no edit: `trace.sh` compiles `src/ui/*.c`.
