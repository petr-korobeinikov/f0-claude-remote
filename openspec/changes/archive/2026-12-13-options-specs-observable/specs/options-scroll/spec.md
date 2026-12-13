## REMOVED Requirements

### Requirement: The rows shown follow the cursor
**Reason**: It names the core, the suites and the platform's hand-over, and `The platform follows` reads source.

**Migration**: `Up to three rows show, the cursor's among them` takes the rest, with `Down and up`, `Stayed` and `A list that fits`.

### Requirement: The core places the scrollbar's thumb
**Reason**: Its title and body name the layer and the suite, its rounding is geometry,
`Many rows` holds more rows than any layout gives, and `By that answer alone` reads source.

**Migration**: `The scrollbar's thumb follows the rows shown` takes the rest, with `Three of four` and `Fits`.

## ADDED Requirements

### Requirement: Up to three rows show, the cursor's among them
The options SHALL show their rows three at once, or all of them where there are fewer, from a first row shown,
which SHALL be the first row at the opening and SHALL move on a tap of Up or Down alone,
and only when the cursor leaves the rows shown:
to the cursor's row when it lies before them, and so that they end on it when it lies past them.

#### Scenario: Down and up
- **WHEN** a file gives the layout, the options open for the first time since a launch, and Down is tapped four times, then Up four times
- **THEN** the first row shown is `Layout`, `Layout`, `Unassigned` and `Layout`,
  then `Unassigned`, `Unassigned`, `Unassigned` and `Layout`, and no key is sent

#### Scenario: Stayed
- **WHEN** a file gives the layout, `Unassigned` is the first row shown, and Back is tapped twice, Left and Right are tapped,
  and the link drops and returns
- **THEN** `Unassigned` is the first row shown after each

#### Scenario: A list that fits
- **WHEN** the built-in layout is in use, the options open, and Down is tapped twice, then Up twice
- **THEN** `Vibration` is the first row shown each time

### Requirement: The scrollbar's thumb follows the rows shown
Where the options' scrollbar thumb stands on its track, and how long it is, SHALL follow the rows:
none while the options hold no more rows than they show;
otherwise as long a part of its track as the rows shown are of all the rows,
and as far down the rest of the track as the first row shown is of the last that can stand first.

#### Scenario: Three of four
- **WHEN** a file gives the layout, and `Layout` is the first row shown, then `Unassigned`
- **THEN** the thumb is three quarters as long as its track, at the track's top, then at its bottom,
  as `E_options_layout` and `E_options_layout_scrolled` draw it

#### Scenario: Fits
- **WHEN** the built-in layout is in use, and the options open
- **THEN** they show no thumb
