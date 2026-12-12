# Proposal

## Why

`developer-guide`'s `Development holds the moved lines` checks that six pages hold `CONTRIBUTING.md`'s and the README's sections "as they stood before `docs-development` moved them" (`2bc7564`, 2026-11-07):
a past move, which no later edit of a page can break or keep, not what the guide gives a developer.
It no longer holds as written: `press-frame-plate-block-terms` (`d4596e3`) rewrote moved lines, the README's `5. Press Resume.` now `5. Click Resume.` on Debugging.
The owner's call, 2026-12-12: it retires in a change of its own, after `press-frame-plate-block-terms`, the last of the spec cleanup after the template update.

- **How hard:** relatively simple - one requirement removed, no page or code changes;
  planned and implemented on `feature/update-copier-f0`, by the owner's call that the cleanup rides on the update's branch.
- **Rigor:** lite - no API, contract, migration or security in it.
- **Covers the item whole.**
- **Builds on `develop` and the eight cleanup changes on `feature/update-copier-f0`;** no queued plan names `developer-guide`.
- **Lands as `docs(specs): retire the moved lines check`.**
- **No requirement replaces it:** what Debug probe and Debugging give is `device-debug`'s `Debugging stays inside the project`,
  and the other four pages have one each in `developer-guide`.
- **The Purpose stays:** the guide still takes a developer to a breakpoint, its last two pages held by `device-debug`.
- **Terms and lasting decisions: none;** `docs/` is untouched.

## What Changes

- `developer-guide` loses `Development holds the moved lines`.

## Capabilities

### New Capabilities

None.

### Modified Capabilities

- `developer-guide`: `Development holds the moved lines` removed.

## Impact

- One main spec shorter on sync. Pages, code, tests, build and behavior unchanged.
