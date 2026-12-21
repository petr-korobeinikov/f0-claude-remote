# Proposal

## Why

Seven of the seventeen specs written speak of a layout file, the layout in use or the next layout,
and none says where the files lie, which one the app opens with, or what asking for the next one does.
This is the ninth of ten changes that write the specs anew from the code.

## What Changes

- Two specs state what the code does today; no behavior changes.
- `docs/domain.md` gets three new terms.

On `feature/housekeeping-openspec` it lands as
`docs(specs): specify layout choice and moves`.
The branch reaches `develop` as one squash after the tenth change,
under a subject chosen at its finish.

### Settled by the owner, 2026-12-20

- The specs are written anew as 20, in ten changes, and follow the code.
- A layout file's name is ASCII alone.

### Settled by the code and the sources

| Question | Answer |
| --- | --- |
| Where the layout folder is | `layout` in the app's own folder: firmware 1.5.1 turns the code's `/data` into `/ext/apps_data/` and the app's id, [`storage_processing.c:524-532`](https://github.com/flipperdevices/flipperzero-firmware/blob/1.5.1/applications/services/storage/storage_processing.c#L524-L532) |
| Is a kept name the app does not list read? | No: a file gone, a folder and a name that opens with a dot are alike to it, `src/core/layout_choice.c:160-173` |
| What becomes of a file name outside ASCII | It is outside the form, so no scenario states it: the app has no check of its own, and the firmware lists a name with a letter outside its code page, 850, [`ffconf.h:89`](https://github.com/flipperdevices/flipperzero-firmware/blob/1.5.1/targets/f7/fatfs/ffconf.h#L89), such as a Cyrillic one, by its short name on a FAT card, [`ff.c:2470-2515`](https://github.com/flipperdevices/flipperzero-firmware/blob/1.5.1/lib/fatfs/ff.c#L2470-L2515), and as `?`, which does not open, on an exFAT one, `:1952-1960`, `:2649`; a line for the guide is in the roadmap of the docs |
| When is there no kept file? | With no `options.txt`, one of another type or version, or one with no line for the layout, `src/platform/options_file.c:138-150` |
| What if the name of the file moved to cannot be written? | The move stands: nothing reads the write's outcome, `src/platform/options_file.c:152-156` |

### Proposed

- **No scenario of their own for four edge cases that follow from the code alone**, as each is data of a scenario beside it:
  a kept name that is a folder's or opens with a dot, in `The kept file gone or not loaded`;
  an `options.txt` with no line for the layout, in `No kept file`;
  the file in use removed, in `The file in use renamed or removed`;
  the layout folder gone during a run, in `None to move to`.
- **`Not written` is a scenario**, though no test and no check on the device holds it: the rules ask one of each error case.

## Capabilities

### New Capabilities

- `layout-choosing`: which files count as layout files, their order, which one the app opens with, and which it keeps for the next launch.
- `layout-switching`: how the user moves to the next layout or the previous one, what a move changes, what shows when there is no other, and where the layout in use is named.

### Modified Capabilities

None.

## Impact

- **Terms**, for `docs/domain.md`: `Layout folder`, `Move` and `Kept file` are new.
- **Actors**: none added, changed or removed.
- **Lasting decisions**: none new.
- **Code and tests**: none; the total stays 261.
- **Dependencies**: none.
