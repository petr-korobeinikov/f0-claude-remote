# Proposal

## Why

`rules.specs` holds every spec to `docs/domain.md`'s terms word for word, yet the page names neither F0 Claude Remote's own kind of thing nor a layout,
and three words carry two meanings or one meaning carries three words:
`the application` (110 uses in specs), `the app` (30) and `the remote` (30) name one thing, in 69 requirements and 15 Purposes of 27 specs;
`layout` names the buttons' layout and the Mac's keyboard layout (`effort-control`'s `The Mac's layout does not matter`, `a non-Latin layout` in 3 specs and 2 pages);
`chord` names a sequence of keystrokes in `host-tests`, `layout-keys` and `docs/guide/layouts.md`, but one keystroke in `Each level is two chords` and `Clear is two chords`, whose keys are one sequence.
This is item 6b of the owner's spec cleanup after the template update, the second part of `domain-terms`.

- **How hard:** relatively simple - seven terms defined and 69 requirements reworded, no code;
  planned and implemented on `feature/update-copier-f0`, by the owner's call that the cleanup rides on the update's branch.
- **Rigor:** lite - no API, contract, migration or security in it.
- **This change covers the item's second part in part:** the app, the keyboard layout and the chord, with `Layout`, `Built-in layout` and `Layout file`, which `domain-terms` left for it.
  `press`, `frame`, `plate` and `block`, which `domain-terms` also named, touch 160 requirements and go to a change of their own after this one.
  `developer-guide`'s `Development holds the moved lines` checks a past move, not behavior: the owner's call, 2026-12-12, retires it in a change of its own after this one.
- **Builds on `develop` and the seven cleanup commits on `feature/update-copier-f0`; no queued plan changes a requirement this one does, nor uses the three words.**
- **Lands as `docs(domain): define the app, chords and layouts`.**
- **`the app` over `the application` and `the remote`:** the owner's call, 2026-12-12 - the firmware's Apps menu, the Flipper Apps Catalog and the ids `app-screen`, `app-build` say `app`, and `docs/` says it 54 times to 1.
- **A chord is a sequence of keystrokes, as Claude Code defines it:** "Chords are sequences of keystrokes separated by spaces" ([Keybindings](https://code.claude.com/docs/en/keybindings#chords)); `Each level is two chords` and `Clear is two chords` become `one chord`, their keys unchanged.
- **`Keyboard layout` is a term of its own beside `Layout`,** not a rewording of every `layout`: the Mac's sense appears in 6 places, the buttons' in hundreds.
- **Names the public has received stay:** `Claude Remote`, the name the Mac lists; `docs/guide/using-the-remote.md`'s path, which the site's URL carries; and the tagline's `a Bluetooth remote for Claude Code`, which says what the app is, not what it is called.
- **Purposes are edited by hand:** OpenSpec 2.3.0's archive ignores a delta's Purpose for a spec that exists (`dist/core/specs-apply.js:258`).

### Terms

| Group | Term | What it is |
|---|---|---|
| Actors | App | A program the firmware runs from its Apps menu; the app is F0 Claude Remote |
| Keys | Keystroke | One key sent to the Mac and released, with Ctrl or alone |
| | Chord | Keystrokes Claude Code binds as one shortcut, each after the one before it |
| | Keyboard layout | The Mac's choice of the character each key types |
| Assignments | Layout | The actions and labels a set of taps and holds is given, under a name |
| | Built-in layout | The layout the app carries in itself, named `Built-in` |
| | Layout file | A file on the device's SD card that gives one layout |

No lasting decision beyond the terms.

## What Changes

- `docs/domain.md` defines the terms above, word for word, each with an anchor.
- `the application` and `the remote` become `the app` in specs and `docs/`, and `Using the remote` becomes `Using the app` as the page's title and the sidebar's entry.
- The Mac's `layout` becomes `keyboard layout`; `two chords` becomes `one chord`, and `docs/guide/claude-code-setup.md` calls the key that arrives under any keyboard layout a Ctrl keystroke.
- No scenario's verdict changes; no file under `src/` or `test/` changes.

## Capabilities

### New Capabilities

None.

### Modified Capabilities

17 requirements renamed, and `device-debug`'s `CLion debugs the application on the device` and `A finished session leaves the device safe` removed and added again under new names, since OpenSpec refuses a modified block whose scenario changes its name; every one below reworded whole:

- `app-build`, `app-screen`, `bluetooth-link`, `button-actions`, `device-debug`, `docs-site`, `dolphin-deeds`, `host-tests`, `internals-guide`, `layout-across-launches`, `layout-block-notice`, `layout-fields`, `layout-folder`, `layout-notice`, `layout-switch`, `main-screen`, `options`, `options-file`, `options-layout-row`, `plate-fit`, `security-policy`, `status-row`, `usb-link`, `user-guide`: `the application` or `the remote` becomes `the app`; `internals-guide` also takes `keyboard layout`.
- `voice-control`: the Mac's keyboard layout.
- `effort-control`, `prompt-control`: the Mac's keyboard layout and the chord.

## Impact

- `docs/domain.md`, `zensical.toml`'s nav, and `docs/quick-start.md`, `docs/guide/{using-the-remote,layouts,claude-code-setup}.md`, `docs/internals/{architecture,keys-in-claude-code}.md`.
- 27 main specs on sync, and 15 Purposes by hand.
