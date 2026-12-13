# Proposal

## Why

The specs of the choice of a layout speak in the core's voice, which OpenSpec 2.3.0 keeps out of a spec:
"If implementation can change without changing externally visible behavior, it likely does not belong in the spec"
([Concepts](https://github.com/Fission-AI/OpenSpec/blob/v2.3.0/docs/concepts.md#what-a-spec-is-and-is-not)).
The audit of 2026-12-13 (`core-voice-layout-choice.md`) found 40 of 43 rows in `layout-choice`, `layout-choice-previous`,
`layout-kept-file` and `layout-folder` saying what "the core answers", which files it reads and how often,
what it is "handed" and which suite "SHALL pin" it, where a user sees only a launch or a move and the layout it opens.
It is the second of three changes the audit settles; `layout-file-specs-observable` made a file "not loaded",
and "rejected" still stands in these four specs, `layout-notice` and `layout-switch`.

- **Covers `core-voice-layout-choice.md` whole and the sweep of "rejected";** the five `options-*` specs come next,
  planned once this one is archived.
- **How hard:** relatively simple - one voice rewritten across specs, no behavior added or moved; on `develop`.
- **Rigor:** lite - no API, contract, migration or security.
- **Builds on `develop` alone;** no change is in flight.
- **Lands as `docs(specs): state the layout choice as observed`.**
- **A scenario is a launch or a move with files on the card** - "the app opens with `10-a`'s" over "the core answers `10-a`'s,
  having read `30-c`, `20-b`, then `10-a`", since the reads are the design's; the choice's host suite still proves each.
- **Two cases the card cannot hold go,** settled by firmware 1.5.1's FatFs and its documentation:
  names are of single-byte characters, 255 at most (`targets/f7/fatfs/ffconf.h:89`, `:118`, `:134`),
  so `The choice holds three names and no open folder` goes whole with `A name too long` and `Listings ended`;
  and its FatFs R0.12c compares long names case-insensitively (`lib/fatfs/ff.c:1693`, `:2236`), so `The order of names` puts `a` before `B` in place of `b` and `B`,
  and the suite's pair follows.
- **`From the fallback` and `Any other action` go:** no press asks for the next layout while the built-in layout is in use,
  as the options show no `Layout` row then (`options-layout-row`) and the built-in layout holds no such cell,
  and an action that does not ask is the core's interface.
- **`Next from the kept file` moves to `layout-choice`,** the one scenario that opens with a kept file and then moves,
  as `The core answers the name in use` goes: `layout-across-launches` says which name is kept.
- **Titles with "rejected" or the core are renamed, as REMOVED plus ADDED,** as in `layout-file-specs-observable`;
  scenario names stay, as the choice's tests bear them and four of `layout-notice`'s scenarios cite `A rejected file`.
- **"Nothing SHALL cap how many files the folder holds" is not carried:** no scenario can hold it.
- **Terms and lasting decisions: none new;** `docs/` is untouched.

## What Changes

- `layout-choice`, `layout-choice-previous`, `layout-kept-file`: every requirement and scenario restated as a launch or a move
  and the layout it opens, or the notice it brings; the reads, the core's memory and the suites removed.
- `layout-folder`, `layout-notice`, `layout-switch`: "rejected" becomes "not loaded", and `layout-switch` points to the layout
  `layout-choice` opens, not one it "answers".
- `test/layout_choice_test.c`: `the_order_of_names` compares `a` with `B` in place of `b` with `B`.
- Five Purposes edited in the main specs: `layout-choice`, `layout-choice-previous`, `layout-kept-file`, `layout-folder`, `layout-notice`.

## Capabilities

### New Capabilities

None.

### Modified Capabilities

- `layout-choice`: `The first file by name not rejected is chosen` becomes `The launch opens the first file by name that loads`,
  `The next file by name not rejected is chosen` becomes `The next layout is the next file by name that loads`;
  `The choice holds three names and no open folder` removed; the other two restated.
- `layout-choice-previous`: `The file before by name not rejected is chosen` becomes `The layout before is the file before by name that loads`.
- `layout-kept-file`: `The kept file opens first` restated; `The core answers the name in use` removed.
- `layout-folder`: `Layout files lie in one folder of the SD card` and `With no layout file the app opens as before` restated.
- `layout-notice`: `The launch names a rejected layout file` becomes `The launch tells of a layout file not loaded`.
- `layout-switch`: `The next layout's cell opens the next file` and `The layout in use stands while the next is tried` restated.

## Impact

- 6 main specs on sync and one pair of names in the choice's suite. Code, build, docs and behavior unchanged.
