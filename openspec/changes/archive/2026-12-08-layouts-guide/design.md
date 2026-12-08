# Design

## Context

See `proposal.md`, Why.
No layer of the app changes: only the site's pages, three files it serves and its config.
Each section's sources are named below; the page cites no spec.

## Goals / Non-Goals

**Goals:** the specs'; `docs/guide/*.md`'s voice: short sentences, tables, code blocks, no intro or summary.

**Non-Goals:** how files reach the card; which broken file the notice names, or when files are read (`launch-reads-every-file`'s).

## Decisions

The page, `docs/guide/layouts.md`, `description` one sentence, sections in this order:

| Section | Holds | Source |
|---|---|---|
| Opening | A layout of the buttons gives Up, Down, Left, Right and OK a tap and a hold; Back stays; with no file, the built-in `Default`, linking `Using the remote`'s table | `layout-folder`, `layout-blocks` |
| Where the files go | The folder; any name, a folder or a dot's name passed over; the first by name that loads, by bytes: `10-` before `20-`, a capital before a small letter; the app never writes the folder | `layout-folder`, `layout-choice` |
| The file | `30-read.txt`'s opening and first block; a field a line, LF or CRLF, `#` and empty lines passed over; 4096 bytes; the three opening fields, `Name` printable ASCII, cut past 60 px; the five block fields in order, `mark` and `text` optional, each pair once; names as written, `button`, `gesture`, `action` and `mark` in either case; a pair no block names does nothing and shows dots | `layout-file`, `layout-fields`, `layout-blocks`, `status-row`, `main-screen` |
| Actions | A table: keys; `voice` on a hold; `next layout`, the next file by name that loads, round, a file that does not load passed over, else `No next layout`, with no key, buzz or flash; a file's `/clear` earns no XP | `layout-actions`, `layout-switch`, `layout-switch-state`, `status-row`, `host-tests` |
| Keys | The 14 names and `ctrl+` with a letter, one space between, either case, any number; `esc`, not `escape`; the eight letters, who takes each, linking `#reserved-shortcuts` and `#terminal-conflicts` | `layout-keys`; [Keybindings](https://code.claude.com/docs/en/keybindings) |
| Labels | The seven marks and their pictures; `text` printable ASCII; a tap and OK show the mark alone, a text after `Sent:`; a hold both, cut with `...` past the built-in's labels' room | `layout-labels`, `main-screen`, `status-row` |
| Mistakes | The 13 reasons: the mistake, the notice's words, file or block; a notice at launch, `Layout not loaded` or `Block not loaded`, with the file and line, OK continuing; the remote opens a layout that loads, else the built-in | `layout-rejection`, `layout-block-rejection`, `layout-notice`, `layout-block-notice` |
| `keybindings.json` | `command:<name>` runs `/<name>`; the lines join `Claude Code setup`'s `Chat` block, clear of Claude Code's `ctrl+x` chords (`#unbind-default-shortcuts`); the OpenSpec chords: area, then verb | Keybindings |
| Examples | Per file: a link with `{ download }`, its text by `--8<--` in a `text` fence, its `keybindings.json` lines or a pointer to `Claude Code setup`; `Read`'s cites fullscreen rendering | [Fullscreen rendering](https://code.claude.com/docs/en/fullscreen) |

The files, in the built-in's block order, a blank line between blocks, LF, one newline at the end.
A cell is action, mark, text; `·` is none, an empty cell no block:

| Cell | `10-default.txt`, `Default` | `20-openspec.txt`, `OpenSpec` | `30-read.txt`, `Read` |
|---|---|---|---|
| Up, tap | `up`, Up | `up`, Up | `pageup`, Up, `page up` |
| Up, hold | `ctrl+x ctrl+f`, Command, `effort high` | `ctrl+x ctrl+o ctrl+p`, Command, `propose` | |
| Down, tap | `down`, Down | `down`, Down | `pagedown`, Down, `page down` |
| Down, hold | `ctrl+x ctrl+x`, Command, `effort max` | `ctrl+x ctrl+o ctrl+g`, Command, `apply` | |
| Left, tap | `left`, Left | `ctrl+x ctrl+o ctrl+e`, Command, `explore` | |
| Left, hold | `ctrl+x ctrl+l`, Command, `clear` | as `Default` | `esc`, ·, `Esc` |
| Right, tap | `right`, Right | `ctrl+x ctrl+o ctrl+r`, Command, `archive` | |
| Right, hold | `next layout`, ·, `>>` | as `Default` | as `Default` |
| OK, tap | `enter`, Enter | as `Default` | as `Default` |
| OK, hold | `voice`, Voice | as `Default` | as `Default` |

`zensical.toml`:

- `nav`: `{ "Button layouts" = "guide/layouts.md" }` after `Using the remote`.
- `llmstxt.sections`: Guide in the sidebar's order, `guide/usb.md` and `guide/layouts.md` added; Internals gains `internals/usb.md` after Bluetooth.
- `markdown_extensions`: `pymdownx.snippets = { check_paths = true }`; a path is the repository's, `docs/layouts/…`,
  as both docs tasks run Zensical at the root (`.mise/tasks/docs-build`, `docs-dev`) and `base_path` is `.`, taken from the working directory (`pymdownx/snippets.py:98-101`, `:657`).

The other pages: `claude-code-setup.md` gains a line after its block; `using-the-remote.md` one before its table;
`troubleshooting.md` two rows, the fix of each linking the page's Mistakes or Actions.

Test seams: `mise run docs-build`, strict, fails on a dead link and on a snippet not found;
the built page, `.site/layouts/` and `llms.txt` are read; the device is walked by `layout-probe/walk.py`, beside the repository.

## Risks / Trade-offs

- Zensical copies a `.txt` from `docs/` as it copies `docs/assets/logo.svg` → task 2.2 compares the three byte for byte.
- `>>` is cut in Right's hold → task 3.1 reads it; the fallback is `mark: Right` with no text, in the three files and the page.
- A page's Markdown in `llms-full.txt` keeps `--8<--` → task 2.2 reads the files' text there.
