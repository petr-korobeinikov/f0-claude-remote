# Spec Delta

## RENAMED Requirements

- FROM: `### Requirement: The application carries its name`
- TO: `### Requirement: The app carries its name`
- FROM: `### Requirement: The application opens on its one screen`
- TO: `### Requirement: The app opens on its one screen`
- FROM: `### Requirement: Holding Back leaves the application`
- TO: `### Requirement: Holding Back leaves the app`
- FROM: `### Requirement: A new launch replaces the running application`
- TO: `### Requirement: A new launch replaces the running app`

## MODIFIED Requirements

### Requirement: The app carries its name
The device SHALL list the app as `Claude Remote`.

#### Scenario: Apps menu
- **WHEN** Apps → Bluetooth opens on the device after `mise run launch`
- **THEN** it lists `Claude Remote`

### Requirement: The app opens on its one screen
Starting the app SHALL show its screen across the whole display,
with no menu first and no system status bar.

#### Scenario: Start
- **WHEN** `mise run launch` runs
- **THEN** the device shows the screen, with no status bar above it

### Requirement: Holding Back leaves the app
Holding Back for the device's long press SHALL end the app, from the options as from the main screen,
and a short press SHALL end nothing,
except on `D_stopped`, where Back's press ends it at once.

#### Scenario: Long press
- **WHEN** Back is held until the long press fires
- **THEN** the app ends and the device returns to the screen it was started from

#### Scenario: Short press
- **WHEN** Back is pressed and released before the long press fires, on any board but `D_stopped`
- **THEN** the app stays open, and its screen changes only as `options` says

#### Scenario: Stopped screen
- **WHEN** Back is pressed on `D_stopped`
- **THEN** the app ends at once, and the device returns to the screen it was started from

### Requirement: A new launch replaces the running app
`mise run launch` SHALL succeed while the app is open on Bluetooth.

#### Scenario: Launch over a running copy
- **WHEN** `mise run launch` runs while the app is open on Bluetooth
- **THEN** it exits 0, its log reads `App closed`, and the app opens again

### Requirement: The status follows the link
The screen SHALL show the ring, under the name of the layout of the buttons,
only while the Mac holds the link, which over Bluetooth means paired.
While the link is offered with none up and the options are closed, it SHALL show `No link` and `Reconnecting...` with no ring,
and `Keys are not sent` unless a voice was cut.
Every no-link board SHALL keep its two lines on the rows of `D_stopped`.

#### Scenario: Opened with no link
- **WHEN** the app opens with no Mac connected
- **THEN** a frame read off the device equals board `D_disconnected`

#### Scenario: The link drops
- **WHEN** the link drops on the main screen
- **THEN** a frame equals `D_disconnected`, with no press

#### Scenario: The link drops during a flash
- **WHEN** the link drops while a flash runs
- **THEN** a frame equals `D_disconnected`, and stays equal past the flash's end

#### Scenario: Nothing jumps
- **WHEN** OK is released on `D_disc_voice`, or the offer stops on `D_disconnected`
- **THEN** the two lines stay on their rows

#### Scenario: The legend
- **WHEN** the developer looks at `D_disconnected` on the device
- **THEN** the status row ends in `HOLD`, white on a black plate, with no `TAP`

### Requirement: A stopped offer has a screen of its own
Once the app stops offering the link, whatever is held,
the screen SHALL show board `D_stopped` until a button is pressed:
`D_disconnected`'s status row with no legend, `Reconnect stopped`, `Any button: retry`,
and the Back mark with `exit` in a thin frame, as a tap.

#### Scenario: Stopped
- **WHEN** the app stops offering the link
- **THEN** a frame equals `D_stopped`

#### Scenario: Stopped with OK still down
- **WHEN** OK stays down on `D_disc_voice` until the app stops offering the link
- **THEN** a frame equals `D_stopped`

#### Scenario: Started over
- **WHEN** a button but Back is pressed on `D_stopped`
- **THEN** a frame equals `D_disconnected`

### Requirement: The backlight follows the offer
While the app holds or offers the link, the backlight SHALL stay on,
whatever the device's Backlight Time,
unless `options`' Backlight is `Auto`:
then it SHALL go off once that time passes with no press, and come on again at a press.
Once the app stops offering the link, the backlight SHALL go off at once, whichever the option,
and the press that starts over SHALL bring it back.
Leaving the app SHALL hand the backlight back to the device's Backlight Time.

#### Scenario: Held on
- **WHEN** the link comes up after a press on `D_stopped`, with Backlight `On`,
  and twice the device's Backlight Time passes with no press
- **THEN** the backlight is on

#### Scenario: Off on stopping
- **WHEN** the app stops offering the link
- **THEN** the backlight goes off with no press

#### Scenario: Leaving after starting over
- **WHEN** the app ends after a press on `D_stopped`,
  and twice the Backlight Time passes on the desktop with no press
- **THEN** the backlight is off

#### Scenario: Left to the device
- **WHEN** Backlight is `Auto`, and the device's Backlight Time passes on `D_Main` with no press
- **THEN** the backlight is off, and a tap on Back lights it and opens the options

#### Scenario: Held again
- **WHEN** Backlight is turned `On` again, and the Backlight Time passes with no press
- **THEN** the backlight is on

#### Scenario: Leaving after a change
- **WHEN** the app ends after Backlight was turned `Auto` and `On` again,
  and the Backlight Time passes on the desktop with no press
- **THEN** the backlight is off

### Requirement: USB has boards of its own
Once USB is taken, the status row SHALL show a USB mark where Bluetooth's boards show theirs,
`Connect the cable` in place of `Reconnecting...`,
and, on `D_usb_disconnected` alone, Right's hold for Bluetooth on a black plate reading `Switch to` and the Bluetooth mark,
with the legend of `D_disconnected`.

#### Scenario: Boards
- **WHEN** the app is on USB
- **THEN** `D_usb_main`, `D_usb_voice`, `D_usb_disconnected`, `D_usb_disc_voice` and `D_usb_stopped`
  stand in for `D_Main`, `D_voice`, `D_disconnected`, `D_disc_voice` and `D_stopped`

#### Scenario: A flash
- **WHEN** an action flashes on USB
- **THEN** its element flashes as on Bluetooth, under the USB mark

#### Scenario: On Bluetooth
- **WHEN** the app is on Bluetooth
- **THEN** no status row shows a USB mark

#### Scenario: The legend on USB
- **WHEN** the developer looks at `D_usb_disconnected` on the device
- **THEN** the status row ends in `HOLD`, white on a black plate, with no `TAP`

### Requirement: The battery takes the legend's place
From the first press on the main screen until the app ends,
its status row SHALL end in the battery the firmware's status bar draws, at the same place:
its bar as long as the charge, and its lightning while the device charges.
`D_Main`, `D_usb_main` and each `D_sent_*` SHALL then show it there.

#### Scenario: The first press
- **WHEN** Back is tapped on `D_Main`, then on the options
- **THEN** a frame equals, in the battery's place, the desktop's read before the launch at the same charge,
  elsewhere `D_Main` with the legend's place clear

#### Scenario: The charge
- **WHEN** the battery shows and the charge is read
- **THEN** the bar is as wide as it gives, changed since the press or not

#### Scenario: The lightning
- **WHEN** the device charges below full, plugged in before the launch or after it
- **THEN** the battery shows the lightning as the desktop does
