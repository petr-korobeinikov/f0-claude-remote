# Tasks

## 1. Integration

- [x] 1.1 In a copy of the repository, run `openspec archive retire-moved-lines -y`; check there: `openspec validate --specs --strict` flags no spec it did not flag before, and `rg -n 'moved lines' openspec/specs` prints nothing.
  57 of 57 passed before and after; `developer-guide` keeps four requirements.

## Workflow follow-up

- Run `openspec-verify-change`, then `openspec-archive-change` with its sync, inside this change's commit on `feature/update-copier-f0`.
