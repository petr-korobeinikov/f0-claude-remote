# host-tests Specification

## Purpose

Proves the app's logic on the Mac, with no device and no Flipper SDK,
so a failure names the broken rule before anything reaches the hardware.

## Requirements

### Requirement: A task runs the tests on the host
`mise run test` SHALL build every suite under `test/` with the system `cc`,
Flipper's warnings as errors and the address and undefined-behavior sanitizers,
and run it. It is the one task that needs a compiler from outside the project.

#### Scenario: Green
- **WHEN** `mise run test` runs with no device attached
- **THEN** it exits 0 and prints one `ok <name>` line per test

#### Scenario: A failing test
- **WHEN** an assertion fails and the output is piped
- **THEN** the task exits non-zero, names the assertion's file and line,
  and the `ok` lines before it are all there

### Requirement: Tests stay out of the package
`test/` SHALL build into no package, and SHALL stay under the linter.

#### Scenario: Package
- **WHEN** `mise run build` runs
- **THEN** `compile_commands.json` lists no path under `test/`

#### Scenario: Lint
- **WHEN** a `.c` file under `test/` breaks Flipper's format and `mise exec -- ufbt lint` runs
- **THEN** it exits non-zero and names that file

### Requirement: The core decides when the wait is counted
What the 60 s of `bluetooth-link` and `usb-link` are counted from, and what ends the count,
SHALL be decided in `src/core/`, which answers every event with what the count does:
it starts, it stops, or it stays as it is.
The keymap's suite SHALL pin that answer,
and the platform SHALL start and stop its timer by it alone, keeping no count of its own.

#### Scenario: Started
- **WHEN** the app opens, the link drops, a press starts over on the stopped screen, or Right's hold switches the link
- **THEN** the core answers that the count starts

#### Scenario: Stopped
- **WHEN** the link comes up, or the 60 s end
- **THEN** the core answers that the count stops

#### Scenario: Left as it is
- **WHEN** any other event comes:
  a button event with no link, a drop reported again, OK released after a cut,
  or an event with the link up or on the stopped screen that starts nothing over
- **THEN** the core answers that the count stays as it is

#### Scenario: Nothing counted in the platform
- **WHEN** `git grep -n 'wait_ms[^(]' -- src/platform` runs
- **THEN** it prints nothing

### Requirement: Every mode is asked how long it waits
The core SHALL say how long each mode waits for a link in a `switch` over the modes,
so `mise run test` fails at a mode nobody has asked.

#### Scenario: A mode not asked
- **WHEN** an enumerator is added to the enum in `src/core/mode.h`,
  and to no switch but the one that says what light a mode gives the display,
  and `mise run test` runs
- **THEN** it exits non-zero and names that enumerator at the switch that says how long a mode waits

### Requirement: The core decides when the display is lit
Whether the backlight of `app-screen`'s `The backlight follows the offer` is held on, left to the device or off
SHALL be decided in `src/core/`,
which says it of each mode, in a `switch` over the modes, given `options`' Backlight.
A suite of its own SHALL pin that answer for every mode and either value,
and the platform SHALL light and darken the display by it alone, asked in one place, at the opening as after it,
naming no action for the light.

#### Scenario: Lit
- **WHEN** the mode holds the link or offers it: main or no link, with the options, the notice or nothing over it,
  voice, or a voice cut by the link, and Backlight is `On`
- **THEN** the core answers that the display is held lit

#### Scenario: Left to the device
- **WHEN** the mode is one of those four, and Backlight is `Auto`
- **THEN** the core answers that the display is left to the device

#### Scenario: Dark
- **WHEN** the mode is the one of a stopped offer, with Backlight `On` or `Auto`
- **THEN** the core answers that the display is dark

#### Scenario: No action named for the light
- **WHEN** `git grep -n -E 'ActionGiveUp|ActionStartOver' -- src/platform` runs
- **THEN** it prints nothing

#### Scenario: The opening
- **WHEN** `git grep -n 'display_light' -- src/platform` runs
- **THEN** it prints four lines of `app.c`: the head of the one function that asks the core for the light, and its call there,
  then the one that opens the backlight and the one that sets it after an event, each with that function's answer

