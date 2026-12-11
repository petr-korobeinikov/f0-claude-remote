# Design

## Context

See `proposal.md`, Why. Lines cite `d64427e`.
The rule lands in the core, `layout_notice`; the keymap keeps its own rules; the platform wires them.

| Fact | Where |
|---|---|
| 1. The keymap keeps the notice and reads of it only whether its name is empty, at its opening | `keymap.c:8`, `:209-216`; `keymap.h:10`, `:33-34` |
| 2. `keymap_notice` hands the pointer back, and `app_follow_keymap` copies it into the state, at the opening and after every event | `keymap.c:327-329`; `keymap.h:54`; `app.c:66`, `:95`, `:229` |
| 3. `App` owns the notice, and the core's choice writes it once, at the opening | `app.c:32`, `:207-211`; `layout_choice.c:148-176` |
| 4. The empty name is read in two places of the core, written in one | `keymap.c:216`, `layout_choice.c:64`; `layout_choice.c:155`; `layout_notice.h:8` |
| 5. Only `app_alloc` builds a state from nothing; every other starts from the screen's | `app.c:228`; `app.c:94`, `:171`; `screen.c:39`, `:127` |
| 6. The UI draws the notice from the state, over `OverlayNotice` alone | `view.c:92-94` |
| 7. The host trace builds its own `ViewState`, the notice included, and calls no keymap | working files' `canvas-check/trace/driver.c:156-172` |

## Goals / Non-Goals

**Goals:** the notice from `App` to the screen with no stop in the keymap; the empty name's rule read once.
**Non-Goals:** the write at `layout_choice.c:155`, which is the choice's own; the header's comment at `layout_notice.h:8`, which tells that writer the rule.

## Decisions

| File | Change |
|---|---|
| `src/core/layout_notice.h` | `bool layout_notice_names_file(const LayoutNotice* notice);` after the type |
| `src/core/layout_notice.c` | new: includes its header and defines the function, `return notice->file[0] != '\0';` |
| `src/core/layout_choice.c` | `:64` asks `layout_notice_names_file(notice)` for `notice->file[0] != '\0'` |
| `src/core/keymap.h` | `keymap_alloc(const Layout* layout, bool notice, OptionChoice* option_choice)`; `:10` and `:54` go |
| `src/core/keymap.c` | the field `:8`, its set `:213` and `keymap_notice` `:327-329` go; `:216` reads `notice ? OverlayNotice : OverlayNone` |
| `src/platform/app.c` | includes `../core/layout_notice.h` after `layout_choice.h`; `:66` goes; `:223` hands `layout_notice_names_file(&app->layout_notice)`; `:228` sets `.notice = &app->layout_notice` first |
| `docs/internals/architecture.md` | `:45` lists `layout_notice.c` beside the header, its task `Names what the launch tells of a layout file, if any`; `:107` drops `the notice, `; `:142` reads `then keymap.c the layout layout_choice.c answers, whether that notice names a file, as layout_notice.c says, and the choice, and writes the notice into the first ViewState, which every later one keeps`, names in backticks |

- **The keymap takes a `bool`,** not the `const LayoutNotice*` read once and dropped:
  it needs one bit, and a header names only what its consumer needs.
- **Not an `Overlay`:** which overlay opens is the keymap's rule, and `The core decides when the notice stands` has the platform name none.
- **The empty name's rule is a function of `layout_notice`,** not `file[0]` in `app.c`:
  a rule left in `app.c` is a structural flaw, and with `layout_choice.c:64` asking it too the encoding is read once (fact 4).
- **The state takes the notice once, in `app_alloc`'s initializer,** not in `app_follow_keymap` from `App`:
  the notice is not the keymap's and is fixed after the opening, and every later state starts from the screen's (fact 5).
- **The names:** `layout_notice_names_file`, the specs' "a notice that names a file", prefixed by its file; the parameter `notice`, read as "a notice opens".

No new type, so no role to look up.

**Test seams.**

- A new suite, `test/layout_notice_test.c`, on `test/layout_cell_test.c`'s pattern:
  `test_a_notice_with_a_name_names_a_file` (`05-broken`) and `test_a_notice_with_an_empty_name_names_none`.
  Before the function exists, the suite's build stops at it, undeclared.
- `test/keymap_test.c`: `keymap_test_no_notice` and `keymap_test_notice` (`:55`, `:57`) go;
  the four calls at `:98`, `:161`, `:169`, `:445` hand `false`, the one at `:190` `true`;
  `test_fresh_keymap_with_a_notice_opens_on_it` loses its `keymap_notice` assert (`:2022`) and keeps the rest.
  Changed before the keymap, the build stops at the `true`, an integer where a pointer is expected.
- `layout_choice_test.c`'s suite pins `:64`'s ask unchanged.
- The UI and the trace see no change (facts 6, 7); `The platform follows` pins `app.c`'s lines.

## Risks / Trade-offs

- A later state built from nothing would drop the notice → `The platform follows` prints the one initializer, and fact 5's lines all start from the screen's state.
