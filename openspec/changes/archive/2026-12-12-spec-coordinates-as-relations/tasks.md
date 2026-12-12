# Tasks

## 1. Integration

- [x] 1.1 In a copy of the repository, run `openspec archive spec-coordinates-as-relations -y`; check there: `openspec validate --specs --strict` flags no spec it did not flag before, and `rg -n -e '\b(x|rows?)\s+\d' -e '\d+\s*\.\.\s*\d+' -e '\b\d+ rows? (lower|under)\b' -e '\bof \d+ rows\b' openspec/specs` prints nothing.
  57 of 57 before and after, 22 requirements modified; the rg prints nothing.
- [x] 1.2 Run `mise exec -- prek run --all-files` and `mise run test`; check: both exit 0, and `git status` shows no file under `src/` or `test/`.
  Both exit 0; 258 tests, as before.

## Workflow follow-up

- Run `openspec-verify-change`, then `openspec-archive-change` with its sync, inside this change's commit on `feature/update-copier-f0`.