#### Scenario: A mode not asked
- **WHEN** an enumerator is added to the enum in `src/core/mode.h`, and to no switch, and `mise run test` runs
- **THEN** it exits non-zero and names that enumerator at the switch that says what light a mode gives the display

### Requirement: The core decides which link is in use
Which of the links of `bluetooth-link` and `usb-link` the app is on, and which is the other one,
SHALL be decided in `src/core/` by the keymap,
which answers both after every event, and SHALL be named there by no action and by no call on the transport.
The keymap's suite SHALL pin when the link moves to the other and when it stays,
and the platform SHALL put the transport on that link, as it shows it on the screen,
at the opening as after an event.

#### Scenario: Moved
- **WHEN** Right's hold fires on the no-link screen, from a press made there
- **THEN** the core answers the other link it answered before the hold, and no action

#### Scenario: Stayed
- **WHEN** any other event comes:
  another button's event on the no-link screen, Right tapped there,
  its hold fired there from no press or from one made on another screen,
  Right held on another screen, or a change of mode
- **THEN** the core answers the link it held

#### Scenario: The other link
- **WHEN** the core is on Bluetooth, or on USB
- **THEN** it answers USB as the other link for the first, and Bluetooth for the second

#### Scenario: Named by no action and no call
- **WHEN** `git grep -l -E 'Usb|Bluetooth' -- src/core` runs
- **THEN** it prints `src/core/keymap.c` and `src/core/link.h` alone

#### Scenario: The platform follows
- **WHEN** `git grep -n 'keymap_link' -- src/platform` runs
- **THEN** it prints three lines of `app.c`:
  the one that gives the screen's state the link, at the opening as after an event,
  and the two that open the transport and set it after an event

### Requirement: The core decides when the legend ends
Whether the main screen's status row ends in the legend or in the battery of `app-screen`
SHALL be decided in `src/core/` by the keymap, which answers it after every event.
The keymap's suite SHALL pin what ends the legend and what leaves it,
and the platform SHALL show the row's end by that answer alone, at the opening as after an event.

#### Scenario: Opened
- **WHEN** a keymap opens, and when its link comes up
- **THEN** the core answers the legend

#### Scenario: Ended
- **WHEN** a button goes down on the main screen, on either link
- **THEN** the core answers the battery,
  and still does once voice, the options, a lost link or a stopped offer has come and gone

#### Scenario: Left
- **WHEN** any other event comes before that press:
  a press, tap or hold on a no-link board or on the stopped screen,
  the release or the tap, on the main screen, of a button that went down before the link came up,
  a link report, or the wait's end
- **THEN** the core answers the legend

#### Scenario: The platform follows
- **WHEN** `git grep -n 'keymap_legend' -- src/platform` runs
- **THEN** it prints one line of `app.c`, which gives the screen's state the legend, at the opening as after an event

### Requirement: The core says how many cells a charge fills
How many cells of `app-screen`'s battery a charge fills SHALL be decided in `src/core/`:
as many of the cells as the charge is of full, a part of a cell counting as one,
and every cell from a full charge on.
A suite of its own SHALL pin it, and the UI SHALL size the bar by that answer alone.

#### Scenario: Rounded up
- **WHEN** the core is asked how many of 20 cells a charge of 1, 5, 6, 94 or 95 % fills
- **THEN** it answers 1, 1, 2, 19 and 19

#### Scenario: Empty and full
- **WHEN** the charge is 0 %, 96 %, 100 %, or a reading past 100
- **THEN** it answers no cell for the first, and all 20 for each of the others

#### Scenario: By that answer alone
- **WHEN** `git grep -n 'charge_cells' -- src/ui src/platform` runs
- **THEN** it prints one line of `view_battery.c`

### Requirement: The core decides when the lightning shows at the opening
Whether `app-screen`'s battery opens with its lightning SHALL be decided in `src/core/`:
while the device charges, below a full charge, before the charger is done.
A suite of its own SHALL pin it, and the platform SHALL open the battery by that answer alone.

#### Scenario: Charging
- **WHEN** the device charges at 0 or 99 %, the charger not done
- **THEN** the core answers the lightning

