# Tasks

Task 1.2's suite closes `layout-choice`'s seven scenarios;
3.1's walks `layout-folder`'s two and `layout-switch`'s two.
Each step is `design.md`'s. Clean means `mise run build`, `mise exec -- ufbt lint` and `mise run clang-tidy` exit 0.
Task 3.1 takes the device, unlocked on the cable, the paired Mac in range, no `layout` folder on the card before or after;
its walks hold Up and tap OK alone, which send no key and do not buzz
(`openspec/specs/layout-switch-state/spec.md`, `Pinned`; `openspec/specs/layout-notice/spec.md`, `OK's tap ends the notice`).
`layout-probe/` lies beside the repository, and the `README.md` over it lists its walks.

## 1. The choice

- [x] 1.1 Note `mise run test`'s `ok` lines, 229 expected. Give the listing its order: `nearest`, `LayoutChoiceOrder`, `layout_choice_ascending` and `layout_choice_nearest_past`, which both of today's passes call. Check: `mise run test` prints 229 `ok` lines; clean.
- [x] 1.2 Change the choice's tests; then add `layout_choice_descending`, the listing's empty `tried` and the opening's pass. Check: `mise run test` fails in `test_the_first_by_name`, at its three reads, then prints 229 `ok` lines, 15 of them the choice's; clean.

## 2. The Purposes

- [x] 2.1 In the Purpose of `openspec/specs/layout-notice/spec.md`, write `the layout opened` for `the layout opened in its place`; in `openspec/specs/layout-block-notice/spec.md`'s, `a file whose layout of the buttons it took` for `the file whose layout of the buttons it opens with`. Check: `git diff -- openspec/specs` changes those words alone; `mise exec -- openspec validate --specs --strict` totals 51 passed.

## 3. On the device

- [x] 3.1 Give `layout-probe/walk.py` the design's two walks, with their lines in that `README.md`; `mise run launch`, then `walk.py switch-check`, `walk.py switch` and `walk.py on-the-card`. Observe: each frame 0 cells from what its scenario gives; `on-the-card` lists the three files as planted; the notes give the milliseconds from `loader open` under `alone`, `beside` and `round`.
  Every frame 0 cells apart; `on-the-card` lists `05-broken` 636 b, `10-first` 604 b, `20-second` 557 b.
  First frame from `loader open`: `alone` 1174 ms, `beside` 1182 ms, `round` 1559 ms.

## 4. Close

- [x] 4.1 Check: clean; `mise run test`, `mise exec -- prek run --all-files` and `mise exec -- openspec validate launch-reads-every-file --strict` exit 0; `git status --short` lists the proposal's Impact and this change's files alone; `wc -w` holds the budgets.

## Workflow follow-up

- After `mise exec -- openspec archive launch-reads-every-file -y`,
  `git status --short -- openspec/specs` shows five specs changed,
  and `mise exec -- openspec validate --specs --strict` totals 51 passed, 0 failed, each expected.
