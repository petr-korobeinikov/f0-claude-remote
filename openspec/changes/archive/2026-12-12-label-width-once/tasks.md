# Tasks

The work runs on `feature/label-width-once`, started with `git flow feature start label-width-once`, a commit for task 2.1, and for 2.2 if it fixes a statement.
No task needs the device. Each step is `design.md`'s, by its signature and table.
Clean means `mise run build`, `mise exec -- ufbt lint` and `mise run clang-tidy` exit 0,
and `mise run test | grep '^ok '` equals 1.1's list.
Equal means `canvas-check/trace/trace.sh` on the checkout gives 1.1's `base.txt`, byte for byte.

## 1. The trace

- [x] 1.1 Start the branch; run `trace.sh` twice on its start and keep one output as `base.txt`, replacing the one there; save `mise run test | grep '^ok '` in a `mktemp -d` folder. Check: both traces equal; 260 `ok` lines expected, the 258 at `74b35ae` and `notice-from-the-app`'s two.
  - Started from `401edd2`: the traces equal, 260 `ok` lines.

## 2. The span

- [x] 2.1 Add `view_label_span` and write `view_label_width` and `view_label_cut` through it by `design.md`'s table. Check: clean; equal; `git grep -c -E 'icon_get_width|canvas_string_width' -- src/ui/view_label.c` prints `src/ui/view_label.c:3`, 5 at the start; `git grep -c 'cut->width =' -- src/ui/view_label.c` prints 1.
  - `furi_string_reset(cut->text)` moved up beside the mark's set, so the advance's declaration stands right before the `if` that reads it.
- [x] 2.2 Read `README.md` and `docs/` against the tree for statements the change makes false; fix each. Check: the findings in this task's notes; `mise run docs:build` exits 0.
  - No finding: the pages name `view_label` once, `docs/internals/architecture.md:72`, still true.

## 3. Close

- [x] 3.1 Check: clean; equal; `app-screen`'s greps over `src/ui` and `host-tests`' `plate_fit(` grep print what they did at the branch's start; `mise exec -- prek run --all-files` and `mise exec -- openspec validate label-width-once --strict` exit 0; `git diff --name-only develop` lists `src/ui/view_label.c` and this change's files alone.

## Workflow follow-up

- `mise exec -- openspec archive label-width-once -y` in the branch's last commit; `git status --short -- openspec/specs` then shows nothing, the change setting `skip_specs: true`.
- On the owner's word, `git flow feature finish label-width-once --squash-message "refactor(view): write a label's width once"`.
