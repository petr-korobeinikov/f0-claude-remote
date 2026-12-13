# Proposal

## Why

The specs of a layout file's reading speak in the core's voice, which OpenSpec 2.3.0 keeps out of a spec:
"If implementation can change without changing externally visible behavior, it likely does not belong in the spec"
([Concepts](https://github.com/Fission-AI/OpenSpec/blob/v2.3.0/docs/concepts.md#what-a-spec-is-and-is-not)).
The audit of 2026-12-13 (`core-voice-layout-reader.md`) found 45 of 54 rows in 8 specs and `app-screen`
saying what "the core rejects", "drops", "skips" or "answers", what "the app hands the core",
and which suite "SHALL pin" a scenario, where a user sees only a file not loaded,
a tap or hold unassigned, and the notice's reason and line.
It is the first of three changes the audit settles, as the choice of a layout borrows its words and the options' specs the choice's.

- **Covers the reader's report whole;** `layout-choice`, `layout-choice-previous`, `layout-kept-file`, `layout-folder` come next,
  the five `options-*` specs after them, each planned once the one before is archived.
- **How hard:** relatively simple - one voice rewritten across specs, no behavior added or moved; on `develop`.
- **Rigor:** lite - no API, contract, migration or security.
- **Builds on `develop` alone;** no change is in flight.
- **Lands as `docs(specs): state layout file checks as observed`.**
- **A file is "not loaded", never "rejected"** - `docs/domain.md`'s Notice and the notice's own `Layout not loaded` say it,
  so one word serves one thing; the ids `layout-rejection` and `layout-block-rejection` stay,
  and the word goes from `layout-notice`, `layout-folder`, `layout-switch` and the choice's specs in the next change.
- **A reason is what the notice gives** - "the notice gives the button, at line 4" over "the core answers the button",
  since the notice is where a reason is seen; the words each reason reads as stay in `layout-notice` and `layout-block-notice`.
- **A cell the core drops is a tap or hold unassigned, with no label** - `docs/domain.md`'s Unassigned.
- **The six titles "… is answered with …" are renamed, as REMOVED plus ADDED** -
  over keeping them as MODIFIED, since four carry "rejected" or the core's verb and the two line requirements lose a scenario anyway,
  which OpenSpec 2.3.0's `--strict` refuses in a MODIFIED block (`2026-12-13-specs-behavior-not-placement`'s proposal).
- **`Every scenario pinned` gives way to a scenario of each line requirement's own,** built from cases that stand today.
- **`app-screen`'s `A button's label comes from the layout` is removed** -
  its data and its suite are the code's, and `The main screen shows the layout's labels` and `main-screen`'s ring state what is shown.
- **Terms and lasting decisions: none new;** `docs/` is untouched.

## What Changes

- The 8 specs and `app-screen`: every line in the core's, a suite's or the reader's voice restated as a file loaded or not,
  a tap or hold unassigned, or the notice's reason and line; the "SHALL pin" clauses and "the source of the fields" removed.
- `layout-notice` and `layout-block-notice`: the reason and line `layout-rejection` and `layout-block-rejection` "give", not "answer".
- Three Purposes edited in the main specs: `layout-file`, `layout-rejection`, `layout-block-rejection`.

## Capabilities

### New Capabilities

None.

### Modified Capabilities

- `layout-file`: all three requirements restated.
- `layout-blocks`: two restated; `A skipped block is answered with its reason` becomes `A block that assigns nothing has its reason`.
- `layout-fields`: both requirements restated.
- `layout-actions`: `A broken block costs its own cell` restated; `A dropped cell is answered with its reason` becomes `A broken block has its reason`.
- `layout-keys`, `layout-labels`: a dropped cell becomes a tap or hold unassigned.
- `layout-rejection`: both requirements renamed and restated, `Every scenario pinned` replaced by `The line of each mistake`.
- `layout-block-rejection`: both renamed and restated, `Every scenario pinned` replaced by `The line of a block's mistake`.
- `app-screen`: `A button's label comes from the layout` removed.
- `layout-notice`: `The notice says where` and `The notice says why` point to the reason `layout-rejection` gives.
- `layout-block-notice`: `The launch tells of a block not loaded` points to the line `layout-block-rejection` gives.

## Impact

- 11 main specs on sync. Code, tests, build, docs and behavior unchanged.
