# Design

## Context

See `proposal.md`, Why. Lines cite `d64427e`; `notice-from-the-app` moves none of them but those of `app_alloc` after its `:223`.
The light's wiring stays in platform-specific code, `app.c`: the rule is the core's `display_light`, and `app.c` alone hands it the keymap's mode and Backlight's value; the reader is the core's.

| Fact | Where |
|---|---|
| 1. The light is asked in two places, the same expression | `app.c:146-149`, `:225-226` |
| 2. Two specs' greps count both | `host-tests/spec.md:102-104`; `options-state/spec.md:47-52` |
| 3. The key count is computed in two places, the same quotient | `layout_reader.c:35`, `:227` |
| 4. A run writes up to the room it is handed, so a room past the allocation writes past it | `layout_vocabulary.c:154`; `layout_reader_test.c:601-633`, 4097 keys |
| 5. The device compiles with GCC 12.3.1, no `-std` in the SDK's `cc_args`; C23's `constexpr` came in GCC 13 | the checkout's `.ufbt/toolchain/arm64-darwin/bin/arm-none-eabi-gcc-12.3.1`, `.ufbt/current/sdk_headers/sdk.opts:3`; [GCC 13 changes](https://gcc.gnu.org/gcc-13/changes.html) |
| 6. The docs name neither expression; `architecture.md:120`, `:135` stay true | `git grep` of `display_light`, `key_size_min` over `docs README.md` |

## Goals / Non-Goals

**Goals:** each fact written once, in the file that already holds it.
**Non-Goals:** the reader's memory, as `layout-from-a-file` designed it.

## Decisions

| File | Change |
|---|---|
| `src/platform/app.c` | `static DisplayLight app_display_light(const App* app)` returns `display_light(keymap_mode(app->keymap), option_choice_value(app->option_choice, OptionBacklight))`, standing right before `app_settle`'s comment (`:136`); `:146-149` read `backlight_set(app->backlight, app_display_light(app));`, `:225-226` `app->backlight = backlight_alloc(app_display_light(app));` |
| `src/core/layout_reader.c` | `static size_t layout_reader_key_count_max(void)` returns `layout_reader_size_max / layout_reader_key_size_min`, the first static function, before `:32`; `:35` reads `layout_reader_key_count_max() - layout_reader->key_count`, `:226-227` `malloc(layout_reader_key_count_max() * sizeof(TransportKey))` |

- **The key count is a static function,** not a `static const size_t` of the quotient:
  C requires a static object's initializer to be a constant expression ([N1570](https://www.open-std.org/jtc1/sc22/wg14/www/docs/n1570.pdf) 6.7.9p4), which a `const` object's value is not (6.6p6), and `constexpr` is past the device's compiler (fact 5).
- **Not a `#define` either:** the rule keeps one only where C requires an integer constant expression, and the buffer is `malloc`'d, no array length.
- **Not a fixed array in `LayoutReader`** whose length is the count: it would reshape the reader's memory, as `layout-from-a-file` designed it, to name one quotient.
- **The light stays in `app.c`,** not a `keymap_light` of the core:
  the keymap holds the options' choice only to hand it an arrow's tap (`keymap.c:117`), and answering the light would give it a second task and `display.h`.
- **`const App*`:** the function only reads, as the core's getters take theirs.
- **The names:** `app_display_light` is the core's `display_light` asked by the app; `layout_reader_key_count_max` is the bound of `key_count`, as `layout_reader_size_max` is the file's.

No new type, so no role to look up.

**Test seams.** None new: no behavior changes.

- The reader's suite pins the room, `Past the room` under the sanitizers the allocation (fact 4); its 42 `ok` lines stand.
- `app.c` has no host suite; the delta greps pin both calls, and `mise run build` compiles it.

## Risks / Trade-offs

- clang-format splits the light's call over two lines → each grep matches one of them, so the counts hold either way.
