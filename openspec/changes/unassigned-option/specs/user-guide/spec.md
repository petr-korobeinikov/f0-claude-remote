## MODIFIED Requirements

### Requirement: Button layouts are written down
`docs/guide/layouts.md` SHALL say where layout files go, their order and which one a launch opens,
how the options' `Layout` row moves between them and their `Unassigned` row picks an unassigned half's look, how one is written,
what each action, key and mark gives, which Ctrl letters a file cannot send and why, what each mistake costs,
and how `keybindings.json` runs a command, linking `https://code.claude.com/docs/en/keybindings`.

#### Scenario: Content
- **WHEN** the page is read
- **THEN** it names `apps_data/f0_claude_remote/layout/`, the order by name;
  `layout-file`'s three opening fields and `layout-blocks`' five, in order;
  `voice` on a hold, `next layout`, the 14 keys' names and `ctrl+` with a letter;
  each of `layout-keys`' eight reserved letters with who takes it;
  the seven marks; each of the 13 reasons' words with its cost, the file or the block;
  that a broken file shows a notice at launch and the remote opens a layout that loads;
  that a launch opens the file `next layout` or the options moved to last, if it loads;
  that the options lead with `Layout` while a file gives the layout, Left opening the one before and Right the next;
  that `Unassigned` follows it, its values `Dots`, `Tread` and `Cross`, `Dots` until changed;
  that a file's `/clear` earns no XP; and `command:<name>`
