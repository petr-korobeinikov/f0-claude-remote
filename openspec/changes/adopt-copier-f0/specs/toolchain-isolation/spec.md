# Spec Delta

## MODIFIED Requirements

### Requirement: Toolchain state stays inside the project
SDK, toolchain, build output and Python bytecode SHALL land inside the project,
however ufbt starts from its root.

#### Scenario: Started through mise
- **WHEN** `mise exec -- ufbt status state_dir` runs in any project directory
- **THEN** it prints `<root>/.ufbt`

#### Scenario: Started by full path
- **WHEN** ufbt runs by full path from the root, `UFBT_HOME` unset
- **THEN** `status state_dir` prints `<root>/.ufbt`

#### Scenario: Setup under denial
- **WHEN** `mise run setup` runs on a fresh clone
- **THEN** it exits 0, the SDK deployed and the app built with writes denied outside the project and temp,
  a throwaway `HOME` left empty, and `~/.ufbt` absent

#### Scenario: Shared runtime untouched
- **WHEN** a clean build follows a timestamp file
- **THEN** no file under the runtime or the venv is newer
