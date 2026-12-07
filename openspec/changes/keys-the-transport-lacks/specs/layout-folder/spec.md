# Spec Delta

## MODIFIED Requirements

### Requirement: A layout file's cells take the buttons
With a layout file chosen, a tap and a hold of Up, Down, Left, Right and OK on the main screen
SHALL act and be labeled as that file's cells give,
and SHALL do nothing and show no label where the file gives no cell.
What `button-actions`, `prompt-control`, `effort-control`, `voice-control`, `dolphin-deeds`, `app-screen`,
`main-screen` and `status-row` require of those taps and holds, they require of the built-in layout,
except where a requirement names any layout of the buttons.

#### Scenario: The file's keys
- **WHEN** `On the card`'s `10-first` is the folder's only file, the application is launched,
  and Up is held on the main screen with the link up
- **THEN** Claude Code prints `Set effort level to max (this session only)`, where the built-in layout sets `high`

#### Scenario: The page keys
- **WHEN** the folder's only file is the built-in layout written as its ten blocks, named `Read`,
  but Up's tap reads `action: pageup` and Down's `action: pagedown`;
  the application is launched, and Up, then Down, is tapped on the main screen with the link up,
  Claude Code showing a conversation longer than its window
- **THEN** the conversation scrolls up, then down, as `Fn+↑` and `Fn+↓` on the Mac's keyboard scroll it
