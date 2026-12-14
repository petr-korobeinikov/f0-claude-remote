# Spec Delta

## MODIFIED Requirements

### Requirement: The task cuts the release
`mise run release <name>` on `develop` SHALL start `release/<name>`,
write `fap_version="<name>"` into `application.fam`, regenerate `CHANGELOG.md`,
put the release's section on top of `.catalog/changelog.md`, build the app,
commit those three files alone as `chore: release <name>`,
finish the branch, which tags `v<name>`, return to `develop`,
and push `main`, `develop` and the tag to `origin` atomically.

#### Scenario: First release
- **WHEN** `mise run release 0.1` runs on `develop`, no tag existing
- **THEN** its output reads `Target: 7, API: 88.2` before the commit's hook lines, ending on `develop`;
  `release/0.1` is gone; `main` and `develop` hold one `chore: release 0.1` commit, changing those three files alone;
  `application.fam` holds one `fap_version="0.1",` line, right after `fap_category`;
  and `git ls-remote origin` shows `main`, `develop` and `v0.1` where `git rev-parse` does

#### Scenario: Next release
- **WHEN** `mise run release 0.2` runs after `v0.1`
- **THEN** `application.fam` holds one `fap_version` line, reading `0.2`

#### Scenario: Next major release
- **WHEN** `mise run release 1.0` runs after `v0.4`
- **THEN** `application.fam` holds one `fap_version` line, reading `1.0`, and `v1.0` is the latest tag

### Requirement: A wrong or failed release changes nothing
The task SHALL exit non-zero, branches, tags and worktree untouched,
on a name not `MAJOR.MINOR`, or neither the latest tag's `MINOR` plus one
nor its `MAJOR` plus one with `MINOR` at `0` (`0.1` with no tag),
a branch not `develop`, an unclean worktree or no `.png` in `asset/screenshot/`, each refused in a `release:` line,
and when a step before the release commit fails.
After that commit it SHALL undo nothing: git-flow-next resumes the finish, and the push is rerun.

#### Scenario: Nothing changed
- **WHEN** it runs as `0.1.1`, as `0.3` after `v0.1`, as `0.6`, `1.1` or `2.0` after `v0.4`, on `main`, with a file edited,
  over a commit with no `.png` in `asset/screenshot/`, or over one that breaks the build
- **THEN** each run exits non-zero, and HEAD, `git show-ref --heads --tags` and `git status --short` print as before

#### Scenario: Push fails
- **WHEN** the push of `mise run release 0.2` fails
- **THEN** the run exits non-zero on `develop`, `v0.2` kept, and the push rerun by hand lands all three refs
