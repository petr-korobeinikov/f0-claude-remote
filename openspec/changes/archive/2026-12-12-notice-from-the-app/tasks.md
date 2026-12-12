# Tasks

The work runs on `feature/notice-from-the-app`, started with `git flow feature start notice-from-the-app`:
one commit for group 2, one for group 3, as each group's first task alone stops the build.
No task needs the device or the trace (`design.md`, facts 6 and 7). Each step is `design.md`'s, by its table.
Clean means `mise run build`, `mise exec -- ufbt lint` and `mise run clang-tidy` exit 0.
The counts are the 258 `ok` lines at `74b35ae`, 112 of them `keymap_test.c`'s and 24 `layout_choice_test.c`'s.

## 1. Start

- [x] 1.1 Start the branch; run `mise run test`. Check: 258 `ok` lines, 112 of them `keymap_test.c`'s, 24 `layout_choice_test.c`'s.

## 2. The notice's own rule

- [x] 2.1 Add `test/layout_notice_test.c` by `design.md`'s Test seams; run `mise run test`. Check: the build stops at `layout_notice_names_file`, undeclared.
- [x] 2.2 Add `layout_notice_names_file` to `layout_notice.h` and a new `layout_notice.c`; have `layout_choice.c:64` ask it; list the file at `architecture.md:45`. Check: 260 `ok` lines, 24 of them `layout_choice_test.c`'s; clean; the delta's `Said once` grep prints what it says.

## 3. The keymap told, not handed

- [x] 3.1 Open `test/keymap_test.c`'s keymaps with `true` or `false` and drop its `keymap_notice` assert, by `design.md`'s Test seams; run `mise run test`. Check: the build stops at the `true` handed to `keymap_alloc`.
- [x] 3.2 Make `keymap.h`, `keymap.c` and `app.c` `design.md`'s; rewrite `architecture.md:107` and `:142` by its table; read `README.md` and `docs/` against the tree for statements the change makes false and fix each. Check: 260 `ok` lines, 112 of them `keymap_test.c`'s; clean; the delta's `The platform follows` grep prints what it says; `mise run docs:build` exits 0.

## 4. Close

- [x] 4.1 Check: clean; 260 `ok` lines; `git grep -n -w keymap_notice -- src test docs` prints nothing;
  `mise exec -- prek run --all-files` and `mise exec -- openspec validate notice-from-the-app --strict` exit 0;
  `git diff --name-only develop` lists the proposal's Impact and this change's files alone.
  Deviation: `ufbt lint` stopped at `test/actions_test.c:15`, left unformatted by `db6dcf0`; joined here on the owner's call, and listed in Impact.

## Workflow follow-up

- In the branch's last commit: `mise exec -- openspec archive notice-from-the-app -y`; `git status --short -- openspec/specs` then shows `host-tests/spec.md` and `layout-notice-state/spec.md` alone.
- On the owner's word, `git flow feature finish notice-from-the-app --squash-message "refactor(keymap): leave the notice to the app"`.
