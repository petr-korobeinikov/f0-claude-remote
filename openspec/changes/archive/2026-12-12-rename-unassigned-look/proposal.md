# Proposal

## Why

`c5af242` brought `rules.specs` from the copier-f0 template, and its rule
"A capability id never ends in `-layout` or `-look`" bars the live capability `unassigned-look`,
whose two requirements say what an unassigned half of the main screen shows while `Unassigned` picks `Tread` or `Cross`.
No other spec, doc or change in flight names the id, so the move touches one spec.
It is the third item of the owner's spec cleanup after the template update.

- **How hard:** relatively simple - one capability moved under a new id, no behavior changed;
  planned and implemented on `feature/update-copier-f0`, by the owner's call that the cleanup rides on the update's branch.
- **Rigor:** lite - no API, contract, migration or security in it.
- **This change covers the item whole.**
- **Builds on `c5af242` alone, no change in flight;** no queued change touches `unassigned-look`.
- **Lands as `docs(specs): rename unassigned-look to unassigned-halves`.**
- **The new id is `unassigned-halves`** - instead of `unassigned-option`, which `options`' requirement `Unassigned picks how an unassigned half looks` already covers,
  since "an unassigned half" is the subject every requirement and the user guide speak of.
- **The capability is moved, not merged into `main-screen` beside its dots** -
  since a spec named for a screen is what the same context bars, and growing it would deepen that.
- **The move is a REMOVED delta under `unassigned-look` with `retire_capabilities: true`, and an ADDED delta under `unassigned-halves`** -
  OpenSpec 2.3.0 has no rename of a capability
  ([Concepts](https://github.com/Fission-AI/OpenSpec/blob/v2.3.0/docs/concepts.md), [CLI: archive](https://github.com/Fission-AI/OpenSpec/blob/v2.3.0/docs/cli.md)).
- **The ADDED requirements are restated by `rules.specs`, not carried word for word** -
  15 coordinates and offsets in THEN, the `×`'s `5 by 5` and "the spare pixel after" give way to `D_layout_fill_tread`, `D_layout_fill_cross`,
  `main-screen`'s `Where a label stands` and relations inside a half's cells -
  since an ADDED text is new and the rules bind it, which outweighs git showing the move as a rename.
- **The Tread counts stay - 10 in OK's tap, 4, 4, 4 and 2 -** as a count is behavior `rules.specs` admits;
  their source is `unassigned-option`'s spec and the lattice `view_unassigned_tread` in `src/ui/view_unassigned.c`, which draws them.
- **Terms and lasting decisions: none;** `src/core/unassigned_look.h` keeps its name, as `rules.specs` binds capability ids alone.

## What Changes

- `openspec/specs/unassigned-look/spec.md` moves to `openspec/specs/unassigned-halves/spec.md`;
  its Purpose reads "shows" for "looks", and its requirements and scenarios keep their names and what they check, restated as relations.
- No file outside `openspec/` changes.

## Capabilities

### New Capabilities

- `unassigned-halves`: what an unassigned half of the main screen shows while `Unassigned` picks `Tread` or `Cross`.

### Modified Capabilities

- `unassigned-look`: retired; both requirements move to `unassigned-halves`, restated.

## Impact

- One main spec under `openspec/specs/` on sync, its folder renamed.
