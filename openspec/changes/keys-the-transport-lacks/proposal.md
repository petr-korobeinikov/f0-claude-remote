# Proposal

## Why

This change covers the first part of the fifth of the rest of the layouts queue's step 3,
the keys the transport lacks, with their marks and voice's small microphone
(`openspec/changes/archive/2026-12-05-layout-from-a-file/proposal.md:42`):
the eight keys Claude Code names that a file holding a layout of the buttons cannot send.
The marks follow as a change of their own, and the keys with no name as another:
this part's design alone holds 874 of the 880 words `openspec/config.yaml:48-51` passes.
A file names 24 keys (`openspec/specs/layout-keys/spec.md:13`, `:23`),
and Claude Code's keystroke syntax eight more, `tab`, `space`, `backspace`, `delete`, `home`, `end`, `pageup` and `pagedown`
([Keybindings](https://code.claude.com/docs/en/keybindings), Special keys).
So `action: pageup` costs its block its cell (`src/core/layout_reader.c:129-137`, `:148`),
and the owner's `Read` sketch, whose taps of Up and Down page through a long answer
(the canvas's `D_layout_read`, at `1796452723-5070`), cannot be written.
It comes now that the labels' cut, the item before it, landed as `d34b345`.

Decisions:

- **All eight are taken,** not PageUp and PageDown alone, the two the sketch taps:
  each costs an enumerator and a row in two tables (`design.md`),
  and what a file may name is then Claude Code's own list, but `wheelup` and `wheeldown`, a mouse wheel's events.
- **`ctrl+` goes before a letter alone, as now,** not before one of the eight, as `ctrl+end`,
  which jumps to the latest message
  ([Fullscreen rendering](https://code.claude.com/docs/en/fullscreen), Scroll the conversation):
  it waits with the keys that have no name.
- **PageUp and PageDown alone flash for 100 ms, as an arrow alone does,** not for the 400 ms of every other key:
  they page tap after tap, and a flash longer than the gap between taps would merge them (`src/core/feedback.c:43`).
  The other six keep the 400 ms.
- **No key gets a mark here:** a file labels one by a text or by one of the seven marks
  (`openspec/specs/layout-labels/spec.md:11`), until the marks' change.
- **One check on the device is the owner's, a tap of Up and one of Down,** not a walk of all eight:
  a tap sends its key to the Mac's focused window and buzzes,
  and `app-build`'s greps pair each of the eight with its code.
- **Relatively simple, so implemented on `develop`:**
  eight names in one enum, their rows in two tables and two keys in one predicate,
  with no call's signature and no frame changed.
- **It builds on `develop` alone:** `openspec list` shows no queued plan.
- **It lands as `feat(layout): send PgUp, PgDn and six more keys`.**

The rest of this item, each planned once the one before it has landed:

1. the marks: `PageUp` and `PageDown`, which alone of the eight the canvas draws (`I_pgup`, `I_pgdn`),
   voice's small microphone by its place, and what a half draws of a mark it has no room for;
2. the keys with no name, a letter, a digit or another printable character, alone or after `ctrl+`,
   and `ctrl+` before a named key, on the owner's call of 2026-12-04, `ctrl` and ASCII.

## What Changes

- A layout file's action may name `tab`, `space`, `backspace`, `delete`, `home`, `end`, `pageup` and `pagedown`,
  in either case, alone or among other keys, and the remote sends each as the Mac's own key.
- `pageup` or `pagedown` alone flashes its half for 100 ms.
- The built-in layout and every frame stay as they are.

## Capabilities

### New Capabilities

None.

### Modified Capabilities

- `layout-keys`: an action names eight more keys.
- `app-build`: the core names those eight, and each has its own code.
- `host-tests`: a page key alone flashes as an arrow alone does.
- `layout-folder`: a file's page keys scroll the conversation.

## Impact

`src/core/transport_key.h`, `layout_reader.c` and `feedback.c`; `src/platform/transport_hid.c`;
`test/layout_reader_test.c` and `test/feedback_test.c`.
The rest of `src/` and `test/`, `asset/`, `docs/` and `README.md` stay as they are:
the guide's page (`layout-from-a-file`'s `proposal.md:45`) brings the layout files, their keys among them.
