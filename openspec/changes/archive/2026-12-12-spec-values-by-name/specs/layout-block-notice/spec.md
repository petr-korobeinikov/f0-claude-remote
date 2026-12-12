## MODIFIED Requirements

### Requirement: A block's reason has its words
Under the file's line the notice SHALL read, centered in the small font,
the words of the block's reason, each within the notice's line, as `layout-notice`'s `The notice says why` gives it:

| Reason | Words |
|---|---|
| The button | `unknown button` |
| The gesture | `gesture missing or unknown` |
| The action | `action missing` |
| Voice | `voice needs a hold` |
| A key | `unknown or reserved key` |
| The mark | `unknown mark` |
| The text | `text empty or not ASCII` |

#### Scenario: Every reason's words
- **WHEN** the folder's only file is, in turn, `read.txt` with the block of Up's tap changed,
  its `button` reading `Back`, its `gesture` `press`, its `action` left out, its `action` reading `voice`, then `ctrl+c`,
  its `mark` reading `Slash`; and `layout-fields`' file of `A field with no value`
- **THEN** the upper lines read `read.txt, line 4:`, `read.txt, line 5:`, three times `read.txt, line 6:`,
  `read.txt, line 7:` and `10-first, line 28:`, each over its reason's words, in the table's order
