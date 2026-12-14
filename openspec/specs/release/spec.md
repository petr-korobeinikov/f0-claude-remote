# release Specification

## Purpose

Cuts a release by one command on `develop` and publishes its GitHub Release from the pushed tag, a draft until every job has passed.

## Requirements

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

### Requirement: A version tag publishes a Release
A pushed tag `v<name>` SHALL run `ci.yml`'s jobs and, once they pass and the tag's commit holds `fap_version="<name>"`,
build the app and draft the Release `v<name>`,
with the notes `git-cliff --current --strip all` prints there and `f0_claude_remote.fap` attached.
The run's last job SHALL publish the draft, once every other job has passed.

#### Scenario: Triggers
- **WHEN** `release.yml`'s `on` is read
- **THEN** it holds `push` limited to tags of the form `v<MAJOR>.<MINOR>`, and nothing else

#### Scenario: Version check
- **WHEN** the check runs on a commit whose `application.fam` lacks `fap_version="<name>"`
- **THEN** it exits non-zero, naming the tag, before anything is built

#### Scenario: Published last
- **WHEN** `release.yml`'s jobs are read
- **THEN** the `draft` job creates the Release as a draft, and the `publish` job alone publishes it;
  `publish` needs `flipper-apps-catalog`, which needs `draft`, which needs `ci`, and no job sets `if`

#### Scenario: On GitHub
- **WHEN** `mise run release 0.1` pushes `v0.1`
- **THEN** every job of its `release` run succeeds, `publish` last,
  and `gh release view v0.1` shows a published, immutable Release with those notes and one asset, `f0_claude_remote.fap`

### Requirement: The release's inputs are pinned and its token scoped
`release.yml` SHALL take actions by commit, mise at one version, tools as `mise.lock` records them
and the SDK at `FLIPPER_SDK_VERSION`, restore no cache,
and give write access to the jobs that draft and publish the Release alone.
The runner's `gh`, like its `cc`, stays unpinned.

#### Scenario: Read off the workflow
- **WHEN** `release.yml` is read
- **THEN** each `uses:` names a 40-hex commit, each `jdx/mise-action` step sets `version: 2026.11.2` and `cache: false`,
  each checkout sets `persist-credentials: false`, and `write` appears in the `draft` and `publish` jobs' `permissions` alone

### Requirement: A tag has one Release
A run SHALL draft no Release for a tag that has one already, draft or published.

#### Scenario: A Release exists
- **WHEN** the `draft` job reaches its last step while `gh release view v<name>` finds a Release
- **THEN** the step exits non-zero, naming the tag, and `gh release create` does not run
