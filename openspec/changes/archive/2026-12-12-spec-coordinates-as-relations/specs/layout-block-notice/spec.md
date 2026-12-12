## MODIFIED Requirements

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
- **THEN** a frame equals `D_layout_error_notice` but for `Layout not loaded` and the two lines under it,
  which read, each centered, `Block not loaded`, `read.txt, line 6:`,
  and under it `unknown or reserved key`

#### Scenario: Continued
- **WHEN** OK is tapped on that notice
- **THEN** a frame equals `D_Main` with `Read` in the name's place, outside Up's plate
