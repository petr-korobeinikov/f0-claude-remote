# Tasks

`design.md`'s Checks maps each scenario to its task.
Copier runs from copier-f0's clone as its README runs it, `GIT_CONFIG_*` included;
`adopt.sh` is `copier-adopt-probe/adopt.sh`, beside the repository.
Build, lint, clang-tidy and docs-build: `mise run build`, `mise exec -- ufbt lint`, `mise run clang-tidy`, `mise run docs-build`.
No task pushes to GitHub, opens a pull request, runs `act` on `release.yml` or holds a GitHub credential:
every clone's `origin` is local, and the job's step runs with a fake `gh` and no network.

## 1. The template

- [ ] 1.1 Pull copier-f0's clone and take its latest release, after `v2026.11.0`. Check: `adopt.sh <release> <dir>` reports the three defects fixed and overwrites only the table's files; a defect present or a file outside the table is a stop. Name the release under the task.

## 2. The adoption

- [ ] 2.1 `git flow feature start adopt-copier-f0`; `git mv debug .debug` and `git mv catalog .catalog`; then `copier copy --overwrite --defaults --vcs-ref <release>` from `gh:petr-korobeinikov/copier-f0` with the design's answers, into this checkout's absolute path. Check: Copier overwrites only the table's files and creates `.copier-answers.yml`.
- [ ] 2.2 Restore the kept files from the index, which holds the moves, and merge the merged ones, per the table. Check: after `git add -A`, `git diff --cached -M HEAD` shows the four moves at 100 %, `.copier-answers.yml` new, and otherwise only the taken lines.
- [ ] 2.3 Check: `mise run test` prints 125 `ok` lines, expected; build, lint, clang-tidy, docs-build, `mise exec -- prek run --all-files` and `mise exec -- actionlint -pyflakes=` exit 0; `mise run check-workflow` ends each job `Job succeeded`; `git grep -n -E '(^|[^./a-z_-])(debug|catalog)/' -- ':!openspec'` prints nothing; `developer-guide`'s line search misses only headings, the two links and `setup`'s line. Commit.

## 3. The behaviors

- [ ] 3.1 Clone the branch into scratch and run `mise trust`, `mise install` and `mise run setup` there, then `mise run setup` in this checkout. Check: `clone-setup`'s two scenarios, `Setup under denial` and `app-build`'s `After setup, build and lint` hold.
- [ ] 3.2 In that clone, `origin` a bare clone and `develop` at the branch's head, commit the removal of every `asset/screenshot/*.png` and run `mise run release 0.5`. Check: `Nothing changed` holds, refused in a `release:` line. Drop the commit.
- [ ] 3.3 Run `mise run release 0.5` there again. Check: `release`'s `First release` holds for `0.5`; `.catalog/changelog.md` opens with `v0.5:`, `- Name the sent action in the status row`, then `v0.4`'s file, as `git-cliff --config .catalog/cliff.toml --current` prints it at `v0.5`.
- [ ] 3.4 Run the `flipper-apps-catalog` step as `v0.5` under a fake `gh`, the network denied: its manifest read on upstream `main` failing, then answered with a blob `sha`. Check: the PUTs read `Add Claude Remote 0.5`, then `Update Claude Remote to 0.5`; `manifest.yml` holds `Manifest`'s fields, the eight screenshots in the list's order.
- [ ] 3.5 Run `copier update --skip-answered --vcs-ref :current:` on the clean checkout; read `.copier-answers.yml`. Check: `No drift` and `Answers` hold; 1.1's run held `The app's icon` and `Markers`.
- [ ] 3.6 With the owner, start CLion's `Debug`, no probe attached. Check: gdb sources `.debug/black_magic.gdb` and stops at the probe; if CLion's own copy still names `debug/`, the owner sets the profile's arguments to the tracked file's.

## 4. Close

- [ ] 4.1 Archive: `mise exec -- openspec archive adopt-copier-f0 -y`. Check: `mise exec -- openspec validate --specs --strict` prints `Totals: 32 passed, 0 failed (32 items)`, expected; 2.3's search over `':!openspec/changes/archive'` prints nothing; `wc -w` holds the budgets. Commit, the branch's last.

## Workflow follow-up

- The owner reviews `git diff develop...feature/adopt-copier-f0`;
  then `git flow feature finish adopt-copier-f0 --squash-message "chore: adopt the copier-f0 template"`.
