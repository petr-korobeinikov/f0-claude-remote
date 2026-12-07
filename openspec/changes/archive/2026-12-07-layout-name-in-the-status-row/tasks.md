# Tasks

Task 1.1's suite closes `host-tests`' `The built-in name`;
1.2's every scenario the reader's suite pins, `layout-file`'s `The name kept` and `The longest name`
and `host-tests`' `Past the room` and `A name past the room` among them;
2.1's grep `host-tests`' `Spelled once`;
3.1's walk `status-row`'s `Default` and the three of `A long name is cut`, with `main-screen`'s `Status row` and `The board`;
3.2's frames `status-row`'s `On the voice screen`, `app-screen`'s `Voice on` and, with the walk's, `Three seconds`,
whose 3 s stand on `screen.c`'s timer.
Every other scenario of the six deltas stands as closed:
this change leaves its lines, but for the title row's one call, which 3.1's frames pass through.
Clean means `mise run build`, `mise exec -- ufbt lint` and `mise run clang-tidy` exit 0; docs-build is `mise run docs-build`.
Group 3 takes the device, unlocked on the cable, with the paired Mac in range and no `layout` folder on the card;
each of its tasks ends so, `storage stat` finding no `layout`, on the tree's build.
Its only presses are Back's taps, which send no key and do not buzz;
`layout-probe/` and `canvas-check/` lie beside the repository, each board the newest copy, equal by sha256 to the canvas's at `1796452723-5070`.

## 1. The name in the core

- [x] 1.1 Note `mise run test`'s `ok` lines, 176 expected. Add `test_the_built_in_name`; then `Layout`'s `name` and the built-in layout's, per the design. Check: `mise run test` fails at `name`, no member of `Layout`, then prints 177 `ok` lines, expected; clean.
  176 `ok` lines before, 177 after; red at `error: no member named 'name' in 'Layout'`.
- [x] 1.2 Add the reader's three tests; then the name taken into `texts` and kept, per the design. Check: `mise run test` fails in `test_the_name_kept`, then prints 180 `ok` lines, expected, 33 of them the reader's; clean.
  Red at `test_the_name_kept`'s `strcmp` on a null name, under ASan; 180 `ok` lines after, 33 the reader's.
- [x] 1.3 In `docs/internals/architecture.md`, give `layout.h`'s row the design's task. Check: docs-build exits 0.

## 2. The row

- [x] 2.1 Add `view_fit.h` and `view_fit.c`, under `git add -N`, which `git grep` and the hooks need; give `view.c` its title's width, the cut in its title row and the name on both boards; reword the two comments, per the design. Check: clean; `mise run test` prints 180 `ok` lines; `Spelled once` holds; `git grep -n -w 'Connected' -- src` prints nothing.
  `transport_hid.c`'s comment says "a report of a link up", as `docs/internals/usb.md:90` does.
- [x] 2.2 In the architecture page, add `view_fit`'s row; write the guide's and the internals' sentences, per the design. Check: docs-build exits 0; the page names every file under `src/` once; `git grep -n -w 'Connected' -- docs README.md` prints nothing.

## 3. On the device

- [x] 3.1 Give `layout-probe/walk.py` the design's walk; `mise run launch`, then run it. Observe: each scenario's frame 0 cells from what it gives, the battery's box aside; the frame between Back's taps 0 cells from `E_options_vibration_on` in rows 0..12; the main screen back under 1000 ms after `A name that fills its file`'s second tap, the notes giving the number.
  `walk.py name`: every frame 0 cells, before, between and after Back's taps, in all four scenarios; the main screen back 118-120 ms after the second tap, 119 for the full name.
  The first run met `No link`: the Mac held the pairing but did not connect, under `develop`'s build too, until its Bluetooth was turned off and on.
- [x] 3.2 With each of the design's two temporary first lines of `view_draw`, alone, `mise run launch` and read the frame over RPC, the voice board's under `A long name`'s file. Check: 0 cells from `D_voice` with `OpenSpec...`, white, in the name's place, and from `D_Main` with that place as `D_sent_up` draws it; then `git diff -- src/ui/view.c` shows no temporary line.
  `walk.py voice` under `10-long` and `walk.py sent` with no folder: 0 cells each; the voice line drew OK's board, the other set `sent` to Up's tap.

## 4. Close

- [x] 4.1 Check: clean; `mise run test`, docs-build, `mise exec -- prek run --all-files` and `mise exec -- openspec validate layout-name-in-the-status-row --strict` exit 0; `git status --short` lists the proposal's Impact and this change's files alone; `wc -w` holds the budgets.

## Workflow follow-up

- After `mise exec -- openspec archive layout-name-in-the-status-row -y`,
  `git diff --numstat -- openspec/specs` prints `4 61` for `app-screen`, `23 6` for `host-tests`, `13 0` for `layout-file` and `2 2` for `layout-folder`,
  `git status --short -- openspec/specs` adds `main-screen` and `status-row`,
  and `mise exec -- openspec validate --specs --strict` prints `Totals: 42 passed, 0 failed (42 items)`, each expected.
