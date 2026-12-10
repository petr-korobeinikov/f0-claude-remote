# Proposal

## Why

A struct's fields run as one flat list:
at `4d4e333` none of the 49 structs under `src/` and `test/` holds an empty line,
so `struct Keymap` (`src/core/keymap.c:10-24`) lists 13 fields with what it reads, the screen, the presses, the options and its answer mixed,
`struct App` (`src/platform/app.c:22-39`) 16, and `ViewState` (`src/ui/view_state.h:15-31`) 15.
Their order follows no rule either:
`struct App` puts `backlight` and `battery` before `keymap`, which `app_alloc` sets before both (`app.c:215`, `:226`, `:234`),
`struct Screen` runs opposite to `screen_alloc` (`src/platform/screen.c:7-16`, `:58-71`),
and `struct Battery` names `power` first while `battery_alloc` sets the queues first (`src/platform/battery.c:8-13`, `:42-46`).
The blank-line rule in `openspec/config.yaml` binds a body alone,
and `blank-line-paragraphs`' design left a struct's members to `.clang-format`.
It is item 5 of the owner's cleanup of the C code before the constructor,
and the owner agreed its direction on 2026-12-09.

Decisions:

- **This change covers item 5 whole:**
  the rule in `config.yaml`'s Engineering section,
  and every struct under `src/` and `test/` brought to it in the same commit,
  not the rule alone: a rule the code breaks on landing is a false statement.
- **The rule binds every struct, a header's too,** not an instance's alone:
  it reads a list of fields wherever it stands, and `ViewState`, gathered from three writers, runs as flat as `Keymap`;
  a struct whose fields make one value is one group, so the value types stay as they are (`design.md`).
- **An instance's fields and its `alloc` keep one order,**
  not the fields by meaning alone:
  `malloc` leaves a field unset unless `alloc` sets it, and a reader checks that by reading the two side by side.
  Where `alloc`'s order is forced the fields follow it; where it is not, `alloc` follows the fields.
- **No behavior moves:** lines move and empty lines are added, which the implementation proves;
  no struct that moves a field is initialized by position, copied by bytes or saved (`design.md`).
- **No spec delta: `.openspec.yaml` sets `skip_specs: true`,**
  as `blank-line-paragraphs` did:
  no requirement and no grep the specs run reads a struct's fields or an `alloc`'s order.
- **Relatively simple:** a mechanical regrouping, which the build, the tests and the proof check.
  It is implemented on `feature/instance-field-paragraphs` all the same,
  by the owner's call of 2026-12-09 that every plan of this cleanup gets its own branch.
- **It builds on `constants-grouped-by-element`, then `source-file-skeleton`:**
  the first adds 20 structs of one value each, the second moves structs whole to the top of their files' types;
  neither changes a field or an `alloc`.
- **It leaves the casts in `src/ui/` to `coordinate-types-in-order`,** which follows it.
- **It lands as `refactor: group every struct's fields by meaning`.**

## What Changes

- `openspec/config.yaml`'s Engineering section gains the rule on a struct's fields.
- 17 structs take empty lines between their groups; `App`, `Battery`, `Keymap`, `Screen` and the test's `LayoutSource` move fields,
  and `keymap_alloc`, `app_alloc` and `layout_source_fake_alloc` move statements to match.

## Capabilities

### New Capabilities

None.

### Modified Capabilities

None: the change sets `skip_specs: true`.

## Impact

`openspec/config.yaml` and the files `design.md`'s table names, under `src/core/`, `src/platform/`, `src/ui/` and `test/`.
`.clang-format`, the specs, `README.md` and `docs/` stay as they are.
