# Tasks

Task 1.2's suites close `layout-rejection`'s eight scenarios and `layout-choice`'s `A rejected file named`;
4.1's walk `layout-notice`'s `A rejected file`, `No layout to open`, `A long name`, `No notice`, `No line` and `Every reason's words`,
`layout-fields`' `Lines counted` and `layout-folder`'s `A folder among the files`.
`layout-choice`'s `None named` stands on its suite.
Clean means `mise run build`, `mise exec -- ufbt lint` and `mise run clang-tidy` exit 0; docs-build is `mise run docs-build`.
A new file goes under `git add -N`, for `git grep` and `git ls-files`.
Group 4 takes the device, unlocked on the cable, the paired Mac in range,
opening and ending with no `layout` folder on the card, on the tree's build; its walk presses nothing.
`layout-probe/` and `canvas-check/` lie beside the repository;
the board is `canvas-check/1796376453-f1df/`'s `D_layout_error_notice`, by sha256 the canvas's at `1796452723-5070`.

## 1. The rejection in the core

- [x] 1.1 Note `mise run test`'s `ok` lines, 189 expected. Give `layout_source.h` its line, the fake its lines and `layout_source_file.c` its count, per the design. Check: `mise run test` prints 189 `ok` lines; clean.
- [x] 1.2 Add the reader's seven tests and the choice's two rejections, both suites handing a rejection; then `layout_rejection.h`, both reads' argument, the reader's reasons with the repeat told at its `gesture`, and the notice's rejection, per the design. Check: `mise run test` fails at `layout_reader_read`'s third argument, then prints 196 `ok` lines, expected, 40 of them the reader's; clean.
  Red came first at `layout_folder_read`'s argument, in the fake: `mise run test` builds the choice's suite before the reader's,
  which fails alone at `LayoutRejection`; `layout_rejection.h` was written before the red, so neither failed at an include.
- [x] 1.3 In `docs/internals/architecture.md`, add `layout_rejection.h`'s row after `layout_reader`'s, with the design's task; in `docs/development/host-tests.md`, have the source's fake hand its fields a line each, and the folder's the layout or the rejection given each. Check: docs-build exits 0; the page names every file of `git ls-files src` once.

## 2. The notice's lines

- [x] 2.1 Add `view_fit_str`, which `view_fit_draw_str` draws; give `view_notice.c` the name's line and the reason's words, per the design. Check: clean; `mise run test` prints 196 `ok` lines; `source-layers`' `Drawn from one state` holds.
- [x] 2.2 In the architecture page, give `view_fit`'s row the design's task. Check: docs-build exits 0.

## 3. A folder among the files

- [x] 3.1 Have `layout_folder_next` read on past a directory, and `layout_folder.h`'s comment say its names are files', per the design. Check: clean; `mise run test` prints 196 `ok` lines.

## 4. On the device

- [x] 4.1 Give `layout-probe/walk.py` the design's walk; `mise run launch`, then run it. Observe: each of the eight scenarios' frames 0 cells from what it gives, `Every reason's words` in each of its six.
  All 13 runs 0 cells apart, the six reasons' words in x 35..92, 33..94, 7..119, 11..116, 30..96 and 10..117.
  The Mac's link dropped after `every-type`; the owner reconnected it and `walk.py reason every-version` ran the rest.

## 5. Close

- [x] 5.1 Check: clean; `mise run test`, docs-build, `mise exec -- prek run --all-files` and `mise exec -- openspec validate layout-error-reason --strict` exit 0; `git diff --name-only develop` lists the proposal's Impact and this change's files alone; `host-tests`' grep of `layout_reader_read` prints its two lines; `wc -w` holds the budgets.

## Workflow follow-up

- After `mise exec -- openspec archive layout-error-reason -y`,
  `git diff --numstat -- openspec/specs` prints `3 2` for `layout-choice`, `9 0` for `layout-fields`, `9 0` for `layout-folder` and `34 4` for `layout-notice`,
  `git status --short -- openspec/specs` adds `layout-rejection`,
  and `mise exec -- openspec validate --specs --strict` totals 45 passed, 0 failed, each expected.
