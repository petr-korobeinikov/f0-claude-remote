# Proposal

## Why

Nineteen of the twenty specs are written, and eight of them name the notice;
none says when it shows, which file it tells of, or what it says of the mistake.
This is the last of ten changes that write the specs anew from the code.

## What Changes

- One spec states what the code does today; no behavior changes.
- `docs/domain.md` gets one new term.

On `feature/housekeeping-openspec` it lands as
`docs(specs): specify mistakes in layout files`.
The branch reaches `develop` as one squash after it,
under a subject chosen at its finish.

### Settled by the owner, 2026-12-20

- The specs are written anew as 20, in ten changes, and follow the code.
- The spec is `layout-proofreading`, not `mistake-finding`, its name in the archived plans.

### Settled by the code

| Question | Answer |
| --- | --- |
| How is an empty `action` told of? | As an unknown key: no key has an empty name, `src/core/layout_vocabulary.c:147-156`. Every other empty value is told of as a wrong one of its own field |
| How is a file in the layout folder that does not open told of? | As one with no field: not a layout file, with no line, `src/platform/layout_source_file.c:31-42`, `:101-103` |
| Which mistake is told where a wrong field both spoils its block and costs the file, as `acton` for `action`? | The one that costs the file, a field out of place, `src/core/layout_reader.c:110-126`, `:273-277` |

### Proposed

- **The spec names the kinds of mistake, not the thirteen texts**, as `openspec/config.yaml` leaves texts to the code; the guide lists them.

## Capabilities

### New Capabilities

- `layout-proofreading`: when the notice shows, which file and which mistake it tells of, what it says, and how the user goes on.

### Modified Capabilities

None.

## Impact

- **Terms**, for `docs/domain.md`: `Mistake` is new.
- **Actors**: none added, changed or removed.
- **Lasting decisions**: none new.
- **Code and tests**: none; the total stays 261.
- **Dependencies**: none.
