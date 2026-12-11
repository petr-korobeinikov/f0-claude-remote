# Tasks

The work runs on `develop`, as one commit. No source file changes and no test is added (`proposal.md`).

## 1. The chord

- [x] 1.1 In `test/layout_reader_test.c`, make `test_blocks`, `test_keys` and `test_a_chord` read `ctrl+x ctrl+p ctrl+g` and expect `TransportKeyControlX`, `TransportKeyControlP`, `TransportKeyControlG`. Check: `git grep -n -e 'ctrl+o' -e 'ControlO' -- test/layout_reader_test.c` prints nothing; `mise run test` exits 0, each suite's count as before.

## 2. Close

- [x] 2.1 Check: `mise exec -- prek run --all-files` and `mise exec -- openspec validate parser-example-off-ctrl-o --strict` exit 0; after `openspec archive parser-example-off-ctrl-o -y`, `git grep -n 'ctrl+o' -- openspec/specs test` prints only `user-guide`'s line and `test/layout_vocabulary_test.c:35`; `git status --short` lists `test/layout_reader_test.c`, the two specs and the archived change alone.
