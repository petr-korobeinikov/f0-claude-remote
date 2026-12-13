## REMOVED Requirements

### Requirement: The core decides when the wait is counted
**Reason**: Which layer decides and which suite pins it is the code's, kept by `.claude/rules/engineering.md` and `.claude/rules/project-engineering.md`.

**Migration**: `bluetooth-link` and `usb-link` state what the wait counts from and what a press does to it.

### Requirement: Every mode is asked how long it waits
**Reason**: An enumerator a `switch` leaves out stops the build by `.claude/rules/engineering.md`.

**Migration**: `bluetooth-link` and `usb-link` state the wait's length.

### Requirement: The core decides when the display is lit
**Reason**: Which layer decides and which suite pins it is the code's, kept by `.claude/rules/engineering.md` and `.claude/rules/project-engineering.md`.

**Migration**: `app-screen`'s `The backlight follows the offer` and `options` state it.

### Requirement: The core decides which link is in use
**Reason**: Which layer decides and which suite pins it is the code's, kept by `.claude/rules/engineering.md` and `.claude/rules/project-engineering.md`.

**Migration**: `usb-link`, `bluetooth-link` and `button-actions` state it.

### Requirement: The core decides when the legend ends
**Reason**: Which layer decides and which suite pins it is the code's, kept by `.claude/rules/engineering.md` and `.claude/rules/project-engineering.md`.

**Migration**: `app-screen` and `main-screen` state it.

### Requirement: The core says how many cells a charge fills
**Reason**: Which layer decides and which suite pins it is the code's, kept by `.claude/rules/engineering.md` and `.claude/rules/project-engineering.md`.

**Migration**: `app-screen` states the battery as the firmware's status bar draws it.

### Requirement: The core decides when the lightning shows at the opening
**Reason**: Which layer decides and which suite pins it is the code's, kept by `.claude/rules/engineering.md` and `.claude/rules/project-engineering.md`.

**Migration**: `app-screen` states it.

### Requirement: The core says how long a sent action stays named
**Reason**: Which layer decides and which suite pins it is the code's, kept by `.claude/rules/engineering.md` and `.claude/rules/project-engineering.md`.

**Migration**: `status-row`'s `The status row names the action sent` states it.

### Requirement: The keymap reads each button's action from a layout
**Reason**: That a layout is data in the core is the code's shape.

**Migration**: `layout-folder`, `layout-blocks` and `button-actions` state what each cell does.

### Requirement: The keys a tap or a hold sends come from the layout
**Reason**: Which layer decides and which suite pins it is the code's, kept by `.claude/rules/engineering.md` and `.claude/rules/project-engineering.md`.

**Migration**: `layout-actions`' `An action sends keys, starts voice or names the next layout` takes the keys' order; the built-in keys stay in `prompt-control`, `effort-control` and `voice-control`.

### Requirement: The core says how long a sent action flashes
**Reason**: Which layer decides and which suite pins it is the code's, kept by `.claude/rules/engineering.md` and `.claude/rules/project-engineering.md`.

**Migration**: `app-screen`'s `A sent action flashes its element` takes the flash of a layout file's cells.

### Requirement: A cell says whether it runs /clear
**Reason**: That a cell carries the word is the code's shape.

**Migration**: `button-actions`, `prompt-control` and `dolphin-deeds` state which hold runs `/clear` and what it earns.

### Requirement: The core says which deed an action earns
**Reason**: Which layer decides and which suite pins it is the code's, kept by `.claude/rules/engineering.md` and `.claude/rules/project-engineering.md`.

**Migration**: `dolphin-deeds` states it.

### Requirement: Voice ends on the release of the button that started it
**Reason**: Which layer decides and which suite pins it is the code's, kept by `.claude/rules/engineering.md` and `.claude/rules/project-engineering.md`.

**Migration**: `button-actions`' `Voice ends on its own button's release` takes it; `app-screen`'s `A voice cut by the link has a screen of its own` states the release after a drop.

### Requirement: The core answers the button that started voice
**Reason**: How the button reaches the screen is the code's wiring.

**Migration**: `app-screen` states the arrow of that button on voice's screens.

### Requirement: The core reads a layout file by its fields
**Reason**: Which layer decides and which suite pins it is the code's, kept by `.claude/rules/engineering.md` and `.claude/rules/project-engineering.md`.

**Migration**: `layout-file`, `layout-blocks`, `layout-actions`, `layout-keys` and `layout-labels` state the reading.

### Requirement: The reader's memory holds the largest file
**Reason**: The reader's memory is the code's.

**Migration**: `layout-file` states the longest file, action, label and name.

### Requirement: No cell of a layout file says it runs /clear
**Reason**: How the reader builds a cell is the code's.

**Migration**: `dolphin-deeds`' `Dictations and /clear earn XP` takes it.

### Requirement: The core chooses the layout the app opens with
**Reason**: Which layer decides and which suite pins it is the code's, kept by `.claude/rules/engineering.md` and `.claude/rules/project-engineering.md`.

**Migration**: `layout-choice`, `layout-choice-previous` and `layout-kept-file` state it.

### Requirement: The built-in layout's name is the core's
**Reason**: Where a string is spelled is the code's.

**Migration**: `status-row` states the built-in layout's name.

### Requirement: The core says whether a tap or a hold is assigned
**Reason**: Which layer decides and which suite pins it is the code's, kept by `.claude/rules/engineering.md` and `.claude/rules/project-engineering.md`.

**Migration**: `main-screen`'s `An unassigned half shows dots` names the half by `docs/domain.md`'s Unassigned.

### Requirement: The core says how long the row says there is no next layout
**Reason**: Which layer decides and which suite pins it is the code's, kept by `.claude/rules/engineering.md` and `.claude/rules/project-engineering.md`.

**Migration**: `status-row`'s `The status row reads No next layout` states it.

### Requirement: The core shares a plate between its halves
**Reason**: Which layer decides and which suite pins it is the code's, kept by `.claude/rules/engineering.md` and `.claude/rules/project-engineering.md`.

**Migration**: `plate-fit` states it.

### Requirement: The switch shows the other link the core answers
**Reason**: Its one scenario counts identifiers in source.

**Migration**: `app-screen` states `Switch to` and each link's mark.

### Requirement: The core says whether a notice names a file
**Reason**: How the notice is stored is the code's.

**Migration**: `layout-notice` states when a notice stands.
