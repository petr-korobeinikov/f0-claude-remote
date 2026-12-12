# Tasks

## 1. Docs

- [x] 1.1 Write `docs/domain.md`: a one-sentence `description`, then the proposal's terms under its groups as a definition list, each term with an anchor, word for word; check: `mise run docs:build` exits 0, and the built sidebar shows Domain between Troubleshooting and Toolchain.
  A definition list, `def_list`, by the owner's call while implementing, in place of bold terms; anchors by `attr_list`, 30 terms.
- [x] 1.2 In `docs/guide/using-the-remote.md`, `docs/guide/layouts.md` and `docs/guide/troubleshooting.md`, write `status row` for `top row`, linked to the domain at a page's first use, and link `using-the-remote.md`'s sentence defining a tap and a hold to the domain's Tap and Hold; check: `rg -n -i -w 'top row' docs README.md` prints nothing, `mise run docs:build` exits 0, and a read of each page finds no term defined outside `docs/domain.md`.
  10 `top row` replaced; the tap-and-hold sentence now links the two terms.
- [x] 1.3 In `openspec/specs/options/spec.md`'s Purpose, write `the user` for `the owner`; check: `rg -n -i -w 'the owner' openspec/specs/options` prints nothing.

## 2. Integration

- [x] 2.1 In a copy of the repository, run `openspec archive domain-terms -y`; check there: `openspec validate --specs --strict` flags no spec it did not flag before, `rg -n -i -w 'top row' openspec/specs` prints nothing, `rg -n -i -w 'the user' openspec/specs/ide-run-configurations openspec/specs/device-debug` prints nothing, and `rg -n -i -w 'the owner' openspec/specs` prints only `flipper-apps-catalog-submission`'s Purpose.
  57 of 57 before and after, 15 requirements modified; each rg as expected.
- [x] 2.2 Run `mise exec -- prek run --all-files` and `mise run test`; check: both exit 0, and `git status` shows no file under `src/` or `test/`.
  Both exit 0; 258 tests, as before.

## Workflow follow-up

- Run `openspec-verify-change`, then `openspec-archive-change` with its sync, inside this change's commit on `feature/update-copier-f0`.
