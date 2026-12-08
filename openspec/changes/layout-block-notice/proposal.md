# Proposal

## Why

This change covers the second and last part `layout-error-at-launch` left of the launch's error screen, whole:
the notice of a block that cost its cell or was skipped
(`openspec/changes/archive/2026-12-07-layout-error-at-launch/proposal.md:46`).
Today such a block goes with no word:
the reader skips it (`src/core/layout_reader.c:257-259`) or drops its cell (`:261-263`),
and answers a reason only where it rejects the file (`:221-227`),
so `action: ctrl+c` leaves its half of a layout of the buttons with no action, and nothing on the device says why.
It comes now on the owner's call of 2026-12-05, one rule:
a mistake inside a block costs that block alone, one in the header or the structure the file,
and either way the launch shows the file, the line and the reason, OK continuing.

Decisions:

- **The message reads `Block not loaded`, where a rejected file's reads `Layout not loaded`,** not that message for both:
  the layout is loaded.
  No board draws this notice (the canvas at `1796452723-5070`), so its text is decided here,
  within `D_layout_error_notice`'s lines and widths.
- **Seven reasons, by the field at fault:** the button, the gesture, the mark, the text,
  and three for the action, a missing one, voice on a tap, a key;
  not one for each way a value goes wrong, which the line shows.
- **A reserved letter and an unknown name share one reason, `unknown or reserved key`,** not one each:
  a reserved letter has no row, so the reader tells neither from the other (`src/core/layout_reader.c:32`).
- **The words name no key,** not the board's `unknown key PgUpp`:
  the owner's call gives the screen a file, a line and a reason,
  and the reasons are a closed list, each within 120 px (the canvas's `noteLayoutLabels`).
- **A launch tells of one mistake:** a rejected file before any block, and of a file's blocks the first by line;
  not a notice for each, which no board draws.
- **A missing `gesture` or `action` is told at the line of the field standing in its place,**
  not at its block's `button`: a rejected file's missing field is told so (`openspec/specs/layout-rejection/spec.md:49-52`).
- **`layout-fields` joins the six specs `layout-notice` scopes to the time after the notice,** not a carve-out in its scenarios:
  its `A field with no value` now opens on this notice, and `No field skipped` has opened on one since `93fcec4`.
- **The guide, `README.md` and the screenshots stay** until the guide's page
  (`openspec/changes/archive/2026-12-05-layout-from-a-file/proposal.md:45`).
- **Complex, so implemented on `feature/layout-block-notice`:**
  every way a block goes wrong gains an answer, through two interfaces of the core into the UI,
  and the card's count of lines now runs in the middle of a read, which no suite builds.
- **It builds on `unassigned-fill`, queued before it:** its three tests come first, its dots outside every frame here.
- **It lands as `feat(layout): explain a broken block at launch`.**

## What Changes

- Where the layout file the remote opens with holds a block it skipped, or whose cell it dropped,
  the launch's notice reads `Block not loaded`, the file's name with the line of the mistake, and the reason, one of seven.
- A file rejected before it is still told of first, and alone.

## Capabilities

### New Capabilities

- `layout-block-rejection`: which block of a layout file the core answers a reason for, and at which line.
- `layout-block-notice`: what the launch tells of a block not loaded.

### Modified Capabilities

- `layout-blocks`: a skipped block's two reasons.
- `layout-actions`: a dropped cell's five reasons.
- `layout-choice`: the notice names the first file with a mistake, a block's among them.
- `layout-notice`: no notice where no file is named; `layout-fields` scoped to the time after the notice.
- `host-tests`: the choice's suite counts nine tests.

## Impact

Changed: `src/core/layout_rejection.h`, `layout_reader.h`, `layout_reader.c`, `layout_folder.h`, `layout_notice.h` and `layout_choice.c`;
`src/ui/view_notice.c`; `src/platform/layout_source_file.c`, one comment;
`test/layout_reader_test.c`, `layout_choice_test.c`, `layout_folder_fake.h` and `layout_folder_fake.c`;
`docs/internals/architecture.md` and `docs/development/host-tests.md`.
The keymap, `app.c`, `view.c`, `view_main.c`, the options and `asset/` stay as they are.
