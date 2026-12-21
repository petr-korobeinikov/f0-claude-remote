# Proposal

## Why

Four of the nine specs written name the options, as a screen that a hold of Back exits from and the end of a wait closes,
and none tells how they open, what they hold, how the user changes one, or whether the next launch keeps the change.
This is the fifth of ten changes that write the specs anew from the code.

## What Changes

- Two specs state what the code does today; no behavior changes.
- `docs/domain.md` gets two new terms.
- One line of `button-pressing` takes the new term `Cursor`, edited in place: no requirement changes its meaning.

On `feature/housekeeping-openspec` it lands as
`docs(specs): specify the options and their file`.
The branch reaches `develop` as one squash after the tenth change,
under a subject chosen at its finish.

### Settled by the owner, 2026-12-20

- The specs are written anew as 20, in ten changes, and follow the code.
- Changing an option and keeping it are two specs.

### Settled by the code and the docs

| Question | Answer |
| --- | --- |
| What `options.txt` loses when the app writes it | Every line the app does not know: the file is the app's own and is written whole, `src/platform/options_file.c:67-86` |
| A value in other words, as `True` | Not the option's word, so that option opens as if never changed: `options_file.c:111-118` compares the word as written |
| Which options the file keeps | All of them, `Unassigned` too while the built-in layout is in use and the options do not list it: `src/platform/app.c:86-91`, `:217-223` |
| What a launch finds after a failed write | What the card last kept, unless the file was written later in the same run, by another change or a move to another layout: the app holds the new value, and each write takes every option, `options_file.c:127-136`, `:152-156` |
| How many rows show at once | Not in the spec: the number is the look's, `src/core/option_list_builtin.c:15`, `:25` |

## Capabilities

### New Capabilities

- `option-changing`: how the user opens the options, moves through them and changes one, and what stays as it was left.
- `option-keeping`: when the SD card gets a change, and what the next launch opens with.

### Modified Capabilities

None.

## Impact

- **Terms**, for `docs/domain.md`: `Row` and `Cursor` are new.
- **Actors**: none added, changed or removed.
- **Lasting decisions**: none new.
- **Code and tests**: none; the total stays 261.
- **Dependencies**: none.
