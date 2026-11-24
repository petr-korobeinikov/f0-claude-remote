# Proposal

## Why

This repository was born from the cookiecutter `sdd-openspec` (`e13184c` lays its files), not from copier-f0:
it holds no `.copier-answers.yml`, so `copier update` cannot reach it,
and what the template has fixed since arrives here by hand or not at all.
Laid over a clone of `develop` at copier-f0's `v2026.11.0` with this app's answers, `debug/` and `catalog/` moved first,
the template leaves 92 files identical, rewrites 25 and adds `.copier-answers.yml`.
The 25 hold the template's work this repository lacks, listed under What Changes,
and the app's own text, which the skeleton would replace.
The owner asked for it on 2026-11-24.

Decisions:

- **Copier lays the template over the tree once, `copier copy --overwrite`,**
  not by hand:
  Copier's FAQ applies `copy` to a preexisting project (`docs/faq.md:3-13`, 9.19.1),
  and it writes `.copier-answers.yml` itself, which its docs forbid editing by hand (`docs/updating.md:100-104`).
- **Each file Copier rewrites is taken, kept or merged, as `design.md`'s table says,**
  the template's machinery taken, the app's own text kept.
- **The screenshots stay listed by hand in `release.yml`,**
  not read from `asset/screenshot/` in name order, as the template reads them:
  name order opens with `main-usb.png`, the list with `main.png` (`release.yml:101-108`).
- **The lockfiles stay as their tools wrote them here,**
  `mise.lock` at format 3 against the template's 4, `skills-lock.json` at 1 against 2:
  only mise writes `mise.lock` (`openspec/config.yaml:55`),
  and `npx skills` writes `skills-lock.json` (`docs/contributing/workflow.md:40`, the `npx-skills` skill).
- **The license is named `GPL-3.0-only`,**
  the template's one GPL choice (`copier.yml`) and `f0-foobar`'s answer,
  where `README.md:79` and `zensical.toml:9` read `GPL-3.0`; `LICENSE` is the same text.
- **The adoption waits for a copier-f0 release that fixes three defects the probes found in its files,**
  not patched here:
  - in a fresh clone, `setup`'s `git flow init --force` (`template/.mise/tasks/setup:12`) makes `main` at `HEAD` and checks it out:
    here on `36daa39`, `origin/main` being `afaf7a2`; `f0-clicker` alike;
  - `copier update`, even to the release recorded, lays the template's placeholder over the app's icon:
    the diff it re-applies is text, which loses a binary's change unless its path is skip-if-exists (`copier/_main.py:505`, `:1538-1599`);
  - `prek.toml`'s `check-merge-conflict` runs without `--assume-in-merge`, which Copier's docs ask for (`docs/updating.md:62-74`):
    `git commit -a` over an update's markers passed it.

  The first task checks all three on the release it takes.
- **Complex, so implemented on `feature/adopt-copier-f0`:**
  25 files across tasks, workflows, IDE and docs, two new capabilities, another repository's release first.
- **It builds on `develop` alone here,** and on that copier-f0 release.
- **It lands as `chore: adopt the copier-f0 template`.**

## What Changes

- `.copier-answers.yml`, written by Copier, records `gh:petr-korobeinikov/copier-f0`, its release and the answers.
- `debug/` moves to `.debug/` and `catalog/` to `.catalog/`, with every path that names them.
- `setup` also writes git-flow's model and installs the hooks;
  `test` and `clang-tidy` take `src/` and `test/` at any depth;
  `release` refuses an `asset/screenshot/` with no `.png`.
- `release.yml`'s Flipper Apps Catalog job takes the template's paths, quoting and name variable, and keeps its list.
- `.gitignore` opens `.idea/` against a user-wide ignore; `check-merge-conflict` takes `--assume-in-merge`.
- `hooks-and-ci.md`, `toolchain.md`, `release.md` and `host-tests.md` follow;
  the README and the site's footer name `GPL-3.0-only`.

## Capabilities

### New Capabilities

- `clone-setup`: `mise run setup` readies a clone for the workflow, git-flow's model and the hooks, its branches left as they were.
- `template-updates`: the project records copier-f0 and its answers; an update keeps the app's files, and its conflicts cannot be committed.

### Modified Capabilities

- `apps-catalog`: the catalog's files live under `.catalog/`.
- `developer-guide`: the moved lines spare `setup`'s, which Toolchain extends with git-flow and the hooks.
- `flipper-apps-catalog-submission`: the manifest names `.catalog/`.
- `release`: the release commit writes `.catalog/changelog.md`, and the task refuses an `asset/screenshot/` with no `.png`.
- `toolchain-isolation`: the sandbox holds `setup`'s SDK deploy and build, not the git-flow and hooks before them.

## Impact

The files of `design.md`'s table, the two moves and `.copier-answers.yml`.
No file under `src/`, `test/` or `asset/` changes.
In copier-f0: its `setup`, `copier.yml` and `prek.toml`, in its next release.
