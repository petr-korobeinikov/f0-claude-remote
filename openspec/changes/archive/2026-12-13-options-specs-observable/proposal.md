# Proposal

## Why

The options' specs speak in the core's voice, which OpenSpec 2.3.0 keeps out of a spec:
"If implementation can change without changing externally visible behavior, it likely does not belong in the spec"
([Concepts](https://github.com/Fission-AI/OpenSpec/blob/v2.3.0/docs/concepts.md#what-a-spec-is-and-is-not)).
The audit of 2026-12-13 (`core-voice-options.md`) found 42 rows in `options-file`, `options-layout-row`, `options-list`,
`options-rows` and `options-scroll`: scenarios where "the core answers" or "is handed" a value, lists of the tests' own,
four `git grep`s over `src/` and seven clauses that a suite "SHALL pin", where a user sees only a tap and the row, cursor or thumb it moves.
It is the last of three changes the audit settles, after `layout-file-specs-observable` and `layout-choice-specs-observable`.

- **Covers `core-voice-options.md` whole:** keep 2, reword 18, remove 22;
  and its open point, `options-list` and `options-rows` folded into `options`, on the operator's yes of 2026-12-13.
- **How hard:** relatively simple - one voice rewritten across five specs, no behavior added or moved; on `develop`.
- **Rigor:** lite - no API, contract, migration or security.
- **Builds on `develop` alone;** no change is in flight.
- **Lands as `docs(specs): state the options as observed`.**
- **A scenario is taps on the options with a file's layout or the built-in one,** and its THEN the row, cursor or thumb seen -
  "the cursor's outline stands on `Unassigned`" over "the core answers the second row"; the host suites still prove each, unchanged.
- **Two requirements go whole:** `options-file`'s `The core takes the options the card holds`,
  whose behavior `The options are kept on the SD card` and `options`' cursor already state,
  and `options-list`'s `The options come from a list`, a shape of the code whose rows, values and openings
  `options` and `options-layout-row` already state.
- **Scenarios on data no layout reaches go:** `A value past two`, `Another list`, `Its list answered` and `Many rows` -
  no option holds four values and no layout gives more than four rows (`src/core/option_list_builtin.c`).
- **The thumb's rounding and least length go as geometry,** which a spec sheds first (`openspec/config.yaml`, `rules.specs`);
  and `test/scrollbar_test.c` keeps proving them.
- **"Three at once" is the count the options show,** `shown_row_count` in `src/core/option_list_builtin.c`, a behavior in place of "as their list gives".
- **`The keymap's answers` becomes `With no link`:** the one case no other scenario states,
  a move on `Layout`'s row while the link is down, which the code makes (`src/platform/app.c:116-129`)
  and `test/keymap_test.c:1545-1573` proves with and without the link.
- **`options-layout-row` follows `layout-choice-specs-observable`'s words:** the next layout "as `layout-choice` says", not one it "answers".
- **Requirements whose scenario names change go as REMOVED plus ADDED under new titles,** OpenSpec refusing a MODIFIED block that drops or renames a scenario;
  no test bears these five specs' scenario names.
- **`options-list` and `options-rows` retire into `options`:** each is left with one requirement, a step of the value or the cursor,
  which `options`' `On the options the arrows and Back act` already states but for the wrap, and `options-list` would name a list no requirement speaks of;
  the step goes into that requirement and the wrap into one of its own, the text over 500 characters together.
  Folded in this change, not the next, so their scenarios are rewritten once.
- **Terms and lasting decisions: none new;** `docs/` is untouched.

## What Changes

- `options-file`: `The core takes the options the card holds` removed with its four scenarios.
- `options-layout-row`: the move on `Layout`'s row restated by what `layout-choice` and `layout-choice-previous` say, its suite clause removed, its keymap scenario restated as `With no link`.
- `options-list`, `options-rows`: **retired**; the list's requirement removed, the steps and their four scenarios restated in `options`, over a file's four rows and Unassigned.
- `options`: the arrows' requirement states the value's step in place of citing `options-list`; the wrap added.
- `options-scroll`: both requirements restated, the platform and the suites removed, `The platform follows`, `Many rows` and `By that answer alone` removed.
- `options-scroll`'s Purpose edited in the main spec.

## Capabilities

### New Capabilities

None.

### Modified Capabilities

- `options-file`: `The core takes the options the card holds` removed.
- `options-layout-row`: `Left and Right on the layout's row move to another layout` becomes ``Right and Left on `Layout`'s row open the next layout and the one before``.
- `options`: `On the options the arrows and Back act` restated; `The cursor and a value step round` added.
- `options-list`: retired, both requirements removed.
- `options-rows`: retired, its requirement removed.
- `options-scroll`: `The rows shown follow the cursor` becomes `Up to three rows show, the cursor's among them`;
  `The core places the scrollbar's thumb` becomes `The scrollbar's thumb follows the rows shown`.

## Impact

- 4 main specs on sync, 2 retired: 52 specs from 54. Code, tests, build, docs and behavior unchanged.
