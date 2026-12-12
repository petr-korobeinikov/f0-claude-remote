# Proposal

## Why

At `74b35ae` two facts are each written twice in one file.
The light the display wants, `display_light` of the keymap's mode and Backlight's value,
is asked in `app_settle` after an event (`src/platform/app.c:146-149`) and again in `app_alloc` for the backlight's opening (`:225-226`).
The number of keys the layout reader holds, `layout_reader_size_max / layout_reader_key_size_min`,
is computed for a run's room in `layout_reader_take_keys` (`src/core/layout_reader.c:35`) and again for the allocation in `layout_reader_alloc` (`:227`):
a room larger than the allocation lets a run write past the buffer.
It is an item of the owner's cleanup of the C code.

Decisions:

- **This change covers the item whole, both facts, as the owner took them as one item.**
- **Each fact becomes one static function of its file,** `app_display_light` and `layout_reader_key_count_max`, which both sites call (`design.md`).
- **`host-tests`' `The core decides when the display is lit` and `options-state`'s `The platform follows the options` follow:**
  their greps over `src/platform` count the lines `app.c` now writes once.
- **The reader's fact takes no requirement:** no spec reads its sizes,
  and `host-tests`' `Past the room` under the sanitizers already fails on a room past the allocation.
- **Relatively simple:** two static functions, four call sites, two files, no behavior changed;
  implemented on `feature/light-and-key-room-once`, on Opus 5.5 at `high`, by the owner's call that every plan of this cleanup gets its own branch.
- **Rigor:** lite - no API, contract, migration or security in it.
- **Touches no term, actor or lasting decision.**
- **It builds on the queued `notice-from-the-app`,**
  which adds an include to `app.c`, drops `:66` and rewrites `:223` and `:228`, none of the lines here,
  and adds two tests, which the total here counts.
- **It lands as `refactor: write the light and the key room once`.**

## What Changes

- `app.c` gains `app_display_light`; the backlight's opening and its set after an event call it.
- `layout_reader.c` gains `layout_reader_key_count_max`; the allocation and a run's room call it.
- No test, board or doc changes; no behavior changes.

## Capabilities

### New Capabilities

None.

### Modified Capabilities

- `host-tests`: `The core decides when the display is lit` has the platform ask the light in one place; `The opening` counts its lines.
- `options-state`: `The platform follows the options` counts one line giving the backlight its light, not two.

## Impact

Changed: `src/platform/app.c`, `src/core/layout_reader.c`.
