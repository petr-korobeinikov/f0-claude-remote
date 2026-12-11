# Tasks

The work runs on `develop`, as one commit. No code changes and no test is added (`proposal.md`). Each edit is a row of `design.md`'s table.

## 1. The chords

- [x] 1.1 Edit `docs/layouts/20-openspec.txt` and `docs/guide/layouts.md` as `design.md`'s table says. Check: `git grep -n 'ctrl+o' -- docs` prints nothing; `git grep -n 'ctrl+x ctrl+p' -- docs` prints the five rows' lines; `mise run docs-build` exits 0 and `.site/layouts/20-openspec.txt` equals `docs/layouts/20-openspec.txt` byte for byte.
- [x] 1.2 Write the owner's two steps in this task's notes: copy `docs/layouts/20-openspec.txt` to `apps_data/f0_claude_remote/layout/`, and in `keybindings.json` move every `ctrl+x ctrl+o` chord to `ctrl+x ctrl+p`. Check: the notes name both.
  - Owner, on the SD card: copy `docs/layouts/20-openspec.txt` over `apps_data/f0_claude_remote/layout/20-openspec.txt`.
  - Owner, in `keybindings.json`: move `ctrl+x ctrl+o ctrl+p` and `ctrl+x ctrl+o ctrl+g` to `ctrl+x ctrl+p ctrl+p` and `ctrl+x ctrl+p ctrl+g`.

## 2. Close

- [x] 2.1 Check: `mise run test` exits 0; `mise exec -- prek run --all-files` and `mise exec -- openspec validate openspec-chords-off-ctrl-o --strict` exit 0; `git diff --name-only develop` lists the two `docs/` files and this change's files alone; `wc -w` holds the budgets.
