# Design

## Context

See `proposal.md`, Why. Lines cite `49b3aee`; firmware lines cite tag `1.5.1`.

| Fact | Where |
|---|---|
| 1. The power service publishes each event on its own thread; `battery.c` queues it there | [`power.c:88-111`, `:162-168`](https://github.com/flipperdevices/flipperzero-firmware/blob/1.5.1/applications/services/power/power_service/power.c#L88-L168); `battery.c:20-38` |
| 2. `power_get_info` is answered on that thread, between two ticks; a tick publishes every change it reads | [`power_api.c:24-37`](https://github.com/flipperdevices/flipperzero-firmware/blob/1.5.1/applications/services/power/power_service/power_api.c#L24-L37); [`power.c:211-212`, `:253-264`](https://github.com/flipperdevices/flipperzero-firmware/blob/1.5.1/applications/services/power/power_service/power.c#L211-L264) |
| 3. The loop serves nothing before `app_alloc` returns | `app.c:280-283` |
| 4. A once timer stops before its callback runs | documented: `event_loop_timer.h:110-117`; [`event_loop_timer.c:139-142`](https://github.com/flipperdevices/flipperzero-firmware/blob/1.5.1/furi/core/event_loop_timer.c#L139-L142) |
| 5. `screen_confirm` sets a moment iff it starts its timer, and stops the timer otherwise | `screen.c:56-63`, `:121-135` |
| 6. C gives the first enumerator 0 unless it is given a value; no enum under `src/` or `test/` gives one | [cppreference, Enumerations](https://en.cppreference.com/w/c/language/enum); `git grep -A2 'typedef enum'` |
| 7. The core includes no SDK header; `COUNT_OF` is `furi`'s | `host-tests`' `#include <(furi…` grep; `core_defines.h:55` |
| 8. Every mark and every key are parsed by a test through its own table | `layout_vocabulary_test.c:121-135`, `:175-181` |

## Goals / Non-Goals

**Goals:** no new file and no new test.

**Non-Goals:** the owner's three weighed items; `src/ui/`, whose loops start at `0` already.

## Decisions

**Platform-specific, for the pubsub, the event loop and its timers:** `battery.c`, `app.c`, `screen.c`.

- **`battery.h`:**
  `typedef void (*BatteryCallback)(uint8_t charge, bool charging, void* context);`
  and `Battery* battery_alloc(FuriEventLoop* event_loop, BatteryCallback callback, void* context);`,
  with one comment: it calls `callback` with the reading before it returns, then after each event, on the loop's thread.
  Its role is the SDK's callback with its context last, as `FuriEventLoopTimerCallback` (`event_loop_timer.h:35`).
  It beat one queue of whole readings in `app.c`: an event carries one half,
  and keeping the other on the power thread needs a lock `battery_alloc` cannot hold across `power_get_info`, which waits on that thread (fact 2).
  It beat `app.c` applying the events: the power service's rule would sit in `app.c`.
- **`battery.c`:** fields `callback`, `context`; `event_loop`, `queue`; `power`, `subscription`; `charge`, `charging`,
  set by `battery_alloc` in that order: the queue joins the loop before the pubsub subscription, the reading after it.
  `battery_event_callback` puts the `PowerEvent` on a queue of 8, as each queue holds now;
  `battery_queue_callback`, on the loop's thread, holds today's switch, writing its field, then calls `callback`.
  `battery_free` undoes it in reverse.
- **The opening reading is set and handed in `battery_alloc`,** not queued as two synthesized events, which would encode `charging_now`'s answer as an event to decode it back:
  an event queued before the read is older than it, and every change since follows it in the queue (fact 2).
  The comment over `battery_alloc` says so beside "subscribes before reading".
- **`app.c`:** `app_battery_callback` writes both into the `ViewState` and sets it once;
  `charge_queue`, `charging_queue`, their callbacks and four free lines go,
  and so does the comment over `battery_alloc`'s call: the reading is in the state once it returns (fact 3).
- **`screen.c`:** `screen_timer_callback`, registered for the three timers,
  clears each moment whose timer is no longer running (`furi_event_loop_timer_is_running`), then sets the state once (facts 4, 5).
  It beat a context per timer naming its moment: three contexts and a switch for what the timers already know.
- **Loops:** `for(Option option = 0; option < OptionMAX; option++)`, the counter keeping the enum's type, as `view_main.c:239` writes it;
  not from the first enumerator by name, for the reason the rule gives (fact 6).
  `config.yaml` gains, after the paragraph on a table indexed by an enum:

  ```yaml
  A loop over an enum runs from `0` to its `…MAX`, the indexes of every
  table the enum sizes: C numbers enumerators from 0 unless one is given
  a value, and a loop from the first one by name skips, with no warning,
  one written before it.
  ```

- **The core: `layout_vocabulary.c`'s marks.** `layout_vocabulary_marks[]`, its comment kept above it,
  then `static const size_t layout_vocabulary_mark_count`, `sizeof` the table over `sizeof` a row, among the tables;
  the loop reads it. The count inline beat it: the line passes `.clang-format`'s 99 columns.

**`architecture.md`:** the charge's paragraph becomes:
"The battery takes a queue of its own:
`battery.c`'s callback, on the power service's thread, puts each event it is told of on it,
and `battery.c`, on the event loop's thread, keeps the charge and the charging from them and from what the power service reads at the opening,
then hands both to `app.c`, which writes them into the `ViewState` `screen.c` shows and sets it whole."

**Test seams.** Loops and marks: the host suites, fact 8's tests among them.
`battery.c` and `screen.c` build for the device alone (`config.yaml`, Platform): the device scenarios `tasks.md` names.

## Risks / Trade-offs

- An event queued before the opening read shows older than it → only a change within that window, whose own event follows (fact 2).
- A full queue drops an event → as each queue does now; a tick publishes two at most (`power.c:253-264`).
- An enum given a first value breaks a loop from `0` → none is (fact 6); the rule says why it holds.
