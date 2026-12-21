# Tasks

## 1. Close

- [x] 1.1 Run every check on the whole change. Verify: `mise run test` passes 261 tests; `mise exec -- prek run --all-files` and `mise exec -- openspec validate exiting-layout-and-xp-specs --strict` exit 0; `git status --short` lists this change's files and the four reworded specs alone.

## Workflow follow-up

- `openspec-verify-change` holds each scenario to the line, the test or the source the design names.
- After the owner's review in CLion, `openspec-archive-change` with the specs synced, in one commit.
