# Proposal

## Why

The C code sets blank lines apart by no rule:
`keymap_wait_entering` (`src/core/keymap.c:71-82`) parts its declarations from its first `if`
yet glues its two `if`s and its `return` together,
and `keymap_test_alloc_connected` (`test/keymap_test.c:100-104`) parts nothing.
At `8f878fb`, 128 `return`s follow a statement with no blank line and 5 follow one;
172 compound statements open right after a statement, and 195 lines follow a block's closing `}` with none.
`openspec/config.yaml` says nothing of blank lines,
so each change writes them as its author reads the code.
It is item 2 of the owner's cleanup of the C code before new work,
and the owner agreed the rule's wording on 2026-12-09.
Reviewing the tree brought to it, the owner found one step split in two
where a declaration meets the call that reads it (`src/ui/view_options.c:121-131`, `:148-158`).

Decisions:

- **This change covers the item whole:**
  the rule in `config.yaml`'s Engineering section,
  and every `.c` and `.h` under `src/` and `test/` brought to it in the same commit,
  not the rule alone:
  a rule the code breaks on landing is a false statement.
- **The owner's wording lands with one exception, the owner's call after that review:**
  a declaration group and the simple statement right after it that reads a name it declares are one paragraph;
  a compound statement and a `return` stay apart from it all the same,
  not glued too: an `if` is a step of its own, the owner kept.
- **`.clang-format` stays Flipper's, unchanged,**
  not tuned to enforce the rule:
  it already refuses two blank lines in a row, one after an opening brace and one before a lone closing brace,
  and no option of its clang-format inserts one inside a body (`design.md`).
- **No spec delta: `.openspec.yaml` sets `skip_specs: true`,**
  as `static-const-over-define` did,
  not a requirement in `app-build`:
  the app and its build behave as before,
  and `The sources follow Flipper's format` stays true as written.
- **Relatively simple, implemented on `feature/blank-line-paragraphs` by the owner's call**
  that every plan of this cleanup takes its own branch:
  only blank lines change, which the implementation proves, and no behavior moves.
- **It builds on `develop`, and is applied after `geometry-shapes` and `drawn-coordinates-named`,**
  whose code it brings to the rule:
  no task names a file, a line or a count those plans change.
- **It lands as `style: split every body into paragraphs`.**

## What Changes

- `openspec/config.yaml`'s Engineering section gains the rule on blank lines.
- Every function body under `src/` and `test/` takes blank lines by the rule, and loses those it forbids;
  no other character changes.

## Capabilities

### New Capabilities

None.

### Modified Capabilities

None: the change sets `skip_specs: true`.

## Impact

`openspec/config.yaml` and the `.c` and `.h` files under `src/` and `test/` that break the rule at apply time.
`.clang-format`, the specs, `README.md` and `docs/` stay as they are:
`docs/development/build-and-run.md:36` says only that lint checks the sources against `.clang-format`.
