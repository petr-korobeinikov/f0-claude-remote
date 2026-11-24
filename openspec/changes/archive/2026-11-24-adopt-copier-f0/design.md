# Design

## Context

See `proposal.md`, Why. No layer of the app changes.

| Fact | Where |
|---|---|
| Outside a terminal, `copy` stops at its first conflict without `--overwrite` | the probe |
| After the two moves, `.debug/black_magic.gdb` and `.catalog/cliff.toml` are among the 92 identical | the probe |
| The template's `test` prints the old one's 125 `ok` lines; its `find` hands `clang-tidy` the old glob's 48 files | the probe |
| An update lays the new release over the project and re-applies the project's own changes as `git diff-tree` text: a binary's change is lost; a skip-if-exists path is left out of both | `copier/_main.py:505`, `:1399-1599`, 9.19.1 |
| A line the template alone changes arrives; a line both changed keeps git's markers, the file unmerged in the index | the probe, at a made-up `v2026.11.1`; `_main.py:1663-1707` |
| `check-merge-conflict` names each marker's line only with `--assume-in-merge`, and no line of either repository trips it | the probes |
| `git flow init --force --preset=classic --defaults` with no local `main` creates it at `HEAD` and checks it out; with one, it moves nothing | the probe |
| `prek install` writes `.cache/` under `HOME` | the probe |
| CLion holds the debug profile in an untracked `.idea/debug-profiles.json` too, written 2026-11-08 and naming `debug/black_magic.gdb` | the owner's checkout; `~/.gitignore_global:3` ignores it |
| Over a copy of the checkout, `.ufbt`, `brief/` and CLion's files in it: Copier writes the 26 files it reports alone; `setup`'s git-flow part, run on the feature branch, moves no branch or key; the finish squashes to one commit | the rehearsal |

The probes, in `copier-adopt-probe/` beside the repository:
`adopt.sh <ref> <dir>` adopts a clone of `develop` and checks the three defects, a made-up later release included;
`rehearse.sh <ref> <dir>` runs 2.1, 2.2's restore, 3.1's git-flow rerun, 3.5 with the icon skipped, and the finish, on a copy of the checkout.

The answers: `Claude Remote`, `f0_claude_remote`, `Bluetooth`, then description, author and web URL as `application.fam` holds them;
`copyright_year` `2026`, `license` `GPL-3.0-only`; `docs_url` by default, the site.

## Goals / Non-Goals

**Goals:** the specs, and `git diff develop` holding only the moves, the answers file and the table's taken lines.

**Non-Goals:** copier-f0's three fixes, made there; the skills updated;
the manifest path and the mise version, hardcoded as the template renders them.

## Decisions

- **The moves go first, by `git mv`, and the copy after:**
  git shows both as renames, and Copier finds `.debug/` and `.catalog/` in place.
- **Copier runs from copier-f0's clone, with `gh:petr-korobeinikov/copier-f0` as the source,**
  as its README runs an update:
  Copier is pinned there, not here, and the answers file then names GitHub.
- **No `--skip` on the copy:**
  each overwritten file is held once against the table, and a file it does not name is a stop.

## The files Copier rewrites

25 at `v2026.11.0`; `prek.toml` joins them with the fix.

| | Files | Why |
|---|---|---|
| Taken | `.gitignore`, `.idea/debug-profiles.xml`, `.mise/tasks/clang-tidy`, `release`, `setup`, `test`, `CLAUDE.md`, `prek.toml`, `docs/contributing/hooks-and-ci.md`, `docs/development/toolchain.md` | the template's machinery, and the moves' paths |
| Kept | `.catalog/description.md`, `docs/index.md`, `SECURITY.md`, `src/platform/main.c` | the app's text and code, against the skeleton's |
| Kept | `application.fam`; the icon; `CONTRIBUTING.md`; `docs/development/build-and-run.md`; `openspec/config.yaml` | `fap_version` and `fap_libs`; the app's; the site's name, `F0 Claude Remote`; Back's hold leaves the app, not its tap; the app's modules, `"../core/action.h"`, the screen's audit |
| Kept | `mise.lock`, `skills-lock.json` | `proposal.md` |
| Merged | `.github/workflows/release.yml` | all but the screenshots: their list stays |
| Merged | `docs/contributing/release.md` | the paths and the refusals; not the name order; the app's page stays |
| Merged | `docs/development/host-tests.md` | `<path>` at any depth and the fakes under `test/`; not "The template ships no suite"; the fake transport and the device's list stay |
| Merged | `README.md`, `zensical.toml` | `GPL-3.0-only` alone |

## Checks

| Scenarios | Closed by |
|---|---|
| `apps-catalog`'s | 2.2: the files its scenarios read moved at 100 %; 2.3: the hooks; 3.3: a release's section and `Rerun on a release commit` |
| `release`'s | 3.2: a release refused with no `.png`; 3.3: one cut against a bare `origin` |
| `flipper-apps-catalog-submission`'s | 3.4: the job's step under a fake `gh`, adding and updating |
| `clone-setup`'s, `Setup under denial`, `app-build`'s `After setup, build and lint` | 3.1 |
| `template-updates`' | 3.5: `Answers`, `No drift`; 1.1's probe: `The app's icon`, `Markers` |
| `developer-guide`'s `Moved` | 2.3 |

Standing as closed: `v0.1`'s `apps-catalog` `First release` and `First submission`;
on lines this change leaves, `Release with neither`, `Push fails`, `Nothing changed` but for the screenshots,
`Open pull request`, and `toolchain-isolation`'s other three;
on the template's tasks and `.gitignore`, as the rehearsal held them: `app-build`'s three findings, `A failing test`, `CLion's private state`.
Seams: a local clone for a fresh one, a bare clone for `origin`, a throwaway `HOME` for a write outside.

## Risks / Trade-offs

- CLion reads its own `.idea/debug-profiles.json` → task 3.6 has the owner start `Debug` with no probe and read which script gdb sources.
- A later release changes a line the app keeps → git's markers in that file, which the fixed `check-merge-conflict` refuses at commit.
