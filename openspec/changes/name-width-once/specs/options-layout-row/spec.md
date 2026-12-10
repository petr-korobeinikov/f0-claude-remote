## MODIFIED Requirements

### Requirement: The options lead with the layout while a file gives it
While a file of the folder gives the layout of the buttons in use, the options SHALL show `Layout` as their first row,
its value the layout's name, cut at the width of `status-row`'s `A long name is cut`, in the options' smaller font,
then `Unassigned`, `Vibration` and `Backlight`, three at once, as `options-scroll` shows them;
while the built-in layout is in use, `Vibration` and `Backlight` alone, as `options` has them.

#### Scenario: Shown
- **WHEN** the folder holds `layout-switch`'s `Next and round` files and the card no `options.txt`,
  the application is launched, its notice ended by a tap of OK, Up held once, then Back tapped, then Down three times
- **THEN** the frames after Back, the first Down and the third equal `E_options_layout`, `E_options_unassigned_dots`
  and `E_options_layout_scrolled`

#### Scenario: With the built-in layout
- **WHEN** the folder is not on the card, and Back is tapped on `D_Main`
- **THEN** a frame equals `E_options_vibration_on`

#### Scenario: A long name
- **WHEN** the folder's only file is `status-row`'s `A long name is cut` file, named `OpenSpec review`, and Back is tapped
- **THEN** a frame equals `E_options_layout_long`
