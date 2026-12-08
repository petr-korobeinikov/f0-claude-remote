# Tasks

Task 1.1 closes `user-guide`'s `The cells`; 2.1 its `Content` and `The chords`; 2.2 its `Served` and `docs-site`'s `Sidebar`;
2.3 `user-guide`'s `Links` and `Rows`; 3.1 its `On the device`.
Each step is `design.md`'s; docs-build is `mise run docs-build`.
Task 3.1 takes the device, unlocked on the cable, the paired Mac in range;
its holds of Right send no key and do not buzz (`openspec/specs/layout-switch-state/spec.md`, `Pinned`).
`layout-probe/` lies beside the repository, under the working files' `README.md`.

## 1. The files

- [x] 1.1 Write `docs/layouts/10-default.txt`, `20-openspec.txt` and `30-read.txt` from the design's table. Check: `wc -c` gives each under 4096; LF alone and one newline at the end; `mise exec -- prek run --files docs/layouts/*` exits 0; each read cell by cell against the table.
  655, 725 and 398 bytes; `10-default` named `Default`, not `Base`, by the owner, 2026-12-08.

## 2. The page

- [x] 2.1 Give `zensical.toml` its nav line, `llmstxt` sections and `pymdownx.snippets`; write `docs/guide/layouts.md` by the design's sections. Check: docs-build exits 0, fails with one snippet's path misspelled, then passes again; the page read claim by claim against each section's sources.
  A misspelled path stops the build with `SnippetMissingError`; `30-read.txt`'s opening and first block come by `:1:9`, one text still.
- [x] 2.2 Read the built site. Check: `cmp` holds each of `.site/layouts/` to `docs/layouts/`; the built page shows the three texts and `download` on their links; the sidebar lists the 21 pages; `llms.txt` links 22, Home and the sidebar's, and `llms-full.txt` holds the three texts.
  The page holds `Filetype: Claude Remote Layout` five times: the opening's excerpt, the three files, a bullet; `llms-full.txt` likewise, with no `--8<--`.
- [x] 2.3 Give `claude-code-setup.md` and `using-the-remote.md` their links, `troubleshooting.md` its two rows. Check: docs-build exits 0; the pages read as `Links` and `Rows` say; `Using the remote`'s `Content` still holds.

## 3. The device

- [x] 3.1 Give `layout-probe/walk.py` a `guide` walk, with its line in that `README.md`: it sets the folder aside, plants the three, launches with `loader open`, holds Right three times over RPC, then restores the folder. Check: no notice; the row reads `Default`, `OpenSpec`, `Read`, `Default`; Right's hold whole on each; a cut `>>` takes the design's fallback.
  0 cells apart at launch and at each hold, on the installed `.fap` of `8516e6f`'s build; `>>` is 7 px of Right's hold's 14, so no fallback.

## 4. Close

- [x] 4.1 Check: `mise exec -- prek run --all-files` and `mise exec -- openspec validate layouts-guide --strict` exit 0; `git diff --name-only develop` lists the proposal's Impact and this change's files alone; `wc -w` holds the budgets.
  Design 879 words and the `user-guide` delta 550, each within a tenth over.

## Workflow follow-up

- After `mise exec -- openspec archive layouts-guide -y`,
  `git status --short -- openspec/specs` shows `user-guide` and `docs-site` changed,
  and `mise exec -- openspec validate --specs --strict` flags no spec it did not flag before.