#### Scenario: Not charging
- **WHEN** the device does not charge, charges at 100 %, or the charger is done
- **THEN** the core answers none

#### Scenario: By the opening's answer alone
- **WHEN** `git grep -n 'charging_now' -- src/ui src/platform` runs
- **THEN** it prints one line of `battery.c`

### Requirement: The core says how long a sent action stays named
For how long the status row names an action, as `status-row` has it, SHALL be decided in `src/core/`:
3 s for each action that flashes, and no time for any other.
The feedback's suite SHALL pin it, and the platform SHALL name an action by that answer alone.

#### Scenario: Named
- **WHEN** the core is asked of the action that sends its cell's keys
- **THEN** it answers 3000 ms

#### Scenario: Not named
- **WHEN** it is asked of no action, the start or the stop of voice, exit, giving up or starting over
- **THEN** it answers none

#### Scenario: By that answer alone
- **WHEN** `git grep -n 'feedback_sent_ms' -- src/ui src/platform` runs
- **THEN** it prints one line of `app.c`

### Requirement: The keymap reads each button's action from a layout
What a tap and a hold of each button but Back do on the main screen SHALL be data:
a layout of the buttons, which the keymap is handed at its opening.
Any tap or hold that sends keys SHALL give the same action, whatever its keys.
The built-in layout SHALL be a unit of `src/core/` with a suite of its own, which pins its every cell.
The keymap's suite SHALL pin, with layouts of its own, that the keymap answers what its layout gives,
and the platform SHALL hand the keymap the layout the core chose.

#### Scenario: The built-in layout
- **WHEN** the built-in layout's suite reads the tap and the hold of every button
- **THEN** the taps of Up, Down, Left, Right and OK and the holds of the first four give the same action, which sends its cell's keys,
  OK's hold gives the start of voice,
  and Back gives nothing

#### Scenario: Another layout
- **WHEN** a keymap opens with a layout unlike the built-in one, and its buttons are tapped and held on the main screen
- **THEN** the core answers the action that layout gives each tap and hold, and none where it gives none

#### Scenario: Each button's own cell
- **WHEN** a keymap opens with a layout that gives nine taps and holds the same action,
  and each button but Back is tapped and held on the main screen
- **THEN** with each action the core answers that button's own cell of the tap or the hold

#### Scenario: Back
- **WHEN** a keymap opens with a layout that gives Back's tap and hold an action
- **THEN** Back's tap opens the options with no action, and its hold answers exit

#### Scenario: Named by the layout alone
- **WHEN** `git grep -n 'ActionSend' -- src/core/keymap.c` runs
- **THEN** it prints nothing

#### Scenario: The platform hands it over
- **WHEN** `git grep -n 'layout_builtin' -- src/platform` runs
- **THEN** it prints two lines of `app.c`: the include,
  and the one that opens the keymap with the core's choice, the built-in layout its fallback

### Requirement: The keys a tap or a hold sends come from the layout
Which keys a tap or a hold sends SHALL be data, voice's key aside: its layout's cell holds them beside the action, however many.
The built-in layout's suite SHALL pin every cell's keys,
and the keymap's suite that the keymap answers, with an action, the cell that gave it, with that cell's keys and no others.
The actions' suite SHALL pin that the core sends the keys it is handed, naming none of its own but voice's,
and the platform SHALL hand the core the keys of the cell the keymap answers.

#### Scenario: The built-in keys
- **WHEN** the built-in layout's suite reads the keys of every cell
- **THEN** the taps of Up, Down, Left and Right give their arrow's key and OK's gives Enter,
  Up's hold gives Ctrl+X then Ctrl+F, Down's Ctrl+X twice, Left's Ctrl+X then Ctrl+L and Right's Esc,
  and OK's hold and Back give no key

#### Scenario: Answered with the action
- **WHEN** a keymap opens with a layout unlike the built-in one, whose cells hold one key, two or three,
  and a button is tapped and held on the main screen
- **THEN** with each action the core answers that layout's own cell of the tap or the hold, its keys in their order

