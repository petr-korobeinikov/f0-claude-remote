## MODIFIED Requirements

### Requirement: The sources pass the checks picked for C
The repository SHALL name its clang-tidy checks one by one in `.clang-tidy`,
and every `.c` and `.h` under `src/` SHALL pass them in the toolchain's `clangd`.
`mise run clang-tidy` SHALL build, read each of those files and fail at a finding, printing its file and its check,
whatever the caller's own clangd configuration says,
and SHALL leave the worktree as it found it.

#### Scenario: Clean
- **WHEN** `mise run clang-tidy` runs in a set-up clone
- **THEN** it exits 0, and `git status --short` prints what it printed before

#### Scenario: A finding
- **WHEN** a function in a source file under `src/` gains a closing `return;` and `mise run clang-tidy` runs
- **THEN** it exits non-zero and prints that file and `readability-redundant-control-flow`

#### Scenario: A finding in a header
- **WHEN** a declaration in a header under `src/` gains a `const` parameter passed by value and `mise run clang-tidy` runs
- **THEN** it exits non-zero and prints that header and `readability-avoid-const-params-in-decls`

#### Scenario: The caller's configuration
- **WHEN** the first finding stands and the task's script runs under a `HOME` whose clangd `config.yaml` removes `readability-redundant-control-flow`
- **THEN** it still exits non-zero

#### Scenario: Named one by one
- **WHEN** `git grep -c -E '^ +- .*\*' -- .clang-tidy` runs
- **THEN** it prints `.clang-tidy:1`, the opening `-*`

#### Scenario: In CLion
- **WHEN** a source file under `src/` that fills a static table with objects' addresses is open in CLion
- **THEN** the table carries no `cppcoreguidelines-interfaces-global-init` warning,
  and a closing `return;` typed into a function there is marked `readability-redundant-control-flow`


## REMOVED Requirements

### Requirement: Every key has its code
**Reason**: Each of its four scenarios counts identifiers in source; which keys the core names and the platform's table of codes are the code's.

**Migration**: `layout-keys`' `An action names its keys as Claude Code does` states that each key a file names gives its own key, with `Every key by its name`.
