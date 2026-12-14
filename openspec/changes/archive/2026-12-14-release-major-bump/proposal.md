# Proposal

## Why

The release after `v0.4` is to be `1.0`,
and `mise run release 1.0` refuses it today:
`require_next_name` in `.mise/tasks/release` takes only the latest tag's `MINOR` plus one,
so it prints `release: the next release is 0.5, not 1.0`.
The same rule stands in `openspec/specs/release/spec.md:30`, `docs/contributing/release.md:23`
and `.claude/rules/committing.md`.

## What Changes

- `.mise/tasks/release` takes either `MAJOR.MINOR+1` or `MAJOR+1.0` after the latest tag,
  still `0.1` alone before the first,
  and names both in its refusal: `release: the next release is 0.5 or 1.0, not 0.6`.
- `docs/contributing/release.md` states the two names.
- The owner edits `.claude/rules/committing.md` by hand in this change,
  as `permissions.deny` keeps the session from it.
- Once the change lands, `copier-f0`'s `template/.mise/tasks/release`, `template/docs/contributing/release.md.jinja`
  and `template/.claude/rules/committing.md` take the same lines byte for byte,
  so the next `copier update` here merges with no conflict.
  That commit is `copier-f0`'s, outside this change.

Decisions this change rests on, proposed:

- Before the first tag the name stays `0.1` alone, not `1.0` too:
  every release so far started there, and a new project gains nothing from a second first name.
- The task offers no third form, a `MAJOR` jump past one:
  the Flipper Apps Catalog needs only a higher version, and a gap reads as a lost release.

No term or actor of `docs/domain.md` changes.
The decision that outlives the change — a release raises `MINOR` or `MAJOR` by one — lands in
`docs/contributing/release.md` and `.claude/rules/committing.md`.

## Capabilities

### New Capabilities

None.

### Modified Capabilities

- `release`: the task takes `MAJOR` plus one, `MINOR` at `0`, beside `MINOR` plus one.

## Impact

- `.mise/tasks/release`: `require_next_name` alone.
- `docs/contributing/release.md`, `.claude/rules/committing.md`.
- `release.yml`'s tag filter `v[0-9]+.[0-9]+` already takes `v1.0`, and `application.fam`'s `fap_version` is `MAJOR.MINOR` either way:
  neither changes.

The change lands on `develop` as `feat(release): accept a major release name`.
