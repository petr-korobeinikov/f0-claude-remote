# Tasks

Task 2.1 closes `host-tests`' `The built-in name` and `Spelled once`; 4.1 `status-row`'s `Default` and `layout-notice`'s `No layout to open`.
`layout-probe/` lies beside the repository, under the working files' `README.md`;
task 4.1 takes the device, unlocked on the cable, the paired Mac in range.

## 1. The board

- [ ] 1.1 On the Claude Design canvas, draw `Built-in` in `D_layout_default`'s name's place, the font and origin of `Default`, nothing else moved. Check: the board read back differs from its prior version only in x 11..73 of rows 0..11, and `Built-in` there is under 60 px wide, so not cut.

## 2. The name

- [ ] 2.1 Make `test_the_built_in_name` in `test/layout_builtin_test.c` expect `"Built-in"`; `mise run test` fails on that assertion alone. Set `src/core/layout_builtin.c:10` to `"Built-in"`. Check: `mise run test` passes, every suite's `ok` count as before; `Spelled once`'s `git grep` prints the one line.

## 3. The guide

- [ ] 3.1 Name the built-in layout `Built-in` at `docs/guide/layouts.md:9`, `:127` and `docs/guide/using-the-remote.md:47`. Check: `mise run docs-build` exits 0; `git grep -n -w Default -- docs` prints only `layouts.md:145`, `:159` and `docs/layouts/10-default.txt:3`, which name the file.

## 4. The device

- [ ] 4.1 Point `layout-probe/walk.py`'s `DEFAULT` and `walk_name`'s text at the board of 1.1; run `mise run launch`, then the `name` and `notice` walks. Check: `default` and `No layout to open` report 0 cells apart; every other scenario of both walks as on `8516e6f`.

## 5. Close

- [ ] 5.1 Check: `mise exec -- prek run --all-files` and `mise exec -- openspec validate built-in-layout-rename --strict` exit 0; `git diff --name-only develop` lists the proposal's Impact and this change's files alone; `wc -w` holds the budgets.

## Workflow follow-up

- After `mise exec -- openspec archive built-in-layout-rename -y`,
  `git status --short -- openspec/specs` shows `status-row`, `layout-notice` and `host-tests` changed,
  and `mise exec -- openspec validate --specs --strict` flags no spec it did not flag before.
