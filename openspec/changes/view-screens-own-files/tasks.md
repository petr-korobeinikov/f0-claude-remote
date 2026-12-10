# Tasks

The work runs on `feature/view-screens-own-files`, started with `git flow feature start view-screens-own-files`:
a commit for each task of groups 2 and 3, and for 4.1 if it fixes a statement.
No task needs the device. Each step is `design.md`'s, by its table and signatures.
`prek` and `openspec` run under `mise exec --`.
Clean means `mise run build`, `mise exec -- ufbt lint` and `mise run clang-tidy` exit 0,
and `mise run test | grep '^ok '` equals 1.1's list.
Equal means `canvas-check/trace/trace.sh` on the checkout gives 1.1's `base.txt`, byte for byte;
equal but `N` fonts means `diff base.txt now.txt` prints `N` added `set_font 0` lines and nothing else.
Each new file's row joins `docs/internals/architecture.md` with it, worded as `design.md`'s table.

## 1. The trace

- [ ] 1.1 Start the branch; run `trace.sh` twice on its start and keep one output as `base.txt`, replacing the one there; save `mise run test | grep '^ok '` in a `mktemp -d` folder. Check: both traces equal; 255 `ok` lines, expected, as no plan before it in the queue adds a test.

## 2. The status row

- [ ] 2.1 Move the status row into `view_status_row.h` and `.c`, with its two entries. Check: clean; equal; `git grep -n -E 'view_title|title_row' -- src` prints nothing.
- [ ] 2.2 Pick the link's mark once in `view_draw` and hand it to every status row. Check: clean; equal; `git grep -n -E 'view_links\[.*\]\.(no_link_)?mark' -- src/ui` prints two lines, both `view_link_mark`'s.

## 3. The boards

- [ ] 3.1 Move the voice board into `view_voice.h` and `.c`, and its arrows into `view_voice_key.h` and `.c`; the voice cut takes its arrow from `view_voice_key_arrow`. Check: clean; equal.
- [ ] 3.2 Move what no link and a voice cut draw under their status row into `view_no_link.h` and `.c`, opening on `FontPrimary`; `view.c` draws their status row from `view_no_link_text`. Check: clean; equal but 32 fonts.
- [ ] 3.3 Move what the stopped board draws under its status row into `view_stopped.h` and `.c`, opening on `FontPrimary`, its status row from `view_no_link_text`; `architecture.md`'s `view.c` row reads "Draws the frame a state names". Check: clean; equal but 34 fonts.

## 4. The docs

- [ ] 4.1 Read `README.md` and `docs/` against the tree for statements the change makes false; fix each. Check: the findings in this task's notes; `architecture.md` names every file of `src/` once; `mise run docs-build` exits 0.

## 5. Close

- [ ] 5.1 Check: clean; equal but 34 fonts; `grep -cv '^[[:space:]]*$'` counts the six files, `view.c` under 100;
  `source-layers`' `Drawn from one state` grep prints three lines; CLion shows no problem on `view.c`'s `view_links`;
  `prek run --all-files` and `openspec validate --strict` exit 0; `git diff --name-only develop` lists the Impact and this change alone; `wc -w` holds the budgets.

## Workflow follow-up

- `mise exec -- openspec archive view-screens-own-files -y` in the branch's last commit; `git status --short -- openspec/specs` then shows nothing, the change setting `skip_specs: true`.
- On the owner's word, `git flow feature finish view-screens-own-files --squash-message "refactor(view): give each board a file of its own"`.
