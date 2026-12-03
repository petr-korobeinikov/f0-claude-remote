# Proposal

## Why

This change covers the keymap's half of the chain's fifth link, whole:
voice ends on the release of the button whose hold started it.
The other half, the texts of the two voice boards, which name OK (`src/ui/view.c:48`, `:106`),
is by the owner's split of 2026-12-03 a change of its own, planned once this one has landed.
A layout of the buttons gives any cell an action (`src/core/layout.h:31-40`),
and the keymap starts voice from any cell that holds its start, Back's aside (`src/core/keymap.c:153-161`),
yet ends it by OK's name (`:129`, `:165`), as it leaves the mode of a voice cut by the link (`:176`).
The owner's order for the sketch `D_layout_read` puts voice on Down's hold and leaves OK's hold empty
(`canvas-orders/2026-11-28-layouts.md:33`, `:36`, beside the repository):
there Down's hold would press Ctrl+Q (`src/core/actions.c:22-24`), Down's release would answer nothing,
and the key would stay down, no button acting (`keymap.c:165-167`), until OK went down and up or the link dropped.
The chain that turns the built-in layout into data left the rule to its last link
(`openspec/changes/archive/2026-11-28-actions-from-the-layout/proposal.md:27-28`,
`openspec/changes/archive/2026-12-03-flash-from-the-layout/proposal.md:24`).

Decisions:

- **During voice no other button acts, exit included, and a second button whose hold starts voice is no exception,**
  not that hold taking voice over:
  the keymap answers every button so today (`keymap.c:165-167`),
  as `button-actions`' `Another button during voice` requires.
- **The rule is added to `host-tests`, and every line that names OK stays,**
  not reworded to "the button that started it":
  57 lines of 11 specs and 24 of ten other files do
  (`git grep -c -w OK -- openspec/specs`, and `-- docs README.md .catalog SECURITY.md`),
  each still true, as the application hands the keymap the built-in layout alone (`src/platform/app.c:168`),
  which gives voice to OK's hold (`src/core/layout_builtin.c:63-64`).
- **What a cell may hold stays a layout's file's to settle, a tap that starts voice included**
  (`openspec/changes/archive/2026-12-03-feedback-from-the-layout/design.md:23`;
  the owner, 2026-11-28: voice on any hold, never a tap),
  not refused by the keymap:
  the rule asks no gesture, so such a voice would end on its tap's release,
  which follows the tap at once (`openspec/changes/archive/2026-11-11-same-screen-gesture/design.md:15`).
- **No task takes the device,** not the owner's hold of OK:
  no line of `src/platform/` or `src/ui/` changes, `keymap.c` is built into its suite,
  and its 99 tests stand as written, with voice on OK's hold.
- **Relatively simple, so implemented on `develop`:**
  one source of the core gains a field and loses OK's name, with no header, platform or UI line changed.
- **It builds on `develop` alone:** `openspec list` shows no queued plan.
- **It lands as `refactor(keymap): end voice on its hold's release`.**

## What Changes

- The keymap remembers the button whose hold starts voice, and ends voice on that button's release.
- The same release leaves the mode of a voice cut by the link for no link, where OK's did.
- The keymap names OK nowhere: the built-in layout alone gives voice to OK's hold.
- The keymap's suite gains a layout with voice on two holds, neither OK's, and three tests on it.
- Every frame, key, buzz, flash, label and deed stays, and both voice boards keep their texts.

## Capabilities

### New Capabilities

None.

### Modified Capabilities

- `host-tests`: voice ends on the release of the button that started it, pinned on a layout of the keymap's suite's own.

## Impact

`src/core/keymap.c`, with `test/keymap_test.c`.
`keymap.h`, every other unit of the core, the UI, the platform, `README.md`, `docs/` and `.catalog/` stay as they are:
`docs/internals/architecture.md:32` gives the keymap's task and `:62` what it answers a press,
neither naming the button that ends voice.
