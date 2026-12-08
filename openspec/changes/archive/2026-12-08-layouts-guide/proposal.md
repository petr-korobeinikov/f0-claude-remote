# Proposal

## Why

This change covers the item whole: the guide's side of layouts of the buttons,
which work on `develop` end to end as of `fc6adf2`:
files in `apps_data/f0_claude_remote/layout/` (`openspec/specs/layout-folder/spec.md:11-12`),
the next layout's cell (`layout-switch`) and the notice at launch (`layout-notice`, `layout-block-notice`).
The site says none of it: `docs/guide/using-the-remote.md:14-27` gives the built-in layout alone,
so writing a file takes reading the fifteen `layout-*` specs.
On the way: `llms.txt` lists 18 of the sidebar's 20 pages, both USB pages left out of `zensical.toml:76-82` and `:91-95`,
against `docs-site`'s `Language models get the site as Markdown`.

Decisions:

- **The page is `Button layouts`, `docs/guide/layouts.md`, after `Using the remote`,** not `Layouts`:
  the site names the Mac's keyboard layout too (`docs/guide/claude-code-setup.md:25`, `docs/index.md:36`).
- **The examples are `docs/layouts/10-default.txt`, `20-openspec.txt` and `30-read.txt`,** not names with no extension:
  a browser shows a `.txt` as text, and the link's `download` saves it.
- **The page takes each file's text by `pymdownx.snippets`,** not a copy in a code block:
  one text, and with `check_paths` the strict build fails on a missing file.
- **`10-default` is named `Default`,** the owner's call of 2026-12-08, not `Base`:
  the built-in layout is to be renamed by a change of its own, after which the name tells the two apart.
- **`next layout`'s label is the text `>>`,** not `next`:
  Right's hold is 14 px wide, which `Esc`'s three letters fill (`openspec/specs/main-screen/spec.md:52-54`, `:63`).
  That `>>` stands whole there is an assumption task 3.1 checks on the device; if it is cut, the label is `mark: Right` alone.
- **`20-openspec`'s taps of Left and Right are explore and archive,** losing the arrows in menus and on the `/effort` slider;
  this placement is for the owner to strike.
- **`30-read` gives Left's hold Esc,** not nothing: a reader stops a turn read going wrong.
  Up's and Down's holds and the taps of Left and Right stay unassigned and show their dots.
- **The OpenSpec chords are the owner's table, tried on Claude Code 2.1.332 on 2026-12-08:**
  `ctrl+x`, then `ctrl+o` for OpenSpec, then the verb; apply is `g`, as `ctrl+a` is reserved (`layout-keys`).
- **`Default` and `Read` point at `Claude Code setup`'s block,** not a copy of it: they bind nothing more.
- **The page says a broken file shows a notice at launch and the remote opens a layout that loads,** not which file the notice names:
  `launch-reads-every-file`, planned beside this one, may change that.
- **The page says a file's `/clear` earns no XP,** as `host-tests`' `No cell of a layout file says it runs /clear` has it.
- **Troubleshooting gains the notice and `No next layout`;** `Claude Code setup` and `Using the remote` link the page.
- **`llms.txt` gains both USB pages with the new one,** fixed in the same section list.
- **Relatively simple, so implemented on `develop`:** Markdown, three text files and the site's config, no code.
- **It builds on `develop` alone.**
- **It lands as `docs(guide): add the button layouts page`.**

## What Changes

- `docs/guide/layouts.md`: where the files go, the format, the actions, the keys, the labels, the mistakes, the order, `keybindings.json`, three examples.
- `docs/layouts/`: the three example files, served by the site.
- `zensical.toml`: the page in the sidebar and `llms.txt`, the USB pages in `llms.txt`, `pymdownx.snippets`.
- `docs/guide/troubleshooting.md`: two rows; `claude-code-setup.md` and `using-the-remote.md`: a link each.

## Capabilities

### New Capabilities

None.

### Modified Capabilities

- `user-guide`: the page and its examples; the links to it; troubleshooting's two rows.
- `docs-site`: the sidebar's twenty-first page.

## Impact

Added: `docs/guide/layouts.md`, `docs/layouts/10-default.txt`, `20-openspec.txt`, `30-read.txt`.
Changed: `zensical.toml`, `docs/guide/troubleshooting.md`, `claude-code-setup.md`, `using-the-remote.md`.
No code, test or build file.
`layout-probe/walk.py`, beside the repository, gains the `guide` walk.
