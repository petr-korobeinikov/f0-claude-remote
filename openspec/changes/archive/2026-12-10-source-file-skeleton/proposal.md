# Proposal

## Why

The C files order their file-scope items by no rule:
`src/core/keymap.c:8-10` puts a constant before `struct Keymap` and declares function-pointer types mid-file at `:37` and `:122`;
`src/core/layout_reader.c:69-76` sets a `#define` and a `typedef` among the constants;
`src/core/layout_choice.c:53-181` interleaves static functions with public ones,
while `keymap.c` and `src/platform/app.c` put every static function first.
At `4d4e333`, `design.md`'s check flags 97 file-scope items in 16 of the 55 `.c` files under `src/` and `test/`,
beside the 13 objects it lists.
`openspec/config.yaml` says nothing of a file's order, so each change places an item where its author reads best.
It is item 4 of the owner's cleanup of the C code before the constructor,
and the owner agreed its direction on 2026-12-09: "Один скелет с порядком типов".

Decisions:

- **This change covers item 4 whole:**
  the rule in `config.yaml`'s Engineering section,
  and every `.c` under `src/` and `test/` brought to it in the same commit,
  not the rule alone: a rule the code breaks on landing is a false statement.
- **The order is the one the owner agreed;** `design.md` gives its text and settles its edge cases:
  `#define`s, function-pointer types, what a table is, a helper of one public function, comments.
- **Items only move:** no line's text changes, which the implementation proves.
- **No spec delta: `.openspec.yaml` sets `skip_specs: true`,**
  as `blank-line-paragraphs` did:
  no behavior changes, and no grep the specs run reads the order of a file's items.
- **Relatively simple:** a mechanical reordering, which the build and the proof check.
  It is implemented on `feature/source-file-skeleton` all the same,
  by the owner's call of 2026-12-09 that every plan of this cleanup gets its own branch.
- **It builds on `constants-grouped-by-element`,** whose element groups it orders among the constants.
- **It leaves a `struct`'s fields to `instance-field-paragraphs` and the casts in `src/ui/` to `coordinate-types-in-order`,**
  which follow it.
- **It lands as `refactor: order every source file by one skeleton`.**

## What Changes

- `openspec/config.yaml`'s Engineering section gains the order of a source file's sections.
- The file-scope items of the files `design.md`'s table names move to that order; no line's text changes.

## Capabilities

### New Capabilities

None.

### Modified Capabilities

None: the change sets `skip_specs: true`.

## Impact

`openspec/config.yaml` and the `.c` files under `src/` and `test/` that `design.md`'s table names.
Headers, the specs, `README.md` and `docs/` stay as they are.
