# Design

## Context

The code already does what the specs say; see `proposal.md` for why they are written.
The plan rests on the code at `b30a7f3`,
on firmware 1.5.1's sources, where a half of a scenario is the firmware's,
and on what earlier changes saw on the device, kept in their archived tasks.

## Goals / Non-Goals

**Goals:** every scenario closed by a host test, a line of code, a source or a check seen on the device.

**Non-Goals:** new behavior, new tests, and what other specs hold:

| Rule | Spec |
| --- | --- |
| What an unassigned tap or hold does | `button-pressing` |
| The built-in layout's labels | `built-in-layout` |
| `Unassigned`'s row, its values and the first of them | `option-changing` |
| The flash, and the label after `Sent:` | `action-confirming` |
| What a block's `mark` and `text` may hold | `action-assigning`, change 8 |
| A text as long as its file leaves the screen quick | `layout-composing`, change 8 |
| The layout's name, and the labels after a move | `layout-switching`, change 9 |

## Decisions

- **No device walk for the specs**, over repeating the checks: `share` walked the labels and the unassigned halves again, and the view's refactors after it kept the trace of the drawing calls byte for byte, as [label-width-once](https://github.com/petr-korobeinikov/f0-claude-remote/blob/e8c5645f0b786e29987d6fcad5a293f8b7dc0609/openspec/changes/archive/2026-12-12-label-width-once/tasks.md), the last to touch a label, did. The fix of `b30a7f3` took its own: `y`, `n`, `il`, `z` and a slash with `a` stood whole, 0 cells from what their halves hold, and `share`'s frames stood as before.
- **The two looks stay unnamed**, over white on black and a thin outline: colors are look, and the legend tells which is which.
- **The battery's steps stay out**, over its 20 cells: what is observed is that the lowest charge shows and a full one fills it.
- **`No room for the text` speaks of a text with no mark too**, over the mark's case alone: Right's hold can be left 9 px, less than `...` with its margins, and then its half is empty.

### Terms

Both go into `docs/domain.md`, under Screens, after Backlight:

| Term | Definition |
| --- | --- |
| Charge | The share of the device's battery that is full. |
| Charging | Said of the device while a charger fills its battery. |

### What closes each scenario

No rule moves: how a plate is shared, what is unassigned, when the legend ends, how far the battery fills and when the device charges are the core's.
`src/ui/` draws them, and `src/platform/battery.c` asks the firmware, which alone knows the charge;
the seams are `plate_fit`, `layout_cell_assigned`, `keymap_legend`, `charge_cells` and `charging_now`.

Tests marked `k` are in `test/keymap_test.c`, `p` in `test/plate_fit_test.c`, `l` in `test/layout_cell_test.c`,
`c` in `test/charge_test.c`, `g` in `test/charging_test.c`.
`cut` is [labels-cut-to-their-halves](https://github.com/petr-korobeinikov/f0-claude-remote/blob/e8c5645f0b786e29987d6fcad5a293f8b7dc0609/openspec/changes/archive/2026-12-07-labels-cut-to-their-halves/tasks.md),
`share` [tap-shares-its-plate](https://github.com/petr-korobeinikov/f0-claude-remote/blob/e8c5645f0b786e29987d6fcad5a293f8b7dc0609/openspec/changes/archive/2026-12-09-tap-shares-its-plate/tasks.md),
`look` [unassigned-option](https://github.com/petr-korobeinikov/f0-claude-remote/blob/e8c5645f0b786e29987d6fcad5a293f8b7dc0609/openspec/changes/archive/2026-12-09-unassigned-option/tasks.md),
`battery` [battery-in-the-status-row](https://github.com/petr-korobeinikov/f0-claude-remote/blob/e8c5645f0b786e29987d6fcad5a293f8b7dc0609/openspec/changes/archive/2026-11-15-battery-in-the-status-row/tasks.md),
`queue` [battery-timers-loops-marks](https://github.com/petr-korobeinikov/f0-claude-remote/blob/e8c5645f0b786e29987d6fcad5a293f8b7dc0609/openspec/changes/archive/2026-12-11-battery-timers-loops-marks/tasks.md),
each with its task;
[`gui.c`](https://github.com/flipperdevices/flipperzero-firmware/blob/1.5.1/applications/services/gui/gui.c)
and [`power.c`](https://github.com/flipperdevices/flipperzero-firmware/blob/1.5.1/applications/services/power/power_service/power.c) are firmware 1.5.1's.

| Scenario | Closed by |
| --- | --- |
| `A layout in use` | `view_main.c:177-180`; `view_label.c:62-78`; p `test_labels_filling_the_widest_fit_exactly`, `test_labels_between_widths_take_the_next`; cut 2.1, share 2.1 |
| `OK` | `view_ok_button.c:74-92`; cut 2.1 |
| `Back` | `view_main.c:154-158` reads no layout; k `test_back_stays_the_keymaps_in_any_layout` |
| `One too long` | p `test_the_narrower_label_past_every_width_stays_whole`; `plate_fit.c:38` for two as wide; share 2.1 |
| `Both too long` | p `test_labels_too_wide_together_halve_the_plate`; share 2.1 |
| `No room for the text` | `view_label.c:50-57`; `view_fit.c:8-19`; share 2.1, its mark alone |
| `Unassigned` | l `test_a_cell_of_nothing_is_unassigned`; p `test_empty_labels_are_raised_to_the_least`; `view_ring_plate.c:123-134`; `view_ok_button.c:108-121`; look 3.1 |
| `Changed` | `app.c:75-84`, `:93-98`; `view_main.c:177`; look 3.1 |
| `An action with no label` | l `test_a_cell_with_an_action_is_assigned`; `view_ring_plate.c:123-134`; `view_label.c:44-78` |
| `The first press` | k `test_press_on_the_main_screen_ends_the_legend`, `test_legend_stays_away` |
| `Before the first press` | k `test_fresh_keymap_shows_the_legend`, `test_nothing_else_ends_the_legend`; `keymap.c:248-250` for the notice; `view_main.c:125-132`, `view_ring_plate.c:22-25`, `:123-126` for the looks |
| `After the first press` | `view_main.c:171-175`; the legend's two tests above; battery 2.3 |
| `The charge` | c `test_no_charge_fills_no_cell`, `test_part_of_a_cell_fills_it`, `test_full_charge_or_more_fills_every_cell`; `battery.c:35-37`, `:64-69`; `app.c:171-178`; `power.c:162-168`; battery 2.3, 3.2 |
| `Charging` | g's three tests; `battery.c:38-44`, `:67-68`; `power.c:88-115`; battery 3.2, queue 4.2 |
| `Other screens` | `view_main.c:174`, the only call; `gui.c:258-264`, no status bar of the firmware's over a full-screen app |

## Risks / Trade-offs

- [Enter's mark, 9 px, runs 1 px past the 8 px that Left's or Right's tap may be left] → it takes a text beside the mark and a hold that fills the rest of the plate, and the mark still reads.
- [A mark with the text `...` itself shows alone though both fit: `view_label.c:54-57` takes the text for a cut one] → no layout has a reason for such a text.
- [`An action with no label` was never seen on the device] → its half is drawn by the calls every other half passes through.
