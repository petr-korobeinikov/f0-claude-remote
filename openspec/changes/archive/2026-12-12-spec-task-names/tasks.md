# Tasks

## 1. Integration

- [x] 1.1 In a copy of the repository, run `openspec archive spec-task-names -y`; check there: `openspec validate --specs --strict` flags no spec it did not flag before, and `rg -n 'docs-build|docs-dev\b|check-workflow' openspec/specs` prints nothing.
  58 of 58 before and after.
- [x] 1.2 Run `mise run docs:build` and `mise tasks ls`; check: the build exits 0, the list names `docs:build`, `docs:serve` and `workflow:check`, `.mise/tasks/workflow/check` passes `--secret GITHUB_TOKEN=`, and `git status --short` shows only `openspec/`.

## Workflow follow-up

- Run `openspec-verify-change`, then `openspec-archive-change` with its sync, inside this change's commit on `feature/update-copier-f0`.
