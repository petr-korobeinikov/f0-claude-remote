# Design

## Context

See `proposal.md`, Why. The change lands in the core, `plate_fit`, and in one line of the UI above it. Lines cite `74b35ae`, which `label-width-once` leaves as they are in these files.

| Fact | Where |
|---|---|
| 1. A plate's widths ascend; `plate_fit_most`, static, answers the last one's `most`, which `plate_fit_total` and `plate_fit` read | `plate_fit.h:18`; `plate_fit.c:9-11`, `:20`, `:29` |
| 2. The ring plate reads the last `most` out of the table and caps each label it measures by it, a cut that changes no width the core answers | `view_ring_plate.c:41-51`, `:103-108` |
| 3. `plate_fit_need` sums a label and its margins, then raises the sum to the half's least; `plate_fit_offset` sums them again | `plate_fit.c:3-7`, `:48-56` |
| 4. `plate_fit.h` serves the ring plate's calls and the tables `view_main.c` hands it | `view_ring_plate.c:60`, `:111`; `view_ring_plate.h:9`; `view_main.c:5`, `:50-122` |
| 5. `room` names a text's room inside the margins, the half less them | `view_label.h:17`; `view_ring_plate.c:137-142` |
| 6. The suite's plates are Up's, `most` 62, and Right's, its last `most` 35; the host tests build with `-Werror` | `test/plate_fit_test.c:4-28`; `.mise/tasks/test:26` |

## Goals / Non-Goals

**Goals:** the widest read once, in the core; a label's room summed once; every board as before.

**Non-Goals:** the half's room for a cut text, `view_ring_plate.c:140-141`: the UI subtracts the margins it owns, a fact no other file writes.

## Decisions

| File | Change |
|---|---|
| `src/core/plate_fit.h` | `size_t plate_fit_most(const PlateFitPlate* plate);` before `plate_fit`, the order the ring plate calls them |
| `src/core/plate_fit.c` | `static size_t plate_fit_taken(const PlateFitLabel* label)` first, answering `before + width + after`; `plate_fit_need` raises `plate_fit_taken`'s answer to `least`; `plate_fit_most` moves unchanged to open the public functions, as the header orders them; `plate_fit_offset`'s `taken` is `plate_fit_taken(label)` |
| `src/ui/view_ring_plate.c` | `:103` becomes `size_t most = plate_fit_most(&plate->fit);` |
| `test/plate_fit_test.c` | `test_the_widest_is_the_last_width`, first in the file and in `main` |

- **`plate_fit_most` goes public,** not a `most` field of `PlateFitPlate`:
  the field would write the table's last `most` again in each of `view_main.c`'s four plates (fact 4).
- **It keeps its name,** not `plate_fit_widest`: `most` is the field it answers, and the name the UI's local and `view_label_width`'s parameter already carry.
- **The header gains it, not a second header:** the ring plate, its one caller, already reads `plate_fit.h` (fact 4).
- **The sum is a static function,** not `plate_fit_need(label, 0)` from the offset:
  a least of 0 hides the sum behind a raise that never acts.
- **`taken`,** the word the offset already uses (`plate_fit.c:49`), not `room`, which names the text's room inside the margins (fact 5).
- **It stays static:** no file outside `plate_fit.c` sums a label; the UI hands the core the margins and the width apart (`view_ring_plate.c:27-38`).

No new type, so no role to look up; the names follow the file prefixes under Engineering.

**Test seams.**

- `test_the_widest_is_the_last_width` asserts `plate_fit_most(&up_plate) == 62` and `plate_fit_most(&right_plate) == 35`,
  `host-tests`' `The widest`. Before the header declares it, the suite's build stops at the call (fact 6).
- `plate_fit_taken` is a refactor under a green suite: the six tests already pinning `plate_fit` and `plate_fit_offset` read every sum it answers.
- The UI's line: `geometry-shapes`' trace, `canvas-check/trace/trace.sh` in the working files folder, builds `plate_fit.c` with the UI and draws texts past each plate's widest (`driver.c:16-46`); equal traces draw equal pixels.

## Risks / Trade-offs

- `plate_fit_total` calls `plate_fit_most` from above its definition → the header's declaration, included at `plate_fit.c:1`, stands before both.
