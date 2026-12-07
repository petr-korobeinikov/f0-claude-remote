# Proposal

## Why

This change covers the fourth of the rest of the layouts queue's step 3 whole, labels cut to their halves
(`openspec/changes/archive/2026-12-05-layout-from-a-file/proposal.md:41`),
and with it the label after `Sent:`, which `sent-in-the-status-row` left to layouts
(`openspec/changes/archive/2026-11-15-sent-in-the-status-row/proposal.md:25`).
A label in a file that holds a layout of the buttons is as long as that file allows
(`openspec/specs/layout-file/spec.md:35`), and the main screen draws it whole (`src/ui/view_main.c:106-108`).
Under the file the canvas's `D_layout_long` draws,
Up's `openspec-propose`, 77 px from x 10, runs 32 px past its half,
Right's `Escape twice` leaves the display,
and after `Sent:` the first lies under the battery (`canvas-check/raster.py`, beside the repository).
It comes now that the card and the name landed (`8ffd07c`, `92afd46`),
on the owner's call of 2026-12-05, a long label is cut on screen, not rejected,
and on the canvas at `1796452723-5070`: `D_layout_long`, `D_sent_long` and the note `noteLayoutLabels`.

Decisions:

- **A text gets its half less 5 px, 2 before the label and 3 after, the note's 46, 47, 24 and 14,**
  not the half less 4 of `D_layout_long`'s first drawing (`canvas-check/1796375419-f0ef/`):
  the built-in four fill those to the pixel, and a cut text, which may end 1 px past its width (`design.md`, fact 2),
  still ends 2 px inside its half.
  Under `D_layout_long`'s file Up's label alone differs, `openspe...` for `openspec...`.
- **A mark stays whole and the text takes what it leaves,** not the mark dropped for the text: the note's rule.
  Under the 5 px of `...` none is drawn.
- **A tap's half and OK's show the mark alone,** not a text cut to the 7 or 4 px a tap has:
  the note's rule, and little but `...` would fit there.
- **After `Sent:` a label is cut to the row's own 56 px, whatever its half shows of it, a tap's text too,**
  not as the ring draws it: `D_sent_long`'s rule, the row having the room a half lacks.
- **Plates keep `D_Main`'s place and size,**
  not the note's halves shrunk to their labels within the recess's limits, each label centered:
  that is item 6, an unassigned half's fill item 7 (`layout-from-a-file`'s `proposal.md:43-44`).
- **Which mark a half takes waits for item 5 (that `proposal.md:42`),** not settled here by a mark's width:
  Enter's 9 px overrun a tap's 7 and 4, and voice's 13 rows a plate's 9 (`asset/image/`),
  and the note gives voice a picture by its place.
- **`layout-folder`'s sentence that holds eight specs to the built-in layout excepts a requirement that names any layout of the buttons,**
  not left to contradict this change's four (`openspec/specs/layout-folder/spec.md:38-39`).
  `main-screen`'s `Nothing clipped` names none and keeps its words.
- **No press is the owner's,** not a tap or a hold, which sends keys to the Mac and buzzes:
  files planted over the console and Back's taps give the ring's frames, and a temporary line `Sent:`'s (`design.md`).
- **Relatively simple, so implemented on `develop`:**
  one function of the UI gains a width, through the unit that cuts the name, with no core or platform code.
- **It builds on `develop` alone:** `openspec list` shows no queued plan.
- **It lands as `feat(view): cut a long label to its place`.**

## What Changes

- On the main screen a hold of Up, Down, Left and Right shows its text cut to its half, with `...`.
- A tap and OK show their mark alone.
- After `Sent:` a label is cut short of the battery.
- Every frame of the built-in layout stays.

## Capabilities

### New Capabilities

None.

### Modified Capabilities

- `main-screen`: a hold's text is cut to its half, and a tap and OK show the mark alone.
- `status-row`: the label after `Sent:` is cut to the row.
- `layout-folder`: its scoping to the built-in layout excepts a requirement that names any layout of the buttons.

## Impact

`src/ui/view_main.c`; `src/ui/view_line.h` and `view_line.c`.
`view_fit`, `view.c`, the core, the platform, `test/`, `docs/` and `README.md` stay as they are.
