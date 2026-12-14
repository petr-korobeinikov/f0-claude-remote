# Design

## Context

The behavior lands in none of the app's layers: `.mise/tasks/release` is a POSIX `sh` task,
and `require_next_name` alone computes the next name, before any branch or file is touched.
`copier-f0`'s `template/.mise/tasks/release` is byte for byte this one today,
line 23 of its `template/docs/contributing/release.md.jinja` is line 23 of `docs/contributing/release.md`,
and its `template/.claude/rules/committing.md` is this tree's.

## Goals / Non-Goals

**Goals:** the lines this change writes are the lines `copier-f0` takes, unchanged.

**Non-Goals:** `release.yml`, the `.fap`'s version, the Flipper Apps Catalog's branch names and `git-cliff`'s configs,
all of which already take any `MAJOR.MINOR`.

## Decisions

- `require_next_name` keeps its shape: with no tag the name is `0.1`;
  otherwise it computes `<MAJOR>.<MINOR+1>` and `<MAJOR+1>.0` from the latest tag
  and refuses a name equal to neither,
  as `release: the next release is 0.5 or 1.0, not 0.6`.
  A `case` over the two names beat a second function: the rule is one check, refused in one line.
- The texts, so `copier-f0` copies them as they stand. This decision outlives the change:
  - `docs/contributing/release.md:23`:
    ``It refuses a name other than the latest tag's `MINOR` plus one or `MAJOR` plus one with `MINOR` at `0`, or `0.1` before the first,``
  - `.claude/rules/committing.md:17`, the owner's hand edit:
    ``the first is `0.1`, and each one after it raises `MINOR` by one, or `MAJOR` by one with `MINOR` back at `0`.``
- The cut is proved in a scratch clone with a bare copy as `origin`, as `release`'s first plan did:
  a run here would push to GitHub.
  The clone takes a copy of this tree's `.ufbt` with `cp -R`, never a symlink,
  so no SDK is downloaded;
  the clone runs with the operator's yes.
  A run in this tree on `feature/release-major-bump` proves the name check alone:
  a name the check takes is refused next on the branch, so the refusal's line tells which check stopped it.

## Risks / Trade-offs

- [`git tag --sort=-v:refname` ranks `v1.0` above `v0.4`, and a later `v1.10` above `v1.9`] → it is git's version sort, which the task already rests on; the clone's cut reads `v1.0` back as the latest tag.
- [`copier-f0` drifts before its commit] → its three files are compared with this tree's before the copy, and the next `copier update` here shows any difference as a diff.

## Migration Plan

None: the next run of the task takes the new rule; no tag or stored file changes.
