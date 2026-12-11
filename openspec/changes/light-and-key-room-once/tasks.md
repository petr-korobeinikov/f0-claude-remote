# Tasks

The work runs on `feature/light-and-key-room-once`, started with `git flow feature start light-and-key-room-once`:
one commit for group 2, one for group 3. Each step is `design.md`'s, by its table.
No task opens with a failing test: no behavior changes (`design.md`, Test seams).
Clean means `mise run build`, `mise exec -- ufbt lint` and `mise run clang-tidy` exit 0.
The counts are `develop`'s 258 `ok` lines, `notice-from-the-app`'s two more and `plate-fit-sums-once`'s one: 261 expected, 42 of them `layout_reader_test.c`'s.

## 1. Start

- [ ] 1.1 Start the branch; run `mise run test`. Check: 261 `ok` lines, 42 of them `layout_reader_test.c`'s, expected.

## 2. The key count once

- [ ] 2.1 Add `layout_reader_key_count_max` to `layout_reader.c` and call it at `:35` and `:226-227`. Check: `mise run test` prints 261 `ok` lines, 42 of them the reader's, and the sanitizers nothing; clean; `git grep -n 'key_size_min' -- src` prints two lines of `layout_reader.c`, the constant and the function's quotient.

## 3. The light once

- [ ] 3.1 Add `app_display_light` to `app.c` and call it at the backlight's opening and its set after an event. Check: clean; 261 `ok` lines; the deltas' `The opening` and `The platform follows` greps print what they say.

## 4. Close

- [ ] 4.1 Check: clean; 261 `ok` lines;
  `mise exec -- prek run --all-files` and `mise exec -- openspec validate light-and-key-room-once --strict` exit 0;
  `git diff --name-only develop` lists the proposal's Impact and this change's files alone; `wc -w` holds the budgets.

## Workflow follow-up

- In the branch's last commit: `mise exec -- openspec archive light-and-key-room-once -y`; `git status --short -- openspec/specs` then shows `host-tests/spec.md` and `options-state/spec.md` alone.
- On the owner's word, `git flow feature finish light-and-key-room-once --squash-message "refactor: write the light and the key room once"`.
