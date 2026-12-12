# Spec Delta

## REMOVED Requirements

### Requirement: The app's pictures live under `asset/`
**Reason**: A process rule: `.claude/rules/engineering.md` gives `asset/` its three folders.
**Migration**: The rule stands there; the site's links into `asset/screenshot/` move to `.claude/rules/project-engineering.md`.

### Requirement: An undecided enumerator stops the build
**Reason**: A process rule: `.claude/rules/engineering.md` has a `switch` over an enum name every enumerator, with no `default:`.
**Migration**: The rule stands in `.claude/rules/engineering.md`.

### Requirement: No table decides for a mode or an action
**Reason**: A process rule: `.claude/rules/engineering.md` lets an enum a `switch` is over index no table.
**Migration**: The rule stands in `.claude/rules/engineering.md`.

### Requirement: A table is as long as its enum
**Reason**: A process rule: `.claude/rules/engineering.md` sizes a table by its enum's `…MAX`.
**Migration**: The rule stands there; a list no enum indexes, counted by `sizeof`, moves to `.claude/rules/project-engineering.md`.
