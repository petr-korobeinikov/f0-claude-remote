# docs-site Specification

## Purpose

Builds the documentation site from `docs/` with Zensical from a locked graph,
read light or dark and offered to language models as Markdown.

## Requirements

### Requirement: The site builds from the repository
`mise run docs:build` SHALL build the site from `docs/` into `.site/` with the Zensical `mise.lock` records,
and fail on a link to a missing page.

#### Scenario: Build
- **WHEN** `mise run docs:build` runs in a fresh clone
- **THEN** it exits 0, `.site/index.html` exists,
  and `.site/assets/screenshot/` holds each file of `asset/screenshot/`, byte for byte

#### Scenario: Dead link
- **WHEN** a page links a missing page
- **THEN** the build exits non-zero and names the link

### Requirement: Pages read from simple to deep
The sidebar SHALL list Quick start, then the Guide's Installation, Pairing, USB, Claude Code setup,
Using the app, Button layouts and Troubleshooting,
then Domain,
then Development's Toolchain, Build and run, Host tests, CLion, Debug probe and Debugging,
then Internals' Architecture, Bluetooth, USB and Keys in Claude Code,
then Contributing's Workflow, Hooks and CI and Release, in that order,
and each page SHALL carry a one-sentence description.

#### Scenario: Sidebar
- **WHEN** the built sidebar and each page's front matter are read
- **THEN** the sidebar lists those twenty-two pages in order, each one existing, and each `description` is one sentence

### Requirement: The site follows the reader's color scheme
The site SHALL use Zensical's `modern` theme, open light or dark as the reader's system prefers,
and offer a switch to the other that holds across pages.

#### Scenario: Scheme
- **WHEN** a page opens with the system dark, the switch is used, then another page opens
- **THEN** the first renders dark, and the second light

### Requirement: Language models get the site as Markdown
The site SHALL serve `llms.txt` at its root, listing every sidebar page by the absolute URL of its Markdown,
`llms-full.txt` with their text, and each page's Markdown at its URL followed by `index.md`.

#### Scenario: Index
- **WHEN** the built `llms.txt` and `llms-full.txt` are read
- **THEN** the first links each sidebar page as `https://petr-korobeinikov.github.io/f0-claude-remote/<path>/index.md`,
  `index.md` as the site's root, and the second holds each page's text once

### Requirement: The site calls no one else
A built page SHALL load nothing from a host other than its own,
but the repository's facts the header shows from `api.github.com`.

#### Scenario: No third-party host
- **WHEN** a page of `docs:serve`'s site opens with the browser's network log on
- **THEN** every request goes to `127.0.0.1:8000`, but those to `api.github.com/repos/petr-korobeinikov/f0-claude-remote`

### Requirement: The site searches itself
The site SHALL search its own pages in the browser, with no outside service.

#### Scenario: Search
- **WHEN** `pairing` is typed into the search of `docs:serve`'s site
- **THEN** the Pairing page is offered

### Requirement: The site reloads as it is edited
`mise run docs:serve` SHALL serve the site to this machine alone
and show each saved edit without a manual reload.

#### Scenario: Live edit
- **WHEN** `mise run docs:serve` runs and an open page's file is saved with a change
- **THEN** the page at `http://127.0.0.1:8000/f0-claude-remote/` shows it without a manual reload

#### Scenario: Loopback only
- **WHEN** `mise run docs:serve` runs
- **THEN** `lsof -nP -iTCP:8000 -sTCP:LISTEN` lists `127.0.0.1:8000` alone

### Requirement: The site stays out of the app
The site's pages, build and cache SHALL reach neither the app's build nor its lint,
and the docs tasks SHALL leave the worktree clean.

#### Scenario: Build and lint
- **WHEN** `mise run build` and `mise exec -- ufbt lint` run after `mise run docs:build`
- **THEN** both exit 0, `compile_commands.json` lists no path under `docs/`, and lint names nothing under `docs/`

#### Scenario: Worktree
- **WHEN** `mise run docs:build` has run in a fresh clone
- **THEN** `git status --short` prints nothing

### Requirement: The header shows the app's icon
The site's header SHALL show the app icon `asset/icon/f0_claude_remote.png` as its logo,
its black pixels black on Flipper orange `#FF8200`, inside a 1-pixel orange margin,
sharp at any size the header draws it.

#### Scenario: Pixels
- **WHEN** `mise run docs:build` has run, and `.site/assets/logo.svg` and `asset/icon/f0_claude_remote.png` are decoded
- **THEN** the SVG's black squares, less the margin, are the icon's black pixels, and the header's `<img>` points at it

#### Scenario: Header
- **WHEN** a page of `docs:serve`'s site opens, light and then dark
- **THEN** the header shows the icon in place of the book, sharp and whole in both
