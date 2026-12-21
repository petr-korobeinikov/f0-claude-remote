# Proposal

## Why

Five of the fifteen specs written speak of a layout file, and none says how one is written
or what a file or a block is not loaded for.
The user writes it by hand on a computer, and the app alone tells whether it is right.
This is the eighth of ten changes that write the specs anew from the code.

## What Changes

- Two specs state what the code does today; no behavior changes.
- `docs/domain.md` gets four new terms and two definitions reworded.

On `feature/housekeeping-openspec` it lands as
`docs(specs): specify layout files and their blocks`.
The branch reaches `develop` as one squash after the tenth change,
under a subject chosen at its finish.

### Settled by the owner, 2026-12-20

- The specs are written anew as 20, in ten changes, and follow the code.
- A space too many is part of the value, and a colon with no space is for the guide alone: both were probed on the device that day.

### Settled by the code and the sources

| Question | Answer |
| --- | --- |
| What a stray space costs | What a wrong value of its field costs: the block for a block's field, the file for `Filetype` and `Version`, and nothing for a name or a text, which keeps it. Firmware 1.5.1 hands the line over as it stands, [`flipper_format_stream.c:197-232`](https://github.com/flipperdevices/flipperzero-firmware/blob/1.5.1/lib/flipper_format/flipper_format_stream.c#L197-L232) |
| What becomes of a field with no space past its colon | The firmware drops the byte there unread, [`:110`](https://github.com/flipperdevices/flipperzero-firmware/blob/1.5.1/lib/flipper_format/flipper_format_stream.c#L110): `text:clear` reads `lear`, an empty `text:` takes the next line in a file of LF line ends, and as the file's last bytes goes unseen. It is outside the form, so no scenario states it; a line for the guide is in the roadmap of the docs |
| Why eight letters of `ctrl+` are no key names | Claude Code keeps C, D, H, I and M, [Reserved shortcuts](https://code.claude.com/docs/en/keybindings#reserved-shortcuts), and a terminal may take A, B and Z first, [Terminal conflicts](https://code.claude.com/docs/en/keybindings#terminal-conflicts) |
| How an empty `action` is told of | As a key name not taken, `src/core/layout_vocabulary.c:147-156`; the words are `mistake-finding`'s, change 10 |
| Are two files of one `Name` a mistake? | No: the file's own name tells them apart, and nothing compares the two, `src/core/layout_reader.c:216-223` |

## Capabilities

### New Capabilities

- `layout-composing`: how a layout file is written, line by line, how it opens, what may follow, how large it may be, and what the whole file is not loaded for.
- `action-assigning`: how a block gives a tap or a hold its action and its label, and what a block is not loaded for.

### Modified Capabilities

None.

## Impact

- **Terms**, for `docs/domain.md`: `Field`, `Opening`, `Key name` and `Loaded` are new; `Layout file` and `Block` are reworded.
- **Actors**: none added, changed or removed.
- **Lasting decisions**: none new.
- **Code and tests**: none; the total stays 261.
- **Dependencies**: none.
