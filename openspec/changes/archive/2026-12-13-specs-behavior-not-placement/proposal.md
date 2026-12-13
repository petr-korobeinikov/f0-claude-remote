# Proposal

## Why

The main specs say where the code keeps a behavior, which OpenSpec 2.3.0 keeps out of a spec:
"If implementation can change without changing externally visible behavior, it likely does not belong in the spec",
and a spec avoids "Internal class/function names"
([Concepts](https://github.com/Fission-AI/OpenSpec/blob/v2.3.0/docs/concepts.md#what-a-spec-is-and-is-not)).
An audit of 2026-12-13 found 25 of `host-tests`' 27 requirements stating a behavior other specs own,
wrapped in "decided in `src/core/`", a suite that "SHALL pin" it and a `git grep` over `src/`;
the three `*-state` specs, whose ids name where a behavior is held, hold 5 requirements of the same shape;
and 28 lines of 7 other specs name the code's own files, functions or types.
A function renamed fails those scenarios with no behavior changed, so every refactor of the core edits the specs.
The owner asked on 2026-12-13 for the specs to meet the docs.

- **How hard:** complex - 8 behaviors move into the specs that own them, carried whole, and three specs retire;
  planned and implemented on `feature/specs-behavior-not-placement`.
- **Rigor:** lite - no API, contract, migration or security in it.
- **This change covers the audit's three reports, minus two groups split off:**
  scenarios voiced through the core ("the core answers", "the choice's suite reads"), about 55 lines in 14 specs,
  and the "suite SHALL pin" clauses that go with them - `options-list`, `options-file`, `options-scroll`, `options-rows`,
  `options-layout-row`, `layout-choice`, `layout-choice-previous`, `layout-rejection`, `layout-block-rejection`, `layout-kept-file` -
  since rewriting them as checks on the device needs an audit of its own;
  it is the next change, planned once this one is archived.
- **Builds on `develop` alone;** no change is in flight.
- **Lands as `docs(specs): state behavior, not code placement`.**
- **A behavior stated only in a removed requirement moves to the spec that owns it, in the same change** -
  since `layout-folder`'s `A layout file's cells take the buttons` binds the older specs' texts to the built-in layout,
  so what a layout file's cells do is said nowhere else:
  their keys' order (`layout-actions`), their flash's length (`app-screen`), the release that ends their voice (`button-actions`),
  no XP for a file's `/clear` keys (`dolphin-deeds`), the next layout's cell confirming nothing,
  a press from before a move not acting (`layout-switch`), and an OK tap from before the link moved leaving the notice (`layout-notice`).
- **`host-tests` keeps `A task runs the tests on the host` and `Tests stay out of the package`** -
  the Developer's task and the package's boundary, each a command and what it observes.
- **`app-build`'s `Every key has its code` is removed, reversing `retire-process-specs`, which kept it as tooling** -
  since each of its four scenarios counts identifiers in source, and what a key sends is `layout-keys`' `Every key by its name`.
- **A requirement that loses a scenario is removed and added back under a new name** -
  OpenSpec 2.3.0 refuses a MODIFIED block that omits a scenario the main spec has (`openspec validate --strict`, run on this change);
  the one reference to a renamed requirement, in `layout-switch`, follows it.
- **`main-screen`'s dots drop their reference to `host-tests`** -
  `docs/domain.md`'s Unassigned already says which half is meant,
  and `layout-actions` drops a block's cell that gives a label with no action, so no cell is labeled and unassigned.
- **Terms and lasting decisions: none;** `docs/` is untouched.

## What Changes

- `openspec/specs/options-state/`, `layout-switch-state/` and `layout-notice-state/` are removed on archive.
- `host-tests` keeps 2 requirements of 27.
- `layout-actions`, `app-screen`, `button-actions`, `dolphin-deeds`, `layout-switch` and `layout-notice` gain what moves to them.
- `app-build`, `app-screen`, `status-row`, `layout-across-launches`, `ide-navigation`, `device-debug` and `internals-guide`
  lose the code's names and the `git grep` scenarios; `main-screen` loses its reference to `host-tests`.

## Capabilities

### New Capabilities

None.

### Modified Capabilities

- `host-tests`: 25 requirements removed.
- `options-state`: both requirements removed; the capability retires.
- `layout-switch-state`: both requirements removed, their behavior moving to `layout-switch`; the capability retires.
- `layout-notice-state`: its requirement removed, one clause moving to `layout-notice`; the capability retires.
- `layout-actions`: `An action sends keys, starts voice or names the next layout` gives the keys' order.
- `app-screen`: `A sent action flashes its element` gives a file's cells their flash;
  `The main screen draws the cells it is handed` becomes `The main screen shows the layout's labels`.
- `button-actions`: `Voice ends on its own button's release` added.
- `dolphin-deeds`: `Dictations and /clear earn XP` gives a file's `/clear` keys none.
- `layout-switch`: `The next layout's cell opens the next file` confirms nothing;
  `A press made under one layout does not act under the next` added;
  `The layout in use stands while the next is tried` follows `status-row`'s new name.
- `layout-notice`: `A tap from before the link moved leaves the notice` added.
- `main-screen`: `An unassigned half shows dots` drops its reference to `host-tests`.
- `status-row`: `The status row says there is no next layout` becomes `The status row reads No next layout`.
- `layout-across-launches`: `The layout moved to opens at the next launch` becomes `The layout moved to is kept for the next launch`.
- `app-build`: `The sources pass the checks picked for C` names no code; `Every key has its code` removed.
- `ide-navigation`, `device-debug`, `internals-guide`: their scenarios name no source file.

## Impact

- 17 main specs on sync, three of them removed. Code, tests, build, docs and behavior unchanged.
