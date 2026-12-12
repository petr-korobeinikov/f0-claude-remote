# Proposal

## Why

At `74b35ae` the launch's notice of a layout of the buttons crosses the core and comes back to reach the screen.
`App` owns the notice (`app.c:32`), which the core's choice writes (`:207-211`);
the keymap is handed a pointer to it (`:223`), keeps it (`keymap.c:8`, `:213`),
reads one fact of it once, whether its name is empty (`:216`),
and hands the same pointer back through `keymap_notice` (`:327-329`, `keymap.h:54`),
which `app_follow_keymap` copies into the screen's state after every event (`app.c:66`).
The keymap's interface names a type it needs one bit of, and the rule of the empty name is read twice in the core (`keymap.c:216`, `layout_choice.c:64`).
It is an item of the owner's cleanup of the C code.

Decisions:

- **This change covers the item whole.**
- **The keymap is told at its opening whether the notice names a file,** a `bool`, and neither holds nor answers the notice (`design.md`).
- **The core says whether a notice names a file,** in a new `layout_notice.c`, which the platform and the core's choice ask alike.
- **`app.c` gives the screen's first state its own notice;** every later state keeps it.
- **`layout-notice-state`'s `The core decides when the notice stands` follows,**
  and `host-tests` gains `The core says whether a notice names a file`, which pins the rule and that it is read once,
  beside the six other rules `host-tests` has the core say.
- **Relatively simple:** one function, one argument's type, four lines of `app.c`, no behavior changed;
  implemented on `feature/notice-from-the-app`, on Opus 5.5 at `high`, by the owner's call that every plan of this cleanup gets its own branch.
- **Rigor:** lite - no API, contract, migration or security in it.
- **Touches no term, actor or lasting decision.**
- **It builds on `develop` alone.**
- **It lands as `refactor(keymap): leave the notice to the app`.**

## What Changes

- `keymap_alloc` takes `bool notice` for its `const LayoutNotice*`; `Keymap.notice` and `keymap_notice` go, and `keymap.h` stops including `layout_notice.h`.
- `layout_notice.h` declares `layout_notice_names_file`, defined in a new `src/core/layout_notice.c`; `layout_choice.c` asks it.
- `app.c` opens the keymap with its answer and sets the notice in the screen's first state, not after every event.
- A new suite, `test/layout_notice_test.c`, pins the function; the keymap's suite opens its keymaps with `true` or `false`.
- Every board stays as it is.

## Capabilities

### New Capabilities

None.

### Modified Capabilities

- `layout-notice-state`: `The core decides when the notice stands` tells the keymap whether the notice names a file, and the screen gets the notice from the platform.
- `host-tests`: the added `The core says whether a notice names a file` puts that rule in the core, once.

## Impact

Changed: `src/core/keymap.h`, `keymap.c`, `layout_notice.h`, `layout_choice.c`; `src/platform/app.c`;
`test/keymap_test.c`, `test/actions_test.c:15`, which `ufbt lint` flags since `db6dcf0`; `docs/internals/architecture.md:45`, `:107`, `:142`.
Added: `src/core/layout_notice.c`, `test/layout_notice_test.c`.
