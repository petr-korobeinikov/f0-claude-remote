# Tasks

Task 1.2's suites close `host-tests`' `The built-in keys`, `Answered with the action`, `Answered with nothing else`,
`Sent as handed` and `Not sent by the rest`;
1.3's greps close `app-build`'s `Every letter named`, `Each letter's own code` and `A row for every key`;
3.1's greps close `host-tests`' `Keys named by the layout alone` and `The platform hands the keys over`.
Standing as closed: on the feedback's suite, which 1.2 rewrites around the count, `host-tests`' `An arrow alone`, `Any other keys` and `Any other action`;
on 1.2's suites together, `prompt-control`'s `The plain keys` and `Clear's keys`, and `effort-control`'s `Effort high's keys` and `Effort max's keys`;
and every scenario read off the device, on those suites and 2.1's hold, as `app.c` and the UI take no line.
Build, lint and clang-tidy are `mise run build`, `mise exec -- ufbt lint` and `mise run clang-tidy`.
Group 2 takes the device, unlocked on the cable, with the paired Mac in range.
Its hold is the owner's, on a scratch Claude Code session, and buzzes, so it waits for the owner's word.

## 1. The slice

- [ ] 1.1 Note `mise run test`'s `ok` lines, 140 expected, and the lines `git grep -n -F '{{Transport' -- src test` prints, 24 of four files expected. Write `KEY_SEQUENCE(…)` in `key_sequence.h` over the array as it stands, and each of those sequences through it. Check: the count stands; the grep prints nothing; build, lint and clang-tidy exit 0.
- [ ] 1.2 Rewrite the four suites as the design lists; then give `key_sequence.h` its slice, and `actions.c` and `feedback.c` the count. Check: `mise run test` fails at the three keys, excess elements for an array of two, then in the feedback's suite, at a key its sequence lacks, then prints 141 `ok` lines, expected; build, lint and clang-tidy exit 0.
- [ ] 1.3 Take `TransportKeyNone` out of `transport_key.h`, and its row out of `transport_hid.c`. Check: `git grep -n -E 'TransportKeyNone|KEY_SEQUENCE_KEYS' -- src test` prints nothing; `app-build`'s three scenarios print 26, 26, and 32 twice; `mise run test` prints 141 `ok` lines; build, lint and clang-tidy exit 0.

## 2. On the device

- [ ] 2.1 Run `mise run launch`; the owner holds Down. Observe: Claude Code prints `Set effort level to max (this session only)`.

## 3. Close

- [ ] 3.1 Check: `mise run test`, build, lint, clang-tidy, `mise exec -- prek run --all-files` and `mise exec -- openspec validate keys-of-any-length --strict` exit 0; the deltas' greps print as their scenarios say; `git status --short` lists the proposal's Impact and this change's files alone; `wc -w` holds the budgets.

## Workflow follow-up

- After `mise exec -- openspec archive keys-of-any-length -y`,
  `git diff --numstat -- openspec/specs` prints `2 2` for `app-build` and `6 6` for `host-tests`,
  and `mise exec -- openspec validate --specs --strict` prints `Totals: 32 passed, 0 failed (32 items)`, each expected.
