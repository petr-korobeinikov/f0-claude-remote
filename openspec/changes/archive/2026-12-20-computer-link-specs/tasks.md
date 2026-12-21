# Tasks

## 1. The terms

- [x] 1.1 Bring `docs/domain.md` in line with the design's table of terms: `Computer` in place of `Mac`, the three new terms, `Status row`, and `computer` in User, Keystroke, Keyboard layout and Link. Verify: `mise run docs:build` exits 0; `rg -n '\bMac\b|#mac\b' docs/domain.md` prints nothing; a read of the page.
- [x] 1.2 In the comments of `src/core/keymap.c` and `src/core/layout_builtin.c` write `computer` for `Mac`, and in `src/core/layout_choice.c` `macOS`. Verify: `rg -n '\bMac\b' src test` prints nothing; `git diff -- src` changes comments alone; `mise run test` passes 261 tests; `mise run build` exits 0.

## 2. Close

- [x] 2.1 Run every check on the whole change. Verify: `mise exec -- ufbt lint`, `mise run clang-tidy`, `mise exec -- prek run --all-files` and `mise exec -- openspec validate computer-link-specs --strict` exit 0; `git status --short` lists `docs/domain.md`, the three sources and this change's files alone.

## Workflow follow-up

- `openspec-verify-change` holds each scenario to the line or the test the design names.
- After the owner's review in CLion, `openspec-archive-change` with the specs synced, in one commit.