#### Scenario: Answered with nothing else
- **WHEN** a keymap has just opened, or an event comes that takes no action of the layout:
  the one after a tap or a hold that acted, be it a release, a link report or the wait's end,
  Back's tap or hold, a tap begun with no link, or a tap on the options
- **THEN** the core answers a cell that holds no key

#### Scenario: Sent as handed
- **WHEN** the core performs the action that sends its cell's keys,
  handed a sequence of no key, of one, of two or of three
- **THEN** it sends nothing for the first,
  and for each of the others sends each key down and up in order, each up before the next goes down

#### Scenario: Not sent by the rest
- **WHEN** the core performs any other action, handed two keys
- **THEN** the start of voice sends Ctrl+Q down alone, its stop sends it up alone,
  and no action, exit, giving up and starting over send no key

#### Scenario: Keys named by the layout alone
- **WHEN** `git grep -n -E 'TransportKey(Arrow|Enter|Esc|Control[^Q])' -- src/core/actions.c src/core/keymap.c` runs
- **THEN** it prints nothing

#### Scenario: The platform hands the keys over
- **WHEN** `git grep -n -E 'keymap_action_cell|actions_perform' -- src/platform` runs
- **THEN** it prints two lines of `app.c`: the one that reads the cell an action came from,
  and the one that hands the core that cell's keys

### Requirement: The core says how long a sent action flashes
How long the flash of `app-screen`'s `A sent action flashes its element` lasts SHALL be decided in `src/core/`,
for an action that sends its cell's keys, from those keys:
100 ms for an arrow's key, PageUp's or PageDown's alone and 400 ms for any others,
and no time for any other action.
The feedback's suite SHALL pin it,
and the platform SHALL hand the core, with the action, the keys of the cell the keymap answers.

#### Scenario: An arrow alone
- **WHEN** the core is asked of each action that sends its cell's keys, handed the key of each arrow alone
- **THEN** it answers 100 ms

#### Scenario: A page key alone
- **WHEN** it is asked of each of them, handed PageUp's key alone, then PageDown's
- **THEN** it answers 100 ms

#### Scenario: Any other keys
- **WHEN** it is asked of each of them, handed Enter's key, Esc's, Tab's, Space's, Backspace's, Delete's, Home's or End's,
  a chord of two Ctrl letters, or an arrow's key or PageUp's with a second after it
- **THEN** it answers 400 ms

#### Scenario: Any other action
- **WHEN** it is asked of no action, the start or the stop of voice, exit, giving up or starting over, handed an arrow's key alone
- **THEN** it answers none

#### Scenario: Handed the cell's keys
- **WHEN** `git grep -n 'feedback_flash_ms' -- src/platform` runs
- **THEN** it prints one line of `app.c`, which hands the core the action and the keys of the cell it came from

### Requirement: A cell says whether it runs /clear
Whether a tap or a hold runs `/clear` SHALL be data:
its cell in a layout of the buttons says so, beside the action, its keys and its label.
The built-in layout's suite SHALL pin that word for every cell.

#### Scenario: Left's hold alone
- **WHEN** the built-in layout's suite reads the word of every cell
- **THEN** Left's hold runs `/clear`, and no other tap or hold does, Back's included

### Requirement: The core says which deed an action earns
Which deed of `dolphin-deeds` an action earns SHALL be decided in `src/core/`:
a clear for an action that sends its cell's keys, where that cell runs `/clear`,
a dictation for the start of voice,
and none for any other.
The deed's suite SHALL pin it,
and the platform SHALL hand the core, with the action, the word of the cell the keymap answers.

#### Scenario: A clear
- **WHEN** the core is asked of each action that sends its cell's keys
- **THEN** it answers a clear where the cell runs `/clear`, and no deed where it does not

#### Scenario: A dictation
- **WHEN** it is asked of the start of voice, whatever its cell says
- **THEN** it answers a dictation

#### Scenario: The rest
- **WHEN** it is asked of no action, the stop of voice, exit, giving up or starting over, whatever the cell says
- **THEN** it answers no deed

#### Scenario: Handed the cell's word
- **WHEN** `git grep -n 'deed_earned' -- src/platform` runs
- **THEN** it prints one line of `app.c`, which hands the core the action and the word of the cell it came from

