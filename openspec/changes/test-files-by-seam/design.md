# Design

## Context

See `proposal.md`, Why. The change lands in the host tests, `test/`; no layer of `src/` moves.
Lines cite `d64427e`; `notice-from-the-app` drops `keymap_test.c:55`, `:57` and `:2022`
and rewrites `:98`, `:161`, `:169`, `:190` and `:445`, none of the lines here.

| Fact | Where |
|---|---|
| 1. A suite links every core source and every `*_fake.c`; `copier-f0`'s runner, `src/core/<path>.c` alone for `test/<path>_test.c` and every `*_fake.c` | `.mise/tasks/test:9-21`, `:32`; `copier-f0` `v2026.12.1`, `template/.mise/tasks/test:9-19`, `:30`; `.copier-answers.yml:2` |
| 2. The three lists, alike but for their names | `keymap_test.c:59-95`, `option_choice_test.c:6-42` |
| 3. Their reads: 133 openings of a choice, `:1557-1558`, `:1595`, `:1648`, `:1791-1792`; 15 lines | `keymap_test.c`; `option_choice_test.c:45-195` |
| 4. The keymap's 112 tests pin one state machine: every event passes one table of presses, which each move of the mode clears, before the overlay or the mode answers it | `keymap.c:68-79`, `:231-256`; 13 requirements of seven specs name its suite, `host-tests/spec.md:46` the first |
| 5. The reader's 42 tests are the scenarios its specs assign it | `host-tests/spec.md:413-420`, `:431`, `:446`; `layout-rejection/spec.md:54`; `layout-block-rejection/spec.md:36` |
| 6. The choice's 24 tests are its three specs' 25 scenarios but `Listings ended` | `host-tests/spec.md:455-461`; `layout-choice/spec.md:47` |
| 7. "Of its own" names a double: the choice's suite pins "on a folder of its own", the fake folder | `options-list/spec.md:15`; `host-tests/spec.md:455` |

## Goals / Non-Goals

**Goals:** each suite past a screen decided by its seams; the lists written once;
261 `ok` lines, 112 of them the keymap's and 12 the choice's, as before.

**Non-Goals:**

- The runner's divergence from `copier-f0` (fact 1), the owner's commit in that repository.
- The wait as a unit of the core, the one seam `keymap.c` shows (`keymap-options-cursor`'s Non-Goals),
  struck by the owner on 2026-12-10; `keymap.c` holds 273 lines not blank.

## Decisions

| Suite | Decided | Its one task |
|---|---|---|
| `keymap_test.c` | stays whole (fact 4) | Pins the keymap's answer to every event |
| `layout_reader_test.c` | stays whole (fact 5) | Pins what the reader builds of a layout file's fields |
| `layout_choice_test.c` | stays whole (fact 6) | Pins which file of the folder the choice answers |
| `option_list_fake.c`, new | fact 2 | Gives the host suites their lists of options |

- **The three suites stay whole,** not split by group of rules:
  a group pins no unit of its own, so the split would move tests with no seam behind them,
  into files `copier-f0`'s runner links no source for (fact 1).
- **The keymap's tests that read the choice stay the keymap's:** each pins which event reaches it (`keymap_test.c:1548-1862`),
  the keymap's rule; how the choice steps is its own suite's (`option_choice_test.c:105-203`).
- **The rejections stay the reader's:** the reason and line are its answer, and `layout_rejection.h` holds a type alone.
- **Each keymap test keeps opening its own choice,** as `keymap-options-cursor` decided:
  a fixture holding both would rewrite all 112 tests for about 270 lines, the file still past a screen.
- **The lists go to a `*_fake.c`,** not to a header of static lists:
  a header holds only the contract, and a fake is the one file both runners link into every suite (fact 1);
  it calls nothing of the core, so either links it.
- **Named `option_list_fake`:** `option_list.h` names the list the choice is handed, `option_list_builtin.c` gives the core's,
  and a test's double puts `fake` after the header's name.
  Each function takes the word the suites use, `short`, `long` and `layout` (`option_choice_test.c:69`, `:193`).
- **Functions, not objects:** a header's data stays behind functions, as in the other three fakes.
- **The lists move as they are,** their `true` included, which `option-values-once` left to the suites (its Non-Goals).
- **The assertions on a cell's keys and label, in three suites, stay** (`keymap_test.c:374-394`, `layout_builtin_test.c:6-33`, `layout_reader_test.c:104-153`):
  each reads its own source of cells, and an assertion is no double for a fake to hold.
- **No spec changes** (fact 7).

```c
/* test/option_list_fake.h */
const OptionList* option_list_fake_short(void);
const OptionList* option_list_fake_long(void);
const OptionList* option_list_fake_layout(void);
```

| File | Change |
|---|---|
| `test/option_list_fake.h` | includes `option_list.h`; the three declarations |
| `test/option_list_fake.c` | includes its header, then `<stdbool.h>`; `static const OptionList option_list_fake_short_list`, `_long_list`, `_layout_list`, `keymap_test.c:59-95`'s bodies; each function returns its list's address |
| `test/option_choice_test.c` | `:6-42` go; includes `option_list_fake.h`; `&option_choice_test_option_list` reads `option_list_fake_short()`, `_long_` `option_list_fake_long()`, `_layout_` `option_list_fake_layout()` |
| `test/keymap_test.c` | `:59-95` go; includes `option_list_fake.h` after `option_choice.h`; the same three reads; `:1557` and `:1791` read the rows through a local `const OptionList* option_list` |
| `docs/development/host-tests.md` | `:38` ends with `;`, and the list of doubles closes on the bullet below |

> - code that opens the options' choice gets an `OptionList` from `option_list_fake_short`, `option_list_fake_long` or `option_list_fake_layout` in `test/option_list_fake.h`.

No new type, so no role to look up.

**Test seams.** The two suites: their 124 tests read the lists, and their `ok` lines stand.

## Risks / Trade-offs

- A list changes in the move → the 124 tests reading it fail, and the counts fall.
- A fake's name clashes with a core one → every external name carries its file's prefix; `mise run test` links them all.
