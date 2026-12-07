# Proposal

## Why

This change covers the first of the two parts `layout-error-at-launch` left of the launch's error screen, whole:
the line and the reason of a file rejected as a layout of the buttons, and a folder among the files
(`openspec/changes/archive/2026-12-07-layout-error-at-launch/proposal.md:43-46`).
The second, the notice of a block that cost its cell or was skipped, follows as a change of its own.
Today the notice says of the rejected file its name alone (`src/ui/view_notice.c:19-27`):
the reader answers `NULL` alike at its three ways out (`src/core/layout_reader.c:273`, `:279`, `:283`),
so `acton` for `action` and a file of 4097 bytes read the same, with nowhere in the file to look.
A folder inside `layout/` is tried as a file (that proposal's `:31`), opens as none
(`lib/fatfs/ff.c:3411-3414`, firmware 1.5.1) and is named as one rejected.
It comes now on the owner's calls of 2026-12-04 and 2026-12-05:
the notice gives the file, the line and the reason,
the reasons a closed list, each within 120 px of the small font
(the canvas's `D_layout_error_notice` and `noteLayoutLabels`, at `1796452723-5070`).

Decisions:

- **Six reasons, by what the file is rejected for:** its size, its type, its version, its name, a field out of place, a pair named again;
  not one for each way a field goes wrong, missing, displaced or of a value not taken, which the line tells apart.
- **The words give no number, `file is too large` and `Version missing or unknown`,**
  not `larger than 4096 bytes` and `Version is not 1`:
  the cap and the version are the reader's (`src/core/layout_reader.c:10`, `:8`),
  and a second copy in the UI would be kept in step by hand.
- **A file over the cap, or one that ends where a field belongs, has no line,** reading `07-large:`,
  not `line 1` nor its last line's number: no line of it holds the mistake.
- **A pair named again is told at its second `gesture`,** not at that block's `button`: the pair is whole there.
- **A folder among the files is passed over, neither read nor named,** not tried as a file, as now:
  a `layout/old/` of files set aside would bring the notice at every launch.
- **The board's own reason, `unknown key PgUpp`, stays as drawn,** not redrawn as one of the six:
  it is a block's, the second part's, and each frame is held to the board outside its two small lines.
- **The guide, `README.md` and the screenshots stay** until the guide's page
  (`openspec/changes/archive/2026-12-05-layout-from-a-file/proposal.md:45`).
- **Complex, so implemented on `feature/layout-error-reason`:**
  two interfaces of the core widened and a third type between them, in all three layers,
  with a count on the card no suite builds.
- **It builds on `keys-the-transport-lacks`, queued before it,**
  whose one change to `layout_reader.c`, its table of keys, this change leaves,
  and whose new test of the feedback's makes the count of `ok` lines 189.
- **It lands as `feat(layout): explain a rejected layout at launch`.**

## What Changes

- The launch's notice reads, under `Layout not loaded`, the rejected file's name with the line of its mistake,
  then the reason, one of six.
- A folder inside `layout/` is neither read nor named.

## Capabilities

### New Capabilities

- `layout-rejection`: why the core rejects a layout file, and at which of its lines.

### Modified Capabilities

- `layout-notice`: the notice's two small lines, the file with its line and the reason's words.
- `layout-choice`: the notice takes the first rejected file's reason and line.
- `layout-fields`: how a field's line is counted.
- `layout-folder`: a folder among the files is passed over.

## Impact

New: `src/core/layout_rejection.h`.
Changed: `src/core/layout_source.h`, `layout_reader.h`, `layout_reader.c`, `layout_folder.h`, `layout_notice.h` and `layout_choice.c`;
`src/ui/view_fit.h`, `view_fit.c` and `view_notice.c`;
`src/platform/layout_source_file.c` and `layout_folder_card.c`;
`test/layout_source_fake.c`, `layout_folder_fake.h`, `layout_folder_fake.c`, `layout_reader_test.c` and `layout_choice_test.c`;
`docs/internals/architecture.md` and `docs/development/host-tests.md`.
The keymap, `app.c`, `view.c` and `asset/` stay as they are.
