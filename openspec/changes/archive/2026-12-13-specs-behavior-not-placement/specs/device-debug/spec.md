## MODIFIED Requirements

### Requirement: The debugging steps are on the site
`docs/development/debug-probe.md` and `docs/development/debugging.md` SHALL state the device's preconditions,
the probe's setup and the steps of a session,
as commands and menu paths that work as written.

#### Scenario: Following the pages
- **WHEN** a reader starts from a powered-off device and follows `docs/development/debugging.md` in order
- **THEN** CLion stops on a breakpoint set in the app's sources


### Requirement: CLion debugs the app on the device
CLion SHALL connect to the running device through the probe,
stop when an app loads, then honor breakpoints set in our sources.

#### Scenario: Breakpoint before the app starts
- **WHEN** `Debug` connects, a breakpoint sits in the app's sources on a line its start reaches, `Launch` runs and the load stop is resumed
- **THEN** CLion stops on that line and shows its local variables

#### Scenario: Stepping over a firmware call
- **WHEN** Step Over runs on a line calling the firmware
- **THEN** CLion stops on the next line of our source

#### Scenario: Load stop without firmware sources
- **WHEN** an app loads during a session
- **THEN** CLion stops in disassembly with the firmware's function name, and no source file is needed
