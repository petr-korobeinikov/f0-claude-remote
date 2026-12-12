# Spec Delta

## RENAMED Requirements

- FROM: `### Requirement: A terminal debugs the application on the device`
- TO: `### Requirement: A terminal debugs the app on the device`

## REMOVED Requirements

### Requirement: CLion debugs the application on the device
**Reason**: Its name and a scenario's said `the application`; OpenSpec keeps a modified requirement's scenario names, so it is added again as `CLion debugs the app on the device`.
**Migration**: None; the behavior and every scenario stand under the new name.

### Requirement: A finished session leaves the device safe
**Reason**: A scenario's name said `the application`; OpenSpec keeps a modified requirement's scenario names, so it is added again as `A CLion session ends with the device safe`.
**Migration**: None; the behavior and every scenario stand under the new name.

## ADDED Requirements

### Requirement: CLion debugs the app on the device
CLion SHALL connect to the running device through the probe,
stop when an app loads, then honor breakpoints set in our sources.

#### Scenario: Breakpoint before the app starts
- **WHEN** `Debug` connects, a breakpoint sits in `app.c`, `Launch` runs and the load stop is resumed
- **THEN** CLion stops on that line and shows its local variables

#### Scenario: Stepping over a firmware call
- **WHEN** Step Over runs on a line calling the firmware
- **THEN** CLion stops on the next line of our source

#### Scenario: Load stop without firmware sources
- **WHEN** an app loads during a session
- **THEN** CLion stops in disassembly with the firmware's function name, and no source file is needed

### Requirement: A CLion session ends with the device safe
Ending a CLion session SHALL leave the device running,
with no debug state that faults a later app start.

#### Scenario: After Stop
- **WHEN** Stop ends a CLion session
- **THEN** `furi_hal_debug_gdb_session_active` reads `false` on the next attach and the program counter lies in flash

#### Scenario: Starting the app afterward
- **WHEN** `mise run launch` runs after Stop, with no debugger attached
- **THEN** it exits 0 and the device's USB console still answers

## MODIFIED Requirements

### Requirement: A terminal debugs the app on the device
`mise run debug` SHALL open GDB on the device in the terminal, with the same symbols.

#### Scenario: Firmware matches its symbols
- **WHEN** `mise run debug` starts with the device running the pinned firmware
- **THEN** every section `compare-sections` reports reads `matched`

#### Scenario: Leaving the terminal session
- **WHEN** the developer types `quit`
- **THEN** the task exits 0, the device keeps running and an app started later runs normally
