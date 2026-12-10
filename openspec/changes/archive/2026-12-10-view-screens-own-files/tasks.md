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

- [x] 1.1 Start the branch; run `trace.sh` twice on its start and keep one output as `base.txt`, replacing the one there; save `mise run test | grep '^ok '` in a `mktemp -d` folder. Check: both traces equal; 255 `ok` lines, expected, as no plan before it in the queue adds a test.
  - Both traces equal; 255 `ok` lines.

## 2. The status row

- [x] 2.1 Move the status row into `view_status_row.h` and `.c`, with its two entries. Check: clean; equal; `git grep -n -E 'view_title|title_row' -- src` prints nothing.
  - Clean, equal, the `ok` list unchanged; the grep prints nothing.
- [x] 2.2 Pick the link's mark once in `view_draw` and hand it to every status row. Check: clean; equal; `git grep -n -E 'view_links\[.*\]\.(no_link_)?mark' -- src/ui` prints two lines, both `view_link_mark`'s.
  - Clean, equal, the `ok` list unchanged; the grep prints `view.c:203` and `:210`.

## 3. The boards

- [x] 3.1 Move the voice board into `view_voice.h` and `.c`, and its arrows into `view_voice_key.h` and `.c`; the voice cut takes its arrow from `view_voice_key_arrow`. Check: clean; equal.
  - Clean, equal, the `ok` list unchanged.
- [x] 3.2 Move what no link and a voice cut draw under their status row into `view_no_link.h` and `.c`, opening on `FontPrimary`; `view.c` draws their status row from `view_no_link_text`. Check: clean; equal but 32 fonts.
  - Clean, the `ok` list unchanged; 32 `set_font 0` added, each right after `draw_line 0 12 127 12`, nothing else.
- [x] 3.3 Move what the stopped board draws under its status row into `view_stopped.h` and `.c`, opening on `FontPrimary`, its status row from `view_no_link_text`; `architecture.md`'s `view.c` row reads "Draws the frame a state names". Check: clean; equal but 34 fonts.
  - Clean, the `ok` list unchanged; 34 `set_font 0` added, each right after `draw_line 0 12 127 12`, nothing else.

## 4. The docs

- [x] 4.1 Read `README.md` and `docs/` against the tree for statements the change makes false; fix each. Check: the findings in this task's notes; `architecture.md` names every file of `src/` once; `mise run docs-build` exits 0.
  - No statement false beyond the file table, kept current by 2.1–3.3; `using-the-remote.md` and `usb.md` speak of the status row by the specs' word.
  - Every file of `src/` named once; the three folders only in Layers; `docs-build` 0.

## 5. Close

- [x] 5.1 Check: clean; equal but 34 fonts; `grep -cv '^[[:space:]]*$'` counts the six files, `view.c` under 100;
  `source-layers`' `Drawn from one state` grep prints three lines; CLion shows no problem on `view.c`'s `view_links`;
  `prek run --all-files` and `openspec validate --strict` exit 0; `git diff --name-only develop` lists the Impact and this change alone; `wc -w` holds the budgets.
  - Clean; 34 fonts; non-blank lines: `view.c` 86, `view_status_row.c` 38, `view_voice.c` 42, `view_voice_key.c` 12, `view_no_link.c` 93, `view_stopped.c` 26.
  - Grep: `view.h`, `view_main.h`, `view_options.h`; CLion on `view.c`: two INFOs on `view_link_mark`'s parameters, none on `view_links`.
  - Words: proposal 558, design 715, tasks 625 as planned.

## Workflow follow-up

- `mise exec -- openspec archive view-screens-own-files -y` in the branch's last commit; `git status --short -- openspec/specs` then shows nothing, the change setting `skip_specs: true`.
- On the owner's word, `git flow feature finish view-screens-own-files --squash-message "refactor(view): give each board a file of its own"`.
