# Tasks

## 1. Archived deltas name the values

- [x] 1.1 In each of the 25 files `rg -l -P '\b\d+(\.\d+)?\s?(dp|sp|px|pt)\b' openspec/changes/archive --glob '**/specs/**'` lists, replace each flagged phrase with the name or relation this change's deltas use, or for a sentence no live spec keeps, a relation in the same names, keeping the rest of the sentence (design.md - Decisions); check: the rg lists nothing, and `git diff --stat -- openspec/changes/archive` touches those 25 files alone.
  102 lines rewritten, 25 files; `hold-fits-its-label`'s older scenarios keep its own rule, "the label at half the spare pixels".

## 2. Integration

- [x] 2.1 In a copy of the repository, run `openspec archive spec-values-by-name -y`, then `openspec archive plate-fit-sums-once -y`; check there: `openspec validate --specs --strict` flags no spec it did not flag before, and `prek run --all-files` passes `specs (no dp, sp, px or pt values)`.
  58 of 58 before and after; `archived changes` fails there on the two trial archives alone, their tasks unticked.
- [x] 2.2 Run `mise run test`; check: green, the suite count and test total as before, no file under `src/` or `test/` in `git status`.
  258 tests, as before.

## Workflow follow-up

- Run `openspec-verify-change`, then `openspec-archive-change` with its sync, inside this change's commit on `feature/update-copier-f0`.
