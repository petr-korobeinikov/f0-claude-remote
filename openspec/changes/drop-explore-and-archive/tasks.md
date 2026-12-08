# Tasks

Task 1.1 closes `user-guide`'s `The cells`; 2.1 its `The chords` and `Served`.
`On the device` holds as on `cecfab5`: no name and no hold of Right changes.

## 1. The file

- [ ] 1.1 In `docs/layouts/20-openspec.txt`, make Left's tap `action: left`, `mark: Left` and Right's tap `action: right`, `mark: Right`, each without `text`, as `10-default.txt` writes them. Check: `diff` against `10-default.txt` shows only Up's and Down's holds and the `Name` line; `mise exec -- prek run --files docs/layouts/20-openspec.txt` exits 0.

## 2. The page

- [ ] 2.1 In `docs/guide/layouts.md`, say at `:160-161` that `OpenSpec` is `Default` with its two commands on Up's and Down's holds, and drop the `ctrl+e` and `ctrl+r` lines at `:176-177`. Check: `mise run docs-build` exits 0; `cmp .site/layouts/20-openspec.txt docs/layouts/20-openspec.txt` exits 0; `git grep -n -e explore -e archive-change -- docs` prints nothing.

## 3. Close

- [ ] 3.1 Check: `mise exec -- prek run --all-files` and `mise exec -- openspec validate drop-explore-and-archive --strict` exit 0; `git diff --name-only develop` lists the proposal's Impact and this change's files alone; `wc -w` holds the budgets.

## Workflow follow-up

- After `mise exec -- openspec archive drop-explore-and-archive -y`,
  `git status --short -- openspec/specs` shows `user-guide` changed,
  and `mise exec -- openspec validate --specs --strict` flags no spec it did not flag before.
