# Tasks

## 1. The terms

- [x] 1.1 Bring `docs/domain.md` in line with the design's table of terms: `Layout in use`, `Voice screen`, `Voice-cut screen`, and the definitions of `Voice` and `Dictation`. Verify: `mise run docs:build` exits 0; a read of the page; the three specs use each term word for word.

## 2. Close

- [x] 2.1 Run every check on the whole change. Verify: `mise run test` passes 261 tests; `mise exec -- prek run --all-files` and `mise exec -- openspec validate button-and-voice-specs --strict` exit 0; `git status --short` lists `docs/domain.md` and this change's files alone.

## Workflow follow-up

- `openspec-verify-change` holds each scenario to the line, the test or the source the design names.
- After the owner's review in CLion, `openspec-archive-change` with the specs synced, in one commit.
