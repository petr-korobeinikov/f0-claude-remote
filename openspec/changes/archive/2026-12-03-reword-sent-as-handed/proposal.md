# Proposal

## Why

This change covers what the chain's fourth link still owes, whole:
the requirement of `host-tests` that `fold-the-sent-actions` left as written for a change of its own
(`openspec/changes/archive/2026-12-03-fold-the-sent-actions/proposal.md:5-9`, `:26-27`).
Its scenario `Sent as handed` has the core perform "Enter, an arrow, Esc, effort high, effort max or clear"
(`openspec/specs/host-tests/spec.md:276`),
the nine actions that `9b17a03` folded into one:
`Action` names `ActionSend` where they stood (`src/core/action.h:5`),
and `actions_perform` taps the keys it is handed under that one case (`src/core/actions.c:19-21`).
`git grep -n -E 'Enter|arrow|Esc|[Ee]ffort|[Cc]lear' -- openspec/specs` prints 93 lines of 11 specs,
and that line alone has the core perform one of the nine.
The fold's design left the list to the next change (its `design.md:76`).

Decisions:

- **That line alone changes; the requirement's other 42 stand,**
  each true of the tree (`design.md`).
- **"Each action that flashes" and "each action that sends its cell's keys" stay**
  (`openspec/specs/host-tests/spec.md:201`, `:304`, `:337`, and `:308`'s "each of them"), not reworded to "the action":
  each names none of the nine and holds of the one,
  and their three requirements, carried whole, hold 565 words, 133, 229 and 203,
  against the 550 a spec document passes (`openspec/config.yaml:39-42`).
- **`options-state`'s `The buzz` stays** (`openspec/specs/options-state/spec.md:31-34`), not reworded for the one action:
  it names none, pointing at `button-actions`' list of what buzzes on the device,
  and the core answers yes for both actions the ten come to, the one that sends its cell's keys and the start of voice
  (`src/core/feedback.c:5-7`, `test/feedback_test.c:27-30`).
- **`button-actions`, `effort-control`, `prompt-control`, `dolphin-deeds`, `app-screen` and `options` stay,**
  not reworded for naming the nine:
  each says what a tap or a hold does on the device or on the Mac,
  which the built-in layout of the buttons still gives, cell by cell (`src/core/layout_builtin.c:15-62`),
  and the fold moved no frame, key, buzz, flash, label or deed (its `proposal.md:54`).
- **The requirement is MODIFIED and carried whole, 43 lines for the one,**
  not edited by hand under `skip_specs: true`:
  the archive applies a MODIFIED requirement, as it did the three of `main-screen-in-the-specs`
  (`openspec/changes/archive/2026-11-15-main-screen-in-the-specs/proposal.md:19-22`).
- **The actions' suite stands as it is,** not given a test for the reworded line:
  since the fold three of its tests perform `ActionSend` with one key, with two, and with no key first
  (`test/actions_test.c:18-49`, the fold's `design.md:57`).
- **Relatively simple, so implemented on `develop`:**
  one line of one spec, with no code, no test and no behavior changed.
- **It builds on `develop` alone:** `openspec list` shows no queued plan.
- **It lands as `docs(host-tests): name one sent action, not nine`,**
  not as a `refactor`, the type of the chain's seven changes, `af39e2c` to `9b17a03`:
  no line of `src/` or `test/` changes,
  and the four spec-only changes in `git log` took `docs`: `da428b5`, `5a92901`, `4eb4b85` and `94d61f2`.
- **Its scope is the capability, as `da428b5`'s was `bluetooth-link`,** not `openspec`, the scope of the other three:
  `changelog`'s `Nothing skipped shows` lets no entry of `CHANGELOG.md` carry that scope
  (`openspec/specs/changelog/spec.md:44-46`), and `5a92901`'s entry already breaks it (`CHANGELOG.md:50`).

## What Changes

- `Sent as handed` says of the action that sends its cell's keys what it said of the nine under six names.
- No requirement changes its meaning.

## Capabilities

### New Capabilities

None.

### Modified Capabilities

- `host-tests`: `The keys a tap or a hold sends come from the layout` has the core perform the one action that sends its cell's keys.

## Impact

`openspec/specs/host-tests/spec.md`, one line, written by the archive.
`src/`, `test/`, `README.md`, `docs/` and `.catalog/` stay as they are:
`git grep -n -E 'Action(Enter|Arrow|Esc|Effort|Clear)' -- . ':!openspec/changes/archive'` prints nothing,
and `docs/internals/architecture.md` names none of the nine (the fold's `proposal.md:72-73`).
