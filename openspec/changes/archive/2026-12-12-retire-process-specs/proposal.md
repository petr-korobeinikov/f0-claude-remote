# Proposal

## Why

`c5af242` brought the copier-f0 context, under which process rules live in `.claude/rules/` and are no capability.
Eight live requirements in three specs still state how the code is written, not what the app or its tooling does:
`source-layers` holds three, `app-build` four, `host-tests` one.
Six of them retell `.claude/rules/engineering.md`, which `c5af242` also brought;
two hold this project's own rules that no rules file carries yet.
A spec that repeats a rules file drifts from it, and the next agent reads two sources for one rule.
It is the fourth item of the owner's spec cleanup after the template update.

| Requirement | Spec | Its rule now |
| --- | --- | --- |
| Every source file sits in its layer's folder | `source-layers` | `engineering.md`: "Sources live in `src/`, one folder per layer" |
| Includes point down the layers | `source-layers` | `engineering.md`: "An include crosses a layer downward only" |
| One state crosses to the UI | `source-layers` | `engineering.md`'s "`view` … only renders the state it is handed", the rest moves to `project-engineering.md` |
| The app's pictures live under `asset/` | `app-build` | `engineering.md`'s `asset/` paragraph; the site's links into `asset/screenshot/` move to `project-engineering.md` |
| An undecided enumerator stops the build | `app-build` | `engineering.md`: "A `switch` over an enum names every enumerator and has no `default:`" |
| No table decides for a mode or an action | `app-build` | `engineering.md`: "An enum a `switch` is over … indexes no table" |
| A table is as long as its enum | `app-build` | `engineering.md`'s `…MAX` rule; a list no enum indexes, counted by `sizeof`, moves to `project-engineering.md` |
| The logic needs no SDK | `host-tests` | `engineering.md`: "The deterministic core includes no Flipper SDK header" |

- **How hard:** relatively simple - requirements leave the specs and three rules enter a rules file, no code changes;
  planned and implemented on `feature/update-copier-f0`, by the owner's call that the cleanup rides on the update's branch.
- **Rigor:** lite - no API, contract, migration or security in it.
- **This change covers the item whole.**
- **Builds on `c5af242` alone;** no change in flight touches these eight requirements.
- **Lands as `docs(specs): move process rules out of the specs`.**
- **What a requirement adds to `engineering.md` moves to `.claude/rules/project-engineering.md`, not dropped** -
  since a rule an owner approved in a spec is still settled, and `project-*.md` is where `CLAUDE.md` puts the project's own rules.
- **A requirement that guards what a build, a check or a package does stays** -
  `The sources follow Flipper's format`, `The sources pass the checks picked for C`, `Every key has its code`,
  `A task runs the tests on the host`, `Tests stay out of the package` -
  since each names a command and what it observes, which is the tooling's behavior.
- **`source-layers` retires whole** (`retire_capabilities: true`), its last requirement moving out with the other two.
- **`label-width-once`'s task 3.1 and `plate-fit-sums-once`'s task 4.1 name "`source-layers`' greps";**
  each is fixed in place when implemented, as `spec-task-names` settled for the queued plans.
- **Terms and lasting decisions: none;** `docs/` is untouched.

## What Changes

- `openspec/specs/source-layers/` is removed on archive.
- `app-build` loses four requirements, `host-tests` one.
- `.claude/rules/project-engineering.md` gains the one-state rule, the `sizeof` rule and the screenshots' links.

## Capabilities

### New Capabilities

None.

### Modified Capabilities

- `source-layers`: all three requirements removed; the capability retires.
- `app-build`: `The app's pictures live under asset/`, `An undecided enumerator stops the build`, `No table decides for a mode or an action` and `A table is as long as its enum` removed.
- `host-tests`: `The logic needs no SDK` removed.

## Impact

- Two main specs shorter and one gone on sync; one rules file longer. Code, tests, build and behavior unchanged.