### Requirement: Voice ends on the release of the button that started it
Which button's release ends voice SHALL be decided in `src/core/` by the keymap, from the hold that started it:
it is that hold's button, whichever a layout of the buttons gives the start of voice to;
the keymap SHALL name OK for the notice only.
After a link lost during voice, the same release alone SHALL turn the mode of a voice cut by the link into no link.
The keymap's suite SHALL pin both with a layout of its own,
which gives the start of voice to the holds of two buttons and nothing to OK.

#### Scenario: Its button's release
- **WHEN** a keymap opens with a layout that gives the start of voice to the holds of two buttons and nothing to OK,
  and either button is held on the main screen, then released
- **THEN** the core answers the start of voice at the hold and its stop at the release, once

#### Scenario: Any other event
- **WHEN** the link has cut a voice one of the two started and returned with that button still down,
  the other is held, and any event of any button comes but the other's release,
  OK's release and the first's among them
- **THEN** the core answers no action and voice stays on,
  and the other's release then stops it

#### Scenario: After a link lost during voice
- **WHEN** the link drops during a voice one of the two started,
  and any event of any button comes but that button's release
- **THEN** the mode stays that of a voice cut by the link,
  and the core answers exit at Back's hold and no action at any other event;
  that button's release then gives no link, with no action

#### Scenario: OK named nowhere in the keymap
- **WHEN** `git grep -n 'KeymapKeyOk' -- src/core/keymap.c` runs
- **THEN** it prints one line, which names the button whose tap ends `layout-notice`'s notice

### Requirement: The core answers the button that started voice
The keymap SHALL answer which button's hold started voice, through voice and through a voice cut by the link,
and the platform SHALL hand that button to the screen with the mode.
The keymap's suite SHALL pin it on its layout that gives the start of voice to the holds of two buttons and nothing to OK.

#### Scenario: Its button answered
- **WHEN** a keymap opens with that layout, either button is held on the main screen,
  and the link then drops
- **THEN** the core answers that button in voice and again in the voice cut by the link

#### Scenario: The platform hands it over
- **WHEN** `git grep -n 'keymap_voice_key' -- src/platform/app.c` runs
- **THEN** it prints one line, the one that gives the screen's state the button with the mode

### Requirement: The core reads a layout file by its fields
What `layout-file`, `layout-blocks`, `layout-actions`, `layout-keys` and `layout-labels` say
of a file that holds a layout of the buttons SHALL be decided in `src/core/`,
which asks for the file's fields one at a time, by name, through an interface it names,
and builds the layout from the values handed to it, keeping no value past its next read.
The vocabulary's suite and the reader's, on a source of its own that frees each value at the next read,
SHALL pin every scenario of the five.

#### Scenario: Every scenario pinned
- **WHEN** `mise run test` runs
- **THEN** the vocabulary's suite prints an `ok` line for `Named in either case`, `Every key by its name`, `Keys in either case`,
  `Another name`, `A reserved letter`, `Every mark by its name` and `A bad label`,
  the reader's suite for each other scenario of the five, and the sanitizers report nothing

#### Scenario: Read again
- **WHEN** a reader that rejected a file after two blocks of it reads another, which names the tap or hold of one of them
- **THEN** it answers the second's layout, with nothing of the first

### Requirement: The reader's memory holds the largest file
The reader SHALL keep a layout's name, keys and texts in memory of its own, until it reads again or ends,
with room for all of them that a file of 4096 bytes can hold, however many bytes a key takes.
It SHALL drop the cell of a block whose keys or text that room cannot take,
and reject a file whose name it cannot, writing nothing past it.
The reader's suite SHALL pin the room by `layout-file`'s `A long action`, `A long label` and `The longest name`,
and what lies past it by the scenarios below.

#### Scenario: Past the room
- **WHEN** the suite's source, giving a size of 4096 bytes, hands a block that stands,
  then a tap whose action names 4097 keys, then a hold of `voice` whose `text` is 4097 characters long
- **THEN** the first cell stands, the other two are dropped, and the sanitizers report nothing

