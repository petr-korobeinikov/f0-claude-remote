## MODIFIED Requirements

### Requirement: A terminal debugs the application on the device
`mise run debug` SHALL open GDB on the device in the terminal, with the same symbols.

#### Scenario: Firmware matches its symbols
- **WHEN** `mise run debug` starts with the device running the pinned firmware
- **THEN** every section `compare-sections` reports reads `matched`

#### Scenario: Leaving the terminal session
- **WHEN** the developer types `quit`
- **THEN** the task exits 0, the device keeps running and an application started later runs normally

### Requirement: Debugging stays inside the project
GDB SHALL run on the toolchain's interpreter, without the developer's Python packages,
and write nothing outside the project and temp.

#### Scenario: User site in CLion's GDB
- **WHEN** a CLion session evaluates `python import site; print(site.ENABLE_USER_SITE)`
- **THEN** it prints `False`

#### Scenario: Terminal session under denial
- **WHEN** `ufbt blackmagic` runs with writes denied outside the project and temp, under a throwaway `HOME`
- **THEN** that `HOME` stays empty
