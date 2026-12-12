# Proposal

## Why

`rules.specs` holds every spec to `docs/domain.md`'s terms word for word, yet four words the specs use hundreds of times carry two meanings each and are on the page under none:
`press` names a button going down (`with no press`), a tap (`Hold and press read apart`, `Short press`) and a key sent down to the Mac (`SHALL press Ctrl+Q and leave it down`);
`frame` names what the display shows (`a frame read off the device equals`) and a tap's thin outline (`a thin frame`, `the cursor's frame`);
`plate` names a button's place (`Back's plate`, `plate-fit`) and a hold's black (`white on a black plate`);
`block` names a layout file's block and a `keybindings.json` entry (`the keybindings.json block`), and once a verb (`blocks pairing`).
The minority senses sit in 21 requirements of 11 specs and in 14 pages of `docs/`.
This is item 6c of the owner's spec cleanup after the template update, after `app-and-chord-terms`.

- **How hard:** relatively simple - five terms defined, 21 requirements reworded and the code's own names for a frame and a sent key renamed, no behavior;
  planned and implemented on `feature/update-copier-f0`, by the owner's call that the cleanup rides on the update's branch.
- **Rigor:** lite - no API, contract, migration or security in it.
- **Covers the item whole:** `press`, `frame`, `plate` and `block`.
  `developer-guide`'s `Development holds the moved lines` checks a past move, not behavior: the owner's call, 2026-12-12, retires it in a change of its own after this one.
- **Builds on `develop` and the seven cleanup changes on `feature/update-copier-f0`; no queued plan changes a requirement this one does,
  and the two that use the words, `plate-fit-sums-once` and `notice-from-the-app`, use the meanings kept.**
- **Lands as `docs(domain): define press, frame, plate and block`.**
- **A press is a button going down, tap or hold to come:** the owner's call, 2026-12-12, and the firmware's own `InputTypePress`;
  a tap is `tap`, a key sent to the Mac is sent `down` and `up`, as the scenarios already check it (`Ctrl+Q down`), or a keystroke.
- **A frame is what the display shows at one moment:** the owner's call, 2026-12-12; a line drawn round a label or a row is an `outline`, the word `main-screen` already gives the recess's.
- **A plate is a button's place, a hold's black is `black`:** over the black fill the owner first agreed to, since `plate-fit`, `host-tests` and every `Back's plate` mean the place,
  and the code's `ViewPlate` and `plate_fit` name the place too, so no identifier moves.
- **`keybindings.json`'s block is a binding block,** Claude Code's word: "`bindings` | Array of binding blocks by context" ([Keybindings](https://code.claude.com/docs/en/keybindings)); Markdown's `code block` and Jinja's `{% block %}` stay theirs.
- **The code says `outline` too:** the owner's call, 2026-12-12 - a term is shared, so `src/ui`'s `frame` for a line drawn round a plate, a row or OK's face moves, the SDK's `canvas_draw_rframe` alone keeping its word.
  `view_plate_draw_outline`, which clears its area before it outlines it, becomes `view_plate_draw_cleared_outline`, freeing the name for `view_plate_draw_frame`'s; `view_rectangle_draw_rframe` becomes `view_rectangle_draw_outline`.
- **A key sent to the Mac goes `down` and `up` in the code too,** by the same call: `transport_press` and `transport_release` become `transport_key_down` and `transport_key_up`, `TransportLink`'s and each link's alike, the fake's `pressed` becomes `down`,
  and `actions_tap` and the tests that say a sent key is tapped say it is sent as a keystroke; the SDK's `furi_hal_hid_kb_press` and `ble_profile_hid_kb_press` alone keep `press`.
- **A button on another screen or board is clicked, chosen or pushed:** the Mac's `Connect`, CLion's `Resume`, Flipper Mobile App's `Install` and the debug board's `RESET`, so `press`, `tap` and `hold` stay the device's.
- **Three requirements are removed and added again under new names:** OpenSpec keeps a modified requirement's scenario names, and `Hold and press read apart`, `Short press` and `Block` change theirs.
- **No Purpose changes:** none of the four words stands in a minority sense in one.

### Terms

| Group | Term | What it is |
|---|---|---|
| Buttons | Press | A button going down, whether it ends as a tap or a hold |
| Assignments | Block | The lines of a layout file that give one cell |
| Screens | Frame | What the display shows at one moment |
| | Plate | The place of Up, Down, Left, Right or Back on a screen, which its tap and hold share |
| Keys | Binding block | An entry of `keybindings.json`'s `bindings` array: a context and the keys it binds to actions |

No lasting decision beyond the terms.

## What Changes

- `docs/domain.md` defines the terms above, word for word, each with an anchor.
- In specs and `docs/`, each minority sense takes the word its bullet above gives.
- `src/` and `test/` rename as the two bullets above say; no scenario's verdict changes, and the test total stands.

## Capabilities

### New Capabilities

None.

### Modified Capabilities

- `voice-control`, `host-tests`, `prompt-control` (2), `effort-control`: a key sent down, not pressed.
- `bluetooth-link`: the Mac takes no press.
- `main-screen`: `The screen shows the status and every button's action` removed and added as `The main screen shows the status and every button's actions`, with a tap, an outline and black;
  `An unassigned half shows dots`'s black.
- `app-screen`: `Holding Back leaves the app` removed and added as `Holding Back ends the app`, with a tap;
  outlines in `A sent action flashes its element`, `A stopped offer has a screen of its own`, `The options have boards of their own`;
  black in that one, `The status follows the link`, `USB has boards of its own`, `No link shows Right's hold for USB`.
- `options`, `layout-notice`: an outline.
- `user-guide`: `Claude Code setup gives the block` removed and added as `Claude Code setup gives the binding block`; binding blocks in `Quick start reaches a dictated prompt` and `Button layouts give three examples`.
- `internals-guide`: `Bluetooth explains the app's own profile` without the verb `blocks`.

## Impact

- `docs/domain.md`, `docs/quick-start.md`, `docs/guide/{installation,pairing,using-the-remote,usb,layouts,claude-code-setup,troubleshooting}.md`,
  `docs/internals/{architecture,bluetooth,keys-in-claude-code}.md`, `docs/development/{host-tests,debugging,debug-probe}.md`.
- `src/ui/view_{rectangle,plate}.{h,c}`, `src/ui/view_{options,ok_button,stopped,notice,main,ring_plate}.c`;
  `src/core/{transport.h,actions.c}`, `src/platform/transport_{link.h,hid.c,bluetooth.c,usb.c}`, `test/{transport_fake.h,transport_fake.c,actions_test.c}`.
- 11 main specs on sync.
