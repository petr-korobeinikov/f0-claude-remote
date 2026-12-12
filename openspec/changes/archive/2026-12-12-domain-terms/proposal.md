# Proposal

## Why

`c5af242` brought in `docs/domain.md` as the template's placeholder, "none settled yet", imported by `CLAUDE.md`, published in the sidebar,
and `rules.specs` now holds every spec to its terms word for word.
The page defines nothing, so the specs' words for one thing differ unchecked:
`the owner` (13 uses in 6 specs) for whoever uses the remote or checks a board, `the user` (5 uses in 2 specs) for whoever works in CLion, `top row` (3 uses in 2 specs) beside `status row` (36 uses in 8 specs).
`docs-site`'s `Pages read from simple to deep` is false already: the sidebar holds 22 pages, Domain among them, the scenario twenty-one.
This is the sixth item of the owner's spec cleanup after the template update.

- **How hard:** relatively simple - one page of terms and 15 requirements reworded, no code;
  planned and implemented on `feature/update-copier-f0`, by the owner's call that the cleanup rides on the update's branch.
- **Rigor:** lite - no API, contract, migration or security in it.
- **This change covers the item's first part, by the owner's split:** the words with one meaning in the specs.
  The second, a change of its own after this one, takes the words that hold two:
  `the application`, `the app` and `the remote` (154 uses) for one thing;
  `press` for any press and for a tap (`Hold and press read apart`);
  `frame` for a drawn screen and a tap's outline; `plate` for a button's place and a hold's black;
  `block` for a layout file's and `keybindings.json`'s; `layout` for the buttons' and the Mac's keyboard's;
  `chord` for one Ctrl key (`Clear is two chords`) and a sequence (`host-tests`, `docs/guide/layouts.md`).
  `Layout`, `Built-in layout` and `Layout file` wait for it.
- **Builds on `develop` and the five cleanup commits on `feature/update-copier-f0`; no queued plan changes a requirement this one does.**
- **Lands as `docs(domain): define the terms the specs share`.**
- **The terms take the specs' majority word:** `status row` over `top row`; `user` and `developer` over `owner`, which named both.
- **`owner` stays where it is GitHub's word for a repository's owner:** `flipper-apps-catalog-submission`'s Purpose and `docs/contributing/release.md`.
- **`options`' Purpose is edited by hand:** OpenSpec 2.3.0's archive ignores a delta's Purpose for a spec that exists (`dist/core/specs-apply.js:258`).

### Terms

| Group | Term | What it is |
|---|---|---|
| Actors | User | A person who runs a Claude Code session on the Mac with the device in hand |
| | Developer | A person who builds, checks or releases F0 Claude Remote from a clone of its repository |
| | Mac | The computer that runs Claude Code and takes the device's keys |
| | Device | The Flipper Zero in the user's hand |
| | Firmware | The device's own software, under which F0 Claude Remote runs |
| Buttons | Button | One of the device's Up, Down, Left, Right, OK and Back |
| | Long press | The firmware's signal that a button has stayed down long enough |
| | Tap | A button released before its long press |
| | Hold | A button kept down until its long press |
| | Gesture | Tap or hold, as a layout file names them |
| | Action | What a tap or a hold is given: keys to send, voice, or the next layout |
| | Voice | The action that dictates into Claude Code's prompt while its hold lasts |
| | Dictation | One run of voice, from its start to its release |
| | Effort | Claude Code's level of reasoning, which `/effort` sets |
| Assignments | Cell | A tap's or a hold's place in a layout: its action and its label |
| | Unassigned | Said of a tap or a hold the layout gives no action |
| | Label | What a tap or a hold shows on the main screen: a mark, a text or both |
| | Mark | A small picture: a label's, the link's or Back's |
| | Notice | The screen at launch that names a layout file or a part of one not loaded, and why |
| Screens | Main screen | The screen of the status row above the ring |
| | Status row | The line across the top of the main screen |
| | Legend | `HOLD` and `TAP` in the status row, telling a hold's look from a tap's |
| | Ring | Up, Down, Left, Right and OK as the main screen draws them, round OK |
| | Half | A tap's or a hold's share of a button's place on the ring |
| | Options | The screen that lists the options |
| | Option | A setting the user changes on the device, kept on its SD card |
| Link | Link | The connection that carries the device's keys to the Mac: Bluetooth or USB |
| Dolphin | Dolphin | The firmware's pet on the device, which levels up with XP |
| | XP | The firmware's experience points for the dolphin |
| | Deed | A piece of work that earns the dolphin XP |

No lasting decision beyond the terms.

## What Changes

- `docs/domain.md` defines the terms above, with a one-sentence `description`.
- `the owner` becomes `the user` where the remote is used, `the developer` where a board is checked; `the user` in CLion and GDB becomes `the developer`; `top row` becomes `status row`.
- `docs/` takes `status row` for `top row`, and links the domain where a page defined a term itself.
- No scenario's verdict changes but `docs-site`'s count; no file under `src/` or `test/` changes.

## Capabilities

### New Capabilities

None.

### Modified Capabilities

- `docs-site`: Pages read from simple to deep.
- `main-screen`: The screen shows the status and every button's action.
- `user-guide`: Using the remote covers every button and screen.
- `app-screen`: A sent action flashes its element; The status follows the link; USB has boards of its own; No link shows Right's hold for USB.
- `bluetooth-link`: The application is a keyboard of its own; Pairing starts on the Mac and ends in the device's own dialog.
- `usb-link`: On USB the application is a keyboard named Claude Remote.
- `voice-control`: Holding OK dictates.
- `ide-run-configurations`: CLion leaves the worktree clean; The debug profile needs one selection per clone.
- `device-debug`: A terminal debugs the application on the device; Debugging stays inside the project.

## Impact

- `docs/domain.md`, `docs/guide/using-the-remote.md`, `docs/guide/layouts.md`, `docs/guide/troubleshooting.md`.
- Nine main specs on sync, and `options`' Purpose by hand.
