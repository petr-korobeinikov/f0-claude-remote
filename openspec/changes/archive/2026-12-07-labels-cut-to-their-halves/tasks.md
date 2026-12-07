# Tasks

Task 2.1's walk closes `main-screen`'s five scenarios,
and 2.2's frames `status-row`'s `A long label named` and `A tap's text named`.
`status-row`'s `Three seconds`, `Another action` and `Voice` stand as closed:
this change leaves their lines, but for the label's one function, which 2.1's and 2.2's frames pass through.
`layout-folder`'s `The file's keys` stands as closed too, on lines this change leaves whole.
The change holds no rule of the core, so no task opens with a failing test.
Clean means `mise run build`, `mise exec -- ufbt lint` and `mise run clang-tidy` exit 0.
Group 2 takes the device, unlocked on the cable, with the paired Mac in range and no `layout` folder on the card;
each of its tasks ends so, `storage stat` finding no `layout`, on the tree's build.
Its only presses are Back's taps, which send no key and do not buzz.
`layout-probe/` and `canvas-check/` lie beside the repository,
each board equal by sha256 to the canvas's at `1796452723-5070`,
and each frame is held outside the battery's box, x 99..124 of rows 1..10.

## 1. The cut

- [x] 1.1 Note `mise run test`'s `ok` lines, 180 expected. Give `view_line` its `view_line_draw_fit_str`, and `view_main.c` its four constants, the label's width and its four calls' widths, per the design. Check: clean; 180 `ok` lines; `git grep -c 'elements_string_fit_width' -- src` prints `src/ui/view_fit.c:2` alone; `app-screen`'s `Named by the layout alone`, `No action read` and `No box of the flash's own` hold.

## 2. On the device

- [x] 2.1 Give `layout-probe/walk.py` the design's `labels`; `mise run launch`, then run it. Observe: each of the four launches' frames 0 cells from what its scenarios give, the first also from `D_layout_default` after Back's two taps; the main screen back under 1000 ms after `10-filled`'s second tap, the notes giving the number.
  Each launch 0 cells apart, the first after Back's taps too; `D_Main` redrawn by the design's calls 0 cells apart, `10-long`'s drawing 0 from `D_layout_long` outside Up's plate.
  The main screen back 115 ms after `10-filled`'s second tap, 122 ms with no folder; log in `layout-probe/log-labels-2.1.txt`.
- [x] 2.2 With the design's temporary line naming Up's hold, `mise run launch` and read the frame with no folder, then under `10-sent`; with it naming Up's tap, under `10-sent` again. Check: rows 0..12 are 0 cells from `D_sent_high`'s, then from what `status-row`'s two scenarios give, Up's plate as they say; then `git diff -- src/platform/screen.c` prints nothing.
  Rows 0..12 0 cells from `D_sent_high`'s, then `D_sent_long`'s, then `D_sent_up`'s with `scroll` in x 49..69; rows 13.. 0 cells from the ring with Up's `effortish...`.
  The application left on the tree's build, `storage stat` finding no `layout`.

## 3. Close

- [x] 3.1 Check: clean; `mise run test`, `mise exec -- prek run --all-files` and `mise exec -- openspec validate labels-cut-to-their-halves --strict` exit 0; `git status --short` lists the proposal's Impact and this change's files alone; `wc -w` holds the budgets.

## Workflow follow-up

- After `mise exec -- openspec archive labels-cut-to-their-halves -y`,
  `git diff --numstat -- openspec/specs` prints `2 1` for `layout-folder`, `47 0` for `main-screen` and `22 1` for `status-row`,
  and `mise exec -- openspec validate --specs --strict` prints `Totals: 42 passed, 0 failed (42 items)`, each expected.
