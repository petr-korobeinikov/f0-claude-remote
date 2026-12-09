# Proposal

## Why

A tap's text never shows on the main screen: `view_main.c:264-268` cuts a tap's label to 0 px (`view_main_mark_alone`),
so `30-read.txt`'s `page up` and `page down` show arrows alone,
and a tap keeps `D_Main`'s 11 or 8 px whatever its mark.
A hold's plate stops where `D_Main` stops: Right's at x 109, which cuts `Escape twice` to `Es...`,
and a lone mark takes 5 px around it (`view_main.c:276`), so Right's hold of `Voice` stands 17 px wide where 9 hold it.
The accepted `noteShare` at `1796811664-d426` reverses that: a tap grows with its content and shares the plate with the hold,
Right's plate grows to x 117, and a lone mark keeps 2 + 2.
It comes now as the second of `noteShare`'s rest, `labels-stand-alike` having landed (`fecd748`).

Decisions:

- **This change covers `noteShare`'s sharing whole:** the tap that grows, text in a tap, the overflow, Right's edges to x 117 and a lone mark's 2 + 2;
  `page-marks` (`PageUp`, `PageDown`) follows once it lands.
- **The core's rule moves from `plate-fit` to `host-tests`,** as `The core shares a plate between its halves`,
  as the scrollbar's and the charge's core rules stand there:
  carried with `plate-fit`'s new and changed scenarios, `plate-fit` ran 816 words against 550.
- **The rule follows `share_boards.py`, beside the repository, which drew the accepted boards,**
  where `noteShare`'s text leaves a point open:
  a cut half takes the whole rest, the plate at its widest, not shrunk to its cut label as `hold-fits-its-label` did;
  on a tie the tap counts as the narrower;
  a label stands `2 + (width − 5 − label) / 2` px in, a lone mark's the same with 4.
- **`D_layout_long` is redrawn in place at `1796817502-56bb`** by that script's rule, 270 cells apart, all in Up's and Right's plates,
  as `Long labels` names it; `D_share_text` and `D_share_long` rebuild 0 cells apart and stand as drawn.
- **`D_layout_fit_openspec` stays:** its Right's microphone stands in 17 px where the rule gives 9,
  but `Fitted` swaps in Enter's arrow, which the rule stands in 17 px as the board's plate.
- **A marked text cut to `...` alone drops the text,** as `noteShare` gives, so Left's `/clear` beside a tap of `back` shows its slash.
- **Relatively simple, so implemented on `develop`:** one core unit rewritten, and `view_main.c` drawing a plate from it.
- **It builds on `develop` alone:** `openspec list` shows no queued plan.
- **It lands as `feat(view): share a plate between its tap and hold`.**

## What Changes

- A tap of Up, Down, Left or Right shows its text, its half growing with it; the hold beside it gives way.
- When both halves are too wide, the narrower stays whole and the wider is cut in the rest, or both are cut in halves.
- Right's plate grows to x 117; a lone mark's half narrows to the mark and 2 px either side.
- A mark whose text would read `...` alone shows the mark alone.

## Capabilities

### New Capabilities

None.

### Modified Capabilities

- `plate-fit`: both halves fit their labels; the overflow; the core's rule moves to `host-tests`.
- `main-screen`: a tap's label is cut as a hold's; OK alone shows a mark only; the long text's coordinates.
- `host-tests`: the core shares a plate between its halves.
- `status-row`: `A sent label is cut to the row` names the renamed cut, and Up's tap on the ring reads its text.

## Impact

Changed: `src/core/plate_fit.h`, `src/core/plate_fit.c`, `test/plate_fit_test.c`, `src/ui/view_main.c`, `src/ui/view_plate.h`, `src/ui/view_plate.c`;
`docs/guide/layouts.md`, `docs/internals/architecture.md`.
The platform, `README.md` and `asset/` stay as they are.