#### Scenario: A name past the room
- **WHEN** the suite's source, giving a size of 4096 bytes, hands a `Name` of 4096 characters
- **THEN** the core rejects the file, and the sanitizers report nothing

### Requirement: No cell of a layout file says it runs /clear
Whether a tap or a hold runs `/clear` SHALL stay the built-in layout's word alone:
a layout file has no field for it, and the reader SHALL build no cell that says so, whatever keys it sends.
The reader's suite SHALL pin it.

#### Scenario: The clear chord
- **WHEN** the reader reads a block whose action reads `ctrl+x ctrl+l`, the built-in layout's own keys for `/clear`
- **THEN** its cell gives both keys, and does not say it runs `/clear`

### Requirement: The core chooses the layout the app opens with
Which of the folder's files the app opens with and moves to SHALL be decided in `src/core/`,
which asks for names and layouts through an interface it names, and is handed the kept name, the fallback and the notice.
The choice's suite SHALL pin `layout-choice`'s, `layout-choice-previous`' and `layout-kept-file`'s scenarios on a folder of its own,
which frees each name at the next it hands,
and the platform SHALL open the keymap with the core's answer, comparing no names itself.

#### Scenario: Every scenario pinned
- **WHEN** `mise run test` runs
- **THEN** the choice's suite prints an `ok` line for each of `layout-choice`'s, `layout-choice-previous`' and `layout-kept-file`'s scenarios
  but `Listings ended`, which the twenty-four close together, and the sanitizers report nothing

#### Scenario: The platform follows
- **WHEN** `git grep -n -E 'layout_choice_(first|next)|layout_reader_read|strcmp' -- src/platform` runs
- **THEN** it prints two lines of `app.c`, which hand the keymap's opening the core's choice and ask it of an action,
  and one of `layout_folder_card.c`, which hands the core's reader a file's fields

### Requirement: The built-in layout's name is the core's
The name `status-row` gives the built-in layout SHALL be that layout's data in `src/core/`,
pinned by its suite and spelled nowhere else under `src/`.

#### Scenario: The built-in name
- **WHEN** the built-in layout's suite reads the layout's name
- **THEN** it reads `Built-in`

#### Scenario: Spelled once
- **WHEN** `git grep -n -e '"Built-in"' -e '"Default"' -- src` runs
- **THEN** it prints one line, of `src/core/layout_builtin.c`, and it holds `"Built-in"`

### Requirement: The core says whether a tap or a hold is assigned
Whether a layout of the buttons assigns a tap or a hold SHALL be decided in `src/core/`:
its cell is assigned where it holds an action, a mark or a text,
and unassigned where it holds none of the three,
as `layout-blocks` leaves one no block names and `layout-actions` one whose block is broken.
A suite of its own SHALL pin it,
and the UI SHALL tell an unassigned half by that answer alone.

#### Scenario: Unassigned
- **WHEN** the core is asked of a cell with no action, no mark and no text
- **THEN** it answers that the cell is unassigned

#### Scenario: Assigned by its action
- **WHEN** it is asked of a cell that sends keys, of one that starts voice and of one that asks for the next layout,
  each with no mark and no text
- **THEN** it answers that each is assigned

#### Scenario: Assigned by its label
- **WHEN** it is asked of a cell with a mark alone, and of one with a text alone, each with no action
- **THEN** it answers that each is assigned

#### Scenario: By that answer alone
- **WHEN** `git grep -n 'layout_cell_assigned' -- src/ui src/platform` runs
- **THEN** it prints four lines, two for a plate and two of `view_ok_button.c`, for OK:
  for each, the one that paints an assigned hold and the one that dots an unassigned half

### Requirement: The core says how long the row says there is no next layout
For how long the status row says there is no next layout, as `status-row` has it, SHALL be decided in `src/core/`,
from the action and the layout of the buttons `layout-choice` or `layout-choice-previous` answers for it:
3 s for the action that asks for the next layout or the one before answered none, and no time otherwise.
The feedback's suite SHALL pin it, and the platform SHALL say it by that answer alone.

#### Scenario: Said
- **WHEN** the core is asked of the action that asks for the next layout, and of the one that asks for the layout before, with no layout answered
- **THEN** it answers 3000 ms

