# Spec Delta

## MODIFIED Requirements

### Requirement: The launch names a rejected layout file
Where `layout-choice` names a rejected file, the application SHALL open on a notice, before any other board:
the link's mark and the name of the layout it opens with, as `status-row` reads and cuts it, above a line across the display;
`Layout not loaded`; the two lines `The notice says where` and `The notice says why` give;
and OK's mark with `continue` in a thin frame.
Where it names none, no notice SHALL show.

#### Scenario: A rejected file
- **WHEN** the folder holds `openspec.txt`, which is `layout-folder`'s `05-broken`,
  and `read.txt`, the built-in layout written as its ten blocks with the `Name` `Read`,
  and the application is launched with the paired Mac in range
- **THEN** a frame equals `D_layout_error_notice` outside rows 30..47,
  which read `openspec.txt, line 6:` in x 23..104, and under it `unexpected field` in x 30..96

#### Scenario: No layout to open
- **WHEN** the folder holds that `openspec.txt` alone
- **THEN** the frame is that one with `Default` in the name's place, as `D_layout_default` draws it

#### Scenario: A long name
- **WHEN** that one file is named `openspec-propose-and-apply-change.txt`
- **THEN** its upper line reads `openspec-propose-..., line 6:`, in x 5..122

#### Scenario: No notice
- **WHEN** the folder holds `read.txt` alone
- **THEN** with no tap a frame equals `D_Main` with `Read` in the name's place

## ADDED Requirements

### Requirement: The notice says where
Under `Layout not loaded` the notice SHALL read, centered in the small font, the file's name,
then `, line ` with the number of the line `layout-rejection` answers, where it answers one, then a colon.
A name wider than the notice's line less what follows it SHALL be cut to that width, as `status-row` cuts a layout's,
and what follows it SHALL stay whole.

#### Scenario: No line
- **WHEN** the folder's only file is `layout-folder`'s `07-large`
- **THEN** the line reads `07-large:`, in x 44..83

### Requirement: The notice says why
Under that line the notice SHALL read, centered in the small font,
the words of the reason `layout-rejection` answers, each within the notice's line:

| Reason | Words |
|---|---|
| The size | `file is too large` |
| The type | `not a layout file` |
| The version | `Version missing or unknown` |
| The name | `Name missing or not ASCII` |
| A field | `unexpected field` |
| A repeat | `button and gesture repeat` |

#### Scenario: Every reason's words
- **WHEN** the folder's only file is, in turn, `07-large`;
  `read.txt` with the type `Claude Remote Options`; with the version `2`; cut after its version;
  `A rejected file`'s `openspec.txt`; and `read.txt` with Up's tap named again after its last block
- **THEN** the upper lines read `07-large:`, `read.txt, line 1:`, `read.txt, line 2:`, `read.txt:`,
  `openspec.txt, line 6:` and `read.txt, line 48:`, each over its reason's words, in the table's order
