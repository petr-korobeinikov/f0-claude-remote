# Design

## Context

See `proposal.md`, Why.
Each `.c` reorders its own file-scope items; no code changes its layer or file.
Lines cite `4d4e333`; the rows for `src/ui/` name what `constants-grouped-by-element` leaves,
its groups being `static const struct { … } <name>` constants.

| Fact | Where |
|---|---|
| No `.c` declares a static function before its definition, so each stands after those it calls | `git grep -nE '^static [^=]*\);$' -- src test` prints nothing |
| The public functions moving down are declared in headers | `view_unassigned.h:18`, `options_file.h:16` |
| `options_file.c` defines `_read_layout` before `_set_option`, against its header | `options_file.c:101`, `:138`; `options_file.h:16`, `:19` |
| A `#define` sizes a field of a type | `test/transport_fake.c:6-9` |
| `transport_bluetooth_params` and `transport_usb_config` are not `const`, only passed by address | `transport_bluetooth.c:17`, `:45`; `transport_usb.c:13`, `:32` |

## Goals / Non-Goals

**Goals:** the rule, and every `.c` keeping it.

**Non-Goals:** headers; any line's text; a `struct`'s fields, left to `instance-field-paragraphs`; the casts in `src/ui/`, left to `coordinate-types-in-order`.

## Decisions

The text, the owner's direction with its edge cases settled:

```yaml
  A source file keeps one order: its includes, its `#define`s, its types -
  the instance's `struct` first - its constants, its tables, its static
  functions, and last its public functions, in the order its own header
  declares them, then the interface it fulfills. A table is an array. An
  object naming a function stands right after the last one it names, and a
  constant naming a table stands among the tables.
```

- **The paragraph follows the one opening "A header is the interface",**
  not the blank-line rule: its last clause reads the header's order.
- **`#define`s stand before the types,** not among the constants:
  a type can need one as an array's length, which a `static const` cannot be, so a constant a type needs is always a `#define`.
- **A function-pointer `typedef` stands with the types,** not beside the functions it types: it names none of them.
- **A table is an array,** not any object with rows: the declarator shows it, so the check reads it.
- **An object naming a function stands right after the last one it names,**
  not with the tables behind prototypes, which write each signature twice.
- **A static function serving one public function stands with the static functions,**
  not beside it (`layout_choice.c:66-181`): one order reads every file alike.
- **The two non-`const` objects stand with the constants:** the file never writes them.
- **A moved item keeps its comment above it and its order among its kind,**
  not re-sorted, and no comment heads a section: the order is the map.

| File | Moves |
|---|---|
| `src/core/feedback.c` | `feedback_flashes`, `feedback_step_alone` above `feedback_vibrates` |
| `src/core/keymap.c` | `KeymapStep`, `KeymapRowTap` after `struct Keymap`; `keymap_link_wait_ms` after them; `keymap_layout_steps` after `keymap_other_links` |
| `src/core/layout_choice.c` | `_note`, `_read_nearest`, `_read_until`, `_past_in_use` above `layout_choice_alloc` |
| `src/core/layout_reader.c` | `LAYOUT_READER_MARKS` after the includes; `struct LayoutReader`, then `LayoutReaderMark`, after it; `_no_button`, `_no_gesture`, `_voice`, `_next_layout` above `layout_reader_buttons` |
| `src/platform/backlight.c` | `backlight_leave`, `backlight_enter` above `backlight_alloc` |
| `src/platform/layout_folder_card.c` | `struct LayoutFolder` above `layout_folder_card_path` |
| `src/platform/options_file.c` | `struct OptionsFile`, then `OptionsFileWords`, after the includes; `_open_existing`, `_write` above `options_file_alloc`; `_set_option` above `_read_layout` |
| `src/platform/screen.c` | `screen_set_timer` above `screen_alloc` |
| `src/platform/transport_bluetooth.c` | `TransportBluetooth` above `transport_bluetooth_nvm_ms` |
| `src/ui/view.c` | `view_links` after the constants |
| `src/ui/view_main.c` | `ViewMainHalf`, `ViewMainPlate`, `ViewMainLabel` after the includes |
| `src/ui/view_options.c` | `ViewOptionsKind` after `ViewOptionsRow`; `view_options_row_height`, `view_options_track` after `view_options_row_items`; the two `_words` tables after them |
| `src/ui/view_plate.c` | `view_plate_narrowed` where `view_plate.h` declares it |
| `src/ui/view_unassigned.c` | `view_unassigned_half` after `view_unassigned_looks` |
| `test/feedback_test.c` | `feedback_test_layout` above `feedback_test_rest` |
| `test/layout_folder_fake.c` | `layout_folder_fake_drop_name` above `layout_folder_fake_alloc` |
| `test/layout_reader_test.c` | `LayoutReaderTestKey`, `LayoutReaderTestMark` after the `#define`; the three `_long_` constants above `layout_reader_test_opening`; `_keys`, `_reserved`, `_reserved_keys`, `_marks` after it |

The check prints each item standing after a later section.
Done, it prints only the 13 objects placed by what they name:
`keymap_steps`, `keymap_row_taps`, `transport_bluetooth`, `transport_usb`,
the four `view_main_*_plate`, `view_options_rows`, `view_options_kinds`, `view_unassigned_looks`,
and `plate_fit_test.c`'s `up_plate` and `right_plate`.

```sh
git ls-files 'src/*.c' 'test/*.c' | xargs awk '
    FNR == 1 { top = 0 }
    /^([ }\/]|$)/ { next }
    { s = /^static/ ? 6 : 7 }
    /^[^(]*=|^static const struct \{/ { s = /^[^=]*\[/ ? 5 : 4 }
    /^(typedef|struct [A-Za-z]+ \{)/ { s = 3 }
    /^#define/ { s = 2 }
    /^#include/ { s = 1 }
    s < top { print FILENAME ":" FNR ": " $0 }
    s > top { top = s }'
```

- **The check runs in the tasks, not as a prek hook:** it reads line shapes, not C;
  the instance's `struct` first and the header's order are read in the diff.

**Test seam.** The proof that lines only moved, which prints nothing:

```sh
t=$(mktemp -d)
git diff -U0 develop -- src test | grep -E '^[-+]' | grep -vE '^([-+]|\+\+\+ .*|--- .*)$' > "$t/d"
grep '^-' "$t/d" | cut -c2- | sort > "$t/old"
grep '^+' "$t/d" | cut -c2- | sort | diff "$t/old" -
```

Beside it, the host tests' `ok` lines and `geometry-shapes`' trace in `canvas-check/trace/` stand as before.

## Risks / Trade-offs

- A move that breaks C's order → the build stops at the undeclared name.
