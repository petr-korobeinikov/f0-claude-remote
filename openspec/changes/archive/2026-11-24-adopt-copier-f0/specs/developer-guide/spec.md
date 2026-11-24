# Spec Delta

## MODIFIED Requirements

### Requirement: Development holds the moved lines
The six pages SHALL hold `CONTRIBUTING.md`'s opening and `## Toolchain`
and the README's `## Debugging`, as they stood before `docs-development` moved them:
`### The probe` and the board's risks on Debug probe, the rest of `## Debugging` on Debugging.

#### Scenario: Moved
- **WHEN** each line of those sections is searched in the six pages
- **THEN** every line is found but headings, the links the move rewrites,
  and `setup`'s, which Toolchain extends with git-flow and the hooks