#### Scenario: Moved
- **WHEN** it is asked of either with a layout answered
- **THEN** it answers none

#### Scenario: Any other action
- **WHEN** it is asked of no action, the one that sends its cell's keys, the start or the stop of voice,
  exit, giving up or starting over, with no layout answered and with one
- **THEN** it answers none

#### Scenario: By that answer alone
- **WHEN** `git grep -n 'feedback_no_next_layout_ms' -- src/ui src/platform` runs
- **THEN** it prints one line of `app.c`

### Requirement: The core shares a plate between its halves
How wide each half of `plate-fit`'s plates stands, how far into it its label starts, and a plate's widest SHALL be decided in `src/core/`,
from each label's width and the pixels it keeps before and after it, each half's least, and the widths the plate allows both halves together;
the label centered between those pixels, a spare pixel after it.
A suite of its own SHALL pin it, and the UI SHALL size a plate's halves, and cap the labels it measures, by that answer alone.

#### Scenario: Exact
- **WHEN** the core is asked, in Up's plate, for a tap's mark alone and a hold's text
  that with their margins fill Up's widest exactly
- **THEN** it answers each half as wide as its label with its margins, each label its margin before it in

#### Scenario: Raised to the least
- **WHEN** it is asked, in Up's plate, for two texts that take no width
- **THEN** it answers each half at its least, each label centered between its margins

#### Scenario: Between Right's widths
- **WHEN** it is asked, in Right's plate, for a tap's mark alone at its least,
  beside a hold's text that with the tap needs a width between two Right allows, then one Right allows exactly
- **THEN** it answers the tap at its least and the hold taking the rest of the next width Right allows,
  the hold's label centered between its margins, then the two as their labels need

#### Scenario: Past every width
- **WHEN** it is asked, in Right's plate, for a tap's mark alone at its least beside a hold's text wider than Right's widest,
  then for those two labels swapped
- **THEN** it answers the narrower at its least and the wider taking the rest of Right's widest, then the same swapped

#### Scenario: Halved
- **WHEN** it is asked, in Right's plate, for two texts alike, each needing all of Right's widest with its margins
- **THEN** it answers Right's widest split in two, the spare pixel to the hold

#### Scenario: The widest
- **WHEN** it is asked for the widest of Up's plate, then of Right's
- **THEN** it answers the most of Up's widths, then of Right's

#### Scenario: By that answer alone
- **WHEN** `git grep -n 'plate_fit(' -- src/ui` runs,
  then `git grep -n -E 'plate_fit_most|width_count' -- src/ui`
- **THEN** the first prints one line of `view_ring_plate.c`;
  the second prints one line of `view_ring_plate.c`, which asks the core for the widest,
  and four of `view_main.c`, each setting a plate's count of widths

### Requirement: The switch shows the other link the core answers
The plate reading `Switch to` on `app-screen`'s no-link boards SHALL show the mark of the other link the keymap answers,
which the platform SHALL hand the screen at the opening as after an event,
and the UI SHALL write each link's mark once.

#### Scenario: The switch draws the core's answer
- **WHEN** `git grep -n 'other_link' -- src/ui src/platform` runs,
  then `git grep -n -w -E 'I_usb|I_bluetooth' -- src/ui`
- **THEN** the first prints the field of `view_state.h`, one line of `view.c`, which hands the no-link board that link's mark,
  and one line of `app.c`, which gives the screen's state the other link, at the opening as after an event;
  the second prints two lines of `view.c`, a link's mark each

### Requirement: The core says whether a notice names a file
Whether `layout-notice`'s notice names a file SHALL be decided in `src/core/`, beside the notice:
it names one unless its name is empty.
A suite of its own SHALL pin it,
and the core SHALL read the empty name nowhere else.

#### Scenario: A name or none
- **WHEN** the core is asked of a notice with a name, and of one with an empty name
- **THEN** it answers that the first names a file, and the second none

#### Scenario: Said once
- **WHEN** `git grep -n -F 'notice->file[0]' -- src` runs
- **THEN** it prints a line of `layout_notice.c`, which says whether a notice names a file,
  and one of `layout_choice.c`, which empties the name at the choice's opening
