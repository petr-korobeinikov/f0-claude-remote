# Proposal

## Why

The `specs (no dp, sp, px or pt values)` hook, which `c5af242` brought into `prek.toml:71-76` from the copier-f0 template,
fails `prek run --all-files` on 158 lines:
43 in ten live specs (`host-tests` 12, `main-screen` 12, `options-scroll` 4, `app-screen`, `plate-fit`, `status-row` 3 each,
`layout-notice`, `unassigned-look` 2 each, `layout-block-notice`, `user-guide` 1 each),
13 in the queued `plate-fit-sums-once`'s `specs/host-tests/spec.md`, and 102 in 25 archived deltas.
CI's `hygiene` job runs that command (`.github/workflows/ci.yml:64`), so nothing on this branch can be pushed green,
and `openspec/config.yaml`'s `rules.specs` asks for a value named by its key and a THEN stated as a relation.
It is the first item of the owner's spec cleanup after the template update.

- **How hard:** complex - ten capabilities, 15 requirements, 25 archived deltas and a queued plan, with no behavior changed and every scenario's verdict kept;
  planned and implemented on `feature/update-copier-f0`, by the owner's call that the cleanup rides on the update's branch.
- **Rigor:** lite - no API, contract, migration or security in it.
- **This change covers the item whole.**
- **Builds on `c5af242` alone, no change in flight;** the queued `plate-fit-sums-once` now builds on it:
  its delta carries this change's scenarios of `The core shares a plate between its halves`, edited in place with this plan.
- **Lands as `docs(specs): name values the specs gave in px`.**
- **The spec text changes through MODIFIED deltas,** as the owner chose for pixelwings' `spec-values-by-name` on 2026-12-12,
  instead of `skip_specs: true` with direct edits, since OpenSpec changes main specs only by syncing a delta.
- **The archived deltas are rewritten the same way,** as in that change, instead of excluding `openspec/changes/archive/` from the template's hook.
- **Terms and lasting decisions: none.** Each value is named by the board that draws it or by a requirement, and `design.md` maps the name to its constant;
  the rule itself already lives in `openspec/config.yaml`.

## What Changes

- Every line the hook flags names its value or states a relation:
  a label's margins, the mark's gap, the width of `...`, a hold's least, a name's room, the notice's line, `D_sent_long`'s room,
  the lattices of `D_layout_fill_dots` and `D_layout_fill_tread`, the gap `D_voice_down_icon` keeps, one width for the README's screens.
- `host-tests`' and `options-scroll`'s scenarios name their test data by what it is; the suites keep their numbers as fixtures.
- The same phrases in the 25 archived deltas read as in the live specs.
- Coordinates the hook does not flag, as `x 14..30` or `5 by 5`, stay; restating them is a change of its own.
- No file under `src/` or `test/` changes.

## Capabilities

### New Capabilities

None.

### Modified Capabilities

- `host-tests`: The core shares a plate between its halves - its five scenarios as relations.
- `main-screen`: A label is cut to its half; An unassigned half shows dots; OK's unassigned half keeps its dots off the diagonal.
- `plate-fit`: A plate's halves fit their labels.
- `status-row`: A long name is cut; A sent label is cut to the row.
- `app-screen`: Voice has a screen of its own; A voice cut by the link has a screen of its own.
- `options-scroll`: The core places the scrollbar's thumb - its two scenarios as relations.
- `layout-notice`: The notice says where; The notice says why.
- `layout-block-notice`: A block's reason has its words.
- `unassigned-look`: An unassigned half shows Tread when Unassigned picks it.
- `user-guide`: The README shows every screen.

## Impact

- Ten main specs under `openspec/specs/` on sync, and `openspec/changes/plate-fit-sums-once/specs/host-tests/spec.md`.
- The 25 archived deltas `rg` lists under `openspec/changes/archive/*/specs/`, in `tasks.md` 1.1.
- `README.md` and `docs/` stay as they are: the hook and `rules.specs` bind specs alone, and `docs/guide/layouts.md:38,63`'s 60 px tells a user how long a name may run.
