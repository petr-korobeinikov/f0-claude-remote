---
description: The terms and actors of F0 Claude Remote, each defined once, as the specs and these pages use them.
---

# Domain

Terms and actors of F0 Claude Remote.
Each says what a thing is;
what F0 Claude Remote does with it is in the specs.

## Actors

User { #user }
:   A person who runs a Claude Code session on the Mac with the device in hand.

Developer { #developer }
:   A person who builds, checks or releases F0 Claude Remote from a clone of its repository.

Mac { #mac }
:   The computer that runs Claude Code and takes the device's keys.

Device { #device }
:   The Flipper Zero in the user's hand.

Firmware { #firmware }
:   The device's own software, under which F0 Claude Remote runs.

App { #app }
:   A program the firmware runs from its Apps menu; the app is F0 Claude Remote.

## Buttons

Button { #button }
:   One of the device's Up, Down, Left, Right, OK and Back.

Long press { #long-press }
:   The firmware's signal that a button has stayed down long enough.

Press { #press }
:   A button going down, whether it ends as a tap or a hold.

Tap { #tap }
:   A button released before its long press.

Hold { #hold }
:   A button kept down until its long press.

Gesture { #gesture }
:   Tap or hold, as a layout file names them.

Action { #action }
:   What a tap or a hold is given:
    keys to send, voice, or the next layout.

Voice { #voice }
:   The action that dictates into Claude Code's prompt while its hold lasts.

Dictation { #dictation }
:   One run of voice, from its start to its release.

Effort { #effort }
:   Claude Code's level of reasoning, which `/effort` sets.

## Assignments

Layout { #layout }
:   The actions and labels a set of taps and holds is given, under a name.

Built-in layout { #built-in-layout }
:   The layout the app carries in itself, named `Built-in`.

Layout file { #layout-file }
:   A file on the device's SD card that gives one layout.

Block { #block }
:   The lines of a layout file that give one cell.

Cell { #cell }
:   A tap's or a hold's place in a layout: its action and its label.

Unassigned { #unassigned }
:   Said of a tap or a hold the layout gives no action.

Label { #label }
:   What a tap or a hold shows on the main screen: a mark, a text or both.

Mark { #mark }
:   A small picture: a label's, the link's or Back's.

Notice { #notice }
:   The screen at launch that names a layout file or a part of one not loaded, and why.

## Screens

Main screen { #main-screen }
:   The screen of the status row above the ring.

Status row { #status-row }
:   The line across the top of the main screen.

Legend { #legend }
:   `HOLD` and `TAP` in the status row, telling a hold's look from a tap's.

Ring { #ring }
:   Up, Down, Left, Right and OK as the main screen draws them, round OK.

Frame { #frame }
:   What the display shows at one moment.

Plate { #plate }
:   The place of Up, Down, Left, Right or Back on a screen, which its tap and hold share.

Half { #half }
:   A tap's or a hold's share of a button's place on the ring.

Options { #options }
:   The screen that lists the options.

Option { #option }
:   A setting the user changes on the device, kept on its SD card.

## Keys

Keystroke { #keystroke }
:   One key sent to the Mac and released, with Ctrl or alone.

Chord { #chord }
:   Keystrokes Claude Code binds as one shortcut, each after the one before it
    ([Keybindings](https://code.claude.com/docs/en/keybindings#chords)).

Binding block { #binding-block }
:   An entry of `keybindings.json`'s `bindings` array: a context and the keys it binds to actions
    ([Keybindings](https://code.claude.com/docs/en/keybindings)).

Keyboard layout { #keyboard-layout }
:   The Mac's choice of the character each key types.

## Link

Link { #link }
:   The connection that carries the device's keys to the Mac: Bluetooth or USB.

## Dolphin

Dolphin { #dolphin }
:   The firmware's pet on the device, which levels up with XP.

XP { #xp }
:   The firmware's experience points for the dolphin.

Deed { #deed }
:   A piece of work that earns the dolphin XP.
