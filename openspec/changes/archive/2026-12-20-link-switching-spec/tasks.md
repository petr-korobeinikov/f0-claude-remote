# Tasks

## 1. Close

- [x] 1.1 Run every check on the whole change. Verify: `mise run test` passes 261 tests; `mise exec -- prek run --all-files` and `mise exec -- openspec validate link-switching-spec --strict` exit 0; `git status --short` lists this change's files alone.
  The plan is committed, so the files are counted by `git diff --name-only a4192d9`: this change's five alone.

## Workflow follow-up

- `openspec-verify-change` holds each scenario to the line, the test or the source the design names.
- After the owner's review in CLion, `openspec-archive-change` with the spec synced, in one commit.
