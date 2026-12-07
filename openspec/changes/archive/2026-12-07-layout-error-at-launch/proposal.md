# Proposal

## Why

This change covers the first part of the third of the rest of the layouts queue's step 3, the launch's error screen:
the notice, the name of a rejected file, and the name of the layout of the buttons opened in its place.
The line and the reason follow as changes of their own:
this part's design alone holds 880 of 880 words, over 18 files outside `docs/`.
Today a file the core rejects is passed over silently
(`src/core/layout_choice.c:29-32`; `openspec/changes/archive/2026-12-07-layout-from-the-card/proposal.md:16`),
so nothing on the device says so.
It comes now as the item `layout-from-a-file` named next
(`openspec/changes/archive/2026-12-05-layout-from-a-file/proposal.md:40`),
on the owner's calls of 2026-12-04 and 2026-12-05:
the canvas's `D_layout_error_notice` and `noteLayoutLabels`, at `1796452723-5070`, where OK continues;
the next file the core takes, else `Default`, opened and named in the status row;
the screen at the launch alone.

Decisions:

- **OK's tap alone ends the notice, as the owner's board reads,** not any button's tap, which would spare a pin:
  that the keymap names OK nowhere (`openspec/specs/host-tests/spec.md:356`, `:380-382`)
  is reworded to one line, the notice's.
- **With no link the notice waits the link's minute, then gives way to `D_stopped`,** not standing until its tap:
  the options give way so (`openspec/specs/options/spec.md:39-43`),
  and it would hold the offer and the light on a remote left with no Mac.
- **No file is read past the one opened,** not every file for its mistakes:
  a file nothing opens costs nothing until step 4's carousel holds it.
- **A name that opens with a dot is neither read nor named,** which the card's plan left here (its `:27-28`):
  on a card macOS keeps a file's metadata in a `._` file beside it (documented: `ditto(1)`, `--rsrc`).
  A folder is still tried as a file.
- **Six specs keep their words on a press and the screen,**
  `app-screen`, `main-screen`, `button-actions`, `prompt-control`, `effort-control` and `voice-control`,
  which `layout-notice` scopes once to the time after the notice, as `layout-folder` does to the built-in layout:
  a carve-out in each is a change of its own at poor payback, for the owner to strike.
- **The guide, `README.md` and the screenshots stay** until the guide's page (`layout-from-a-file`'s `:45`)
  brings the layout files and this screen.
- **Complex, so implemented on `feature/layout-error-at-launch`:**
  two modes through five switches, a new board and the opening rewired, in all three layers.
- **It builds on `develop` alone:** `labels-cut-to-their-halves`, queued before it, shares no source file and no requirement with it.
- **It lands as `feat(layout): name a rejected layout at launch`.**

The rest of this item:

1. a rejected file's line and reason, and a folder among the files;
2. the notice of a block that cost its cell or was skipped.

## What Changes

- Where the core rejects the first layout file it tries, the application opens on a notice
  that names the file and the layout opened in its place.
- OK's tap ends the notice, and holding Back exits.
- A file whose name opens with a dot is no layout file.

## Capabilities

### New Capabilities

- `layout-notice`: what the launch tells of a rejected layout file.
- `layout-notice-state`: the core decides when that notice stands.

### Modified Capabilities

- `layout-choice`: the first file rejected is named, a dot-first name passed over.
- `layout-folder`: a rejected file brings the notice.
- `host-tests`: the choice is handed the notice, and the keymap names OK for it only.

## Impact

New: `src/core/layout_folder_name.h` and `layout_notice.h`; `src/ui/view_notice.h` and `.c`; `asset/image/ok.png`.
Changed: `src/core/mode.h`, `keymap.h`, `keymap.c`, `display.c`, `layout_folder.h`, `layout_choice.h` and `.c`;
`src/ui/view_state.h` and `view.c`; `src/platform/app.c`;
`test/layout_choice_test.c`, `keymap_test.c` and `display_test.c`; `docs/internals/architecture.md`.
The reader, `view_fit` and `view_main.c` stay as they are.
