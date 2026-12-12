# Proposal

## Why

`c5af242` moved three file tasks into folders from the copier-f0 template,
so `mise tasks ls` now names them `docs:build`, `docs:serve` and `workflow:check`,
while 16 lines of three live specs still run `docs-build`, `docs-dev` and `check-workflow`, which no longer exist:
`docs-site` 11, `ci` 4, `user-guide` 1, and `ci` names the task's file as `.mise/tasks/check-workflow`, now `.mise/tasks/workflow/check`.
Every scenario that runs them fails as written.
It is the second item of the owner's spec cleanup after the template update.

- **How hard:** relatively simple - a rename in ten requirements, no behavior changed;
  planned and implemented on `feature/update-copier-f0`, by the owner's call that the cleanup rides on the update's branch.
- **Rigor:** lite - no API, contract, migration or security in it.
- **This change covers the item whole.**
- **Builds on `c5af242` alone, no change in flight;** no queued change modifies these requirements.
- **Lands as `docs(specs): use the renamed mise tasks`.**
- **The spec text changes through MODIFIED deltas,** as `spec-values-by-name` did,
  instead of `skip_specs: true` with direct edits, since OpenSpec changes main specs only by syncing a delta.
- **The 122 archived files naming the old tasks stay as written** - instead of rewriting them as `spec-values-by-name` did for its hook,
  since no hook reads task names and each was true when it was archived.
- **The five queued plans whose tasks run `mise run docs-build` are fixed in place when implemented** -
  `label-width-once`, `notice-from-the-app`, `plate-fit-sums-once`, `test-files-by-seam`, `voice-key-hint-once` -
  instead of with this plan, as the owner's queue records, since a task step is no spec and `openspec/config.yaml` already names `mise run docs:build`.
- **Terms and lasting decisions: none;** `docs/` already names the new tasks.

## What Changes

- `docs-build` reads `docs:build`, `docs-dev` reads `docs:serve`, `check-workflow` reads `workflow:check`,
  and `.mise/tasks/check-workflow` reads `.mise/tasks/workflow/check`, in the live specs.
- No other word of those requirements changes; no file outside `openspec/` changes.

## Capabilities

### New Capabilities

None.

### Modified Capabilities

- `docs-site`: The site builds from the repository; The site calls no one else; The site searches itself; The site reloads as it is edited; The site stays out of the app; The header shows the app's icon.
- `ci`: Pushes and pull requests are checked; The jobs run the local checks; Local workflow runs stay contained.
- `user-guide`: Button layouts give three examples.

## Impact

- Three main specs under `openspec/specs/` on sync.
