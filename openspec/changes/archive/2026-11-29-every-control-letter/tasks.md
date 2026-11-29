# Tasks

Task 1.1 closes `app-build`'s `Every letter named`, `Each letter's own code` and `A row for every key`.
The change holds no rule of the core, so no task opens with a failing test:
1.1 opens with the scenarios' counts as `develop` gives them.
Build, lint, clang-tidy and docs-build are `mise run build`, `mise exec -- ufbt lint`, `mise run clang-tidy` and `mise run docs-build`.
No task takes the device (`design.md`, Decisions).

## 1. The letters

- [x] 1.1 Note what the spec's three scenarios print, 4, 4, and 11 twice, and `mise run test`'s `ok` lines, 130, each expected. Give `transport_key.h` its 22 letters and `transport_hid.c` their rows, per the design. Check: the scenarios print 26, 26, and 33 twice; `mise run test` prints 130 `ok` lines; build, lint and clang-tidy exit 0.
  Measured on `develop`: 4, 4, 11 and 11; 130 `ok`. After: 26, 26, 33 and 33; 130 `ok`.
- [x] 1.2 Write the architecture page's row for `transport_key.h`, per the design. Check: docs-build exits 0; `internals-guide`'s `Files` holds.

## 2. Close

- [x] 2.1 Check: `mise run test`, build, lint, clang-tidy, docs-build, `mise exec -- prek run --all-files` and `mise exec -- openspec validate every-control-letter --strict` exit 0; `git status --short` lists the proposal's Impact and this change's files alone; `wc -w` holds the budgets.

## Workflow follow-up

- After `mise exec -- openspec archive every-control-letter -y`, `git diff --numstat -- openspec/specs` prints `19 0` for `app-build`,
  and `mise exec -- openspec validate --specs --strict` prints `Totals: 32 passed, 0 failed (32 items)`, each expected.
