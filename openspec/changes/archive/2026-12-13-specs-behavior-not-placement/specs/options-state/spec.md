## REMOVED Requirements

### Requirement: The core holds the options' values
**Reason**: Which layer holds the options and which suite pins it is the code's, kept by `.claude/rules/engineering.md` and `.claude/rules/project-engineering.md`.

**Migration**: `options`, `options-rows` and `options-list` state what the options show and what a tap on them does; `button-actions` states the buzz Vibration turns off.

### Requirement: The platform follows the options
**Reason**: How the platform follows the core is the code's wiring; its scenarios count identifiers in source.

**Migration**: `options`, `options-file` and `app-screen` state what the options change on the screen and on the SD card.
