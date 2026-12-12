## MODIFIED Requirements

### Requirement: Pushes and pull requests are checked
`ci.yml` SHALL run on each push to `develop` or `main`, on each pull request
and when `release.yml` calls it, and on nothing else.

#### Scenario: Triggers
- **WHEN** the workflow's `on` is read
- **THEN** it holds `push`, limited to `develop` and `main`, `pull_request` and `workflow_call`

#### Scenario: On GitHub
- **WHEN** a commit whose jobs pass under `workflow:check` is pushed to `develop`
- **THEN** its `ci` run ends with `test`, `build`, `hygiene` and `docs` succeeded

### Requirement: The jobs run the local checks
Four parallel jobs on Linux SHALL run the host tests;
the SDK's deploy, the build, lint and the checks `.clang-tidy` names;
the hooks and the workflow linter over the whole tree, both running shellcheck;
and the site's build,
each step a command that runs the same on the Mac.

#### Scenario: Commands
- **WHEN** the jobs' steps are read
- **THEN** `test` runs `mise run test`;
  `build` deploys the SDK at `FLIPPER_SDK_VERSION` with `ufbt update --branch`, then runs `mise run build`, `mise exec -- ufbt lint` and `mise run clang-tidy`;
  `hygiene` installs `aqua:koalaman/shellcheck`, then runs `mise exec -- prek run --all-files` and `mise exec -- actionlint -pyflakes=`;
  `docs` runs `mise run docs:build`

#### Scenario: Shell checked
- **WHEN** a `.sh` file, an executable task under `.mise/tasks/` or a workflow's `run` step holds `echo $1`
- **THEN** the `shellcheck` hook fails on either file, and actionlint on the step, each naming SC2086

#### Scenario: Pinned SDK
- **WHEN** the `build` job's log is read
- **THEN** it reads `Target: 7, API: 88.2`

#### Scenario: Unbuilt checkout
- **WHEN** `mise exec -- prek run --all-files` runs in a checkout that has not built
- **THEN** it exits 0

### Requirement: Local workflow runs stay contained
`mise run workflow:check` SHALL run `ci.yml`'s jobs with no Docker socket,
no host network, no GitHub token and nothing written to the real `HOME`.

#### Scenario: Contained job
- **WHEN** a job container is inspected during a run
- **THEN** it mounts no Docker socket and its network is `bridge`

#### Scenario: No credential
- **WHEN** `.mise/tasks/workflow/check` is read
- **THEN** it passes an empty `GITHUB_TOKEN` secret, so `act` does not call `gh auth token`

#### Scenario: Local outcome
- **WHEN** it runs with a Docker daemon up
- **THEN** `test`, `build`, `hygiene` and `docs` each end `Job succeeded`
