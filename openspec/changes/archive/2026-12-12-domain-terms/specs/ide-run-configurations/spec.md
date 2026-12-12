## MODIFIED Requirements

### Requirement: CLion leaves the worktree clean
Opening a fresh clone in CLion, and selecting the debug profile there,
SHALL leave no change that `git status` reports.

#### Scenario: First open
- **WHEN** CLion has opened a clone where `mise run setup` has run, finished the database import and closed
- **THEN** `git status --short` prints nothing

#### Scenario: Profile selection
- **WHEN** the developer selects `Flipper` and closes CLion
- **THEN** `git status --short` prints nothing

### Requirement: The debug profile needs one selection per clone
CLion SHALL offer the `Flipper` profile on first open,
and SHALL keep the selection once the developer makes it.

#### Scenario: Selecting the profile
- **WHEN** the developer selects `Flipper` and CLion restarts on the same clone
- **THEN** `Flipper` is still selected
