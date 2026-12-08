# Proposal

## Why

This change covers the item whole.
`docs/layouts/20-openspec.txt` puts `/openspec-explore` on Left's tap and `/openspec-archive-change` on Right's
(`docs/layouts/20-openspec.txt:27-43`): a tap, where propose and apply take a hold,
so one stray press starts a skill the owner did not ask for; the owner asked on 2026-12-08 to take both off.
Archive is the costlier of the two: it moves a change and rewrites `openspec/specs/`,
and this project archives with `openspec archive <id> -y` alone (`CLAUDE.md`, Implementation), never by the skill.

Decisions:

- **Left's and Right's taps go back to `left` and `right` with the marks `Left` and `Right`,** as in `10-default.txt`,
  not left unassigned: menus and the `/effort` slider move again, and `OpenSpec` becomes `Default` but for three holds.
- **`OpenSpec`'s `keybindings.json` block drops the `ctrl+e` and `ctrl+r` lines;**
  the chord rule at `docs/guide/layouts.md:138` stays, as propose and apply still follow it.
- **No design:** no alternative beyond the one above.
- **Relatively simple, so implemented on `develop`:** one example file, four lines of one page, no code.
- **It builds on `develop` alone.**
- **Lands as `docs(guide): drop explore and archive from OpenSpec`.**

## What Changes

- `docs/layouts/20-openspec.txt`: Left's and Right's taps send `left` and `right`.
- `docs/guide/layouts.md:160-161`: the layout carries two commands, on Up's and Down's holds.
- `docs/guide/layouts.md:176-177`: the `openspec-explore` and `openspec-archive-change` lines go.

## Capabilities

### New Capabilities

None.

### Modified Capabilities

- `user-guide`: `Button layouts give three examples` — `The cells` and `The chords` lose explore and archive.

## Impact

- `docs/layouts/20-openspec.txt`, `docs/guide/layouts.md`.
- A card that holds the old `20-openspec.txt` keeps both commands until the file is copied again.
