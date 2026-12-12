# Spec Delta

## Purpose

Says what the remote tells at its launch of a block it did not load from the file
whose layout of the buttons it opens with: `layout-notice`'s notice under another message,
with the block's line and its reason's words.

## ADDED Requirements

### Requirement: The launch tells of a block not loaded
Where `layout-choice` names a file that gave its layout of the buttons,
the application SHALL open on `layout-notice`'s notice, with three things changed:
`Block not loaded`, centered, stands in the place of `Layout not loaded`;
`The notice says where`'s line gives the line of the block's reason, as `layout-block-rejection` answers it;
and the line under it reads that reason's words.
What `layout-notice` says of OK's tap, of Back and of a change of link, it SHALL say of this notice too.

#### Scenario: A dropped cell
- **WHEN** the folder's only file is `layout-notice`'s `read.txt` with Up's tap reading `action: ctrl+c`,
  and the application is launched with the paired Mac in range
- **THEN** a frame equals `D_layout_error_notice` outside rows 18..47,
  which read `Block not loaded` in x 23..103, `read.txt, line 6:` in x 33..94,
  and under it `unknown or reserved key` in x 12..115

#### Scenario: Continued
- **WHEN** OK is tapped on that notice
- **THEN** a frame equals `D_Main` with `Read` in the name's place, outside Up's plate, x 3..67 of rows 14..24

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
