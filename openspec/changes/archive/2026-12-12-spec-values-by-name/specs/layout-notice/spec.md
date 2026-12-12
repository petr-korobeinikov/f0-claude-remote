## MODIFIED Requirements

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
