# Tasks

No business logic changes, so no host test pins it:
the task's own refusals are the failing check, run in this tree on `feature/release-major-bump`,
where every run stops before a branch or a file is touched.
No task pushes, tags or publishes on GitHub: tags and pushes reach only group 2's bare copy.

## 1. The name check

- [x] 1.1 Run `mise run release 1.0` here. Check: it fails for the right reason, `release: the next release is 0.5, not 1.0`.
- [x] 1.2 Rewrite `require_next_name` per the design. Check: `1.0` and `0.5` stop on `release: run it on develop, not feature/release-major-bump`; `0.6`, `1.1` and `2.0` on `release: the next release is 0.5 or 1.0, not <name>`; `mise exec -- prek run --files .mise/tasks/release` exits 0, `shellcheck` included.
- [x] 1.3 Rewrite `docs/contributing/release.md:23` to the design's line. Check: `mise run docs:build` and `mise exec -- prek run --files docs/contributing/release.md` exit 0; the page reads as the task behaves.
- [x] 1.4 The owner edits `.claude/rules/committing.md:17` to the design's line. Check: `git diff` shows that line alone changed.

## 2. A major release in a scratch clone

Every command runs through this project's mise, `mise exec -- sh -c 'cd <clone> && …'`; the clone runs with the operator's yes.

- [x] 2.1 Clone this repository bare into a `mktemp -d` folder, drop the copy's `origin`, clone the copy with `-b develop`. First, `git remote -v` lists nothing in the copy, the copy alone in the clone. Turn signing off, `prek install`, commit this branch as one `chore`, ready git-flow-next, `command cp -R` `.ufbt`. Check: `ufbt status version` prints `1.5.1`.
  `git flow config sync` readied git-flow-next; `main` was made from `origin/main` by hand, the clone holding `develop` alone.
- [x] 2.2 Run the task as `0.6`, `1.1` and `2.0`, then cut `1.0`, then delete the folder. Check: `Nothing changed` holds for the three; `Next major release` holds, `git tag --sort=-v:refname | head -n 1` printing `v1.0`.
  The cut exited 0 on `develop`; the bare copy's `main`, `develop` and `v1.0` matched the clone's `git rev-parse`.

## 3. Close

- [x] 3.1 Check: `mise exec -- prek run --all-files`, `mise run test` and `mise exec -- openspec validate release-major-bump --strict` exit 0; `git status --short` lists only the design's files and this change; `wc -w` holds the budgets.

## Workflow follow-up

- `copier-f0` takes the task, line 23 of `template/docs/contributing/release.md.jinja` and `template/.claude/rules/committing.md:17` byte for byte, in a commit of its own after this change lands.
