# Design

## Context

See `proposal.md`, Why.
The core names the looks and holds the option, a value past two included;
the UI draws each look from the value in the state it is handed;
platform-specific code, `options_file.c`, writes the value as a word, as only it reaches the SD card,
and `app.c` hands the keymap a value past two.

| File | Its one task |
|---|---|
| `src/core/unassigned_look.h` | Names the looks an unassigned half takes |
| `src/core/option.h` | Names the remote's options |
| `src/core/option_list_builtin.c` | Holds the built-in lists of options |
| `src/ui/view_unassigned.h`, `.c` | Draws what an unassigned half shows |
| `src/ui/view_options.c` | Draws the options board's controls |
| `src/platform/options_file.h`, `.c` | Keeps what the user chose on the SD card |

| Fact | Where |
|---|---|
| 1. Tread: lattice 4 by 3 px, motif 4 by 2, `/` where column + row is even; Cross: lines (x − 2, y − 2) to (x + 2, y + 2) and (x − 2, y + 2) to (x + 2, y − 2) at the middle `x0 + (w − 1) / 2`, `y0 + (h − 1) / 2` | `canvas-check/fills.py:34-48`, `:77-81`, beside the repository |
| 2. OK's crosses at (53, 36) for the hold and (68, 42) for the tap | `fills.py:98-99`; `D_layout_fill_cross` |
| 3. The preview: `rframe (90, top + 2, 25, 9, 2)`, the look in x 92..112 of rows top + 4..top + 8; ◀ at x 80 | `E_options_unassigned_*`, canvas `1796452723-5070` |
| 4. A bool is written `true` or `false` | `flipper_format_stream.c:315`, firmware 1.5.1 |
| 5. The keymap and the card take a `bool` | `src/core/keymap.h:47`; `src/platform/options_file.h:13-15` |

## Goals / Non-Goals

**Goals:** the specs'; every frame under Dots as `develop` draws it.

**Non-Goals:** plates fitted to their labels; the built-in layout's options, which keep two rows.

`UnassignedLook` is the core's data, as `LayoutMark` is; no new type plays an SDK role.

## Decisions

- **`unassigned_look.h` declares `UnassignedLook`: `UnassignedLookDots`, `UnassignedLookTread`, `UnassignedLookCross`, `UnassignedLookMAX`,**
  an enum no `switch` is over, indexing the view's table of looks and the card's words, not a `switch` in each.
- **`ViewUnassignedHalf` gains `cross_x` and `cross_y`, and `view_unassigned_half(x, y, width, height)` answers a half with open sums and its middle,**
  not a middle computed by each caller, nor a cross at OK's middle, which lies on the diagonal:
  OK's two halves alone overwrite the point, from `view_main_ok_crosses[LayoutGestureMAX]`.
- **A motif is drawn only where each of its pixels lies within the sums,** as a dot is now:
  the rule that keeps OK's dots off the diagonal keeps a dash or a cross off it too.
- **Dots and Tread walk one lattice, `ViewUnassignedLattice`, of steps, row shift and motif size, each look drawing its motif at each place,**
  not two copies of the walk.
- **The preview calls `view_unassigned_draw` with the half 1 px inside fact 3's frame,** so it is the main screen's drawing.
- **`ViewOptionsRow` gains `draw_value`: the word for Vibration and Backlight, the preview for Unassigned,**
  not a row kind of the core's, where `OptionListRowKindOption` already says how Left and Right act.
- **`options_file.c` holds `options_file_words[OptionMAX]`, each option's words in its values' order,
  reads a value by `flipper_format_read_string`, the index of the word, and writes the word,**
  not `read_bool` for two options and a `uint32` for the third.

The parts:

- `option.h`: `OptionUnassigned` before `OptionMAX`.
- `option_list_builtin.c`: both lists `[OptionUnassigned] = {.value_count = UnassignedLookMAX, .opening_value = UnassignedLookDots}`;
  a file's rows Layout, Unassigned, Vibration, Backlight.
- `keymap.h`: `void keymap_set_option(Keymap* keymap, Option option, size_t value)`.
- `view_unassigned.h`: `void view_unassigned_draw(Canvas* canvas, const ViewUnassignedHalf* half, UnassignedLook look)`;
  `.c`: `view_unassigned_looks[UnassignedLookMAX]`, dots' lattice as it is, Tread's and Cross's from fact 1;
  a cross only where the cells hold 5 by 5.
- `view_plate.h`: `view_plate_draw_unassigned` gains `UnassignedLook look`.
- `view_main.c`: the plate's and OK's passes hand `state->options[OptionUnassigned]`.
- `view_options.c`: `view_options_draw_preview(canvas, top, value)`; the Unassigned row's ◀ at fact 3's x, as an option's.
- `options_file.h`: `size_t options_file_read_option(OptionsFile*, Option, size_t fallback)`,
  `void options_file_set_option(OptionsFile*, Option, size_t value)`; a word not among its option's gives the fallback.
- `app.c`: the fallback a `size_t`.

The tests, each a seam:

- `test/option_list_builtin_test.c`: the values' test and the file's rows' test read Unassigned; three tests stay, red at the build.
- `test/keymap_test.c`: `keymap_test_option_list` gains `[OptionUnassigned] = {.value_count = 2, .opening_value = true}`, so every suite's "every option" stays;
  `test_keymap_takes_a_saved_value_past_two`, red as the `bool` turns 3 into 1; 120 tests become 121, 247 in all.
- The UI and the card, which only render and store: the walk below, the build's types and the specs' greps.

`layout-probe/walk.py` gains `walk_unassigned_option`: files over the console, presses and frames over RPC, `options.txt` read back over the console;
each frame against `canvas-check/raster.py`'s from the boards' calls, and Tread's and Cross's halves from `fills.py` on `D_Main`'s,
0 cells apart.

`docs/internals/architecture.md` gains `unassigned_look.h`;
`docs/guide/layouts.md` says `Unassigned` under From the options and at an unassigned half (`:45`);
`using-the-remote.md` steps a value by Left and Right (`:71`).

## Risks / Trade-offs

- A card edited by hand to `Vibration: yes` now opens `On`, not `Off` → no build writes such a word.
- A firmware bump steps a 2 px line otherwise (u8g2, read from sources) → the walk's frames meet it.
