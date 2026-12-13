# Tasks

## 1. Purposes and proofs

- [x] 1.1 Edit the Purposes of `openspec/specs/layout-file/spec.md`, `layout-rejection/spec.md` and `layout-block-rejection/spec.md` by hand, a delta's being ignored for an existing spec, to the rewrites of `core-voice-layout-reader.md`'s rows `layout-file:5-6`, `layout-rejection:5-6`, `layout-block-rejection:5-7`. Check: `awk '/^## Purpose/,/^## Requirements/' openspec/specs/{layout-file,layout-rejection,layout-block-rejection}/spec.md | rg -i "core|reject|answer"` prints nothing; the requirements follow at the archive's sync.
  The check narrowed to the Purposes: the bodies say "the core" until the sync.
- [x] 1.2 Name here the host tests that prove the two new scenarios: `The line of each mistake` - `layout_reader_test`'s `another_version`, `a_name_not_taken`, `a_pair_named_again`, `too_large`; `The line of a block's mistake` - `an_action_left_out`, `a_key_not_allowed`. Check: `mise run test` exits 0 and prints each named test's `ok` line.
  `mise run test` exits 0, 261 `ok` lines, the six named among them as `test_<name>`.

## 2. Integration

- [x] 2.1 In a copy of the repository, run `openspec archive layout-file-specs-observable -y`; check there: `openspec validate --specs --strict` passes 54 of 54, as before; `rg -n -i "the core|suite|reader|reject|answer|dropped" openspec/specs/{layout-file,layout-blocks,layout-fields,layout-actions,layout-keys,layout-labels,layout-rejection,layout-block-rejection}/spec.md` prints only the titles, the ids `layout-rejection` and `layout-block-rejection`, and the scenario `A rejection after it`; `rg -n "is answered with|rejection. answers|comes from the layout" openspec/specs` prints nothing.
  54 of 54 passed after; the first search printed the two titles, four lines naming the ids and `A rejection after it`; the second nothing.

## Workflow follow-up

- Run `openspec-verify-change`, then `openspec-archive-change` with its sync, inside the change's one commit on `develop`: `docs(specs): state layout file checks as observed`.
- Plan the next change, `layout-choice`, `layout-choice-previous`, `layout-kept-file` and `layout-folder` from `core-voice-layout-choice.md`, with the sweep of "rejected" from `layout-notice`, `layout-folder` and `layout-switch`, once this one is archived.
