# Design

## Context

See `proposal.md`, Why. The change lands in the core, `keymap` and a new unit;
the platform follows in `app.c`, the UI not at all: `ViewState` keeps its fields. Lines cite `fc61f45`.

| Fact | Where |
|---|---|
| 1. The options' state is four fields of `struct Keymap` | `keymap.c:10-13` |
| 2. Of the mapping, only the options' taps read them, through three tables | `keymap.c:27`, `:29`, `:46-64`, `:137-182` |
| 3. The keymap opens them, takes a saved value and answers four getters | `keymap.c:278-285`, `:382-384`, `:426-440` |
| 4. A short tap on the options reaches them; Back's closes the overlay | `keymap.c:171-172`, `:193-198` |
| 5. `app.c` reads them for the screen, the card, the buzz and the light | `app.c:72-79`, `:84`, `:104`, `:142`, `:223-231` |
| 6. A core unit borrows what `app.c` owns, as `LayoutChoice` borrows the folder | `layout_choice.h:10`, `app.c:209-210` |
| 7. A suite links every core unit and fake, by `layout-reader-vocabulary` | its `design.md`, `.mise/tasks/test` |

## Goals / Non-Goals

**Goals:** `keymap.c` and `option_choice.c` each one task; no getter forwarded across the keymap.

**Non-Goals:**

- The wait, `keymap.c:31-33`, `:66-93`, `:390-396`: a rule over two modes and two links, as `display.c`'s is over a mode,
  the next seam of `keymap.c`, which stays at about 270 non-blank lines; named for a plan of its own.
- The option's shape (item 10): it will take `option_choice.c`'s reads of `OptionListEntry`, as they move.
- The enum loop's style (item 12): `option_choice_alloc` takes `keymap.c:280` as it stands.

## Decisions

- **The unit `OptionChoice`, `src/core/option_choice.h` and `.c`,** its one task: "Steps the options' cursor, or the row under it, by an arrow's tap".
  It beat `OptionState`, which names nothing it does and stands beside `ViewState`,
  and `OptionCursor`, which names half of what it holds. The SDK's nearest, `VariableItemList`, is a view module
  ([`variable_item_list.h:3`](https://github.com/flipperdevices/flipperzero-firmware/blob/1.5.1/applications/services/gui/modules/variable_item_list.h#L3)), and the core has none; the name follows `LayoutChoice`'s.
- **`app.c` owns it, the keymap borrows it,** as fact 6: `keymap_alloc(const Layout*, const LayoutNotice*, OptionChoice*)`.
  It beat the keymap owning it, which leaves `app.c` either fact 3's getters and setter as forwards, one fact under two names,
  or the keymap's inside through an accessor.
- **`option_choice.h`, in this order:** `option_choice_alloc(const OptionList*)`, `option_choice_free`,
  `Action option_choice_tap(OptionChoice*, KeymapKey)`, `option_choice_set_value(OptionChoice*, Option, size_t)`,
  then `option_choice_list`, `option_choice_value(…, Option)`, `option_choice_cursor`, `option_choice_first_shown_row`.
- **What moves, as it is:** fact 1's fields, `options` named `values`; fact 2's types, tables and functions, `keymap_` read `option_choice_`;
  fact 3's opening as `option_choice_alloc`. `option_choice_tap` is `keymap_tap_options` less Back's branch;
  any key but the four arrows moves nothing and answers `ActionNone`, as OK's tap does today.
- **The keymap keeps** Back's branch in `keymap_tap_options`, which hands every other key to `option_choice_tap`;
  `keymap.h` drops fact 3's getters and setter, and includes `option_choice.h` for `option.h` and `option_list.h`.
- **`app.c`:** `OptionChoice* option_choice;` before `Keymap* keymap;`, opened before the keymap, on the list `option_list_builtin_for` gives,
  then given the card's values by `:223-227`'s loop, renamed; closed after `keymap_free`.
  A new `app_follow_option_choice(App*, ViewState*)` writes the list, the values, the cursor and the first row shown,
  called after `app_follow_keymap` wherever it is; fact 5's other reads ask `option_choice_value`.
- **The suites need no change** (fact 7): `keymap.c` calls `option_choice.c` as `layout_reader.c` calls `layout_vocabulary.c`.
  Every external name in the core carries its file's prefix,
  and each interface the core calls, `transport.h`, `layout_source.h`, `layout_folder.h`, has its fake under `test/`, linked already.
- **The suites:** `test/option_choice_test.c` takes these 11, on the unit's own calls, `keymap` read `choice`:
  `test_fresh_keymap_has_every_option_on`, `…_has_the_cursor_on_vibration`, `…_opens_each_option_as_its_list_does`,
  `test_keymap_answers_its_option_list`, `…_takes_each_saved_option`, less its mode, link and wait, `…_takes_a_saved_value_past_two`,
  `test_right_tap_steps_round_the_option_values`, `test_left_…_back`, `test_side_tap_steps_the_option_its_row_names`,
  `test_up_or_down_tap_steps_round_the_rows`, `test_the_rows_shown_follow_the_cursor`;
  and one new, `test_side_tap_on_the_layout_row_answers_its_step`, Right and Left on the layout's row.
  Each of the keymap's 111 left opens the choice it hands the keymap before it and closes it after;
  every `keymap_test_alloc…` takes it first, so the four helpers that pick a list fold into those that do not.
- **The docs:** `architecture.md` gains `option_choice`'s row after `option_list_builtin`'s;
  `keymap`'s reads "given the mode with what stands over it", with no "and";
  step 4 hands an arrow's tap on the options to `option_choice.c`, which answers `Layout`'s row;
  the paragraphs on what `app.c` writes before step 5 and on the opening name the choice where they name the options.
- **Specs:** `host-tests`' greps of `keymap.c` stay true, as `option_choice.c` names no link, `ActionSend`, `TransportKey` or OK;
  `options-layout-row`'s answers stay the keymap's suite's.
  `options-state`'s `The core takes the options the card holds` moves to `options-file`: carried whole, it would put `options-state`'s delta at about 650 words against 500.

**Test seams.** `option_choice.h` for the choice's suite; `keymap.h` with a choice handed for the keymap's.

## Risks / Trade-offs

- A suite links a unit whose name clashes with another's → every external name carries its file's prefix; `mise run test` is the check.
- A test reads a choice another test moved → each opens its own.
