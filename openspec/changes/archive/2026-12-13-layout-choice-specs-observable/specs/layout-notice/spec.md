## REMOVED Requirements

### Requirement: The launch names a rejected layout file
**Reason**: The domain's word for a file the app does not take is "not loaded", as the notice itself reads.

**Migration**: `The launch tells of a layout file not loaded` states it in that word, with its four scenarios.

## ADDED Requirements

### Requirement: The launch tells of a layout file not loaded
Where `layout-choice` names a file not loaded, the app SHALL open on a notice, before any other board:
the link's mark and the name of the layout it opens with, as `status-row` reads and cuts it, above a line across the display;
`Layout not loaded`; the two lines `The notice says where` and `The notice says why` give;
and OK's mark with `continue` in a thin outline.
Where it names no file, no notice SHALL show.

#### Scenario: A rejected file
- **WHEN** the folder holds `openspec.txt`, which is `layout-folder`'s `05-broken`,
  and `read.txt`, the built-in layout written as its ten blocks with the `Name` `Read`,
  and the app is launched with the paired Mac in range
- **THEN** a frame equals `D_layout_error_notice` but for the two lines under `Layout not loaded`,
  which read, centered, `openspec.txt, line 6:`, and under it `unexpected field`

#### Scenario: No layout to open
- **WHEN** the folder holds that `openspec.txt` alone
- **THEN** the frame is that one with `Built-in` in the name's place, as `D_layout_default` draws it

#### Scenario: A long name
- **WHEN** that one file is named `openspec-propose-and-apply-change.txt`
- **THEN** its upper line reads `openspec-propose-..., line 6:`, centered within the notice's line

#### Scenario: No notice
- **WHEN** the folder holds `read.txt` alone
- **THEN** with no tap a frame equals `D_Main` with `Read` in the name's place
