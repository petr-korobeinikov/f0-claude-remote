# Design

## Context

See `proposal.md`, Why.
Each layer regroups its own structs; no code changes its file.
Lines cite `4d4e333`; `source-file-skeleton` moves some structs below whole.

| Fact | Where |
|---|---|
| clang-format keeps one empty line between two fields and aligns no declaration | `.clang-format:20-21`, `:157`; `blank-line-paragraphs`' design |
| Every instance is `malloc`'d by `sizeof`; none is initialized by position, copied by bytes or saved | `git grep`: no compound literal of one; `memset` clears only `pressed` and `named` (`keymap.c:88`, `layout_reader.c:396`) |
| `ViewState` is initialized by designators and copied whole | `app.c:229`, `screen.c:59`, `:92`, `:104`; `canvas-check/trace/driver.c:64-71` |
| `battery_alloc` sets the queues its callback writes before it subscribes | `battery.c:18-19`, `:42-46` |
| `screen_alloc` sets the mutex and the state before the view port joins the GUI | `screen.c:20-25`, `:54`, `:58-71` |
| `app_alloc` builds four parts on fields set before them, the battery ahead of the transport; only `app_perform` reads the notification record | `app.c:206-235`, `:101` |

## Goals / Non-Goals

**Goals:** the rule, and every struct keeping it.

**Non-Goals:** an initializer's parts; a body's paragraphs; any `_free`; the casts in `src/ui/`, left to `coordinate-types-in-order`.

## Decisions

The text, on the owner's direction:

```yaml
  A struct's fields are grouped as declarations are, by what they
  describe, with one blank line between two groups; fields that together
  make one value - a point, a cell, a notice - are one group. An
  instance's `alloc` sets its fields in the order they stand; where its
  statements must come in another order, the fields follow it.
```

- **The paragraph follows the blank-line rule's bullets,** not a fourth bullet: the bullets split a body, and a struct is not one.
- **A struct of one value is one group,** as a range, a pointer with its count, an interface's functions:
  so are the 32 value types at `4d4e333` and the 20 `constants-grouped-by-element` adds.
  `ViewState` is not one: it gathers the keymap's state, the battery's reading and the screen's moments (`app.c:61-76`, `:158-172`; `screen.c:126-128`).
- **Where `alloc`'s order is forced, the fields follow it** (`App`, `Battery`, `Screen`);
  elsewhere a group gathers where its first field stood, its fields in their order, and `alloc` follows (`Keymap`, the test's `LayoutSource`),
  not `alloc` reordered everywhere: a forced order is behavior.
- **`app_alloc` opens the notification record beside the backlight,** not after the wait timer:
  the vibration joins the device's group, and no step between reads it.
- **`_free` keeps its order,** not the fields' reversed: release order is behavior, as a forced `alloc`'s is.
- **A comment stays on the field it explains,** the blank line above it.
- **This rule replaces `blank-line-paragraphs`' reading that a struct's members keep `.clang-format`'s parts;** an initializer keeps it.

The 17 structs of more than one group, each group parted by `;`;
→ marks those whose fields move:

| Struct | Where | Groups |
|---|---|---|
| `Keymap` → | `src/core/keymap.c:10` | `layout`, `notice`; `option_list`, `options`, `cursor`, `first_shown_row`; `mode`, `voice_key`, `link`, `legend`; `pressed`; `wait`, `action_cell` |
| `LayoutChoice` | `src/core/layout_choice.c:7` | `layout_folder`; `in_use`, `tried`, `nearest` |
| `LayoutReader` | `src/core/layout_reader.c:91` | `layout`, `named`; `keys`, `key_count`; `texts`, `text_count` |
| `App` → | `src/platform/app.c:22` | `event_loop`, `input_queue`, `link_queue`, `charge_queue`, `charging_queue`, `wait_timer`; `layout_folder`, `layout_choice`, `options_file`, `layout_notice`; `keymap`; `notification`, `backlight`, `screen`, `battery`, `transport` |
| `Backlight` | `backlight.c:6` | `notification`; `light` |
| `Battery` → | `battery.c:8` | `charge_queue`, `charging_queue`; `power`, `subscription` |
| `LayoutFolder` | `layout_folder_card.c:11` | `storage`; `directory`, `listing`, `name`; `kept`, `spare` |
| `LayoutSource` | `layout_source_file.c:9` | `format`, `opened`, `size`; `value`, `stopped`, `stop` |
| `OptionsFile` | `options_file.c:42` | `storage`; `options`, `layout` |
| `Screen` → | `screen.c:7` | `mutex`, `state`; `flash_timer`, `sent_timer`, `no_next_layout_timer`; `view_port`, `gui` |
| `TransportBluetooth` | `transport_bluetooth.c:10` | `bt`; `profile_template`, `profile` |
| `Transport` | `transport_hid.c:8` | `link_queue`; `link`, `instance` |
| `TransportUsb` | `transport_usb.c:6` | `link_queue`; `previous` |
| `ViewState` | `src/ui/view_state.h:15` | `mode`, `voice_key`, `link`, `legend`; `charge`, `charging`; `layout`, `notice`; `flash`, `sent`, `no_next_layout`; `option_list`, `options`, `cursor`, `first_shown_row` |
| `LayoutFolder` | `test/layout_folder_fake.c:8` | `files`, `count`; `listing`, `next`, `name`; `read_names`, `read_count` |
| `LayoutSource` → | `test/layout_source_fake.c:7` | `fields`, `count`, `size`; `next`, `line`, `value` |
| `Transport` | `test/transport_fake.c:8` | `events`, `count`; `offered` |

`Keymap`'s and `ViewState`'s shared groups hold the same fields.

The check counts the empty lines inside each file's structs;
done, it prints the table's 17 files, each with its groups less one, 29 in all:

```sh
git ls-files 'src/*.[ch]' 'test/*.[ch]' | xargs awk '
    /^(typedef |static const )?struct( [A-Za-z]+)? \{$/ { s = 1; next }
    s && /^}/ { s = 0 }
    s && /^$/ { n[FILENAME]++ }
    END { for(f in n) print f, n[f] }' | sort
```

**Test seam.** `source-file-skeleton`'s proof that lines only move, which prints nothing:

```sh
t=$(mktemp -d)
git diff -U0 develop -- src test | grep -E '^[-+]' | grep -vE '^([-+]|\+\+\+ .*|--- .*)$' > "$t/d"
grep '^-' "$t/d" | cut -c2- | sort > "$t/old"
grep '^+' "$t/d" | cut -c2- | sort | diff "$t/old" -
```

Beside it, the host tests' `ok` lines and `geometry-shapes`' trace in `canvas-check/trace/` stand as before.

## Risks / Trade-offs

- A line moved out of its struct or function → the build stops at the member; 2.6 reads the diff against the table.
