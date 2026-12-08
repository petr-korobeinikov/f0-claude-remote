# Design

## Context

See `proposal.md`, Why.
Which file the opening reads last and which mistake the notice names are the core's rules, in `layout_choice.c`.
The name kept between launches lives on the SD card, in `options_file.c`, platform code:
it reads and writes FlipperFormat through the SDK's storage, which no host suite builds.
`app.c` hands one to the other. The UI does not change.

| File | Its one task |
|---|---|
| `src/core/layout_choice.c` | Chooses which of the folder's layouts of the buttons the remote uses |
| `src/platform/options_file.c` | Keeps what the user chose on the SD card |

| Fact | Where |
|---|---|
| 1. A rejected read leaves the layout read before it standing: only a layout swaps the card's readers | `src/platform/layout_folder_card.c:70-77`; `src/core/layout_folder.h:16-18` |
| 2. The opening lists downward, and writes each reason over the notice, so the last written is the first by name | `src/core/layout_choice.c:58-80` |
| 3. A move never answers the file in use | `openspec/specs/layout-choice/spec.md`, `The next file by name not rejected is chosen` |
| 4. A string is written `Key: value`, and read from past `: ` to the line's end, a CR dropped; an empty value reads as none | firmware 1.5.1 `lib/flipper_format/flipper_format_stream.c:17-28`, `:110`, `:197-232` |
| 5. Each read of `options.txt` opens the file anew and seeks its key forward, so the lines' order is free | `src/platform/options_file.c:32-52`; `flipper_format_stream.c:101-123` |
| 6. The pass meets only names the listing hands, under 256 bytes and not opening with a dot | `src/core/layout_choice.c:34-41` |

## Goals / Non-Goals

**Goals:** the specs'.

**Non-Goals:** the options' `Layout` row; a version 2 of `options.txt`.

## Decisions

- **The kept name is an argument of `layout_choice_first`,** not a setter on `LayoutChoice`:
  the opening alone reads it, and the choice copies it nowhere, so its three names stay three.
- **The pass skips the kept name where it meets it and reads it after the pass,** not at its turn:
  by fact 1 the first by name that loads still stands where the kept file is rejected, and no file is read twice.
  By fact 6 a hand-edited `Layout:` line naming no file of the folder reads nothing.
- **A reason is written only where the notice names no file yet or its file stands past this one,** not over it:
  downward it gives what fact 2 gives, and the kept file read last cannot hide an earlier name.
- **`options_file_set_layout` writes at every call,** not only past a comparison with the name held:
  by fact 3 the name handed after a move differs from the one in use,
  and `host-tests`' `The platform follows` finds no `strcmp` in `src/platform`.
- **The `Layout:` line is written first, and only while a name is held:**
  the options' `Layout` row will be first, fact 5 leaves the order free, and fact 4 reads an empty value as none.

`layout_choice.h`:
`layout_choice_first(LayoutChoice*, const char* kept, const Layout* fallback, LayoutNotice*)`, `kept` empty for none;
`const char* layout_choice_in_use(const LayoutChoice*)`, its comment: empty for the layout handed to fall back on.

`layout_choice.c`: `layout_choice_note(layout_choice, layout, rejection, notice)` writes the reason as the decision says,
for `nearest`; `layout_choice_first` calls it for each file, and after the pass reads `kept` where the pass met it.

`options_file.h`:
`const char* options_file_read_layout(OptionsFile*)`, the name `Layout:` holds, empty for none;
`void options_file_set_layout(OptionsFile*, const char* name)`.
`OptionsFile` holds a `FuriString* layout`, allocated and freed with it;
the read opens the file as `options_file_read_option` does and keeps what `flipper_format_read_string` answers.
`options_file_write` writes `Layout` before the options while `layout` is not empty.

`app.c`: `options_file_alloc` moves before `layout_choice_first`, which takes `options_file_read_layout`'s answer;
where a move answers a layout, `options_file_set_layout(app->options_file, layout_choice_in_use(app->layout_choice))`
follows `keymap_set_layout`.

Tests, in `test/layout_choice_test.c`, the five of `layout-kept-file` named for their scenarios,
`test_the_kept_file` to `test_next_from_the_kept_file`; the fifteen hand `""` as `kept`.
Test seam: `layout_folder.h`, by its fake, which records the reads' order;
red in `test_the_kept_file`, where the pass reads `20-b` second.
`options_file.c` and `app.c` have no host seam; the walk checks them on the device.

`layout-probe/walk.py`, beside the repository, gains `kept`:
`layout-across-launches`' `Kept` and `Gone and back` on `switch`'s three files,
`storage read` of `options.txt` after each launch, and `options-file`'s `The layout's line`.
It saves `options.txt` before and puts it back after.

## Risks / Trade-offs

- The walk leaves a `Layout:` line in the owner's `options.txt` → it restores the file it saved, and `storage read` shows it.
