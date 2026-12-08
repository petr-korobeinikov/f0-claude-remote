# Design

## Context

See `proposal.md`, Why.
Which files the opening reads, in which order, and which of them the notice names are the core's rules, in `layout_choice.c`;
the UI draws the notice it is handed.
Platform-specific code does not change:
the folder's interface and the card's two readers stay as `several-layouts` left them.

| File | Its one task |
|---|---|
| `src/core/layout_choice.c` | Chooses which of the folder's layouts of the buttons the remote uses |

| Fact | Where |
|---|---|
| 1. A read goes into the card's spare reader, which a layout makes the kept one: a layout lives until the read after the next layout's | `src/platform/layout_folder_card.c:16-18`, `:70-77`; `src/core/layout_folder.h:16-18` |
| 2. The opening stops at the first layout, and writes the notice once | `src/core/layout_choice.c:52-59` |
| 3. The listing finds the least name past `tried`, a pass of the folder each | `src/core/layout_choice.c:18-33` |
| 4. The fake's layouts outlive every read, so the suite tells which layout stands by the order of the reads alone | `test/layout_folder_fake.c:89-94`; `test/layout_choice_test.c:10-13` |
| 5. A hold to its frame takes 251 to 301 ms where the move reads a whole file, 45 to 66 ms where it opens none | `openspec/changes/archive/2026-12-08-several-layouts/tasks.md:41` |
| 6. In Secondary `20-broken, line 6:` measures 75 px, its ink x 26..100 once centered; `openspec.txt, line 6:` gives `layout-notice`'s x 23..104 | `canvas-check/raster.py`, beside the repository, on the fonts of `.ufbt/current/firmware.elf` |

## Goals / Non-Goals

**Goals:** the specs'.

**Non-Goals:** the two parts the proposal leaves; a notice at a move; a cap on the files.

## Decisions

- **The opening lists the names from the last to the first,**
  not from the first with a second read of the file opened,
  nor with a read that keeps nothing, added to `layout_folder.h`:
  by fact 1 the layout that stands is the last one read, which downward is the first by name.
  A second read costs a file's time at every launch and may be rejected where the first was not;
  a read that keeps nothing puts the choice's rule into platform code no suite builds.
- **The listing takes its order as a function, `LayoutChoiceOrder`,**
  not a second listing written beside the first:
  the pass, the dot rule and the names' room stay written once (fact 3).
- **Downward, each reason read is written over the notice,**
  not kept only where the notice names none, as upward (fact 2), nor placed by comparing names:
  the last written is the first file's by name.

`LayoutChoice`'s `least` becomes `nearest`.
`LayoutChoiceOrder` is `int (*)(const char* name, const char* other)`, above zero where `name` stands past `other`:
`layout_choice_ascending` answers `strcmp(name, other)`, and `layout_choice_descending` `strcmp(other, name)`.
`layout_choice_least_past` becomes `layout_choice_nearest_past(layout_choice, order)`:
it takes a name past `tried` by `order`, any name where `tried` is empty, and keeps the nearest by `order`.
Its comment gains that an empty `tried` stands before every name in either order.
`layout_choice_first` empties `tried`, `in_use` and the notice's name and takes the fallback as its answer.
While `layout_choice_nearest_past` finds a name by `layout_choice_descending`, it reads that file:
a layout becomes the answer, and its name `in_use`;
a reason is written into the notice, with the name and whether the read gave a layout;
the name becomes `tried`.
A comment there says why downward (fact 1).
`layout_choice_read_before` lists by `layout_choice_ascending`; a move is otherwise as it is.

The tests, fifteen as before, in `test/layout_choice_test.c`:

- `test_the_first_by_name`, `test_a_rejected_file` and `test_no_file` assert three reads: `30-c`, `20-b`, then `10-a`.
- `test_a_rejected_file_named`'s first folder, `test_none_named`'s second and `test_a_block_named`'s three are their scenarios';
  the last drops its count of one read.
- The six of the next file note the reads the opening made and count their own from there.

Test seams: `layout_folder.h`, by its fake: red in `test_the_first_by_name`, at three reads,
which by fact 4 is what holds the answer to the last layout read.
Platform-specific code has no change to test; the walks hold fact 1 on the card:
`round`'s frame after the notice is `10-read`'s, with `30-spec` read before it,
and `on-the-card`'s `10-first`'s, with `05-broken` rejected after it.

`layout-probe/walk.py`, beside the repository:

- `switch`: under `round` and `beside` the first frame awaited is
  `reason_notice("20-broken", 6, "unexpected field", title("Read"))` (fact 6),
  and OK is tapped on it once held, as `notice_scenario` taps; the frames after are as before.
  Each scenario prints the milliseconds from `loader open` to its first frame, as `launch` does.
- `on-the-card`, new: `layout-folder`'s three files, the notice held to
  `reason_notice("05-broken", 6, "unexpected field", title("First"))`, OK tapped on it,
  the frame after held to `named(NO_UP_HOLD, title("First"))`, then `storage list`.

## Risks / Trade-offs

- A folder of many files holds the launch and the link's start (`src/platform/app.c:192-212`), about 200 ms a file (fact 5) →
  task 3.1's notes give the time under one file, two and three.
- A later change of the card's readers moves fact 1, which no suite holds →
  the two walks' frames after the notice fail first.
