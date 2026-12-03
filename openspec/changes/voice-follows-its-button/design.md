# Design

## Context

See `proposal.md`, Why.
The change lands in the core, in `src/core/keymap.c` alone.

| Fact | Where |
|---|---|
| 1. `ok_released` names OK, and two cases read it: voice, and a voice cut by the link | `keymap.c:129`, `:165`, `:176` |
| 2. Each of the two modes has one way in: voice at a cell that starts it, on the main screen, and the cut from voice | `keymap.c:159-161`, `:215-218` |
| 3. Four lines leave them, two with the button still down, whose release then answers nothing, as the suite pins on OK | `keymap.c:168`, `:177`, `:229`, `:249`; `:162-163`, `:191-193`; `test/keymap_test.c:610`, `:745` |
| 4. `KeymapKey` has no enumerator for no button; the keymap's cell of no action is a named constant, and the firmware documents its `InputKeyMAX` as a special value | `keymap_key.h:3-11`; `keymap.c:22`; `furi_hal_resources.h:22` |
| 5. The suite runs 99 tests of the 136 on two layouts of the buttons, the first with voice on OK's hold | `test/keymap_test.c:4-39`; `grep -c 'test_run(' test/*_test.c` |
| 6. A suite is built from one source of the core | `.mise/tasks/test:28-30` |

## Goals / Non-Goals

**Goals:** the spec's, with the suite's 99 tests standing as written.

**Non-Goals:** the voice boards' texts,
and a way for the UI to read the button, which nothing asks for until they name it;
a tap that starts voice, and each line that names OK (`proposal.md`, Why);
voice's two actions, key, buzz and deed.

## Decisions

- **The keymap remembers the button at the hold that starts voice,**
  not asking its layout, at a release, whether that button's hold starts voice:
  two cells may (`layout.h:31-40`), and the second's release would end a voice it did not start.
- **The button is one field, `voice_key`, compared at every event as OK is (fact 1),
  so it opens as `keymap_no_voice_key`, a `static const KeymapKey` of `KeymapKeyMAX`,**
  not a flag per button, as `pressed` is (`keymap.c:13`), which needs no value for none (fact 4):
  the flag of a button left down by a voice the link cut would end the next voice.
- **Its name is `voice_key`, a button in the keymap's own word (`keymap.c:126`),**
  not `voice_button`, the specs' word:
  its comparison would read `key == voice_button`,
  and its type tells it from `actions_voice_key`, a key of the Mac's (`actions.c:8`).
- **No line that leaves the two modes clears the field (fact 3),**
  not each resetting it to `keymap_no_voice_key`:
  either mode is entered only after the hold that sets it (fact 2),
  so a reset changes no answer, and no test can pin it.
- **The suite's 99 tests stand on OK, their names too, and the rule's three take a third layout,**
  not the voice tests rewritten over a button:
  as written they pin that a layout shaped as the built-in one acts as before.
- **That layout gives voice to two holds, Up's and Down's, and nothing to OK,**
  not to Down's alone, as the sketch does:
  with one, a keymap that asks its layout, or that keeps its first button for good, passes.

`src/core/keymap.c` still maps a button event, a link change or the wait's end to an action,
given the mode, by its layout.
`Keymap` gains `voice_key`, a `KeymapKey`, after `pressed` (`:13`);
`keymap_no_voice_key` stands after `keymap_no_cell` (`:22`),
and `keymap_alloc` sets the field to it once the presses are forgotten (`:110`).
In `keymap_handle`, `ModeMain`'s case sets `voice_key` to the event's button
under the `if` that enters `ModeVoice` (`:159-161`),
and a local `voice_key_released`, true at the release of that field's button,
takes `ok_released`'s place (`:129`) in both cases (`:165`, `:176`).
`keymap.h` and every other line stand.

The tests, in `test/keymap_test.c`, each beside its twin on OK (`:307`, `:324`, `:588`):

- `keymap_test_voice_layout`, the start of voice on Up's hold and on Down's, every other cell empty,
  opened with the link up by `keymap_test_alloc_voice_layout`, as `:92-96` opens the other layout;
- `test_voice_ends_on_its_buttons_release`: for Up and for Down, each on a keymap of its own,
  the hold answers the start of voice and enters `ModeVoice`,
  the release answers the stop and returns to `ModeMain`, and a second release answers nothing;
- `test_voice_ignores_every_event_but_its_buttons_release`:
  the link cuts Down's voice and returns with no release, then Up is held;
  each of the 29 other events of the six buttons answers `ActionNone` in `ModeVoice`, and Up's release then the stop;
- `test_voice_cut_ends_on_its_buttons_release`: the link drops during Down's voice;
  each of the 29 other events keeps `ModeVoiceCut`, Back's hold answering exit and the rest nothing,
  and Down's release then answers nothing and enters `ModeNoLink`.

Test seam: `keymap.c`'s suite, through the layout handed at the opening (fact 6), a cycle for each mode.
Task 1.1's red is the first test's assert of the stop, as Up's release answers nothing (`keymap.c:165-167`);
the second fails on `develop` too, at OK's release, though a run ends at the first.
Task 1.2's red is the third test's assert of the mode, which OK's release moves (`:176-178`).

## Risks / Trade-offs

- Both voice boards say `OK` whichever button holds voice (`src/ui/view.c:48`, `:106`) →
  `src/platform/app.c:168` hands the keymap the built-in layout alone, and the suite's are the only others.
- `voice_key` outlives its voice → fact 2;
  the second test holds a voice against the button of the one before.
