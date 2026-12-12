# Tasks

## 1. Integration

- [x] 1.1 In a copy of the repository, run `openspec archive rename-unassigned-look -y`; check there: `openspec validate --specs --strict` flags no spec it did not flag before, `openspec/specs/unassigned-look/` is gone, and `rg -n 'unassigned-look' openspec/specs docs` prints nothing.
  58 of 58 before and after.
- [x] 1.2 In that copy, run `rg -n '\(\d+, \d+\)|\bx \d+|rows? \d+|\d+ by \d+|spare pixel' openspec/specs/unassigned-halves`; check: it prints nothing, and each scenario keeps its name and its WHEN.
  `Cross on the board`'s WHEN gains `main-screen`'s before `Halves on the board`, as its Tread twin names it.

## Workflow follow-up

- Run `openspec-verify-change`, then `openspec-archive-change` with its sync, inside this change's commit on `feature/update-copier-f0`.
