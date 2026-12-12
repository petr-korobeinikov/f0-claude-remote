# Tasks

## 1. Rules

- [x] 1.1 Add to `.claude/rules/project-engineering.md` what the proposal's table moves there: the one state `view` draws from, set whole and drawn with its copy held; a list no enum indexes, counted by `sizeof`; the site's screenshots as links into `asset/screenshot/`. Check: each removed requirement's text is in `engineering.md` or there, and `mise exec -- prek run --all-files` exits 0.

## 2. Integration

- [x] 2.1 In a copy of the repository, run `openspec archive retire-process-specs -y`; check there: `openspec validate --specs --strict` flags no spec it did not flag before, `openspec/specs/source-layers/` is gone, and `rg -n 'source-layers' openspec/specs docs` prints nothing.
  58 of 58 passed before, 57 of 57 after: `source-layers` retired, none flagged.

## Workflow follow-up

- Run `openspec-verify-change`, then `openspec-archive-change` with its sync, inside this change's commit on `feature/update-copier-f0`.
