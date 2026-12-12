# Spec Delta

## REMOVED Requirements

### Requirement: Every source file sits in its layer's folder
**Reason**: A process rule: `.claude/rules/engineering.md` puts sources in `src/core/`, `src/ui/` and `src/platform/`.
**Migration**: The rule stands in `.claude/rules/engineering.md`.

### Requirement: Includes point down the layers
**Reason**: A process rule: `.claude/rules/engineering.md` lets an include cross a layer downward only.
**Migration**: The rule stands in `.claude/rules/engineering.md`.

### Requirement: One state crosses to the UI
**Reason**: A process rule on how the platform hands `view` its state; `.claude/rules/engineering.md` holds its first half.
**Migration**: The rest moves to `.claude/rules/project-engineering.md`.
