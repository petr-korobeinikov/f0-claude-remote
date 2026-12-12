# Tasks

## 1. Docs

- [x] 1.1 Write the proposal's seven terms into `docs/domain.md` word for word, each with an anchor: App under Actors, Layout, Built-in layout and Layout file under Assignments, Keystroke, Chord and Keyboard layout under a new `## Keys` before `## Link`, Chord linking `https://code.claude.com/docs/en/keybindings#chords`; check: `mise run docs:build` exits 0.
- [x] 1.2 Write `the app` for `the remote`, `the remote's` and `the application` in `docs/guide/layouts.md`, `docs/guide/using-the-remote.md` and `docs/internals/architecture.md`; title `using-the-remote.md` and its links in `docs/quick-start.md`, `docs/guide/layouts.md` and `zensical.toml`'s nav `Using the app`, the path kept; check: `rg -n -w 'the remote|the application|Using the remote' docs zensical.toml` prints nothing.
  Verify also found `a second application` in `docs/internals/usb.md`, which `internals-guide` now calls `a second app`: reworded.
- [x] 1.3 Write `keyboard layout` for the Mac's `layout` in `docs/internals/keys-in-claude-code.md`, and `a Ctrl keystroke` for `a Ctrl chord` in `docs/guide/claude-code-setup.md`; check: `rg -n 'non-Latin layout|any layout|a Ctrl chord arrives' docs` prints nothing, and `mise run docs:build` exits 0.
- [x] 1.4 In the Purposes of the 15 specs the proposal names by hand, write `the app` for `the remote` and `the application`, `the app's` for `the remote's`, `Flipper app` for `Flipper application`, `a working app` for `a working remote`; check: the same `rg -n -w` over each spec's `## Purpose` alone prints nothing outside backticks; the requirements take their words from the sync in 2.1.
  The check first ran over whole specs, whose requirements the archive's sync rewrites; narrowed to the Purposes while implementing.

## 2. Integration

- [x] 2.1 In a copy of the repository, run `openspec archive app-and-chord-terms -y`; check there: `openspec validate --specs --strict` passes 57 of 57, as before, and `rg -n -w "the application|the remote|two chords|non-Latin layout|Mac's layout" openspec/specs` prints nothing.
  57 of 57 after; the rg prints nothing.
- [x] 2.2 Run `mise exec -- prek run --all-files` and `mise run test`; check: both exit 0, 258 tests as before, and `git status` shows no file under `src/` or `test/`.
  Both exit 0; 258 tests, as before.

## Workflow follow-up

- Run `openspec-verify-change`, then `openspec-archive-change` with its sync, inside this change's commit on `feature/update-copier-f0`.
