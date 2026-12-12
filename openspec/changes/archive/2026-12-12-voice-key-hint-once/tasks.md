# Tasks

The work runs on `feature/voice-key-hint-once`, started with `git flow feature start voice-key-hint-once`:
a commit for 2.1 and one for 2.2, and one for 2.3 if it fixes a statement.
No task needs the device. Each step is `design.md`'s.
Clean means `mise run build`, `mise exec -- ufbt lint` and `mise run clang-tidy` exit 0,
and `mise run test | grep -c '^ok '` prints 261, expected: 258 at `74b35ae`, two from `notice-from-the-app` and one from `plate-fit-sums-once`.
Equal means `canvas-check/trace/trace.sh` on the checkout gives 1.1's `base.txt`, byte for byte.

## 1. Start

- [x] 1.1 Start the branch; run `trace.sh` twice on its start and keep one output as `base.txt`, replacing the one there. Check: both traces equal; 261 `ok` lines.

## 2. One hint

- [x] 2.1 Add `ViewVoiceKeyHint`, `view_voice_key_draw_hint` and `view_voice_key_gap` to `view_voice_key`; `view_voice_draw` builds its hint and calls it, dropping its branch, `view_voice_hint_gap` and its include of `view_line.h`. Check: clean; equal.
- [x] 2.2 `view_no_link_draw_voice_cut` builds its hint and calls `view_voice_key_draw_hint`; `view_no_link_draw_message` draws the message alone; drop `view_voice_key_arrow`; `architecture.md`'s `view_voice_key` row takes `design.md`'s task. Check: clean; equal; `git grep -n -w -E 'view_voice_key_arrow|view_voice_hint_gap' -- src` prints nothing; `git grep -c view_voice_key_draw_hint -- src` prints four files, 1 each.
- [x] 2.3 Read `README.md` and `docs/` against the tree for statements the change makes false; fix each. Check: the findings in this task's notes; `architecture.md` names every file of `src/` once; `mise run docs:build` exits 0.
  - No statement false beyond `architecture.md`'s `view_voice_key` row, fixed in 2.2: no other page names the hint, its file or its functions; so no commit of its own.

## 3. Close

- [x] 3.1 Check: clean; equal; `mise exec -- prek run --all-files` and `mise exec -- openspec validate voice-key-hint-once --strict` exit 0;
  `git diff --name-only develop` lists the proposal's Impact and this change's files alone.

## Workflow follow-up

- In the branch's last commit: `mise exec -- openspec archive voice-key-hint-once -y`; `git status --short -- openspec/specs` then shows nothing, the change setting `skip_specs: true`.
- On the owner's word, `git flow feature finish voice-key-hint-once --squash-message "refactor(view): write the voice key's hint once"`.
