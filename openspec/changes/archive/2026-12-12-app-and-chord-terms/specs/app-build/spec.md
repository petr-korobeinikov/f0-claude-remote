# Spec Delta

## RENAMED Requirements

- FROM: `### Requirement: A build yields the application package`
- TO: `### Requirement: A build yields the app package`
- FROM: `### Requirement: Tasks build the application and start it on the device`
- TO: `### Requirement: Tasks build the app and start it on the device`

## MODIFIED Requirements

### Requirement: A build yields the app package
Building from the repository root SHALL produce a package for hardware target 7
against the pinned SDK's API.

#### Scenario: Successful build
- **WHEN** `mise exec -- ufbt` runs at the root
- **THEN** it exits 0, `dist/f0_claude_remote.fap` exists and the log reads `Target: 7, API: 88.2`

### Requirement: Tasks build the app and start it on the device
`mise run build` SHALL build the app,
and `mise run launch` SHALL build it, upload it to the device and start it.

#### Scenario: Build
- **WHEN** `mise run build` runs
- **THEN** it exits 0 and `dist/f0_claude_remote.fap` exists

#### Scenario: Launch
- **WHEN** `mise run launch` runs with the device unlocked on USB
- **THEN** it exits 0 and its log reads `Launching app: /ext/apps/Bluetooth/f0_claude_remote.fap`

#### Scenario: Device locked by PIN
- **WHEN** `mise run launch` runs while a PIN locks the device, which drops its USB console
- **THEN** it exits non-zero
