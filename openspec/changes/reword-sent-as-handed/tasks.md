# Tasks

Task 1.1 closes the delta's seven scenarios on the tree:
`Sent as handed` as reworded, on the actions' suite,
and the six carried as written, each on what `design.md`'s table names.
No task changes code or a test, or takes the device (`proposal.md`, Why).

## 1. The requirement against the tree

- [ ] 1.1 Run `mise run test`, then the delta's two greps. Check: 136 `ok` lines, among them `ok test_a_sent_action_taps_one_key_handed`, `ok test_a_sent_action_taps_two_keys_in_order` and `ok test_a_sent_action_stops_at_no_key`; the first grep prints nothing, the second `src/platform/app.c:42` and `:43`.

## 2. Close

- [ ] 2.1 Check: `mise exec -- prek run --all-files` and `mise exec -- openspec validate reword-sent-as-handed --strict` exit 0; `git status --short` lists this change's files alone; `wc -w` holds the budgets.

## Workflow follow-up

- After `mise exec -- openspec archive reword-sent-as-handed -y`, `git diff --numstat -- openspec/specs` prints `1 1 openspec/specs/host-tests/spec.md`, `git grep -n -i effort -- openspec/specs/host-tests/spec.md` prints nothing, and `mise exec -- openspec validate --specs --strict` prints `Totals: 32 passed, 0 failed (32 items)`, each expected.
