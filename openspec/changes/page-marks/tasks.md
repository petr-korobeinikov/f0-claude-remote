# Tasks

Task 1.1 closes `layout-labels`' scenarios; 1.2 and 1.3 `app-screen`'s `Named by the layout alone`; 2.1 `main-screen`'s `Page marks`; 3.1 `user-guide`'s `Content`.
Each step is `design.md`'s. Clean means `mise run build`, `mise exec -- ufbt lint` and `mise run clang-tidy` exit 0.

## 1. The marks

- [ ] 1.1 Add `PageUp`, `PageDown` and `pageup` to `test/layout_reader_test.c`'s `layout_reader_test_marks`, `PgUp` to `test_a_bad_label`; then the two enumerators in `layout.h` and their rows in `layout_reader.c`. Check: `mise run test` fails to build at the new enumerators, then prints 253 `ok` lines.
- [ ] 1.2 Add `asset/image/page_up.png` and `page_down.png` from `icons.txt`'s `pgup` and `pgdn`. Check: the build's `f0_claude_remote_icons.h` declares `I_page_up` and `I_page_down`; `raster.py`'s `png_rows` reads each file as `icons.txt`'s rows.
- [ ] 1.3 Give `view_main_mark_icon` the two cases. Check: clean; `Named by the layout alone`'s greps print nothing and `src/ui/view_main.c:10`.

## 2. On the device

- [ ] 2.1 Give `layout-probe/walk.py`'s `MARK_ICONS` and `share_cell` the page marks, and a `pages` walk of `Page marks` with its `-check` against `D_share_marks`; run the `-check`s, then, after `mise run launch`, `walk.py pages`, `share`, `marks` and `guide`. Observe: every `-check` and frame 0 cells apart; the folder and `options.txt` restored.

## 3. The docs

- [ ] 3.1 Rewrite `docs/guide/layouts.md:107-114` and `:139` as `design.md` gives, and set `docs/layouts/30-read.txt:8` and `:14` to `mark: PageUp` and `mark: PageDown`. Check: `mise run docs-build` exits 0.

## 4. Close

- [ ] 4.1 Check: clean; `mise run test`, `mise run docs-build`, `mise exec -- prek run --all-files` and `mise exec -- openspec validate page-marks --strict` exit 0; `git diff --name-only develop` lists the proposal's Impact and this change's files alone; `wc -w` holds the budgets.

## Workflow follow-up

- After `mise exec -- openspec archive page-marks -y`,
  `git status --short -- openspec/specs` shows `layout-labels`, `main-screen`, `app-screen` and `user-guide` changed,
  and `mise exec -- openspec validate --specs --strict` totals 58 passed, 0 failed, each expected.
